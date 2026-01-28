#ifndef SENSOR_H
#define SENSOR_H

// Inicializa sensor DHT
void sensor_init();

// Lê temperatura do sensor
float sensor_read_temperature();

// Lê umidade do sensor
float sensor_read_humidity();

// Verifica se deve fazer leitura (intervalo de 5 minutos)
bool sensor_should_read();

// Reseta o timer de leitura
void sensor_reset_timer();

#endif
