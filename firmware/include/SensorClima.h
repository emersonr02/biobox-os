#ifndef SENSOR_CLIMA_H
#define SENSOR_CLIMA_H

#include <Adafruit_AHTX0.h>

class SensorClima {
  private:
    // Atributos privados: só a própria classe pode mexer neles
    Adafruit_AHTX0 aht;
    float temperatura;
    float umidade;
    bool statusOk;

  public:
    // Métodos públicos: como o resto do sistema interage com o sensor
    SensorClima();          // Construtor
    bool inicializar();     // Liga o I2C e testa a conexão
    void lerDados();        // Puxa os dados físicos

    // Getters para proteger as variáveis (Encapsulamento)
    float getTemperatura();
    float getUmidade();
    bool isOk();            // Retorna se o sensor está vivo
};

#endif