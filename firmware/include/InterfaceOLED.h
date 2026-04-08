#ifndef INTERFACE_OLED_H
#define INTERFACE_OLED_H

#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Arduino.h>

// Definimos o tamanho padrão do ecrã
#define LARGURA_TELA 128
#define ALTURA_TELA 64
#define PINO_RESET -1 // -1 significa que partilha o reset do ESP32

class InterfaceOLED {
  private:
    Adafruit_SSD1306 display;
    bool statusOk;

  public:
    // Construtor
    InterfaceOLED();
    
    bool inicializar();
    
    // O método principal que vai desenhar a "Dashboard"
    void atualizarDashboard(float temp, float humAr, int humSolo, String hora, bool temAgua);
    
    // Útil para mostrar mensagens de Boot ou Erros Críticos
    void mostrarMensagem(String titulo, String subtitulo); 
};

#endif