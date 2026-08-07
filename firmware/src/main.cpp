#include <Arduino.h>
#include <Wire.h>
#include <esp_task_wdt.h>

// Ecossistema de classes do Biobox OS
#include "SensorClima.h"
#include "SensorSolo.h"
#include "SensorNivel.h"
#include "AtuadorRele.h"
#include "RelogioRTC.h"
#include "LuzLED.h"
#include "InterfaceOLED.h"

// ==========================================
// 📍 MAPEAMENTO DE PINOS ESP32
// ==========================================
#define PINO_SDA 21     //preto
#define PINO_SCL 22     // branco
#define PINO_LED 14
#define QTD_LEDS 16
#define PINO_BOMBA 26      // Cinza
#define PINO_NEVOA 27      // Verde
#define PINO_AQUECEDOR 13  // Amarelo
#define PINO_EXAUSTOR 25   // Branco (movido do GPIO12: pino de strapping do boot do ESP32)
#define PINO_SOLO 32
#define PINO_NIVEL 33

// Watchdog: reinicia o ESP32 se o loop principal travar (ex: I2C preso)
#define WDT_TIMEOUT_SEGUNDOS 15

// ==========================================
// 🎯 PARÂMETROS DO BIOMA
// ==========================================
const int UMIDADE_SOLO_ALVO = 40; 
const float UMIDADE_AR_ALVO = 80.0; 
const float TEMP_ALVO = 25.0;
const float MARGEM_HISTERESE = 5.0; 
const float MARGEM_TEMP = 2.0;

const int HORA_AMANHECER = 6; 
const int HORA_ANOITECER = 20;

// ==========================================
// 🛠️ INSTÂNCIAS
// ==========================================
SensorClima clima;
SensorSolo solo(PINO_SOLO);
SensorNivel nivelAgua(PINO_NIVEL);

AtuadorRele bombaAgua(PINO_BOMBA, true);
AtuadorRele umidificador(PINO_NEVOA, true);
AtuadorRele aquecedor(PINO_AQUECEDOR, true);
AtuadorRele exaustor(PINO_EXAUSTOR, true);

RelogioRTC rtc;
LuzLED sol(PINO_LED, QTD_LEDS);
InterfaceOLED tela;

unsigned long ultimoCiclo = 0;
const long intervaloDeLeitura = 2000; 

// Protótipo da função de telemetria
void exibirLog(float t, float hAr, int hSolo, bool agua);

void setup() {
    Serial.begin(115200);
    Wire.begin(PINO_SDA, PINO_SCL);

    // Inicialização dos módulos
    tela.inicializar();
    if (!clima.inicializar()) {
        Serial.println("[ERRO CRÍTICO] Sensor AHT20 nao respondeu na inicializacao!");
    }
    solo.inicializar();
    nivelAgua.inicializar();
    if (!rtc.inicializar()) {
        Serial.println("[ERRO CRÍTICO] RTC nao respondeu na inicializacao!");
    }
    bombaAgua.inicializar();
    umidificador.inicializar();
    aquecedor.inicializar();
    exaustor.inicializar();
    sol.inicializar();

    // Watchdog: se o loop nao "confirmar vida" dentro do timeout, o ESP32 reinicia
    esp_task_wdt_init(WDT_TIMEOUT_SEGUNDOS, true);
    esp_task_wdt_add(NULL);

    Serial.println("\n[SISTEMA] Biobox OS v2.1 Online - Aguardando estabilizacao...");
}

void loop() {
    // Confirma ao watchdog que o loop principal esta vivo e progredindo
    esp_task_wdt_reset();

    unsigned long tempoAtual = millis();

    if (tempoAtual - ultimoCiclo >= intervaloDeLeitura) {
        ultimoCiclo = tempoAtual;

        // --- FASE 1: LEITURA ---
        clima.lerDados();
        solo.lerDados();
        nivelAgua.lerDados();
        float t = clima.getTemperatura();
        float hAr = clima.getUmidade();
        int hSolo = solo.getUmidade();
        bool temAgua = nivelAgua.hasAgua();

        // 🚨 TRAVA DE SEGURANÇA (Fail-Safe)
        // Cobre tanto leitura fisicamente absurda quanto sensor que nunca respondeu no I2C
        // (nesse caso a leitura fica parada em 0.0 e passaria despercebida pelo teste de faixa)
        if (!clima.isOk() || isnan(t) || t < -10 || t > 60) {
            Serial.println("[ERRO CRÍTICO] Sensor AHT20 ausente ou com leitura invalida! Shutdown de seguranca.");
            aquecedor.desligar();
            exaustor.desligar();
            bombaAgua.desligar();
            umidificador.desligar();
            return;
        }

        // --- FASE 2: FOTOPERÍODO ---
        // Sem RTC confiavel nao ha como saber a hora: mantem o sol desligado por seguranca
        if (!rtc.isOk()) {
            sol.desligar();
        } else {
            int horaAtual = rtc.getHoraAtual();
            if (horaAtual >= HORA_AMANHECER && horaAtual < HORA_ANOITECER) sol.ligarSol();
            else sol.desligar();
        }

        // --- FASE 3: LÓGICA DE CLIMA (Histerese) ---
        
        // 💧 Kill-Switch de água: sem água no reservatório, bomba e névoa ficam bloqueadas
        if (!temAgua) { bombaAgua.desligar(); umidificador.desligar(); } else {

            // Regra da Bomba (Solo)
            if (hSolo < (UMIDADE_SOLO_ALVO - MARGEM_HISTERESE)) bombaAgua.ligar();
            else if (hSolo > (UMIDADE_SOLO_ALVO + MARGEM_HISTERESE)) bombaAgua.desligar();

            // Regra da Névoa (Ar)
            if (hAr < (UMIDADE_AR_ALVO - MARGEM_HISTERESE)) umidificador.ligar();
            else if (hAr > (UMIDADE_AR_ALVO + MARGEM_HISTERESE)) umidificador.desligar();

        } // Fim do Kill-Switch

            // Controle Térmico Refinado
            if (t < (TEMP_ALVO - MARGEM_TEMP)) {
                aquecedor.ligar();
                exaustor.desligar();
            } else if (t > (TEMP_ALVO + MARGEM_TEMP)) {
                aquecedor.desligar();
                exaustor.ligar();
            } else if (t >= TEMP_ALVO && aquecedor.isLigado()) {
                // Desliga o aquecedor assim que atingir o alvo para evitar inércia térmica
                aquecedor.desligar();
            } else if (t <= TEMP_ALVO && exaustor.isLigado()) {
                // Desliga o exaustor assim que atingir o alvo
                exaustor.desligar();
            }
        // --- FASE 4: INTERFACE E TELEMETRIA ---
        tela.atualizarDashboard(t, hAr, hSolo, rtc.getHoraFormatada(), temAgua);
        exibirLog(t, hAr, hSolo, temAgua);
    }
}

// Implementação do Log (Fora do Loop)
void exibirLog(float t, float hAr, int hSolo, bool agua) {
    Serial.printf(">>> T: %.1fC | H: %.1f%% | Solo: %d%% | Agua: %s | B:%s N:%s A:%s E:%s\n", 
                  t, hAr, hSolo, agua ? "OK" : "VAZIO",
                  bombaAgua.isLigado() ? "ON" : "OFF",
                  umidificador.isLigado() ? "ON" : "OFF",
                  aquecedor.isLigado() ? "ON" : "OFF",
                  exaustor.isLigado() ? "ON" : "OFF");
}