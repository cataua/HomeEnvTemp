#ifndef DISPLAY_H
#define DISPLAY_H

#include <Adafruit_SSD1306.h>

// Inicializa o display OLED
void display_init();

// Renderiza o logo de inicialização
void display_show_logo();

// Renderiza logo com texto
void display_show_logo_with_text(const char* text);

// Exibe temperatura e umidade
void display_show_data(float temperature, float humidity);

// Obtém a instância do display (para uso externo se necessário)
Adafruit_SSD1306* get_display();

#endif
