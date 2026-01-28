#ifndef PRINTER_H
#define PRINTER_H

// Imprime dados na impressora POS-58
void printer_print(float temperature, float humidity);

// Testa conexão com impressora via ping
void printer_test_ping();

// Verifica se impressora está disponível
bool printer_is_available();

#endif
