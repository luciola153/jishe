#include "normal_motor.h"
#include "system.h"

#include "stm32f4xx_hal.h" // 示例，具体请根据您的芯片型号选择

#define PWM_MAX 1000    // 最大占空比值（略小于 ARR=1029）
#define PWM_MIN -1000   // 修正：最小占空值

void normal_motor_init(void)
{
    // 启动 PWM 通道 - 确保启动 motor_set_speed() 函数中使用的所有通道
    // TIM4 用于 Motor 1 (CH3/CH4)
    HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_3);     // PD14 - Motor 1 正转/反转控制
    HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_4);     // PD15 - Motor 1 反转/正转控制
    
    // TIM3 用于 Motor 2 (CH2/CH3)
    HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_2);     // PA7  - Motor 2 正转/反转控制
    HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_3);     // PB0  - Motor 2 反转/正转控制
    
    // 根据新函数逻辑，Motor 0 和 Motor 3 (即 motor_number 0 和 3) 未被定义。
    // 如果需要，您可以添加对 TIM4_CH1/CH2 和 TIM3_CH1/CH4 的初始化，
    // 并在 motor_set_speed 函数中添加 case 0 和 case 3 的处理。
    // 例如：
    // HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_1); // 为 Motor 0 预留
    // HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_2); // 为 Motor 0 预留
    // HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1); // 为 Motor 3 预留
    // HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_4); // 为 Motor 3 预留
}

/**
 * @brief 设置电机速度和方向
 * @param motor_number: 电机编号 (1, 2)
 * @param speed: 速度 (-1000 到 1000)，正值为一个方向，负值为反方向
 */
void motor_set_speed(uint8_t motor_number, int16_t speed)
{
    // 限幅处理
    if(speed > PWM_MAX) speed = PWM_MAX;
    else if(speed < PWM_MIN) speed = PWM_MIN;

    if(speed >= 0)
    {
        switch(motor_number)
        {
            case 1:
                // Motor 1: 正转，CH3 输出高电平，CH4 输出可变占空比 (速度)
                // 实际上是 CH3 输出 100% 占空比，CH4 输出 (100%-speed%) 占空比
                TIM4->CCR3 = PWM_MAX;         
                TIM4->CCR4 = (uint32_t)(PWM_MAX - speed); 
                break;
            case 2:
                // Motor 2: 正转，CH2 输出高电平，CH3 输出可变占空比 (速度)
                TIM3->CCR2 = PWM_MAX;         
                TIM3->CCR3 = (uint32_t)(PWM_MAX - speed); 
                break;
            // case 0: // 如需添加 Motor 0 的支持
            //     TIM4->CCR1 = PWM_MAX;
            //     TIM4->CCR2 = (uint32_t)(PWM_MAX - speed);
            //     break;
            // case 3: // 如需添加 Motor 3 的支持
            //     TIM3->CCR3 = PWM_MAX;
            //     TIM3->CCR4 = (uint32_t)(PWM_MAX - speed);
            //     break;
        }
    }
    else // speed < 0
    {
        switch(motor_number)
        {
            case 1:
                // Motor 1: 反转，CH3 输出可变占空比 (速度)，CH4 输出高电平
                // 实际上是 CH3 输出 (100%+speed%) 占空比 (因为 speed 是负数), CH4 输出 100%
                TIM4->CCR3 = (uint32_t)(PWM_MAX + speed); // speed 是负数，所以是减法
                TIM4->CCR4 = PWM_MAX;                    
                break;
            case 2:
                // Motor 2: 反转，CH2 输出可变占空比 (速度)，CH3 输出高电平
                TIM3->CCR2 = (uint32_t)(PWM_MAX + speed); // speed 是负数，所以是减法
                TIM3->CCR3 = PWM_MAX;                    
                break;
            // case 0: // 如需添加 Motor 0 的支持
            //     TIM4->CCR1 = (uint32_t)(PWM_MAX + speed);
            //     TIM4->CCR2 = PWM_MAX;
            //     break;
            // case 3: // 如需添加 Motor 3 的支持
            //     TIM3->CCR3 = (uint32_t)(PWM_MAX + speed);
            //     TIM3->CCR4 = PWM_MAX;
            //     break;
        }
    }
}

/**
 * @brief 同时设置所有电机的速度 (使用新接口)
 */
void allmotor(int speed_0, int speed_1, int speed_2, int speed_3)
{
    // 根据您的新函数定义，motor_number 从 1 开始
    // 如果您希望 allmotor 也能控制 motor_number 为 0 的电机，
    // 需要在 motor_set_speed 中添加 case 0 的处理。
    motor_set_speed(1, speed_1);
    motor_set_speed(2, speed_2);
    // motor_set_speed(0, speed_0); // 需要先在函数内实现 case 0
    // motor_set_speed(3, speed_3); // 需要先在函数内实现 case 3
}

/**
 * @brief 速度规划函数 - 实现加速-匀速-减速曲线
 * @param elapsed 当前已用时间（time单位）
 * @param total_duration 总时间（time单位）
 * @param max_speed 最大速度
 * @param accel_time 加速时间（time单位）
 * @param decel_time 减速时间（time单位）
 * @return 当前时刻的目标速度
 */
float trapezoidal_speed_profile(int32_t elapsed, int32_t total_duration, 
                               float max_speed, int32_t accel_time, int32_t decel_time)
{
    if (elapsed < 0) return 0.0f;
    
    if (elapsed < accel_time) {
        // 加速阶段
        return (float)elapsed / accel_time * max_speed;
    }
    else if (elapsed <= total_duration - decel_time) {
        // 匀速阶段
        return max_speed;
    }
    else if (elapsed <= total_duration) {
        // 减速阶段
        int32_t decel_elapsed = elapsed - (total_duration - decel_time);
        return max_speed * (1.0f - (float)decel_elapsed / decel_time);
    }
    else {
        // 超时后停止
        return 0.0f;
    }
}




