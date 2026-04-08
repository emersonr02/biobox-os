#include "InterfaceOLED.h"

// Inicializa o objeto do display passando as dimensões e o endereço I2C base
InterfaceOLED::InterfaceOLED() : display(LARGURA_TELA, ALTURA_TELA, &Wire, PINO_RESET) {
    statusOk = false;
}

bool InterfaceOLED::inicializar() {
    // 0x3C é o endereço I2C padrão de fábrica para 99% destes ecrãs OLED
    if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
        Serial.println("[ERRO] Ecrã OLED não encontrado!");
        statusOk = false;
        return false;
    }
    
    statusOk = true;
    display.clearDisplay();
    display.setTextColor(SSD1306_WHITE); // A única cor possível
    
    // Ecrã de Boot
    mostrarMensagem("BIOBOX OS", "Iniciando v2.0...");
    delay(2000); // Mostra o logo por 2 segundos antes de começar
    
    return true;
}

void InterfaceOLED::mostrarMensagem(String titulo, String subtitulo) {
    if (!statusOk) return;
    
    display.clearDisplay();
    
    // Título Grande
    display.setTextSize(2);
    display.setCursor(0, 10);
    display.println(titulo);
    
    // Subtítulo Pequeno
    display.setTextSize(1);
    display.setCursor(0, 40);
    display.println(subtitulo);
    
    display.display(); // Envia o buffer de vídeo para a tela
}

void InterfaceOLED::atualizarDashboard(float temp, float humAr, int humSolo, String hora, bool temAgua) {
    if (!statusOk) return;
    
    display.clearDisplay();
    display.setTextSize(1);

    // --- LINHA 1: Cabeçalho (Hora e Status da Água) ---
    display.setCursor(0, 0);
    display.print("Hora: ");
    display.print(hora);
    
    display.setCursor(80, 0);
    if (temAgua) {
        display.print("[ OK ]");
    } else {
        display.print("[VAZIO]");
    }
    
    // Linha divisória
    display.drawLine(0, 12, 128, 12, SSD1306_WHITE);

    // --- LINHA 2: Clima do Ar ---
    display.setCursor(0, 18);
    display.print("Ar: ");
    display.print(temp, 1); // 1 casa decimal
    display.print("C | ");
    display.print(humAr, 0); // Sem casas decimais
    display.print("%");

    // --- LINHA 3: Solo ---
    display.setCursor(0, 32);
    display.print("Solo: ");
    display.print(humSolo);
    display.print("%");

    // --- LINHA 4: Barra de Status (Atuadores visuais podem entrar aqui no futuro) ---
    display.drawLine(0, 46, 128, 46, SSD1306_WHITE);
    display.setCursor(0, 52);
    display.print("Sistema Operacional");

    // Dispara o desenho para o ecrã
    display.display(); 
}