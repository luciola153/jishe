#ifndef __PRESSADC_H
#define __PRESSADC_H

static long map(long x, long in_min, long in_max, long out_min, long out_max);
float read_voltage(void);
float read_pressure_sensor(void);
float get_last_pressure_value(void);


#endif

