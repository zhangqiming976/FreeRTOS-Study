#ifndef __TIM3_H
#define __TIM3_H

#include "stm32f10x.h"
#include "uart.h"

//初始化TIM3
void TIM3_Init(void);

//开启定时器
void TIM3_ON(void);

//关闭定时器
void TIM3_OFF(void);

//获取输入信号的周期或者频率的函数
double TIM3_Get_PWM_Cycle(void);
double TIM3_Get_PWM_Freq(void); 

//获取PWM波形的占空比
double TIM3_Get_PWM_Dutycycle(void);


#endif
