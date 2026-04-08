#include "AtuadorRele.h"
#include <Arduino.h>

AtuadorRele::AtuadorRele(int pino, bool activeLow) {
    pinoControle = pino;
    ativoEmLow = activeLow;
    estadoAtual = false; // Começa sempre desligado por segurança
}

void AtuadorRele::inicializar() {
    pinMode(pinoControle, OUTPUT);
    desligar(); // Garante que não liga acidentalmente no boot do ESP32
}

void AtuadorRele::ligar() {
    if (ativoEmLow) {
        digitalWrite(pinoControle, LOW);
    } else {
        digitalWrite(pinoControle, HIGH);
    }
    estadoAtual = true;
}

void AtuadorRele::desligar() {
    if (ativoEmLow) {
        digitalWrite(pinoControle, HIGH);
    } else {
        digitalWrite(pinoControle, LOW);
    }
    estadoAtual = false;
}

bool AtuadorRele::isLigado() {
    return estadoAtual;
}