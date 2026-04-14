#include "SensorSolo.h"
#include <Arduino.h>

// Construtor: Inicializa os membros da classe que estão no seu .h
SensorSolo::SensorSolo(int pino) {
    pinoAnalise = pino;
    // IMPORTANTE: Aqui atribuímos aos membros da classe, sem o "int" na frente
    valorSeco = 3200;    
    valorMolhado = 1100;
    umidadePercentual = 0;
}

void SensorSolo::inicializar() {
    pinMode(pinoAnalise, INPUT);
}

void SensorSolo::calibrar(int leituraSeco, int leituraMolhado) {
    valorSeco = leituraSeco;
    valorMolhado = leituraMolhado;
}

void SensorSolo::lerDados() {
    // 1. Usamos 'pinoAnalise' que é o nome que você definiu no construtor
    int bruto = analogRead(pinoAnalise); 
    
    // 2. Usamos 'valorSeco' e 'valorMolhado' que agora são membros da classe
    // Mapeamento linear inverso: Seco (3200) -> 0% | Molhado (1100) -> 100%
    int percentual = map(bruto, valorSeco, valorMolhado, 0, 100);
    
    // 3. Travamos o valor entre 0 e 100 e guardamos no membro da classe
    umidadePercentual = constrain(percentual, 0, 100);
    
    Serial.printf("RAIO-X SOLO -> Bruto: %d | Calculado: %d%%\n", bruto, umidadePercentual);
}

int SensorSolo::getUmidade() { 
    return umidadePercentual; 
}

int SensorSolo::getValorBruto() { 
    return analogRead(pinoAnalise); 
}