#include "stm32f10x.h"                  // Device header
#include "Motor.h"

void Motor_Init(void)
{
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);
	TIM_InternalClockConfig(TIM2);
	
	/*引脚重映射至PA15*/
//	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);
//	GPIO_PinRemapConfig(GPIO_PartialRemap1_TIM2, ENABLE);
//	GPIO_PinRemapConfig(GPIO_Remap_SWJ_JTAGDisable, ENABLE);//解除PA15的调试功能
	
	/*初始化定时器2，用于电机*/
	TIM_TimeBaseInitTypeDef TIM_InitStructure;
	TIM_InitStructure.TIM_ClockDivision = TIM_CKD_DIV1;
	TIM_InitStructure.TIM_CounterMode = TIM_CounterMode_Up ;
	TIM_InitStructure.TIM_Period = 10000 - 1;
	TIM_InitStructure.TIM_Prescaler = 7200 - 1;
	TIM_InitStructure.TIM_RepetitionCounter = 0x00;
	TIM_TimeBaseInit(TIM2, &TIM_InitStructure);
	
	TIM_ARRPreloadConfig(TIM2, ENABLE);                   // ARR预装载使能
    TIM_OC1PreloadConfig(TIM2, TIM_OCPreload_Enable);     // CCR预装载使能
	
	/*初始化定时器2输出比较通道，用于电机*/
	TIM_OCInitTypeDef TIM_OCInitStructure;
	TIM_OCStructInit(&TIM_OCInitStructure);
	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;;
	TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;//极性不反转
	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
	TIM_OCInitStructure.TIM_Pulse = 50;
	TIM_OC2Init(TIM2, &TIM_OCInitStructure);
	
	TIM_Cmd(TIM2, ENABLE);
}

void Set_PWM1Compare(uint16_t num)
{
	TIM_SetCompare1(TIM2, num);
}


