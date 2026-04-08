#include "SensorNivel.h"
#include <Arduino.h>

SensorNivel::SensorNivel(int pino) {
    pinoDigital = pino;
    temAgua = false;
}

void SensorNivel::inicializar() {
    // O pulo do gato: INPUT_PULLUP é obrigatório para sensores NPN
    // Mantém o pino em HIGH (3.3v) até que a água feche o circuito para o GND (LOW)
    pinMode(pinoDigital, INPUT_PULLUP);
}

void SensorNivel::lerDados() {
    // Se a leitura for LOW, significa que o circuito fechou (tem água)
    if (digitalRead(pinoDigital) == LOW) {
        temAgua = true;
    } else {
        temAgua = false;
    }
}

bool SensorNivel::hasAgua() { return temAgua; }