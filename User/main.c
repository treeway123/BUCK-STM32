#include"stm32f10x.h"
#include"GPIO.h"
#include"Key.h"
#include"Delay.h"
#include"myEXTI.h"
#include"OLED.h"
#include"Timer.h" 
#include"STimer.h" 
#include"myDMA.h" 
#include"PI_Caculate.h"

void OLED_Show(void);

uint16_t Num1 = 0;
uint16_t Num2 = 0;
int16_t Temp = 0;
uint16_t Freq = 0;

int main(void)
{
	GPIO_InitFunc();
	OLED_Init();
	Timer2_Init();
	TIM1_PWMInit();
	PI_CacuInit();
	myDMA_Init();
	while(1)
	{ 	
		OLED_Show();
		switch(KeyGetNum()){
			case 4:
				set_V++;
			case 3:
				set_V--;
		}
	}
}

void OLED_Show(void)
{
	OLED_ShowString(1, 1, "V:");
	OLED_ShowNum(1, 3, ((float)ADC_Value[0] / 4095) * 3.3, 1);
	OLED_ShowChar(1, 4, '.');	
	OLED_ShowNum(1, 5, (uint16_t)(100*(((float)ADC_Value[0] / 4095) * 3.3)) % 100, 2);
	OLED_ShowString(2, 1, "I:");
	OLED_ShowNum(2, 3, ((float)ADC_Value[1] / 4095) * 3.3, 1);
	OLED_ShowChar(2, 4, '.');	
	OLED_ShowNum(2, 5, (uint16_t)(100*(((float)ADC_Value[1] / 4095) * 3.3)) % 100, 2);
	
	OLED_ShowString(3, 1, "Vn:");
	OLED_ShowNum(3, 4, (uint32_t)set_V, 2);
	OLED_ShowString(4, 1, "In:");
	OLED_ShowNum(4, 4, (uint32_t)set_I, 2);
}
