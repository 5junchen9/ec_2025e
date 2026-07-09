#ifndef __PID_H
#define __PID_H

#include "ti_msp_dl_config.h"

// PID 开放给外部调节的参数
extern float Kp_Track;
extern float Kd_Track;
extern int Output_Track;

// 函数声明
void Pid_Track_Init(float kp, float kd);
void Pid_Track_Update(int actual_pos);

#endif