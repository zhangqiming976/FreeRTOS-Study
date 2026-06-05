#ifndef __TIM1_H
#define __TIM1_H

#include "stm32f10x.h"
#include <stdio.h>
#include "uart.h"

//初始化TIM1
void TIM1_Init(void);

//开启定时器
void TIM1_ON(void);

//关闭定时器
void TIM1_OFF(void);

#endif
