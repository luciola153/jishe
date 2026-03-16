#include "task_execute.h"
#include "system.h"

void run_mode_zero(void)
{
    if(time > 300)
    {
        g_elapsed = time - (time_b + 300);  // 0 ~ 50
        g_target_speed = trapezoidal_speed_profile(g_elapsed, 50000, g_max_pro_speed, g_accel_time, 0);
        Normal_motor_Speed_1 = g_target_speed;
        Normal_motor_Speed_2 = -g_target_speed;
    }
//    else if(time > 800)
//    {
//        run_mode = 1;
//        time_b = time;
//        Normal_motor_Speed_1 = 0;
//    }
}

void run_mode_one(void)
{
	
    //任务1代码
}

void run_mode_two(void)
{
    //任务2代码
}

void run_mode_three(void)
{
    //任务3代码
}

void run_mode_four(void)
{
    //任务4代码
}

void run_mode_five(void)
{
    //任务5代码
}

void run_mode_six(void)
{
    //任务6代码
}

