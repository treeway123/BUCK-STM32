#ifndef __ADC_H
#define __ADC_H

#include "stm32f10x.h"                  // Device header

void myADC_Init(void);
uint16_t Get_ADCValue(void);

#endif