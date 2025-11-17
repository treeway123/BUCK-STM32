#include "stm32f10x.h"                  // Device header

int16_t Num;

void Timer2_Init(void)
{
	/*配置时钟源——内部时钟*/
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);
	TIM_InternalClockConfig(TIM2);
	
	/*时基单元初始化*/
	TIM_TimeBaseInitTypeDef TIM_InitStructure;
	TIM_InitStructure.TIM_ClockDivision = TIM_CKD_DIV1;
	TIM_InitStructure.TIM_CounterMode = TIM_CounterMode_Up;
	TIM_InitStructure.TIM_Period = 100 - 1;
	TIM_InitStructure.TIM_Prescaler = 72 - 1;	
	TIM_InitStructure.TIM_RepetitionCounter = 0;
	TIM_TimeBaseInit(TIM2, &TIM_InitStructure);
	
	TIM_ClearFlag(TIM2, TIM_FLAG_Update);
	TIM_ARRPreloadConfig(TIM2, ENABLE);                   // ARR预装载使能
  TIM_OC2PreloadConfig(TIM2, TIM_OCPreload_Enable);     // CCR预装载使能
	
	TIM_OCInitTypeDef TIM_OCInitStructure;
	TIM_OCStructInit(&TIM_OCInitStructure);
	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;
	TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;
	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
	TIM_OCInitStructure.TIM_Pulse = 2;
	TIM_OC2Init(TIM2, &TIM_OCInitStructure);//使用通道2进行ADC触发
	
	TIM_SelectOutputTrigger(TIM2, TIM_TRGOSource_OC2Ref);
	
	/*使能时基单元*/
	TIM_Cmd(TIM2, ENABLE);
}

int16_t TIM2_Get(void)
{
	int16_t Temp = 0;
	Temp = Num;
	Num = 0;
	return Temp;
}


