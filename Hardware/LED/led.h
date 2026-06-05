#ifndef __LED_H
#define __LED_H

#include "stm32f10x.h"

//宏定义，定义每个灯对应的寄存器
#define LED0 GPIO_ODR_ODR0
#define LED1 GPIO_ODR_ODR1
#define LED4 GPIO_ODR_ODR4

//初始化
void LED_Init(void);

//控制某个LED的开关
void LED_ON(uint16_t led);
void LED_OFF(uint16_t led);

//翻转LED的电平
void LED_Toggle(uint16_t led);

//对一组LED进行全开或者全关
void LED_Onall(uint16_t led[],uint16_t size);
void LED_Offall(uint16_t led[],uint16_t size);

#endif
