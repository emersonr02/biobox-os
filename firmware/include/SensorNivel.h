#ifndef SENSOR_NIVEL_H
#define SENSOR_NIVEL_H

class SensorNivel {
  private:
    int pinoDigital;
    bool temAgua;

  public:
    SensorNivel(int pino);
    
    void inicializar();
    void lerDados();
    
    bool hasAgua(); // Retorna true se estiver tudo seguro
};

#endif