#include "PID.h"

// 循迹 PD 参数 (默认值，可在 main 中被初始化覆盖)
float Kp_Track = 0.8f;  // 比例系数 (控制转向力度)
float Kd_Track = 0.5f;  // 微分系数 (控制阻尼，防止画龙)

int Err_Track = 0;      // 当前误差
int LastErr_Track = 0;  // 上一次误差
int Output_Track = 0;   // PD计算出的最终转向PWM输出
int max_out = 70;       // 输出限幅最大值 (防止一侧轮子反转太猛)

/**
  * @brief  初始化循迹PD参数
  */
void Pid_Track_Init(float kp, float kd)
{
    Kp_Track = kp;
    Kd_Track = kd;
    Err_Track = 0;
    LastErr_Track = 0;
    Output_Track = 0;
}

/**
  * @brief  循迹 PD 核心计算函数 (无 I 积分)
  * @param  actual_pos: 当前灰度传感器计算出的黑线重心位置
  */
void Pid_Track_Update(int actual_pos)
{
    // 我们的目标是让黑线在正中间，所以 Target = 0
    Err_Track = 0 - actual_pos;
    
    // PD 核心公式：比例项 + 微分项
    // 微分项 (Err_Track - LastErr_Track) 用于预测偏差趋势，起阻尼防抖作用
    Output_Track = (int)((Kp_Track * Err_Track) + (Kd_Track * (Err_Track - LastErr_Track)));
    
    // 更新上一次偏差
    LastErr_Track = Err_Track;
    
    // 输出限幅保护
    if (Output_Track > max_out) Output_Track = max_out;
    if (Output_Track < -max_out) Output_Track = -max_out;
}