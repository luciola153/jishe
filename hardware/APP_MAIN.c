#include "APP_MAIN.h"
#include "system.h"

void APP_Init(void)        //状态机初始化
{
    timer_init();
	UART_DMA_Init();
    OLED_Init();
    normal_motor_init();
//	zdt_Pos_mode(1, 0, 0, 0);
	delay_ms(2000);

}

void APP_MAIN(void)        //状态机主函数
{
    OLED_Show();
    test_all_task();
	main_loop();
    allmotor(Normal_motor_Speed_1, Normal_motor_Speed_2, Normal_motor_Speed_3, Normal_motor_Speed_4);
}

void test_all_task(void)   //任务切换函数
{
    switch (run_mode)
    {
    case 0:
        run_mode_zero();
        break;
    
    case 1:
        run_mode_one();
        break;

    case 2:
        run_mode_two();
        
    case 4:
        run_mode_four();
        break;
        
    case 5:
        run_mode_five();
        break;

    case 6:
        run_mode_six();
        break;

    }
}

//OLED显示函数
void OLED_Show(void)
{
    if(OLED_Update_flag == 1)
    {
        OLED_Clear();
        OLED_ShowNum(0, 0, time, 4, OLED_8X16);
    //   OLED_ShowString(0, 0, "Pre:", OLED_8X16);
    //   OLED_ShowString(0, 16, "Vol:", OLED_8X16);
    //    OLED_ShowFloatNum(40, 0, read_pressure_sensor(), 4, 2, OLED_8X16);
    //    OLED_ShowFloatNum(40, 16, read_voltage(), 4, 2, OLED_8X16);
    //    OLED_ShowString(0, 0, "Dis:", OLED_8X16);
    //    OLED_ShowNum(40, 0, distance, 4, OLED_8X16);
        OLED_Update();
        OLED_Update_flag = 0;
    }

}


