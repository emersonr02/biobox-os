#include "SensorSolo.h"
#include <Arduino.h>

// Construtor: Guarda o pino e define valores de calibração padrão de fábrica
SensorSolo::SensorSolo(int pino) {
    pinoAnalise = pino;
    valorSeco = 3000;    // Valor genérico de terra seca no ESP32
    valorMolhado = 1200; // Valor genérico de água no ESP32
    umidadePercentual = 0;
}

void SensorSolo::inicializar() {
    // Pinos analógicos de leitura no ESP32 não precisam de pinMode obrigatório,
    // mas é boa prática para clareza da arquitetura.
    pinMode(pinoAnalise, INPUT);
}

void SensorSolo::calibrar(int leituraSeco, int leituraMolhado) {
    valorSeco = leituraSeco;
    valorMolhado = leituraMolhado;
}

void SensorSolo::lerDados() {
    int leituraBruta = analogRead(pinoAnalise);
    
    // LINHA TEMPORÁRIA PARA DEBUG:
    Serial.printf("DEBUG SOLO - Valor Bruto ADC: %d\n", leituraBruta);
    
    // Garante que não teremos valores bizarros como -5% ou 110%
    umidadePercentual = constrain(umidadePercentual, 0, 100);
}

int SensorSolo::getUmidade() { return umidadePercentual; }
int SensorSolo::getValorBruto() { return analogRead(pinoAnalise); }