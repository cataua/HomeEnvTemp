#include <Arduino.h>
#include "config.h"
#include "display.h"
#include "wifi_mqtt.h"
#include "sensor.h"
#include "printer.h"

/**
 * MAIN SETUP - Inicializa todos os módulos
 */
void setup() {
  Serial.begin(9600);
  
  // Inicializar módulos na ordem correta
  // display_init();
  // display_show_logo();
  delay(2000);
  
  wifi_init();
  mqtt_init();
  sensor_init();
}

/**
 * MAIN LOOP - Orquestração do programa
 */
void loop() {
  // Manter conexões ativas
  wifi_maintain();
  mqtt_loop();
  
  // Ler sensor a cada 5 minutos
  if (sensor_should_read()) {
    float temperature = sensor_read_temperature();
    float humidity = sensor_read_humidity();
    
    // Publicar no MQTT
    mqtt_publish_sensor(temperature, humidity);
    
    // Atualizar display
    // display_show_data(temperature, humidity);
    
    // Descomente para imprimir na impressora
    // if (printer_is_available()) {
    //   printer_print(temperature, humidity);
    // }
  }
}
