#include<stm32f10x.h>

void GPIO_InitFunc(void)
{
	
  RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	
	/*将ADC1的通道0、1PA0、PA1配置为模拟输入*/
	GPIO_InitTypeDef GPIOInitStructure1;
	GPIOInitStructure1.GPIO_Mode = GPIO_Mode_AIN;
	GPIOInitStructure1.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1;
	GPIOInitStructure1.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIOInitStructure1);
	
	/*将PB12、PB13、PB14、PB15配置为上拉输入*/
	GPIO_InitTypeDef GPIOInitStructure2;
	GPIOInitStructure2.GPIO_Mode = GPIO_Mode_IPU;
	GPIOInitStructure2.GPIO_Pin = GPIO_Pin_12 | GPIO_Pin_13 | GPIO_Pin_14 | GPIO_Pin_15;
	GPIOInitStructure2.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIOInitStructure2);
	
	/*将定时器1的输出比较通道1PA8配置为复用推挽输出*/
	GPIO_InitTypeDef GPIOInitStructure3;
	GPIOInitStructure3.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIOInitStructure3.GPIO_Pin = GPIO_Pin_8 | GPIO_Pin_9;
	GPIOInitStructure3.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIOInitStructure1);
	
	/*将I2C通信接口PB6、PB7配置为复用推挽输出*/
	GPIO_InitTypeDef GPIOInitStructure4;
	GPIOInitStructure4.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIOInitStructure4.GPIO_Pin = GPIO_Pin_6 | GPIO_Pin_7;
	GPIOInitStructure4.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIOInitStructure1);
	
	/*将PA9、PA10配置为推挽输出*/
	GPIO_InitTypeDef GPIOInitStructure5;
	GPIOInitStructure5.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIOInitStructure5.GPIO_Pin = GPIO_Pin_10 | GPIO_Pin_9;
	GPIOInitStructure5.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIOInitStructure1);

  // GPIO_SetBits(GPIOC, GPIO_Pin_13);//IO口置1
	// GPIO_ResetBits(GPIOC, GPIO_Pin_13);//IO口置0 

}

