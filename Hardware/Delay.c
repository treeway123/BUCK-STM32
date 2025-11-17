#include<stm32f10x.h>

void Delay_us(uint32_t us)
{
    uint32_t ticks = 0;
    SysTick->CTRL |= SysTick_CTRL_CLKSOURCE_Msk;//配置CTRL寄存器，使滴答时钟为HCLK
    SysTick->CTRL &= ~SysTick_CTRL_TICKINT_Msk;//禁用中断，使用轮询方式检测计数完成
    ticks = 72;//计算1us所需要的时钟周期数
    SysTick->LOAD = ticks - 1;//配置LOAD寄存器，设置向下计数次数
    SysTick->VAL = 0;//VAL为当前值寄存器，置零以确保从LOAD值开始计数
    SysTick->CTRL |= SysTick_CTRL_ENABLE_Msk;//启动计数器
    while(us--)
    {
       while (!(SysTick->CTRL & SysTick_CTRL_COUNTFLAG_Msk));//轮询状态位，计数器从1减少至0时，此位自动置1
    }
     SysTick->CTRL &= ~SysTick_CTRL_ENABLE_Msk;//停止计数器
}

void Delay_ms(uint32_t ms)
{
     uint32_t ticks = 0;
    SysTick->CTRL |= SysTick_CTRL_CLKSOURCE_Msk;//配置CTRL寄存器，使滴答时钟为HCLK
    SysTick->CTRL &= ~SysTick_CTRL_TICKINT_Msk;//禁用中断，使用轮询方式检测计数完成
    ticks = 72000;//计算1us所需要的时钟周期数
    SysTick->LOAD = ticks - 1;//配置LOAD寄存器，设置向下计数次数
    SysTick->VAL = 0;//VAL为当前值寄存器，置零以确保从LOAD值开始计数
    SysTick->CTRL |= SysTick_CTRL_ENABLE_Msk;//启动计数器
    while(ms--)
    {
       while (!(SysTick->CTRL & SysTick_CTRL_COUNTFLAG_Msk));//轮询状态位，计数器从1减少至0时，此位自动置1
    }
     SysTick->CTRL &= ~SysTick_CTRL_ENABLE_Msk;//停止计数器
}
