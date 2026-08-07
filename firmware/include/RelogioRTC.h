#ifndef RELOGIORTC_H
#define RELOGIORTC_H

#include <RTClib.h>

class RelogioRTC {
private:
    RTC_DS3231 rtc;
    char bufferDataHora[20]; // Buffer para formatar a string de saída
    bool statusOk;

public:
    RelogioRTC();
    bool inicializar();
    String getHoraFormatada();
    String getDataFormatada();
    int getHoraAtual();
    int getMinutoAtual();
    void ajustarDataHora(int ano, int mes, int dia, int hora, int min, int seg);
    bool isOk();            // Retorna se o RTC está vivo
};

#endif