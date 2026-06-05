#include "key.h"
#include "delay.h"
#include "uart.h"
#include <stdio.h>
void KEY_Init(void)
{
    //开启时钟
    RCC->APB2ENR |= RCC_APB2ENR_IOPBEN;
    // RCC->APB2ENR |= RCC_APB2ENR_AFIOEN;

    //配置IO口的工作模式PB0口和PB11口作为按键输入口，都配置为输入上拉MODE：00；CNF：10
    GPIOB->CRL &= ~GPIO_CRL_MODE0;
    GPIOB->CRL |= GPIO_CRL_CNF0_1;
    GPIOB->CRL &= ~GPIO_CRL_CNF0_0;

    GPIOB->CRH &= ~GPIO_CRH_MODE11;
    GPIOB->CRH |= GPIO_CRH_CNF11_1;
    GPIOB->CRH &= ~GPIO_CRH_CNF11_0;

    //输出寄存器决定默认上下拉，输出寄存器给1.默认上拉，给0默认下拉
    GPIOB->ODR |= GPIO_ODR_ODR0;
    GPIOB->ODR |= GPIO_ODR_ODR11;
#if 0
    //选择PB口作为外部中断信号的口，PX分成16根外部中断线，然后每根线代表一个口一共16个引脚
    AFIO->EXTICR[0] |= AFIO_EXTICR1_EXTI0_PB;

    AFIO->EXTICR[3] |= AFIO_EXTICR3_EXTI11_PB;

    //外部中断寄存器配置下降沿触发，
    EXTI->FTSR |= EXTI_FTSR_TR0;
    EXTI->IMR  |= EXTI_IMR_MR0;//不屏蔽该外部中断上的中断请求

    EXTI->FTSR |= EXTI_RTSR_TR11;
    EXTI->IMR  |= EXTI_IMR_MR8;//不屏蔽该外部中断上的中断请求

    NVIC_SetPriorityGrouping(3);
    NVIC_SetPriority(EXTI0_IRQn,3);
    NVIC_EnableIRQ(EXTI0_IRQn);

    NVIC_SetPriority(EXTI15_10_IRQn,3);
    NVIC_EnableIRQ(EXTI15_10_IRQn);
#endif
}

/**
 * @func :获取按键键码，
 * @desc :设置了两个io口作为按键的输入口，当按键按下不用触发中断，只需要获取当前按键键码，用于操作其他外设
 * @param :void
 * @return :按键键码，1代表按键1,2代表按键2
 */
uint8_t KEY_GetNum(void)
{
    uint8_t KEY_Num = 0;                   //初始化键码为0

    //printf("%d\n",GPIOB->IDR & GPIO_IDR_IDR0);
    if ((GPIOB->IDR & GPIO_IDR_IDR0)==0)        //读取输入寄存器的值，判断是否按下
    {
        Delay_ms(30);                           //消抖延迟
        while((GPIOB->IDR & GPIO_IDR_IDR0)==0); //等待按键消抖
        Delay_ms(30);
        KEY_Num = 1;                        //当PB0按下返回1
    }
    if ((GPIOB->IDR & GPIO_IDR_IDR11)==0)       //读取输入寄存器的值，判断是否按下
    {
        Delay_ms(30);
        while((GPIOB->IDR & GPIO_IDR_IDR11)==0);//等待按键消抖完成
        Delay_ms(30);
        KEY_Num = 2;                            //当PB11按下返回2
    }

    return KEY_Num;                             //返回按键键码，
}

#if 0 
void EXTI0_IRQHandler(void)
{

    //清除中断挂起寄存器防止反复进入中断
    EXTI->PR |= EXTI_PR_PR0;
    
    //按键消抖
    Delay_ms(30);
    
    //按键按下，LED灯电平翻转
    if((GPIOB->IDR& GPIO_IDR_IDR0)==0)
    {
        LED_Toggle(LED0);
    }
}

void EXTI9_5_IRQHandler(void)
{
    EXTI->PR |= EXTI_PR_PR8;

    Delay_ms(30);

    if((GPIOA->IDR & GPIO_IDR_IDR8) !=0)
    {
        //irq_flat = ~irq_flat; 
        //按键按下状态进行切换
        status = (KEY_STATUS)((status+1)%3);

    }
}
#endif
