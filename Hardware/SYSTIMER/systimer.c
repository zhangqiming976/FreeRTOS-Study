/*
* @Description: 系统滴答定时器
* @Author: zhangqiming
* @Date: 2025-11-05
* @LastEditTime: 2025-11-05
*/
#include "systimer.h"

void Systimer_Init(void)
{

    //设置时钟源,选择AHB总线上的时钟作为系统定时器的时钟，72MHZ
    SysTick->CTRL |= SysTick_CTRL_CLKSOURCE;


    //设置重装载值;相当于72000个时钟周期就是1ms因为没法进行更多的计数值了，最多只能2的24次方减一
    SysTick->LOAD = 72000-1;

    //使能中断
    SysTick->CTRL |= SysTick_CTRL_TICKINT;

    //使能计数器
    SysTick->CTRL |= SysTick_CTRL_ENABLE;

    //不开启系统定时器的中断，内核编程文件已经编辑好了
     
}

// //定义一个计数值用时计时多少毫秒
// uint32_t count = 0;
// void SysTick_Handler(void)
// {

//     count++;
//     if (count==1000)
//     {
//         LED_Toggle(LED0);
//         count = 0;
//     }
// }
