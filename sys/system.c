#include "system.h"

//定时器节点控制
uint32_t time;    //系统运行时间，单位：10ms
uint16_t Time_100ms; //100ms定时器
uint16_t Time_1s;    //1s定时器
uint32_t time_b;

//OLED更新标志位
uint8_t OLED_Update_flag;   //OLED更新标志位
uint8_t OLED_Update_time;   //OLED更新计时器

//状态跳转参数
uint8_t run_mode;             //运行模式选择

//张大头通讯控制电机运动标志位
uint8_t zdt_run_flag[9];

//张大头运行超时时间
float zdt_over_time[9];
float zdt_over_time_max[9];
//当前坐标
int now_pos[9];
//目标坐标
int tar_pos[9];

//控制标志位
uint8_t ctrl_flag;

//电机标志位
uint8_t motor_flag;

//直流电机速度
int16_t normal_motor_speed = 0;

//TOF测距距离
uint16_t distance = 0;

//四个直流电机参数
int Normal_motor_Speed_1;
int Normal_motor_Speed_2;
int Normal_motor_Speed_3;
int Normal_motor_Speed_4;

// 全局速度规划参数
int32_t g_accel_time = 50;      // 加速时间（500ms，以time单位计）
int32_t g_decel_time = 50;      // 减速时间（500ms，以time单位计）
float g_max_pro_speed = 800.0f; // 最大速度
float g_max_speed = 500.0f;      // 极大速度
float g_medium_speed = 250.0f;   // 中等速度
float g_low_speed = 100.0f;      // 低速
// 通用变量（可在函数中使用）
int32_t g_elapsed;
float g_target_speed;


u32 myabs(long int a)
{ 		   
	  u32 temp;
		if(a<0)  temp=-a;  
	  else temp=a;
	  return temp;
}
/*
int fputc(int ch, FILE *f)
{
		uint8_t temp[1] = {ch};
		HAL_UART_Transmit(&huart3, temp, 1, 2);//huart1??????????	HAL_MAX_DELAY
		return ch;
}
*/
// ����ʵ���������������printf�Ῠ��
#include <stdio.h>

// �ض���printf������
int fputc(int ch, FILE *f) 
{
    // �ȴ����ڷ���׼����
    while((USART3->SR & USART_SR_TXE) == 0);
    USART3->DR = (ch & 0xFF);
    return ch;
}

int fgetc(FILE *f)
 {
    // �ȴ����ڽ�������
    while((USART3->SR & USART_SR_RXNE) == 0);
    return (int)USART3->DR;
}

