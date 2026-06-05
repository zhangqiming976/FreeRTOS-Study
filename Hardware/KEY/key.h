#ifndef __KEY_H
#define __KEY_H

#include "stm32f10x.h"
// extern uint16_t irq_flat  ;
void KEY_Init(void);

//按键按下通过检测IO口的电平变化，辨别是哪个按键按下

uint8_t KEY_GetNum(void);

//定义枚举类型表示按键状态的状态
typedef enum 
{
    NO_KEY,    //默认初始状态全部关闭
    KEY_1,
    KEY_11,
}KEY_NUM ;

#endif
