#include "stm32f10x.h"                  // Device header

void TIM1_PWMInit(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM1, ENABLE);
	TIM_InternalClockConfig(TIM1);
	
	TIM_TimeBaseInitTypeDef TIM_InitStructure;
	TIM_InitStructure.TIM_ClockDivision = TIM_CKD_DIV1;
	TIM_InitStructure.TIM_CounterMode = TIM_CounterMode_Up;
	TIM_InitStructure.TIM_Period = 72 - 1;
	TIM_InitStructure.TIM_Prescaler = 100 - 1;
	TIM_InitStructure.TIM_RepetitionCounter = 0;
	TIM_TimeBaseInit(TIM1, &TIM_InitStructure);
	TIM_ClearFlag(TIM1, TIM_FLAG_Update);
	
	TIM_ARRPreloadConfig(TIM1, ENABLE);                   // ARR预装载使能
  TIM_OC1PreloadConfig(TIM1, TIM_OCPreload_Enable);     // CCR预装载使能
	
	/*输出比较初始化*/
	TIM_OCInitTypeDef TIM_OCInitStructure;
	TIM_OCStructInit(&TIM_OCInitStructure);
	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;;
	TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;//极性不反转
	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
	TIM_OCInitStructure.TIM_Pulse = 50;
	TIM_OC1Init(TIM1, &TIM_OCInitStructure);
	
//	/*使能中断通道*/
//	TIM_ITConfig(TIM2, TIM_IT_Update, ENABLE);
//	
//	/*设置优先级分组*/
//	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
//	
//	/*NVIC初始化*/
//	NVIC_InitTypeDef NVIC_InitStructure;
//	NVIC_InitStructure.NVIC_IRQChannel = TIM1_UP_IRQn;
//	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
//	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 2;
//	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
//	NVIC_Init(&NVIC_InitStructure);
	
	/*开启主输出（高级定时器特有）*/
	TIM_CtrlPWMOutputs(TIM1, ENABLE);
	
	/*使能时基单元*/
	TIM_Cmd(TIM1, ENABLE);
}

//void TIMBiPWM_Init(void)
//{
//	RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM1, ENABLE);
//	TIM_InternalClockConfig(TIM1);

//	TIM_TimeBaseInitTypeDef TIM_InitStructure;
//	TIM_InitStructure.TIM_ClockDivision = TIM_CKD_DIV1;
//	TIM_InitStructure.TIM_CounterMode = TIM_CounterMode_Up;
//	TIM_InitStructure.TIM_Period = 10000 - 1;
//	TIM_InitStructure.TIM_Prescaler = 7200 - 1;
//	TIM_InitStructure.TIM_RepetitionCounter = 0x00;
//	TIM_TimeBaseInit(TIM1, &TIM_InitStructure);
//	
//	TIM_ARRPreloadConfig(TIM1, ENABLE);                   // ARR预装载使能
//  TIM_OC1PreloadConfig(TIM1, TIM_OCPreload_Enable);     // CCR预装载使能
//	
//	TIM_OCInitTypeDef TIM_OCInitStructure;
//	TIM_OCInitStructure.TIM_OCIdleState = TIM_OCIdleState_Reset;
//	TIM_OCInitStructure.TIM_OCNIdleState = TIM_OCIdleState_Reset;
//	TIM_OCInitStructure.TIM_OCNPolarity = TIM_OCPolarity_High;
//	TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;//极性不反转
//	TIM_OCInitStructure.TIM_OutputNState = TIM_OutputNState_Enable;
//	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
//	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;;
//	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
//	TIM_OCInitStructure.TIM_Pulse = 5000;
//	TIM_OC1Init(TIM1, &TIM_OCInitStructure);
//	
//	TIM_CtrlPWMOutputs(TIM1, ENABLE);
//	
//	TIM_Cmd(TIM1, ENABLE);
//}

//void TIMBDTR_Init(void)
//{
//	RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM1, ENABLE);
//	TIM_InternalClockConfig(TIM1);
//	
//	TIM_TimeBaseInitTypeDef TIM_InitStructure;
//	TIM_InitStructure.TIM_ClockDivision = TIM_CKD_DIV1;
//	TIM_InitStructure.TIM_CounterMode = TIM_CounterMode_Up;
//	TIM_InitStructure.TIM_Period = 10000 - 1;
//	TIM_InitStructure.TIM_Prescaler = 7200 - 1;
//	TIM_InitStructure.TIM_RepetitionCounter = 0x00;
//	TIM_TimeBaseInit(TIM1, &TIM_InitStructure);
//	
//	TIM_ARRPreloadConfig(TIM1, ENABLE);                   // ARR预装载使能
//    TIM_OC1PreloadConfig(TIM1, TIM_OCPreload_Enable);     // CCR预装载使能
//	
//	TIM_OCInitTypeDef TIM_OCInitStructure;
//	TIM_OCInitStructure.TIM_OCIdleState = TIM_OCIdleState_Reset;
//	TIM_OCInitStructure.TIM_OCNIdleState = TIM_OCIdleState_Reset;
//	TIM_OCInitStructure.TIM_OCNPolarity = TIM_OCPolarity_High;
//	TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;//极性不反转
//	TIM_OCInitStructure.TIM_OutputNState = TIM_OutputNState_Enable;
//	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
//	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;;
//	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
//	TIM_OCInitStructure.TIM_Pulse = 5000;
//	TIM_OC1Init(TIM1, &TIM_OCInitStructure);
//	
//	TIM_BDTRInitTypeDef TIM_BDTRInitStructure;
//	TIM_BDTRInitStructure.TIM_AutomaticOutput = TIM_AutomaticOutput_Enable;
//	TIM_BDTRInitStructure.TIM_Break = TIM_Break_Enable;
//	TIM_BDTRInitStructure.TIM_BreakPolarity = TIM_BreakPolarity_Low;
//	TIM_BDTRInitStructure.TIM_DeadTime = 0xFF;
//	TIM_BDTRInitStructure.TIM_LOCKLevel = TIM_LOCKLevel_OFF;
//	TIM_BDTRInitStructure.TIM_OSSIState = TIM_OSSIState_Enable;
//	TIM_BDTRInitStructure.TIM_OSSRState = TIM_OSSRState_Enable;
//	TIM_BDTRConfig(TIM1, &TIM_BDTRInitStructure);
//	
//	TIM_CtrlPWMOutputs(TIM1, ENABLE);
//	
//	TIM_Cmd(TIM1, ENABLE);
//}

//void TIM1_UP_IRQHandler(void)
//{
//	if(TIM_GetITStatus(TIM1, TIM_IT_Update) == SET){
//		TIM_ClearITPendingBit(TIM1, TIM_IT_Update);
//        GPIO_WriteBit(GPIOA, GPIO_Pin_0, (BitAction)(1 - GPIO_ReadOutputDataBit(GPIOA, GPIO_Pin_0)));
//	}
//}
