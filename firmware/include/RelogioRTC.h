#ifndef RELOGIO_RTC_H
#define RELOGIO_RTC_H

#include <RTClib.h>
#include <Arduino.h>

class RelogioRTC {
  private:
    RTC_DS3231 rtc;
    bool statusOk;

  public:
    RelogioRTC();
    bool inicializar();
    
    int getHora();             // Retorna 0 a 23 (Excelente para os IFs do fotoperíodo)
    String getHoraFormatada(); // Retorna "14:30" (Excelente para o ecrã OLED)
    bool isOk();
};

#endif