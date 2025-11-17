#include<stm32f10x.h>

int16_t Encoder_Count = 0;
int16_t Signal_Count = 0;

void myEXTI_Init(void)
{
	/*配置GPIO引脚连接至EXTI输入线*/
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOA, GPIO_PinSource1);
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOA, GPIO_PinSource2);
	
	/*初始化EXTI*/
	EXTI_InitTypeDef EXTI_InitStructure;
	EXTI_InitStructure.EXTI_Line = EXTI_Line1 | EXTI_Line2;
	EXTI_InitStructure.EXTI_LineCmd = ENABLE;
	EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
	EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling;
	EXTI_Init(&EXTI_InitStructure);
	
	
	/*初始化NVIC*/
	NVIC_InitTypeDef NVIC_InitStructure;
	NVIC_InitStructure.NVIC_IRQChannel = EXTI1_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 2;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 2;
	NVIC_Init(&NVIC_InitStructure);
	
	NVIC_InitStructure.NVIC_IRQChannel = EXTI2_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
	NVIC_Init(&NVIC_InitStructure);
	
}

void EXTI1_IRQHandler(void)
{
    if(EXTI_GetITStatus(EXTI_Line1) != RESET){
        EXTI_ClearITPendingBit(EXTI_Line1);
		if(GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_2) == 0){
			Encoder_Count-=10;
		}
    }
}

void EXTI2_IRQHandler(void)
{
    if(EXTI_GetITStatus(EXTI_Line2) != RESET){
        EXTI_ClearITPendingBit(EXTI_Line2);
        if(GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_1) == 0){
			Encoder_Count+=10;
		}
    }
}

void EXTI9_5_IRQHandler(void)
{
    if(EXTI_GetITStatus(EXTI_Line5) != RESET){
        EXTI_ClearITPendingBit(EXTI_Line5);
        if(GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_1) == 0){
			Signal_Count++;
		}
    }
}

int16_t Encoder_Get(void)
{
	int16_t Temp;
	Temp = Encoder_Count;
	Encoder_Count = 0;
	return Temp;
}

int16_t Signal_Get(void)
{
	int16_t Temp;
	Temp = Signal_Count;
	Signal_Count = 0;
	return Temp;
}

uint16_t Limit(uint16_t num1, uint16_t num2, int16_t temp)
{
	if(num2 == 0){
		if(num1 >= 100){
			return 0;
		}
		else
			return num1;
	}
	else
		if(temp >= 0){
				if(num1 >= 100){
					return 100;
				}
				else
					return num1;
			}
		else
			return num1;
}


