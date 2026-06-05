#include "motor.h"
#include "stdio.h"
void Motor_Init(void)
{
    //开启定时器时钟以及PA口的时钟
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;
    RCC->APB1ENR |= RCC_APB1ENR_TIM2EN;

    //设置GPIOPA2,4，5，45作为控制方向角，2作为PWM输出口用于控制电机速度，4，5用于控制电机方向

    //PA2作用TIM2的复用IO口用于输出PWM方波
    GPIOA->CRL |= GPIO_CRL_MODE2;
    GPIOA->CRL |= GPIO_CRL_CNF2_1;
    GPIOA->CRL &= ~GPIO_CRL_CNF2_0;

    //PA4，PA5用于IO口给驱动芯片电势差用于控制方向
    GPIOA->CRL |= GPIO_CRL_MODE4;
    GPIOA->CRL &= ~GPIO_CRL_CNF4;

    GPIOA->CRL |= GPIO_CRL_MODE5;
    GPIOA->CRL &= ~GPIO_CRL_CNF5;

    //预分频器给36分频
    TIM2->PSC = 36-1;

    //计数器给1000，控制PWM波形在20khz，人耳的听力范围外
    TIM2->ARR = 100-1;

    //捕获比较寄存器不用给值
    TIM2->CCR3 = 0;

    //向下计数
    TIM2->CR1 &= ~TIM_CR1_DIR;

    //选择通道三作为输出比较模式
    TIM2->CCMR2 &= ~TIM_CCMR2_CC3S;

    //输出模式为PWM1模式，
    TIM2->CCMR2 |= TIM_CCMR2_OC3M_2;
    TIM2->CCMR2 |= TIM_CCMR2_OC3M_1;
    TIM2->CCMR2 &= ~TIM_CCMR2_OC3M_0;

    //产生更新事件，让寄存器刷新，能够实时生效
    TIM2->EGR |= TIM_EGR_UG;

    //计数器使能，产生载波
    TIM2->CR1 |= TIM_CR1_CEN;

    //输出比较使能；开始产生PWM波形
    TIM2->CCER |= TIM_CCER_CC3E;

    printf("init\n");
}

void Motor_Set_Speed(int8_t speed)
{
    if (speed>=0)
    {
        GPIOA->BSRR |= GPIO_BSRR_BS4;
        GPIOA->BSRR &= ~GPIO_BSRR_BS5;
        TIM2->CCR3 = speed;
    }
    else
    {
        GPIOA->BSRR |= GPIO_BSRR_BR4;
        GPIOA->BSRR |= GPIO_BSRR_BS5;
        TIM2->CCR3 = -speed;
    }
    
}
