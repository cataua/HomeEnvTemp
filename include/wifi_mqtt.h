#ifndef WIFI_MQTT_H
#define WIFI_MQTT_H

#include <PubSubClient.h>

// Inicializa WiFi
void wifi_init();

// Mantém conexão WiFi ativa (chamada no loop)
void wifi_maintain();

// Inicializa MQTT e conecta
void mqtt_init();

// Mantém conexão MQTT ativa (chamada no loop)
void mqtt_loop();

// Publica leitura de sensor
void mqtt_publish_sensor(float temperature, float humidity);

// Verifica se MQTT está conectado
bool mqtt_is_connected();

// Obtém instância do cliente MQTT
PubSubClient* get_mqtt_client();

#endif
