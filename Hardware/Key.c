#include<stm32f10x.h>
#include<Delay.h>

uint8_t KeyGetNum(void)
{
   uint8_t KeyNum = 0;
	if(GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_12) == 0){
		Delay_ms(20);
		while(GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_12) == 0);
		KeyNum = 1;
	}
	if(GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_13) == 0){
		Delay_ms(20);
		while(GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_13) == 0);
		KeyNum = 2;
	}
	if(GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_14) == 0){
		Delay_ms(20);
		while(GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_14) == 0);
		KeyNum = 3;
	}
	if(GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_15) == 0){
		Delay_ms(20);
		while(GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_15) == 0);
		KeyNum = 4;
	}
    return KeyNum;
}