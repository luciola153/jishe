#ifndef __SYSTEM_H
#define __SYSTEM_H

#define subdivision 16
#define PI 3.14159265358979323846f
#define Log 1

#include "stm32f4xx_hal.h"
#include "usart.h"
#include "gpio.h"
#include "tim.h"
#include "adc.h"

#include "UART_NVIC.h"
#include "sys.h"
#include "OLED.h"
#include "app_main.h"
#include "delay.h"
#include "timer.h"
#include "task_execute.h"
#include "bsp_motor.h"
#include "uart_execute.h"
#include "Emm_V5.h"
#include "pressADC.h"
#include "normal_motor.h"

#include <stdio.h> 
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "stdarg.h"
#include "stdbool.h"  

extern uint32_t time;                //系统运行时间，单位：10ms
extern uint16_t Time_100ms;          //100ms定时器
extern uint16_t Time_1s;             //1s定时器
extern uint8_t OLED_Update_flag;   //OLED更新标志位
extern uint8_t OLED_Update_time;   //OLED更新计时器
extern uint8_t run_mode;             //运行模式选择
extern float speed1, speed2, speed3, speed4; //四个电机速度值
extern uint8_t zdt_run_flag[9];      //张大头通讯控制电机运动标志位
extern float zdt_over_time[9];      //张大头运行超时时间
extern float zdt_over_time_max[9];   //张大头最大运行超时时间
extern int now_pos[9];               //当前坐标
extern int tar_pos[9];               //目标坐标
extern uint8_t ctrl_flag;
extern uint8_t motor_flag;
extern int16_t normal_motor_speed;   //直流电机速度
extern uint16_t distance;             //TOF测距距离
extern int Normal_motor_Speed_1;   //直流电机速度
extern int Normal_motor_Speed_2;   //直流电机速度
extern int Normal_motor_Speed_3;   //直流电机速度
extern int Normal_motor_Speed_4;   //直流电机速度
extern int32_t g_accel_time;
extern int32_t g_decel_time;
extern float g_max_pro_speed;
extern float g_max_speed;
extern float g_medium_speed;
extern float g_low_speed;
extern int32_t g_elapsed;
extern float g_target_speed;
extern uint32_t time_b;


u32 myabs(long int a);
int fputc(int ch, FILE *f);
int fgetc(FILE *f);
#endif 
