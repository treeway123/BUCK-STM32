#include "PI_Caculate.h"

PI_Controller_Q16_t ctrl;

/**Q16转换函数*/
int32_t FLOAT_TO_Q16(float x) 
{
    const float MAX_Q16 = 32767.99998f;  // Q16上限
    const float MIN_Q16 = -32768.0f;     // Q16下限
    
    if (x > MAX_Q16) return INT16_MAX;   
    if (x < MIN_Q16) return INT16_MIN;
	//四舍五入
    if (x >= 0) {
        return (int32_t)(x * 65536.0f + 0.5f);
    } else {
        return (int32_t)(x * 65536.0f - 0.5f);
    }
}

/**Q16加法函数*/
int32_t q16_add(int32_t a, int32_t b) 
{
     int32_t sum = a + b;
    // 溢出检测原理：
    // 如果两个正数相加得到负数，说明正溢出
    // 如果两个负数相加得到正数，说明负溢出  
    if (a > 0 && b > 0 && sum < 0) {
        return INT32_MAX;  // 正饱和
    } else if (a < 0 && b < 0 && sum >= 0) {
        return INT32_MIN;  // 负饱和
    } else {
        return sum;        // 无溢出
    }
}

/**Q16减法函数*/
int32_t q16_sub(int32_t a, int32_t b) 
{
    return a - b;
}

/**Q16乘法函数*/
int32_t q16_mul(int32_t a, int32_t b) 
{
    int64_t temp = (int64_t)a * (int64_t)b;
    return (int32_t)(temp >> Q16_SHIFT);
}

/**Q16除法函数*/
int32_t q16_div(int32_t a, int32_t b) 
{
    if (b == 0) return 0;  
    int64_t temp = ((int64_t)a << Q16_SHIFT) / (int64_t)b;
    return (int32_t)temp;
}
/**
  * @brief  PI初始化函数；将kpki等参数重新输入，便于修改；
  * @param  ctrl: PI_Controller_Q16_t结构体参数，包含kpki以及误差等参数；
  * @param  Kp：比例参数；
	* @param  Ki：积分参数；
	* @param  out_min：输出最小值
	* @param  out_max：输出最大值
	* @param  error_th:
  * @retval None
  */
void PI_Controller_Q16_Init(PI_Controller_Q16_t *ctrl, float Kp, float Ki, float error_th) 
{
    ctrl->Kp = FLOAT_TO_Q16(Kp);
    ctrl->Ki = FLOAT_TO_Q16(Ki);
    ctrl->integral = 0;
    ctrl->current_error = 0;
    ctrl->output = 0;
    ctrl->output_min = DUTY_MIN_Q16;
    ctrl->output_max = DUTY_MAX_Q16;
    ctrl->integral_min = FLOAT_TO_Q16(DUTY_MIN_Q16 * 5);
    ctrl->integral_max = FLOAT_TO_Q16(DUTY_MIN_Q16 * 5);
		ctrl->error_thr = FLOAT_TO_Q16(error_th);
}

void PI_CacuInit(void)
{
	PI_Controller_Q16_Init(&ctrl, 0.01, 10.0f, DUTY_MIN_Q16/2);
}

/**
  * @brief  PI计算函数
  * @param  ctrl: PI_Controller_Q16_t结构体参数，包含kpki以及误差等参数；
  * @param  setpoint：设定值；
	* @param  feedback：采样值；
  * @retval 输出
  */
int32_t PI_Controller_Q16_Update(PI_Controller_Q16_t *ctrl, float setpoint, float feedback, float Ts) 
{
		//计算误差 
		int32_t setpoint_q16 = FLOAT_TO_Q16(setpoint);
		int32_t feedback_q16 = FLOAT_TO_Q16(feedback);
		int32_t Ts_q16 = FLOAT_TO_Q16(Ts);
		ctrl->current_error = q16_sub(setpoint_q16, feedback_q16);
	  //误差绝对值，用于积分分离
	  int32_t abs_error = (ctrl->current_error >= 0) ? ctrl->current_error : -ctrl->current_error;
	
		//计算比例项=kp * error
    int32_t proportional = q16_mul(ctrl->Kp, ctrl->current_error);
	
    //计算积分项
		int32_t integral_term = 0;
    if (abs_error <= ctrl->error_thr) {  // 积分分离：误差小时才积分
        ctrl->integral += q16_mul(ctrl->current_error, Ts_q16);  // 关联采样周期Ts（Q16格式）
        // 积分限幅（防止积分饱和）
        if (ctrl->integral > ctrl->integral_max) {
            ctrl->integral = ctrl->integral_max;
        } else if (ctrl->integral < ctrl->integral_min) {
            ctrl->integral = ctrl->integral_min;
        }
        integral_term = q16_mul(ctrl->Ki, ctrl->integral);
    }
    
    //计算输出
    int64_t output_temp = (int64_t)proportional + integral_term; 
    
    //输出限幅
    if (output_temp > ctrl->output_max) {
        ctrl->output = ctrl->output_max;
        // 修正积分项：避免积分继续累积
        if (ctrl->Ki != 0) {
					ctrl->integral = q16_div((ctrl->output - proportional), ctrl->Ki);
				} 
				else {
				// Ki=0时的处理策略
					ctrl->integral = 0; 
				}
			  if (ctrl->integral > ctrl->integral_max) {
					ctrl->integral = ctrl->integral_max;
				} 
				else if (ctrl->integral < ctrl->integral_min) {
					ctrl->integral = ctrl->integral_min;
				}
		} 
		else if (output_temp < ctrl->output_min) {
        ctrl->output = ctrl->output_min;
        if (ctrl->Ki != 0) {
					ctrl->integral = q16_div((ctrl->output - proportional), ctrl->Ki);
				} 
				else {
				// Ki=0时的处理策略
					ctrl->integral = 0; 
				}
				if (ctrl->integral > ctrl->integral_max) {
					ctrl->integral = ctrl->integral_max;
				} 
				else if (ctrl->integral < ctrl->integral_min) {
					ctrl->integral = ctrl->integral_min;
				}
    } 
		else {
        ctrl->output = (int32_t)output_temp;
    }
    return ctrl->output;
}
