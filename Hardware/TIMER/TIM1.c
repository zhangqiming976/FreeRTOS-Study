#include "TIM1.h"

void TIM1_Init(void)
{

    //1.开启时钟TIM1在APB1总线上,开启GPIO的IO口也需要
    RCC->APB2ENR |= RCC_APB2ENR_TIM1EN;
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;
    
    //2.配置IO口的工作模式复用推挽输出
    GPIOA->CRH |= GPIO_CRH_CNF8_1;
    GPIOA->CRH &= ~GPIO_CRH_CNF8_0;
    GPIOA->CRH |= GPIO_CRH_MODE8;

    //3.定时器配置
    //3.1预分频值，就是实际计数器的时钟,7200分频值，得到计数器时钟为10000HZ,就是0.1ms
    TIM1->PSC = 7200-1;
    
    //3.2自动重装载值给99，对应计数5000个，然后就比较好算占空比,每隔0.5s溢出一次
    TIM1->ARR = 5000-1;

    //3.3设置计数方向，向上计数，可以不设置默认为向上计数
    TIM1->CR1 &= ~TIM_CR1_DIR;

    //3.4输出通道的配置
    //通道2的输出比较的值,
    TIM1->CCR1 = 2500;
        
    //设置重复计数器，计数五个重复周期的PWM波形
    TIM1->RCR = 5-1;

    //3.5配置通道1为输出模式
    //通道1为输出模式
    TIM1->CCMR1 &= ~TIM_CCMR1_CC1S;

    //3.6配置通道2为PWM1模式，也就是小于计数值，输出高电平，大于等于计数值，输出低电平
    TIM1->CCMR1 |= TIM_CCMR1_OC1M_2;
    TIM1->CCMR1 |= TIM_CCMR1_OC1M_1;
    TIM1->CCMR1 &= ~TIM_CCMR1_OC1M_0; 

    //手动产生一个更新事件，让设置的预分频值和重复计数器的值立即生效
    TIM1->EGR |= TIM_EGR_UG;

    //3.8主输出使能，使能高级定时器的附带功能
    TIM1->BDTR |= TIM_BDTR_MOE;

    //3.7使能输出通道
    TIM1->CCER |= TIM_CCER_CC1E;//使能输出比较通道
    TIM1->CCER &= ~TIM_CCER_CC1P;//极性选择，使用高电平有效

    //4.当重复计数器溢出时，产生中断，
    //4.1使能更新中断，
    TIM1->DIER |= TIM_DIER_UIE;

    //4.2NVIC配置
    NVIC_SetPriorityGrouping(3);
    NVIC_SetPriority(TIM1_UP_IRQn,3);
    NVIC_EnableIRQ(TIM1_UP_IRQn);
}
/**
 * @func :开启定时器
 * @desc :
 * @param :
 * @return :
 */
void TIM1_ON(void)
{
    TIM1->CR1 |= TIM_CR1_CEN;
}

/**
 * @func :关闭定时器
 * @desc :
 * @param :
 * @return :
 */
void TIM1_OFF(void)
{
    TIM1->CR1 &= ~TIM_CR1_CEN;
}

//中断服务程序
void TIM1_UP_IRQHandler(void)
{

    printf("in interrupt\n");
    TIM1->SR &= ~TIM_SR_UIF;
    TIM1_OFF();
    
}
