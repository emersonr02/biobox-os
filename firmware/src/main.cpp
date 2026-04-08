#include <Arduino.h>
#include <Wire.h>

// Importando o nosso ecossistema de classes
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
#define PINO_SDA 23
#define PINO_SCL 22
#define PINO_LED 14
#define QTD_LEDS 16
#define PINO_BOMBA 26
#define PINO_NEVOA 27
#define PINO_SOLO 32
#define PINO_NIVEL 33

// ==========================================
// 🎯 PARÂMETROS DO BIOMA (O "Cérebro" da Estufa)
// ==========================================
const int UMIDADE_SOLO_ALVO = 40;   // % mínima de humidade na terra
const float UMIDADE_AR_ALVO = 65.0; // % mínima de humidade no ar
const int HORA_AMANHECER = 6;       // Liga a luz às 06:00
const int HORA_ANOITECER = 20;      // Desliga a luz às 20:00 (14h de Fotoperíodo)

// ==========================================
// 🛠️ INSTANCIANDO OS OBJETOS
// ==========================================
SensorClima clima;
SensorSolo solo(PINO_SOLO);
SensorNivel nivelAgua(PINO_NIVEL);

AtuadorRele bombaAgua(PINO_BOMBA, true);
AtuadorRele umidificador(PINO_NEVOA, true);

RelogioRTC rtc;
LuzLED sol(PINO_LED, QTD_LEDS);
InterfaceOLED tela;

// Variáveis de ritmo do sistema
unsigned long ultimoCiclo = 0;
const long intervaloDeLeitura = 2000; // O cérebro pensa a cada 2 segundos

void setup() {
    Serial.begin(115200);
    
    // 1. Acorda o barramento de comunicação principal (MUITO IMPORTANTE SER O PRIMEIRO)
    Wire.begin(PINO_SDA, PINO_SCL);

    // 2. Inicia o "Rosto" da máquina primeiro para dar feedback visual
    tela.inicializar();
    
    // 3. Inicializa os Sensores (Os Olhos)
    clima.inicializar();
    solo.inicializar();
    nivelAgua.inicializar();
    rtc.inicializar();

    // 4. Inicializa os Atuadores (Os Músculos)
    bombaAgua.inicializar();
    umidificador.inicializar();
    sol.inicializar();

    Serial.println("\n[SISTEMA] Todos os modulos online. Iniciando loop principal.");
}

void loop() {
    unsigned long tempoAtual = millis();

    // Loop Não-Bloqueante: Só executa a cada 2 segundos
    if (tempoAtual - ultimoCiclo >= intervaloDeLeitura) {
        ultimoCiclo = tempoAtual;

        // --- FASE 1: LEITURA DE DADOS ---
        clima.lerDados();
        solo.lerDados();
        nivelAgua.lerDados();
        
        int horaAtual = rtc.getHora();
        String horaString = rtc.getHoraFormatada();

        // --- FASE 2: LÓGICA DO FOTOPERÍODO (Luz) ---
        if (horaAtual >= HORA_AMANHECER && horaAtual < HORA_ANOITECER) {
            sol.ligarSol();
        } else {
            sol.desligar();
        }

        // --- FASE 3: LÓGICA DE CLIMA E SEGURANÇA (Relés) ---
        if (!nivelAgua.hasAgua()) {
            // KILL-SWITCH: Tanque vazio! Corta tudo imediatamente.
            bombaAgua.desligar();
            umidificador.desligar();
        } else {
            // Tem água, pode processar as regras do bioma
            
            // Regra da Rega
            if (solo.getUmidade() < UMIDADE_SOLO_ALVO) {
                bombaAgua.ligar();
            } else {
                bombaAgua.desligar();
            }

            // Regra do Nevoeiro
            if (clima.getUmidade() < UMIDADE_AR_ALVO) {
                umidificador.ligar();
            } else {
                umidificador.desligar();
            }
        }

        // --- FASE 4: ATUALIZAÇÃO DA INTERFACE (OLED) ---
        tela.atualizarDashboard(
            clima.getTemperatura(),
            clima.getUmidade(),
            solo.getUmidade(),
            horaString,
            nivelAgua.hasAgua()
        );
    }
}