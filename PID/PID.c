#include "PID.h"

// 循迹 PID 参数 (默认值，可在 main 中被初始化覆盖)
float Kp_dx = 0.8f;  // 比例系数 (控制转向力度)
float Ki_dx = 1.0f;  // 积分系数
float Kd_dx = 0.5f;  // 微分系数 (控制阻尼，防止画龙)

float Kp_dy = 0.8f;  // 比例系数 (控制转向力度)
float Ki_dy = 1.0f;  // 积分系数
float Kd_dy = 0.5f;  // 微分系数 (控制阻尼，防止画龙)


static float Last_dx = 0.0f;  // 上一次误差
static float Last_dy = 0.0f;  // 上一次误差
float Output_dx = 0.0f;   // PID计算出的最终dx转向PWM输出
float Output_dy = 0.0f;   // 
static float integer_dx = 0.0f;
static float integer_dy = 0.0f;

/**
  * @brief  初始化循迹PID参数
  *         输入Kp，Ki，Kd，输出为空
  */
void Pid_Servo_Init(
    float kp_dx,
    float ki_dx,
    float kd_dx,
    float kp_dy,
    float ki_dy,
    float kd_dy
)
{
    Kp_dx = kp_dx;
    Ki_dx = ki_dx;
    Kd_dx = kd_dx;

    Kp_dy = kp_dy;
    Ki_dy = ki_dy;
    Kd_dy = kd_dy;

    Pid_Servo_Reset();
}

/**
 * @brief 清除 PID 状态
 */
void Pid_Servo_Reset(void)
{
    Last_dx = 0;
    Last_dy = 0;

    integer_dx = 0;
    integer_dy = 0;

    Output_dx = 0;
    Output_dy = 0;
}

/**
  * @brief  循迹 PID 核心计算函数 
  * @param  dx
  * @param  dy
  */
void Pid_Servo_Update(int16_t dx,int16_t dy)
{
    // 我们的目标是让黑线在正中间，所以 Target = 0
    // PID 核心公式：比例项 + 微分项
    // 微分项 (Err_Track - LastErr_Track) 用于预测偏差趋势，起阻尼防抖作用
    integer_dx = integer_dx + (float)dx;
    integer_dy = integer_dy + (float)dy;
    Output_dx = (float)( Kp_dx * dx + Ki_dx * integer_dx + Kd_dx * (dx - Last_dx ));
    Output_dy = (float)( Kp_dy * dy + Ki_dy * integer_dy + Kd_dx * (dy - Last_dy ));

    // 更新上一次偏差
    Last_dx = dx ;
    Last_dy = dy ;

}
