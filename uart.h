#ifndef UART_H
#define UART_H

#include <stdint.h>
#include <stm32f10x.h>

void UART_Init(void);
void UART_Write(uint8_t data);
void UART_WriteInt(int32_t val);
uint8_t UART_Read(void);
void UART_WriteString(const char *str);

#endif