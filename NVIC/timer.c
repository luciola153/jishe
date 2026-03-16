#include "timer.h"
#include "system.h"

void timer_init(void)
{
    HAL_TIM_Base_Start_IT(&htim6);
    
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance == htim6.Instance)
    {
        //10ms响应区域
        time++;
        Time_100ms++;
        Time_1s++;

        //100ms响应区域
        if (Time_100ms >= 10)
        {
					
            Time_100ms = 0;
           
        }

        //1s响应区域
        if (Time_1s >= 100)
        {
					
            Time_1s = 0;
        }

        //OLED刷新率配置(20Hz)
        if(OLED_Update_flag != 1 && OLED_Update_time < 5)
        {
            OLED_Update_time++;
        }

        else if(OLED_Update_flag != 1 && OLED_Update_time >= 5)
        {
            OLED_Update_flag = 1;
            OLED_Update_time = 0;
        }
        //张大头超时检测
		zdt_over_time_jc();
    }
   
}

void zdt_over_time_jc(void)//张大头超时检测
{
    for(int i = 1; i <= 8; i++) // 循环处理8个电机 (1-8)
    {
        if(zdt_over_time[i] >= 0 && zdt_run_flag[i] == 1)
        {
            zdt_over_time[i] -= 0.01;
        }
        else if(zdt_over_time[i] < 0 && zdt_run_flag[i] == 1)
        {
            zdt_run_flag[i] = 0;
        }
    }
}

uint8_t zdt_motor_stop_wait(uint8_t motor_1, uint8_t motor_2, uint8_t motor_3, uint8_t motor_4, 
                           uint8_t motor_5, uint8_t motor_6, uint8_t motor_7, uint8_t motor_8)                    
{
    uint8_t wait = 1;
    wait = ( (motor_1 & zdt_run_flag[1] ) | (motor_2 & zdt_run_flag[2] ) | 
            (motor_3 & zdt_run_flag[3] ) | (motor_4 & zdt_run_flag[4] ) |
            (motor_5 & zdt_run_flag[5] ) | (motor_6 & zdt_run_flag[6] ) | 
            (motor_7 & zdt_run_flag[7] ) | (motor_8 & zdt_run_flag[8] ) );
    return wait;
}

void zuobiao_group1(int32_t motor_pos_1, int32_t motor_pos_2, int32_t motor_pos_3, int32_t motor_pos_4)
{
    if(motor_pos_1 > now_pos[1])
    {
        zdt_Pos_mode(1, 250, 236, motor_pos_1 - now_pos[1]);
        delay_ms(3);
    }
    else if(motor_pos_1 < now_pos[1])
    {
        zdt_Pos_mode(1, -250, 236, now_pos[1] - motor_pos_1);
        delay_ms(3);
    }
    
    if(motor_pos_2 > now_pos[2])
    {
        zdt_Pos_mode(2, 100, 206, motor_pos_2 - now_pos[2]);
        delay_ms(3);
    }
    else if(motor_pos_2 < now_pos[2])
    {
        zdt_Pos_mode(2, -100, 206, now_pos[2] - motor_pos_2);
        delay_ms(3);
    }
    
    if(motor_pos_3 > now_pos[3])
    {
        zdt_Pos_mode(3, 100, 206, motor_pos_3 - now_pos[3]);
        delay_ms(3);
    }
    else if(motor_pos_3 < now_pos[3])
    {
        zdt_Pos_mode(3, -100, 206, now_pos[3] - motor_pos_3);
        delay_ms(3);
    }

    if(motor_pos_4 > now_pos[4])
    {
        zdt_Pos_mode(4, 100, 206, motor_pos_4 - now_pos[4]);
        delay_ms(3);
    }
    else if(motor_pos_4 < now_pos[4])
    {
        zdt_Pos_mode(4, -100, 206, now_pos[4] - motor_pos_4);
        delay_ms(3);
    }
    
    now_pos[1] = motor_pos_1;
    now_pos[2] = motor_pos_2;
    now_pos[3] = motor_pos_3;
    now_pos[4] = motor_pos_4;
}

void zuobiao_group2(int32_t motor_pos_5, int32_t motor_pos_6, int32_t motor_pos_7, int32_t motor_pos_8)
{
    if(motor_pos_5 > now_pos[5])
    {
        zdt_Pos_mode(5, 100, 206, motor_pos_5 - now_pos[5]);
        delay_ms(3);
    }
    else if(motor_pos_5 < now_pos[5])
    {
        zdt_Pos_mode(5, -100, 206, now_pos[5] - motor_pos_5);
        delay_ms(3);
    }
    
    if(motor_pos_6 > now_pos[6])
    {
        zdt_Pos_mode(6, 100, 206, motor_pos_6 - now_pos[6]);
        delay_ms(3);
    }
    else if(motor_pos_6 < now_pos[6])
    {
        zdt_Pos_mode(6, -100, 206, now_pos[6] - motor_pos_6);
        delay_ms(3);
    }
    
    if(motor_pos_7 > now_pos[7])
    {
        zdt_Pos_mode(7, 100, 206, motor_pos_7 - now_pos[7]);
        delay_ms(3);
    }
    else if(motor_pos_7 < now_pos[7])
    {
        zdt_Pos_mode(7, -100, 206, now_pos[7] - motor_pos_7);
        delay_ms(3);
    }
    
    if(motor_pos_8 > now_pos[8])
    {
        zdt_Pos_mode(8, 100, 206, motor_pos_8 - now_pos[8]);
        delay_ms(3);
    }
    else if(motor_pos_8 < now_pos[8])
    {
        zdt_Pos_mode(8, -100, 206, now_pos[8] - motor_pos_8);
        delay_ms(3);
    }
    
    now_pos[5] = motor_pos_5;
    now_pos[6] = motor_pos_6;
    now_pos[7] = motor_pos_7;
    now_pos[8] = motor_pos_8;
}

void zuobiao(int32_t motor_pos_1, int32_t motor_pos_2, int32_t motor_pos_3, int32_t motor_pos_4,
             int32_t motor_pos_5, int32_t motor_pos_6, int32_t motor_pos_7, int32_t motor_pos_8)
{
    zuobiao_group1(motor_pos_1, motor_pos_2, motor_pos_3, motor_pos_4);
    zuobiao_group2(motor_pos_5, motor_pos_6, motor_pos_7, motor_pos_8);
}
void zdt_stop_read(void)
{
    if (RXdata_4[1].Rx[RXdata_4[1].number_finall - 2] == 0x9F && RXdata_4[1].Rx[RXdata_4[1].number_finall - 3] == 0xFD)
    {
        zdt_run_flag[RXdata_4[1].Rx[RXdata_4[1].number_finall - 4]] = 0;
    }
}


