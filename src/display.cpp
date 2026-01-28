#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "config.h"
#include "display.h"
#include <logo.c>

// Instância global do display
static Adafruit_SSD1306 display(OLED_WIDTH, OLED_HEIGHT, &Wire, OLED_RESET);
static uint8_t bmpX = 0;
static uint8_t bmpY = 0;

void display_init() {
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 allocation failed"));
    for (;;);
  }
  Wire.begin(SDA, SCL);
}

void display_show_logo() {
  display.clearDisplay();
  display.drawBitmap(bmpX, bmpY, (const uint8_t*)logo, 128, 64, SSD1306_WHITE);
  
  // Renderizar texto sobre o bitmap
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(2, 56);
  display.println("Iniciando...");
  
  display.display();
}

void display_show_logo_with_text(const char* text) {
  display.clearDisplay();
  display.drawBitmap(bmpX, bmpY, (const uint8_t*)logo, 128, 64, SSD1306_WHITE);
  
  // Renderizar texto centralizado no topo do bitmap
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(2);
  display.setTextWrap(false);
  
  // Centralizar horizontalmente
  int16_t x1, y1;
  uint16_t w, h;
  display.getTextBounds(text, 0, 0, &x1, &y1, &w, &h);
  int x = (OLED_WIDTH - w) / 2;
  
  display.setCursor(x, 10);
  display.println(text);
  
  display.display();
}

void display_show_data(float temperature, float humidity) {
  const int screenPad = 2;
  const int screenHalfWidth = (OLED_WIDTH / 2) - screenPad;

  display.clearDisplay();
  display.fillRect(0, 0, OLED_WIDTH, 16, SSD1306_WHITE);
  display.drawRect(0, 0, OLED_WIDTH, 16, SSD1306_WHITE);
  display.fillRect((screenHalfWidth + 2), 0, (screenHalfWidth - 2), 16, SSD1306_WHITE);
  display.drawRect((screenHalfWidth + 2), 0, (screenHalfWidth - 2), 16, SSD1306_WHITE);
  display.drawRect(0, 17, screenHalfWidth, (OLED_HEIGHT - 17), SSD1306_WHITE);
  display.drawRect((screenHalfWidth + 2), 17, (screenHalfWidth - 2), (OLED_HEIGHT - 17), SSD1306_WHITE);
  
  display.setTextColor(SSD1306_BLACK);
  display.setTextSize(2);
  display.setCursor(2, 1);
  display.print("UMID");
  display.setCursor(screenHalfWidth + 4, 1);
  display.print("TEMP");
  
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(2);
  display.setCursor(0, 30);
  display.print(" ");
  display.printf("%d%%", (int)humidity);
  display.setCursor(screenHalfWidth + 6, 30);
  display.printf("%d%cC", (int)temperature, char(247));
  
  display.display();
}

Adafruit_SSD1306* get_display() {
  return &display;
}
