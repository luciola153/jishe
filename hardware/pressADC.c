#include "pressADC.h"
#include "system.h"

#define PRESS_MIN 50
#define PRESS_MAX 1000

//以下2个参数根据获取方法：
//理论上：
// 1.薄膜压力传感器不是精准的压力测试传感器，只适合粗略测量压力用，不能当压力计精确测量。
// 2. AO引脚输出的电压有效范围是0.1v到3.3v，而实际根据不同传感器范围会在这个范围内，并不一定是最大值3.3v，也可能低于3.3v，要实际万用表测量，
// 	例程只是给出理论值，想要精确请自行万用表测量然后修正以下2个AO引脚电压输出的最大和最小值
//调节方法：
//薄膜压力传感器的AO引脚输出的增益范围是通过板载AO_RES电位器调节实现的，
//想要稍微精准点，需要自己给定具体已知力，然后调节AO_RES电位器到串口输出重量正好是自己给定力就可以了

#define VOLTAGE_MIN 150
#define VOLTAGE_MAX 3300


/**
 * 内部映射函数 - 将输入值从一个范围映射到另一个范围
 * @param x 输入值
 * @param in_min 输入范围最小值
 * @param in_max 输入范围最大值
 * @param out_min 输出范围最小值
 * @param out_max 输出范围最大值
 * @return 映射后的值
 */
static long map(long x, long in_min, long in_max, long out_min, long out_max)
{
    return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}

/**
 * 读取PA5引脚的电压值 - 直接返回电压值，不做压力转换
 * @return 电压值（单位：毫伏）
 */
float read_voltage(void)
{
    static float last_voltage = 0.0f;  // 静态变量，存储上次电压值
    uint8_t i = 0;
    uint32_t total_adc = 0;
    
    // 对PA5进行多次采样以提高精度
    for(i = 0; i < 200; i++)
    {
        HAL_ADC_Start(&hadc1);  // 启动ADC1转换（PA5连接到ADC1_IN5）
        
        if(HAL_ADC_PollForConversion(&hadc1, HAL_MAX_DELAY) == HAL_OK)  // 等待转换完成
        {
            total_adc += HAL_ADC_GetValue(&hadc1);  // 获取ADC值并累加
        }
        
        HAL_ADC_Stop(&hadc1);  // 停止ADC1转换
        HAL_Delay(1);  // 短暂延时，避免连续转换过快
    }
    
    // 计算平均ADC值
    uint32_t avg_adc = total_adc / 200;
    
    // 将ADC值转换为电压值(mV)
    float voltage = (avg_adc * 3300.0f) / 4095.0f;
    
    last_voltage = voltage;
    
    return last_voltage;
}

/**
 * 读取压力传感器值 - 使用PA5(ADC1_IN5)引脚连接压力传感器AO输出
 * @return 压力值（单位：克）
 */
float read_pressure_sensor(void)
{
    static float last_pressure = 0.0f;  // 静态变量，存储上次压力值
    uint8_t i = 0;
    uint32_t total_adc = 0;
    
    // 对PA5上的压力传感器进行多次采样以提高精度
    for(i = 0; i < 200; i++)
    {
        HAL_ADC_Start(&hadc1);  // 启动ADC1转换（PA5连接到ADC1_IN5）
        
        if(HAL_ADC_PollForConversion(&hadc1, HAL_MAX_DELAY) == HAL_OK)  // 等待转换完成
        {
            total_adc += HAL_ADC_GetValue(&hadc1);  // 获取ADC值并累加
        }
        
        HAL_ADC_Stop(&hadc1);  // 停止ADC1转换
        HAL_Delay(1);  // 短暂延时，避免连续转换过快
    }
    
    // 计算平均ADC值
    uint32_t avg_adc = total_adc / 200;
    
    // 将ADC值转换为电压值(mV)
    int voltage_ao = (int)((avg_adc * 3300.0f) / 4095.0f);
    
    // 根据电压值计算压力值
    long pressure_value = 0;
    if(voltage_ao < VOLTAGE_MIN)
    {
        pressure_value = 0;
    }
    else if(voltage_ao > VOLTAGE_MAX)
    {
        pressure_value = PRESS_MAX;
    }
    else
    {
        // 使用map函数将电压值映射到压力范围
        pressure_value = map(voltage_ao, VOLTAGE_MIN, VOLTAGE_MAX, PRESS_MIN, PRESS_MAX);
    }
    
    last_pressure = (float)pressure_value;
    
    return last_pressure;
}


/**
 * 获取上次采样的压力值
 * @return 上次计算得到的压力值（单位：克）
 */
float get_last_pressure_value(void)
{
    static float last_pressure = 0.0f;
    return last_pressure;
}






