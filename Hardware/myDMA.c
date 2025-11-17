#include "myDMA.h"
#include "PI_Caculate.h"

float set_V = 0;
float set_I = 0;

uint16_t ADC_Value[2];//缓冲数组
float voltage_raw = 0;//电压采集值
float current_raw = 0;//电流采集值
float duty_cycle = 0;//占空比
int32_t duty_cycle_q16 = 0;//占空比


void myDMA_Init(void)
{
	/*开启ADC时钟，设置分频*/
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC1, ENABLE);
	RCC_ADCCLKConfig(RCC_PCLK2_Div6);
	/*开启DMA时钟*/
	RCC_AHBPeriphClockCmd(RCC_AHBPeriph_DMA1, ENABLE);
	
	/*设置ADC规则组排序*/
	ADC_RegularChannelConfig(ADC1, ADC_Channel_0, 1, ADC_SampleTime_7Cycles5);
	ADC_RegularChannelConfig(ADC1, ADC_Channel_1, 2, ADC_SampleTime_7Cycles5);
	
	/*初始化ADC结构体*/
	ADC_InitTypeDef ADC_InitStructure;
	ADC_InitStructure.ADC_ContinuousConvMode = DISABLE;//关闭连续模式，由定时器触发采集
	ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right;//右对齐
	ADC_InitStructure.ADC_ExternalTrigConv = ADC_ExternalTrigConv_T2_CC2;//由定时器2输出比较通道2触发
	ADC_InitStructure.ADC_Mode = ADC_Mode_Independent;//单ADC独立
	ADC_InitStructure.ADC_NbrOfChannel = 2;//ADC通道数
	ADC_InitStructure.ADC_ScanConvMode = ENABLE;//扫描模式开启
	ADC_Init(ADC1, &ADC_InitStructure);
	
	/*允许外部触发ADC*/
	ADC_ExternalTrigConvCmd(ADC1, ENABLE);
	/*ADC开启DMA*/
	ADC_DMACmd(ADC1, ENABLE);
	
	/*初始化DMA结构体*/
	DMA_InitTypeDef myDMAInitStructure;
	myDMAInitStructure.DMA_Mode = DMA_Mode_Circular;//循环模式（外设到内存）	
	myDMAInitStructure.DMA_BufferSize = 2;//缓冲大小，即DMA一次搬运多少个数据
	myDMAInitStructure.DMA_DIR = DMA_DIR_PeripheralSRC;//DMA搬运方向
	myDMAInitStructure.DMA_M2M = DMA_M2M_Disable;//关闭M2M，即存储到存储
	myDMAInitStructure.DMA_Priority = DMA_Priority_High;//优先级
	myDMAInitStructure.DMA_MemoryBaseAddr = (uint32_t)ADC_Value;//设置数据缓冲为存储区地址
	myDMAInitStructure.DMA_MemoryDataSize = DMA_MemoryDataSize_HalfWord;//存储侧读取方式为半字
	myDMAInitStructure.DMA_MemoryInc = DMA_MemoryInc_Enable;//存储侧允许自增
	myDMAInitStructure.DMA_PeripheralBaseAddr = (uint32_t)&ADC1->DR;//设置ADC1为外设区地址
	myDMAInitStructure.DMA_PeripheralDataSize = DMA_PeripheralDataSize_HalfWord;//外设侧读取方式为半字
	myDMAInitStructure.DMA_PeripheralInc = DMA_PeripheralInc_Disable;//外设侧不允许自增
	DMA_Init(DMA1_Channel1, &myDMAInitStructure);
	
	/*开启DMA中断通道*/
	DMA_ITConfig(DMA1_Channel1, DMA_IT_TC, ENABLE);  // 
	/*NVIC优先级分组*/
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	/*NVIC结构体初始化*/
	NVIC_InitTypeDef NVIC_InitStructure;
	NVIC_InitStructure.NVIC_IRQChannel = DMA1_Channel1_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
	NVIC_Init(&NVIC_InitStructure);
	/*ADC校准*/
	ADC_ResetCalibration(ADC1);
	while(ADC_GetResetCalibrationStatus(ADC1));
	ADC_StartCalibration(ADC1);
	while(ADC_GetCalibrationStatus(ADC1));
	
	ADC_Cmd(ADC1, ENABLE);
	DMA_Cmd(DMA1_Channel1, ENABLE);
}

/**
	* @brief  DMA1中断服务函数；
						该函数在DMA转换完成之后将缓冲区内的数组值赋给全局变量；
  * @param  无
  * @retval 无
  */
void DMA1_Channel1_IRQHandler(void)
{
	//验证标志位
	if(DMA_GetITStatus(DMA1_FLAG_TC1) != RESET){
		DMA_ClearITPendingBit(DMA1_FLAG_TC1); 
    //读取
    voltage_raw = (float)ADC_Value[0];
    current_raw = (float)ADC_Value[1];
    // PI计算
    duty_cycle_q16 = PI_Controller_Q16_Update(&ctrl, set_V, voltage_raw, 1e-4);        
		duty_cycle = duty_cycle_q16 / 65536.0f;
    //给定时器CCR赋值
    TIM1->CCR1 = (uint16_t)(duty_cycle * TIM1->ARR);
	}
}
