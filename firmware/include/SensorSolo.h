#ifndef SENSOR_SOLO_H
#define SENSOR_SOLO_H

class SensorSolo {
  private:
    int pinoAnalise;
    int valorSeco;
    int valorMolhado;
    int umidadePercentual;

  public:
    // O construtor agora pede qual pino o sensor está ligado
    SensorSolo(int pino);
    
    void inicializar();
    void lerDados();
    
    // Método para você injetar a calibração depois do teste do copo d'água
    void calibrar(int leituraSeco, int leituraMolhado); 
    
    int getUmidade();
    int getValorBruto(); // Útil apenas para a fase de testes/calibração
};

#endif