#include "TIM2.h"
/*
* @Description: Servo Driver 
* @Author: zhangqiming
* @Date: 2025-11-20
* @LastEditTime: 2025-11-20
*/
void TIM2_Init(void)
{

    //1.开启时钟TIM2在APB1总线上,开启GPIO的IO口也需要
    RCC->APB1ENR |= RCC_APB1ENR_TIM2EN;
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;
    
    //2.配置IO口的工作模式复用推挽输出
    GPIOA->CRL |= GPIO_CRL_CNF1_1;
    GPIOA->CRL &= ~GPIO_CRL_CNF1_0;
    GPIOA->CRL |= GPIO_CRL_MODE1;

    //3.定时器配置
    //3.1预分频值，就是实际计数器的时钟,7200分频值，得到计数器时钟为1MHZ
    TIM2->PSC = 72-1;
    
    //3.2自动重装载值给199，对应计数200个，,每隔20ms溢出一次,PWM波形的周期也是20ms对应舵机
    TIM2->ARR = 20000-1;

    //3.3设置计数方向，向上计数，可以不设置默认为向上计数
    TIM2->CR1 &= ~TIM_CR1_DIR;

    //3.4输出通道的配置
    //通道2的输出比较的值,
    TIM2->CCR2 = 0;

    //3.5配置通道2，通道3的输出模式
    //通道2为输出模式
    TIM2->CCMR1 &= ~TIM_CCMR1_CC2S;

    //3.6配置通道2为PWM1模式，也就是小于计数值，输出高电平，大于等于计数值，输出低电平
    TIM2->CCMR1 |= TIM_CCMR1_OC2M_2;
    TIM2->CCMR1 |= TIM_CCMR1_OC2M_1;
    TIM2->CCMR1 &= ~TIM_CCMR1_OC2M_0;

    //3.7使能输出通道
    TIM2->CCER |= TIM_CCER_CC2E;//使能输出比较通道
    TIM2->CCER |= TIM_CCER_CC2P;//极性选择，使用高电平有效

}
/**
 * @func :开启定时器
 * @desc :
 * @param :
 * @return :
 */
void TIM2_ON(void)
{
    TIM2->CR1 |= TIM_CR1_CEN;
}

/**
 * @func :关闭定时器
 * @desc :
 * @param :
 * @return :
 */
void TIM2_OFF(void)
{
    TIM2->CR1 &= ~TIM_CR1_CEN;
}

void TIM2_Set_CH2_DutyCycle(uint32_t DutyCycle)
{
    TIM2->CCR2 = DutyCycle;
}

void TIM2_Set_CH3_DutyCycle(uint32_t DutyCycle)
{
    TIM2->CCR3 = DutyCycle;
}
