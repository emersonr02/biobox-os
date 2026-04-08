#include "RelogioRTC.h"

RelogioRTC::RelogioRTC() {
    statusOk = false;
}

bool RelogioRTC::inicializar() {
    if (!rtc.begin()) {
        Serial.println("[ERRO] Modulo RTC DS3231 nao encontrado!");
        statusOk = false;
        return false;
    }

    // Se a bateria falhar ou for a primeira vez que ligamos
    if (rtc.lostPower()) {
        Serial.println("[AVISO] RTC perdeu a hora. Ajustando para a hora da compilacao!");
        // Este comando mágico pega a hora exata em que você clicou no botão "Build" do VS Code
        rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
    }
    
    statusOk = true;
    return true;
}

int RelogioRTC::getHora() {
    if (!statusOk) return 12; // Valor de fallback seguro
    DateTime agora = rtc.now();
    return agora.hour();
}

String RelogioRTC::getHoraFormatada() {
    if (!statusOk) return "--:--";
    DateTime agora = rtc.now();
    
    char buffer[6];
    // Formata com zero à esquerda (ex: "09:05")
    sprintf(buffer, "%02d:%02d", agora.hour(), agora.minute()); 
    return String(buffer);
}

bool RelogioRTC::isOk() { return statusOk; }