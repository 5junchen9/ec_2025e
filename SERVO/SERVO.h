#ifndef __SERVO_H
#define __SERVO_H


#include "ti_msp_dl_config.h"

extern uint32_t ori_count_compare_value;
extern uint32_t max_angle0;
extern uint32_t max_angle1;

void set_PWM(float duty, uint32_t channel);
void set_angle(uint32_t angle, uint32_t motor_num);

#endif