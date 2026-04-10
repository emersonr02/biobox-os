#include "InterfaceOLED.h"

// Ícone Termômetro (8x16 px)
const unsigned char iconTemp[] PROGMEM = {
  0x1c, 0x22, 0x22, 0x22, 0x22, 0x22, 0x22, 0x36, 0x49, 0x5d, 0x5d, 0x5d, 0x49, 0x36, 0x1c, 0x00
};

// Ícone Gota (8x16 px)
const unsigned char iconHum[] PROGMEM = {
  0x10, 0x10, 0x28, 0x28, 0x44, 0x44, 0x82, 0x82, 0x82, 0x82, 0x82, 0x44, 0x44, 0x38, 0x00, 0x00
};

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
    mostrarMensagem("BIOBOX OS", "Iniciando v0.2.1...");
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
    display.clearDisplay();
    display.setTextColor(SSD1306_WHITE);

    // --- LINHA 1: STATUS E HORA ---
    display.setTextSize(1);
    display.setCursor(0, 0);
    display.print(hora);
    
    // Status do Tanque (Ícone simples ou texto no canto)
    display.setCursor(80, 0);
    display.print(temAgua ? "AGUA [OK]" : "SEM AGUA!");
    display.drawLine(0, 10, 127, 10, SSD1306_WHITE); // Linha divisória

    // --- LINHA 2: TEMP E HUMIDADE (TAMANHO 2) ---
    // Temperatura
    display.drawBitmap(5, 18, iconTemp, 8, 16, SSD1306_WHITE);
    display.setTextSize(2);
    display.setCursor(18, 18);
    display.print((int)temp);
    display.setTextSize(1);
    display.print("C");

    // Humidade do Ar
    display.drawBitmap(70, 18, iconHum, 8, 16, SSD1306_WHITE);
    display.setTextSize(2);
    display.setCursor(83, 18);
    display.print((int)humAr);
    display.setTextSize(1);
    display.print("%");

    // --- LINHA 3: HUMIDADE DO SOLO (BARRA DE PROGRESSO) ---
    display.setTextSize(1);
    display.setCursor(0, 42);
    display.print("Solo:");
    display.setCursor(100, 42);
    display.print(humSolo);
    display.print("%");

    // Desenho da Barra: drawRect(x, y, largura, altura, cor)
    display.drawRect(0, 52, 128, 10, SSD1306_WHITE); // Borda da barra
    int larguraBarra = map(humSolo, 0, 100, 0, 124);
    display.fillRect(2, 54, larguraBarra, 6, SSD1306_WHITE); // Enchimento

    display.display();
}