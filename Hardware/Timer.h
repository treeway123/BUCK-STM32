#ifndef __TIMER2_H
#define __TIMER2_H

#include "stm32f10x.h"                  // Device header

void Timer2_Init(void);
void TIM2_IRQHandler(void);
int16_t TIM2_Get(void);

#endif
