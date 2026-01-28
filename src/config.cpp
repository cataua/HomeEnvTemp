#include "config.h"

// Definições reais das variáveis globais
const long interval = 300000; // Interval between readings (5 minutes)
unsigned long previousMillis = 0; // Store last time sensor was read
const int screenPad = 2;
const int screenHalfWidth = (OLED_WIDTH / 2) - screenPad;
char humidityStr[8];
char temperatureStr[8];
bool printed = false;
bool started = false;