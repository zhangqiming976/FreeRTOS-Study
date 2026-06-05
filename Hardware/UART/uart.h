#ifndef __UART_H
#define __UART_H

#include "stm32f10x.h"

#include <stdio.h>
// extern uint8_t buffer[100];
// extern uint32_t size;
// extern uint32_t rx_cmp;

void UART_Init(void);

void UART_Sendbyte(uint8_t data);

uint8_t UART_Receivebyte(void);

void UART_Sendstring(uint8_t * string,uint32_t size);

//void UART_Receivestring(uint8_t *buffer,uint32_t* size);

#endif
