#include "SERVO.h"

uint32_t ori_count_compare_value = 32000;
uint32_t max_angle0 = 180;
uint32_t max_angle1 = 360;



/**
  * @brief  设置输出PWM波
  *         50hz
  *         0.5-2.5ms对应其量程
  *         angle = (pulse_ms - 0.5) / (2.5 - 0.5) * max_angle
  */
void set_PWM(float duty, uint32_t channel)
{
    uint32_t count_compare_value =
        (uint32_t)((1.0f - duty) * (float)ori_count_compare_value);

    DL_TimerG_setCaptureCompareValue(PWM_SERVO_INST, count_compare_value, channel);
}


/**
  * @brief  将角度转换为PWM
  */

void set_angle(uint32_t angle, uint32_t motor_num)
{
    uint32_t max_angle;
    uint32_t channel;

    if (motor_num == 0) {
        max_angle = max_angle0;
        channel = DL_TIMER_CC_0_INDEX;
    } else if (motor_num == 1) {
        max_angle = max_angle1;
        channel = DL_TIMER_CC_1_INDEX;
    } else {
        return;
    }

    if (angle > max_angle) {
        angle = max_angle;
    }

    float percent = (float)angle / (float)max_angle;
    float pulse_ms = 0.5f + 2.0f * percent;
    float duty = pulse_ms / 20.0f;

    set_PWM(duty, channel);
}



