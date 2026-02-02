#include <Arduino.h>
#include <DHT.h>
#include "config.h"
#include "sensor.h"

// Instância global do sensor
static DHT dht(DHT_PIN, DHTTYPE);

void sensor_init() {
  Serial.println("DHTxx test!");
  dht.begin();
}

float sensor_read_temperature() {
  float temp = dht.readTemperature();
    Serial.println(temp);
  if (isnan(temp)) {
    Serial.println("Failed to read temperature from DHT sensor!");
    return 0.0;
  }
  
  return temp;
}

float sensor_read_humidity() {
  float humidity = dht.readHumidity();
  Serial.println(humidity);
  if (isnan(humidity)) {
    Serial.println("Failed to read humidity from DHT sensor!");
    return 0.0;
  }
  
  return humidity;
}

bool sensor_should_read() {
    if (!started) {
        started = true;
        previousMillis = millis();
        return true;
    }
  unsigned long currentMillis = millis();
  
  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;
    return true;
  }
  
  return false;
}

void sensor_reset_timer() {
  previousMillis = millis();
}
