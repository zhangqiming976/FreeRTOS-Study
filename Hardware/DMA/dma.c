#include "dma.h"


//初始化DMA
void DMA1_Init()
{
    //开启时钟
    RCC->AHBENR |= RCC_AHBENR_DMA1EN;

    //DMA相关的配置
    //数据传输的方向
    DMA1_Channel4->CCR &= ~DMA_CCR4_MEM2MEM;//存储器到存储器
    DMA1_Channel4->CCR |= DMA_CCR4_DIR; //从存储器读，发送到uart外设

    //数据宽度:外设和存储器的数据宽度要相同
    DMA1_Channel4->CCR &= ~DMA_CCR4_MSIZE;
    DMA1_Channel4->CCR &= ~DMA_CCR4_PSIZE;

    //设置存储器地址自增，外设uart地址不自增。
    DMA1_Channel4->CCR &= ~DMA_CCR4_PINC;
    DMA1_Channel4->CCR |= DMA_CCR4_MINC;

    //使能中断，当传输完成后进入中断
    DMA1_Channel4->CCR |= DMA_CCR4_TCIE;

    //使能uart的DMA,开启外设和存储器之间的数据传输
    USART1->CR3 |= USART_CR3_DMAT;
    USART1->CR3 |= USART_CR3_DMAR;

    //配置中断优先级组，以及DMA的优先级以及子优先级，使能中断
    NVIC_SetPriorityGrouping(3);
    NVIC_SetPriority(DMA1_Channel4_IRQn,3);
    NVIC_EnableIRQ(DMA1_Channel4_IRQn);

}


/**
 * @func :数据传输
 * @desc :Flash中的数据通过DMA通道传输到RAM
 * @param :Srcaddr：数据来源的地址；Destaddr:数据目标地址；size：数据传输长度（单位字节）
 * @return :void
 */
void DMA_Transmit(uint32_t Srcaddr, uint32_t Destaddr, uint32_t size)
{
    //设置数据源地址，也就是Flash的地址,这里把Flash当作外设读取数据
    DMA1_Channel4->CPAR = Destaddr;
    
    //设置数据目标地址，就是RAM的地址，将读取的数据写入RAM中
    DMA1_Channel4->CMAR = Srcaddr;

    //配置传输数据的数量（单位为字节）
    DMA1_Channel4->CNDTR = size;
    //使能DMA1通道开启数据传输
    DMA1_Channel4->CCR |= DMA_CCR4_EN;
    
    //每次进行dma传输时判断串口是否发送完毕，发送完毕才继续传输
    while((USART1->SR & USART_SR_TXE)==0)
    {}
}

//中断服务程序
void DMA1_Channel4_IRQHandler(void)
{
    //判断是什么事件触发的中断
    if((DMA1->ISR & DMA_ISR_TCIF4))
    {

        //清除标志位
        DMA1->IFCR |= DMA_IFCR_CTCIF4;

        //关闭通道使能
        DMA1_Channel4->CCR &= ~DMA_CCR4_EN;

    }
    
}
