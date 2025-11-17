#ifndef __MOTOR_H
#define __MOTOR_H

#include "stm32f10x.h"                  // Device header

void Motor_Init(void);
void Set_PWM1Prescaler(uint16_t num);
void Set_PWM1Compare(uint16_t num);

//#define Motor_DirectionA_Port GPIOB
//#define Motor_DirectionA_Pin  GPIO_Pin_12
//#define Motor_DirectionB_Port GPIOB
//#define Motor_DirectionB_Pin  GPIO_Pin_13

//#define Motor_ENABLE_Port GPIOB
//#define Motor_ENABLE_Pin  GPIO_Pin_14

#endif
