#ifndef __DELAY_H
#define __DELAY_H

#include "stm32f10x.h"
//延时函数us级
void Delay_us(uint32_t us);
//延时函数ms级
void Delay_ms(uint32_t ms);
//延时函数s级
void Delay_s(uint32_t s);



#endif
