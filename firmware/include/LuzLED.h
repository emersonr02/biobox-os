#ifndef LUZ_LED_H
#define LUZ_LED_H

#include <Adafruit_NeoPixel.h>

class LuzLED {
  private:
    Adafruit_NeoPixel anel;
    int numeroLeds;

  public:
    // Construtor: definimos qual pino e quantos LEDs tem o anel
    LuzLED(int pino, int qtdLeds);
    
    void inicializar();
    void ligarSol();   // Liga uma luz branca/amarelada de espectro total
    void desligar();
};

#endif