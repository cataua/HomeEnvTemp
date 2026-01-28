#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <PubSubClient.h>
#include "config.h"
#include "wifi_mqtt.h"

// Instâncias globais
static WiFiClientSecure espClient;
static PubSubClient client(MQTT_SERVER, MQTT_PORT, nullptr, espClient);

// Forward declarations de funções internas
void mqtt_reconnect();
void mqtt_loop();

// Callback de MQTT
void mqtt_callback(char* topic, byte* payload, unsigned int length) {
  byte* p = (byte*)malloc(length);
  memcpy(p, payload, length);
  client.publish("outTopic", p, length);
  free(p);
}

void wifi_init() {
  delay(10);
  Serial.println();
  Serial.print("Connecting to ");
  Serial.println(SSID);

  WiFi.mode(WIFI_STA);
  WiFi.begin(SSID, PASSWORD);
  Serial.print("Connecting to WiFi");
  
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 20) {
    delay(500);
    Serial.print(".");
    attempts++;
  }
  
  randomSeed(micros());
  
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("");
    Serial.println("WiFi connected");
    Serial.print("IP address: ");
    Serial.println(WiFi.localIP());
    
    // Ignorar validação de certificado SSL para HiveMQ Cloud
    espClient.setInsecure();
  } else {
    Serial.println("\nFailed to connect to WiFi");
  }
}

void wifi_maintain() {
  if (WiFi.status() != WL_CONNECTED) {
    wifi_init();
  }
}

void mqtt_init() {
  // Configurar callback antes de conectar
  client.setCallback(mqtt_callback);
  
  mqtt_loop();
}

void mqtt_loop() {
  if (!client.connected()) {
    mqtt_reconnect();
  }
  client.loop();
}

void mqtt_reconnect() {
  // Reconectar ao MQTT se desconectado
  while (!client.connected()) {
    Serial.print("Attempting MQTT connection... ");
    
    // Criar ID único para o cliente
    String clientId = "ESP8266Client-";
    clientId += String(random(0xffff), HEX);
    
    // Tentar conectar com credenciais
    if (client.connect(clientId.c_str(), MQTT_USER, MQTT_PASSWORD)) {
      Serial.println("MQTT connected");
      client.subscribe("inTopic");
    } else {
      Serial.print("Failed, rc=");
      Serial.print(client.state());
      Serial.println(" trying again in 5 seconds");
      delay(5000);
    }
  }
}

void mqtt_publish_sensor(float temperature, float humidity) {
  if (client.connected()) {
    char tempStr[8];
    char humStr[8];
    
    snprintf(tempStr, sizeof(tempStr), "%.1f", temperature);
    snprintf(humStr, sizeof(humStr), "%.1f", humidity);
    
    client.publish(TEMPERATURE_TOPIC, tempStr);
    client.publish(HUMIDITY_TOPIC, humStr);
    
    Serial.println("Published to MQTT");
  } else {
    Serial.println("MQTT not connected, cannot publish");
  }
}

bool mqtt_is_connected() {
  return client.connected();
}

PubSubClient* get_mqtt_client() {
  return &client;
}
