#ifndef ATUADOR_RELE_H
#define ATUADOR_RELE_H

class AtuadorRele {
  private:
    int pinoControle;
    bool estadoAtual;
    bool ativoEmLow; // True se o seu relé for Active-Low (liga no GND)

  public:
    // Construtor: Passamos o pino e se ele é de lógica invertida (comum em relés de Arduino)
    AtuadorRele(int pino, bool activeLow = true);
    
    void inicializar();
    void ligar();
    void desligar();
    bool isLigado();
};

#endif