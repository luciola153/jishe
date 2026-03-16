#ifndef NORMAL_MOTOR_H
#define NORMAL_MOTOR_H 

#include <stdint.h>

void normal_motor_init(void);
void motor_set_speed(uint8_t motor_number, int16_t speed);
void allmotor(int speed_0, int speed_1, int speed_2, int speed_3);
float trapezoidal_speed_profile(int32_t elapsed, int32_t total_duration, 
                               float max_speed, int32_t accel_time, int32_t decel_time);

#endif


