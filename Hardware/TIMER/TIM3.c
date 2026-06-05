#include "TIM3.h"

/*
* @Description: TIM输入捕获测量 TIM2输出的PWM波形Test
* @Author: zhangqiming
* @Date: 2025-11-15
* @LastEditTime: 2025-11-15
*/
void TIM3_Init(void)
{

    //1.开启时钟TIM3在APB1总线上,开启GPIO的IO口也需要
    RCC->APB1ENR |= RCC_APB1ENR_TIM3EN;
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;
    
    //2.配置IO口的工作模式浮空输入
    GPIOA->CRL &= ~GPIO_CRL_CNF6_1;
    GPIOA->CRL |=  GPIO_CRL_CNF6_0;
    GPIOA->CRL &= ~GPIO_CRL_MODE6;

    //3.定时器配置
    //3.1预分频值，就是实际计数器的时钟,72分频值，得到计数器时钟为1000000HZ也就是1us
    TIM3->PSC = 72-1;
    
    //3.2自动重装载值给65536-1，防止测量波形一个周期内，计数器溢出
    TIM3->ARR = 65536-1;

    //3.3设置计数方向，向上计数，可以不设置默认为向上计数
    TIM3->CR1 &= ~TIM_CR1_DIR;


    //4配置通道1的输入通道
    //4.1设置通道外部信号作为TI1的输入而不是其他通道异或后的结果
    TIM3->CR2 &= ~TIM_CR2_TI1S;

    //4.2输入信号滤波选择：不滤波
    TIM3->CCMR1 &= ~TIM_CCMR1_IC1F;

    //4.3输入信号边沿检测：选择捕获上升沿
    TIM3->CCER &= ~TIM_CCER_CC1P;

    //通道2捕获下降沿，用于检测占空比
    TIM3->CCER |= TIM_CCER_CC2P;

    //4.4配置通道为输入捕获通道，将输入信号TI1直接给到IC1，而不是让其他通道的作为输入信号的来源
    TIM3->CCMR1 &= ~TIM_CCMR1_CC1S_1;
    TIM3->CCMR1 |= TIM_CCMR1_CC1S_0;

    //配置通道2输入捕获，将通道1的输入信号给通道2捕获下降沿
    TIM3->CCMR1 |=   TIM_CCMR1_CC2S_1;
    TIM3->CCMR1 &= ~TIM_CCMR1_CC2S_0;

    //4.5捕获信号设置预分配:不分频
    TIM3->CCMR1 &= ~TIM_CCMR1_IC1PSC;

    //4.6从模式触发信号选择为通道一的TI1FP1作为触发信号，用于测量周期
    TIM3->SMCR |=  TIM_SMCR_TS_2;
    TIM3->SMCR &= ~TIM_SMCR_TS_1;
    TIM3->SMCR |=  TIM_SMCR_TS_0;
    
    //4.7从模式选择，选择为复位模式，用于PWM波形周期测量
    TIM3->SMCR |=  TIM_SMCR_SMS_2;
    TIM3->SMCR &= ~TIM_SMCR_SMS_1;
    TIM3->SMCR &= ~TIM_SMCR_SMS_0;

    //4.8使能输入通道:通道1,2都开启输入模式
    TIM3->CCER |= TIM_CCER_CC1E;
    TIM3->CCER |= TIM_CCER_CC2E;

}
/**
 * @func :开启定时器
 * @desc :
 * @param :
 * @return :
 */
void TIM3_ON(void)
{
    TIM3->CR1 |= TIM_CR1_CEN;
}

/**
 * @func :关闭定时器
 * @desc :
 * @param :
 * @return :
 */
void TIM3_OFF(void)
{
    TIM3->CR1 &= ~TIM_CR1_CEN;
}

double TIM3_Get_PWM_Cycle(void)
{
    return TIM3->CCR1 / 1000.0;
}

double TIM3_Get_PWM_Freq(void)
{
    return 1000000.0/TIM3->CCR1;
}

double TIM3_Get_PWM_Dutycycle(void)
{
    return (TIM3->CCR2 * 1.0)/TIM3->CCR1;
}
