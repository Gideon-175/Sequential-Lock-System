#ifndef UART_H
#define UART_H

#include "main.h"

#define UART_BUFFER_SIZE 32

// Function declarations
void UART_Init(void);
void UART_SendChar(char c);
void UART_SendString(const char* str);
uint8_t UART_DataAvailable(void);
const char* UART_GetBuffer(void);
void UART_ClearBuffer(void);

#endif
