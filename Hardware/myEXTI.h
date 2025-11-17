#ifndef __EXTI_H
#define __EXTI_H

#include "stm32f10x.h"                  // Device header


void myEXTI_Init(void);
void EXTI7_Handler(void);
int16_t Encoder_Get(void);
int16_t Signal_Get(void);
uint16_t Limit(uint16_t num1, uint16_t num2, int16_t temp);
	
#endif
