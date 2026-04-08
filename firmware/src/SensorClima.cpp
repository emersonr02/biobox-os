#include "SensorClima.h"
#include <Arduino.h>

// Construtor: Valores padrão ao ligar a máquina
SensorClima::SensorClima() {
    temperatura = 0.0;
    umidade = 0.0;
    statusOk = false;
}

bool SensorClima::inicializar() {
    // Tenta iniciar o sensor no barramento I2C
    if (!aht.begin()) {
        Serial.println("[ERRO] Sensor AHT20 nao encontrado. Verifique a fiacao!");
        statusOk = false;
        return false;
    }
    statusOk = true;
    return true;
}

void SensorClima::lerDados() {
    // Trava de segurança: não tenta ler se o sensor estiver morto
    if (!statusOk) return;

    sensors_event_t humidity, temp;
    aht.getEvent(&humidity, &temp);

    temperatura = temp.temperature;
    umidade = humidity.relative_humidity;
}

// Retornos protegidos
float SensorClima::getTemperatura() { return temperatura; }
float SensorClima::getUmidade() { return umidade; }
bool SensorClima::isOk() { return statusOk; }