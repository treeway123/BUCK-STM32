#ifndef __MYDMA_H__
#define __MYDMA_H__

#include "stm32f10x.h"                  // Device header

void myDMA_Init(void);
extern uint16_t ADC_Value[2];
extern float set_V;
extern float set_I;

#endif
