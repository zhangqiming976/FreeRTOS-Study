#include "uart.h"

void UART_Init(void)
{
    //开启IO口时钟和串口外设时钟
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;
    RCC->APB2ENR |= RCC_APB2ENR_USART1EN;

    //设置IO口的工作模式，TX口(PA9)：复用推挽，RX口(PA10):浮空输入
    GPIOA->CRH |= GPIO_CRH_MODE9;
    GPIOA->CRH |= GPIO_CRH_CNF9_1;
    GPIOA->CRH &= ~GPIO_CRH_CNF9_0;

    GPIOA->CRH &= ~GPIO_CRH_MODE10;
    GPIOA->CRH &= ~GPIO_CRH_CNF10_1;
    GPIOA->CRH |=  GPIO_CRH_CNF10_0;

    //设置波特率为115200
    USART1->BRR = 0x271;

    //使能收发和使能uart
    USART1->CR1 |= (USART_CR1_TE|USART_CR1_RE|USART_CR1_UE);

    //设置数据帧的有效数据位位八位，不开启校验位，一位停止位。
    USART1->CR1 &= ~USART_CR1_M;
    USART1->CR1 &= ~USART_CR1_PCE;
    USART1->CR2 &= ~USART_CR2_STOP;

    //中断使能:接受数据寄存器非空产生中断（接收到数据）；接收到空闲帧产生中断（字符串接收结束，总线空闲标志）
    USART1->CR1 |= USART_CR1_RXNEIE;
    USART1->CR1 |= USART_CR1_IDLEIE;

    //配置NVIC中断优先级组（整个系统的中断），以及串口中断的优先级（优先级组的位置和子优先级位置）
    NVIC_SetPriorityGrouping(3);
    NVIC_SetPriority(USART1_IRQn,3);
    NVIC_EnableIRQ(USART1_IRQn);

}

void UART_Sendbyte(uint8_t data)
{
    while ((USART1->SR & USART_SR_TXE)==0)
    {
    }
    USART1->DR = data;
}

uint8_t UART_Receivebyte(void)
{
    while ((USART1->SR & USART_SR_RXNE)==0)
    {
    }
    
return USART1->DR;
}

void UART_Sendstring(uint8_t * string, uint32_t size)
{

    for (uint8_t i = 0; i < size; i++)
    {
        UART_Sendbyte(string[i]);
    }
    
}
/**
 * @func :轮询方式接受字符串
 * @desc :
 * @param :
 * @return :
 */
void UART_Receivestring(uint8_t * buffer, uint32_t * size)
{
    uint32_t i = 0;
    while(1)
    {
        //判断接受的数据是否完成
      while ((USART1->SR & USART_SR_RXNE)==0)
      { 
        //假如接收的是空闲帧就退出返回size
        while (USART1->SR & USART_SR_IDLE)
        {
            *size = i;
            return;
        }
      }
      //读取数据
      buffer[i] = USART1->DR;
      i++;
        
    }
}

/**
 * @func :串口服务中断程序
 * @desc :
 * @param :
 * @return :
 */
// void USART1_IRQHandler(void)
// {
//     //判断中断类型如果是接收数据寄存器非空，就
//      if(USART1->SR & USART_SR_RXNE)
//      {
//         buffer[size] = USART1->DR;
//         size++;
//      }
//      //字符串发送完，检测到空闲帧中断标志位
//      else if(USART1->SR & USART_SR_IDLE)
//      {
//         //清除空闲帧中断标志位
//         USART1->DR;

//         //给一个将字符发送出去的标志位
//         rx_cmp = 1;
//         // //将接受到的字符串再发送出去
//         // UART_Sendstring(buffer,size);
        

//         // //size清0，给下次接受使用
//         // size = 0;

        
//      }
// }

/**
 * @func :printf重写
 * @desc :能够正常打印变量或者字符到串口中
 * @param :
 * @return :
 */
int fputc(int ch, FILE* file)
{
    UART_Sendbyte(ch);
    return ch;
}
