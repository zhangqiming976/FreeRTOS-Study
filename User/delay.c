#include "delay.h"

/*
  延时函数，利用系统滴答定时器创建，系统滴答定时器采用72MHZ的时钟频率,一次时钟周期就是1/72 us
  也就是说72个时钟周期等于1us
*/
void Delay_us(uint32_t us)
{
	//
	SysTick->LOAD = 72 * us;//系统时钟
	
	//
	SysTick->CTRL |= SysTick_CTRL_CLKSOURCE;//选择时钟源
	SysTick->CTRL &= ~SysTick_CTRL_TICKINT;//关闭中断
	SysTick->CTRL |= SysTick_CTRL_ENABLE;//开启计数器
	
	//
	while((SysTick->CTRL & SysTick_CTRL_COUNTFLAG)==0)//检查计时是否结束标志，结束则关闭定时器
	{
	}
	
	//SysTick->CTRL &= ~SysTick_CTRL_ENABLE;//延时结束，关闭系统定时器
}


void Delay_ms(uint32_t ms)
{
	while(ms--)
	{
		Delay_us(1000);
	}
}

void Delay_s(uint32_t s)
{
	while(s--)
	{
		Delay_ms(1000);
		
	}
}
