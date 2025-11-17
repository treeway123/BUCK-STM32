#ifndef __PI_CACULATE_H__
#define __PI_CACULATE_H_

#include "stm32f10x.h"                  // Device header


#define Q16_SHIFT  16
#define Q16_MULT   (1 << Q16_SHIFT)

// 占空比限幅值（转换为Q16格式）
#define DUTY_MAX_Q16 (int32_t)(0.95f * 65536.0f)   // 95% 占空比
#define DUTY_MIN_Q16 (int32_t)(0.05f * 65536.0f)   // 5% 占空比

//简化转换Q16
//#define FLOAT_TO_Q16(x)   ((int32_t)((x) * Q16_MULT))

// PI结构体
typedef struct {
    volatile int32_t Kp;           
    volatile int32_t Ki;           //千万不能等于0
    volatile int32_t integral;     // 积分项
    volatile int32_t current_error;   // 当前误差
    volatile int32_t output;       // PI输出值
    volatile int32_t output_min;   // PI输出值下限
    volatile int32_t output_max;   // PI输出值上限
    volatile int32_t integral_min; // 积分项下限
    volatile int32_t integral_max; // 积分项上限
		volatile int32_t error_thr;    //积分分离误差上限
} PI_Controller_Q16_t;

extern PI_Controller_Q16_t ctrl;

int32_t FLOAT_TO_Q16(float x) ;
int32_t q16_add(int32_t a, int32_t b) ;
int32_t q16_sub(int32_t a, int32_t b) ;
int32_t q16_mul(int32_t a, int32_t b) ;
int32_t q16_div(int32_t a, int32_t b) ;
void PI_Controller_Q16_Init(PI_Controller_Q16_t *ctrl, float Kp, float Ki, float error_th) ;
int32_t PI_Controller_Q16_Update(PI_Controller_Q16_t *ctrl, float setpoint, float feedback, float Ts) ;
void PI_CacuInit(void);


#endif

