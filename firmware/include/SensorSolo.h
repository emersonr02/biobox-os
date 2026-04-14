#ifndef SENSORSOLO_H
#define SENSORSOLO_H

class SensorSolo {
private:
    int pinoAnalise;
    int umidadePercentual;
    int valorSeco;      // Atributo para guardar a calibração
    int valorMolhado;   // Atributo para guardar a calibração

public:
    SensorSolo(int pino);
    void inicializar();
    void lerDados();
    void calibrar(int leituraSeco, int leituraMolhado);
    int getUmidade();
    int getValorBruto();
};

#endif