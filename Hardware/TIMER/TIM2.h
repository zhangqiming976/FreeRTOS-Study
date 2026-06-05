#ifndef __TIM2_H
#define __TIM2_H

#include "stm32f10x.h"

//初始化TIM2
void TIM2_Init(void);

//开启定时器
void TIM2_ON(void);

//关闭定时器
void TIM2_OFF(void);

//调节占空比
void TIM2_Set_CH2_DutyCycle(uint32_t DutyCycle);
void TIM2_Set_CH3_DutyCycle(uint32_t DutyCycle);

//设置舵机角度


#endif
