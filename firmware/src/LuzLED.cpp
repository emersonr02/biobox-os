#include "LuzLED.h"

// Inicializa o objeto NeoPixel na memória
LuzLED::LuzLED(int pino, int qtdLeds) : anel(qtdLeds, pino, NEO_GRB + NEO_KHZ800) {
    numeroLeds = qtdLeds;
}

void LuzLED::inicializar() {
    anel.begin();
    
    // ZONA DE CALIBRAÇÃO (Brilho: 0 a 255)
    // CUIDADO: Comece com 100. Acima disso, consome muita corrente.
    anel.setBrightness(100); 
    
    desligar(); // Começa apagado
}

void LuzLED::ligarSol() {
    // Código de cor RGB (Red, Green, Blue)
    // 255, 214, 170 cria uma luz "Warm White" (Branco Quente) semelhante ao Sol da manhã
    uint32_t corDoSol = anel.Color(255, 214, 170);
    
    for(int i = 0; i < numeroLeds; i++) {
        anel.setPixelColor(i, corDoSol);
    }
    anel.show(); // Envia o comando para acender
}

void LuzLED::desligar() {
    anel.clear(); // Apaga a memória
    anel.show();  // Executa o apagão
}