#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <ESP8266Ping.h>
#include "config.h"
#include "printer.h"

void printer_print(float temperature, float humidity) {
  WiFiClient clientPrinter;
  clientPrinter.setTimeout(5000);
  
  Serial.print("Attempting to connect to printer: ");
  Serial.print(PRINTER_IP);
  Serial.print(":");
  Serial.println(PRINTER_PORT);
  
  if (!clientPrinter.connect(PRINTER_IP, PRINTER_PORT)) {
    Serial.println("ERROR: Connection to printer failed!");
    Serial.println("Diagnostico:");
    Serial.print("- Verifique se o IP esta correto: ");
    Serial.println(PRINTER_IP);
    Serial.print("- Verifique se a porta esta correta: ");
    Serial.println(PRINTER_PORT);
    Serial.println("- Verifique se a impressora esta compartilhada no Windows");
    Serial.println("- Verifique se o Firewall nao esta bloqueando a conexao");
    return;
  }
  
  Serial.println("Connected to printer successfully!");
  
  // Dados otimizados para impressora térmica POS-58
  String printData = "";
  printData += (char)27; 
  printData += "@";  // Reset da impressora
  printData += (char)27; 
  printData += "E"; 
  printData += (char)1;  // Ativa negrito
  printData += "HOME ENV MONITOR\n\n";
  printData += (char)27; 
  printData += "E"; 
  printData += (char)0;  // Desativa negrito
  printData += "Temperatura: " + String((int)temperature) + "C\n";
  printData += "Umidade: " + String((int)humidity) + "%\n\n";
  printData += (char)29; 
  printData += "V"; 
  printData += (char)66;  // Corte parcial
  
  Serial.print("Sending ");
  Serial.print(printData.length());
  Serial.println(" bytes to printer...");
  
  clientPrinter.print(printData);
  clientPrinter.flush();
  delay(500);
  clientPrinter.stop();
  
  Serial.println("Data sent to POS-58 printer");
}

void printer_test_ping() {
  Serial.println("\n=== TESTE DE PING ===");
  Serial.print("Ping para ");
  Serial.print(PRINTER_IP);
  Serial.println("...");
  
  if (Ping.ping(PRINTER_IP)) {
    Serial.println("PING OK! Impressora respondeu.");
    Serial.print("Tempo medio: ");
    Serial.print(Ping.averageTime());
    Serial.println(" ms");
  } else {
    Serial.println("PING FALHOU! Impressora nao respondeu.");
    Serial.println("Possíveis causas:");
    Serial.println("1. Impressora desligada ou nao conectada a rede");
    Serial.println("2. Firewall bloqueando ICMP");
    Serial.println("3. IP incorreto");
  }
  Serial.println("====================\n");
}

bool printer_is_available() {
  WiFiClient testClient;
  testClient.setTimeout(3000);
  
  if (testClient.connect(PRINTER_IP, PRINTER_PORT)) {
    testClient.stop();
    return true;
  }
  
  return false;
}
