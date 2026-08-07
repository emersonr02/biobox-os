#include "RelogioRTC.h"

RelogioRTC::RelogioRTC() {
    statusOk = false;
}

bool RelogioRTC::inicializar() {
    if (!rtc.begin()) {
        statusOk = false;
        return false; // Falha na comunicação I2C
    }

    // Se o RTC perdeu energia (bateria nova ou descarregada)
    if (rtc.lostPower()) {
        // Sincroniza com a hora da compilação do código
        rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
    }
    statusOk = true;
    return true;
}

bool RelogioRTC::isOk() { return statusOk; }

String RelogioRTC::getHoraFormatada() {
    DateTime agora = rtc.now();
    sprintf(bufferDataHora, "%02d:%02d:%02d", agora.hour(), agora.minute(), agora.second());
    return String(bufferDataHora);
}

String RelogioRTC::getDataFormatada() {
    DateTime agora = rtc.now();
    sprintf(bufferDataHora, "%02d/%02d/%04d", agora.day(), agora.month(), agora.year());
    return String(bufferDataHora);
}

int RelogioRTC::getHoraAtual() { return rtc.now().hour(); }
int RelogioRTC::getMinutoAtual() { return rtc.now().minute(); }

void RelogioRTC::ajustarDataHora(int ano, int mes, int dia, int hora, int min, int seg) {
    rtc.adjust(DateTime(ano, mes, dia, hora, min, seg));
}