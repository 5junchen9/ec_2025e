#ifndef __PID_H
#define __PID_H

#include "ti_msp_dl_config.h"

// PID 开放给外部调节的参数
extern float Kp_dx ;  // 比例系数 (控制转向力度)
extern float Ki_dx ;  // 积分系数
extern float Kd_dx ;  // 微分系数 (控制阻尼，防止画龙)
extern float Kp_dy ;  // 比例系数 (控制转向力度)
extern float Ki_dy ;  // 积分系数
extern float Kd_dy ;  // 微分系数 (控制阻尼，防止画龙)

/*
 * 增量式 PID 输出。
 * 表示本次需要改变的舵机角度，而不是最终绝对角度。
 */
extern float Output_dx;
extern float Output_dy;
// 函数声明
void Pid_Servo_Init(
    float kp_dx,
    float ki_dx,
    float kd_dx,
    float kp_dy,
    float ki_dy,
    float kd_dy
);
void Pid_Servo_Reset(void);
void Pid_Servo_Update(int16_t dx,int16_t dy);

#endif