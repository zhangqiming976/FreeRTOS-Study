#ifndef __DMA_H
#define __DMA_H
#include "stm32f10x.h"
#include "stdio.h"
#include "uart.h"


//初始化
void DMA1_Init(void);

//开启DMA数据传输
void DMA_Transmit(uint32_t Srcaddr,uint32_t Destaddr,uint32_t size);


#endif
