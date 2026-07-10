/*
 * Copyright (c) 2021, Texas Instruments Incorporated
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 * *  Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 *
 * *  Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * *  Neither the name of Texas Instruments Incorporated nor the names of
 *    its contributors may be used to endorse or promote products derived
 *    from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
 * THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR
 * CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 * PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS;
 * OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
 * WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR
 * OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE,
 * EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

// #include "ti_msp_dl_config.h"

// #define MOTOR_PWM_PERIOD       (1000U)
// #define MOTOR_TEST_DUTY        (20U)
// #define MOTOR_TEST_TIME_CYCLES (CPUCLK_FREQ * 3U)
// #define MOTOR_STOP_TIME_CYCLES (CPUCLK_FREQ * 1U)

// /* 左轮 Motor A 引脚定义 */
// #define MOTOR_AIN1_IOMUX       (IOMUX_PINCM1) /* PA0 */
// #define MOTOR_AIN2_IOMUX       (IOMUX_PINCM2) /* PA1 */
// #define MOTOR_AIN_PORT         (GPIOA)
// #define MOTOR_AIN1_PIN         (DL_GPIO_PIN_0)
// #define MOTOR_AIN2_PIN         (DL_GPIO_PIN_1)

// /* 右轮 Motor B 引脚定义 (PB10, PB11) */
// #define MOTOR_BIN1_IOMUX       (IOMUX_PINCM27) /* PB10 */
// #define MOTOR_BIN2_IOMUX       (IOMUX_PINCM28) /* PB11 */
// #define MOTOR_BIN_PORT         (GPIOB)
// #define MOTOR_BIN1_PIN         (DL_GPIO_PIN_10)
// #define MOTOR_BIN2_PIN         (DL_GPIO_PIN_11)

// static void motor_gpio_init(void)
// {
//     // 初始化 Motor A GPIO
//     DL_GPIO_initDigitalOutput(MOTOR_AIN1_IOMUX);
//     DL_GPIO_initDigitalOutput(MOTOR_AIN2_IOMUX);
//     DL_GPIO_clearPins(MOTOR_AIN_PORT, MOTOR_AIN1_PIN | MOTOR_AIN2_PIN);
//     DL_GPIO_enableOutput(MOTOR_AIN_PORT, MOTOR_AIN1_PIN | MOTOR_AIN2_PIN);

//     // 初始化 Motor B GPIO
//     DL_GPIO_initDigitalOutput(MOTOR_BIN1_IOMUX);
//     DL_GPIO_initDigitalOutput(MOTOR_BIN2_IOMUX);
//     DL_GPIO_clearPins(MOTOR_BIN_PORT, MOTOR_BIN1_PIN | MOTOR_BIN2_PIN);
//     DL_GPIO_enableOutput(MOTOR_BIN_PORT, MOTOR_BIN1_PIN | MOTOR_BIN2_PIN);
// }

// static void motor_set_dutyR(uint32_t dutyPercent)
// {
//     if (dutyPercent > 100U) {
//         dutyPercent = 100U;
//     }
    
//     uint32_t compareValue = MOTOR_PWM_PERIOD - ((MOTOR_PWM_PERIOD * dutyPercent) / 100U);

//     // 设置 Motor A PWM (通道 0)
//     DL_TimerG_setCaptureCompareValue(PWM_MOTOR_INST, compareValue, DL_TIMER_CC_0_INDEX);
// }

// static void motor_set_dutyL(uint32_t dutyPercent)
// {
//     if (dutyPercent > 100U) {
//         dutyPercent = 100U;
//     }
    
//     uint32_t compareValue = MOTOR_PWM_PERIOD - ((MOTOR_PWM_PERIOD * dutyPercent) / 100U);

//     // 设置 Motor B PWM (通道 1) 
//     DL_TimerG_setCaptureCompareValue(PWM_MOTOR_INST, compareValue, DL_TIMER_CC_1_INDEX);
// }

// static void motor_stop(void)
// {
//     motor_set_dutyR(0U);
//     motor_set_dutyL(0U);
//     // 停止 A 轮
//     DL_GPIO_clearPins(MOTOR_AIN_PORT, MOTOR_AIN1_PIN | MOTOR_AIN2_PIN);
//     // 停止 B 轮
//     DL_GPIO_clearPins(MOTOR_BIN_PORT, MOTOR_BIN1_PIN | MOTOR_BIN2_PIN);
// }

// static void motor_forward(uint32_t dutyPercent)
// {
//     // A 轮正转
//     DL_GPIO_setPins(MOTOR_AIN_PORT, MOTOR_AIN1_PIN);
//     DL_GPIO_clearPins(MOTOR_AIN_PORT, MOTOR_AIN2_PIN);
    
//     // B 轮正转
//     DL_GPIO_setPins(MOTOR_BIN_PORT, MOTOR_BIN1_PIN);
//     DL_GPIO_clearPins(MOTOR_BIN_PORT, MOTOR_BIN2_PIN);

//     motor_set_dutyR(dutyPercent);
//     motor_set_dutyL(dutyPercent);
// }

// static void motor_reverse(uint32_t dutyPercent)
// {
//     // A 轮反转
//     DL_GPIO_clearPins(MOTOR_AIN_PORT, MOTOR_AIN1_PIN);
//     DL_GPIO_setPins(MOTOR_AIN_PORT, MOTOR_AIN2_PIN);
    
//     // B 轮反转
//     DL_GPIO_clearPins(MOTOR_BIN_PORT, MOTOR_BIN1_PIN);
//     DL_GPIO_setPins(MOTOR_BIN_PORT, MOTOR_BIN2_PIN);

//     motor_set_dutyR(dutyPercent);
//     motor_set_dutyL(dutyPercent);
// }

// static void motor_TurnRight(uint32_t dutyPercent)
// {
//     // A 轮反转
//     DL_GPIO_clearPins(MOTOR_AIN_PORT, MOTOR_AIN1_PIN);
//     DL_GPIO_setPins(MOTOR_AIN_PORT, MOTOR_AIN2_PIN);
    
//     // B 轮反转
//     DL_GPIO_clearPins(MOTOR_BIN_PORT, MOTOR_BIN1_PIN);
//     DL_GPIO_setPins(MOTOR_BIN_PORT, MOTOR_BIN2_PIN);

//     motor_set_dutyR(0U);
//     motor_set_dutyL(dutyPercent);
// }

// static void motor_TurnLeft(uint32_t dutyPercent)
// {
//     // A 轮反转
//     DL_GPIO_clearPins(MOTOR_AIN_PORT, MOTOR_AIN1_PIN);
//     DL_GPIO_setPins(MOTOR_AIN_PORT, MOTOR_AIN2_PIN);
    
//     // B 轮反转
//     DL_GPIO_clearPins(MOTOR_BIN_PORT, MOTOR_BIN1_PIN);
//     DL_GPIO_setPins(MOTOR_BIN_PORT, MOTOR_BIN2_PIN);

//     motor_set_dutyR(dutyPercent);
//     motor_set_dutyL(0U);
// }

// int main(void)
// {
//     SYSCFG_DL_init();
//     motor_gpio_init();

//     DL_TimerG_setLoadValue(PWM_MOTOR_INST, MOTOR_PWM_PERIOD);
//     motor_stop();
//     DL_TimerG_startCounter(PWM_MOTOR_INST);

//     while (1) {
//         motor_forward(MOTOR_TEST_DUTY);
//         DL_Common_delayCycles(MOTOR_TEST_TIME_CYCLES);

//         motor_stop();
//         DL_Common_delayCycles(MOTOR_STOP_TIME_CYCLES);

//         motor_reverse(MOTOR_TEST_DUTY);
//         DL_Common_delayCycles(MOTOR_TEST_TIME_CYCLES);

//         motor_stop();
//         DL_Common_delayCycles(MOTOR_STOP_TIME_CYCLES);

//         motor_TurnLeft(MOTOR_TEST_DUTY);
//         DL_Common_delayCycles(MOTOR_STOP_TIME_CYCLES);

//         motor_TurnRight(MOTOR_TEST_DUTY);
//         DL_Common_delayCycles(MOTOR_STOP_TIME_CYCLES);
//     }
// }

//不停止
#include "ti_msp_dl_config.h"

/* ================= 宏定义区 ================= */
#define MOTOR_PWM_PERIOD       (1000U)
#define BASE_SPEED             (30)  // 小车直线行驶的基础占空比 (0-100)
#define TURN_SPEED             (30)  // 丢线原地旋转时的速度

// /* 右轮 Motor A 引脚定义 (参考之前的配置) */
#define MOTOR_AIN_PORT         (GPIOA)
// #define MOTOR_AIN1_PIN         (DL_GPIO_PIN_0)
// #define MOTOR_AIN2_PIN         (DL_GPIO_PIN_1)

// /* 左轮 Motor B 引脚定义 (参考之前的配置) */
#define MOTOR_BIN_PORT         (GPIOB)
// #define MOTOR_BIN1_PIN         (DL_GPIO_PIN_11)
// #define MOTOR_BIN2_PIN         (DL_GPIO_PIN_10)
                                                                                                      
#define MOTOR_AIN1_PIN         GPIO_MOTOR_AIN1_PIN                                                                                                                                                              
#define MOTOR_AIN2_PIN         GPIO_MOTOR_AIN2_PIN
#define MOTOR_BIN1_PIN         GPIO_MOTOR_BIN1_PIN                                                                                                                                                              
#define MOTOR_BIN2_PIN         GPIO_MOTOR_BIN2_PIN

// /* * 灰度传感器引脚宏定义 (请确保与SysConfig生成的ti_msp_dl_config.h一致)
//  * 这里假设您在SysConfig中建立了一个名为 GPIO_TRACK 的组
//  */
#define GPIO_TRACK_PORT       (GPIOA)  // 根据实际生成修改

/* ================= 全局变量区 ================= */
// 记录上一次检测到黑线的位置 (负数偏左，正数偏右，0为居中)
static int last_line_pos = 0; 
volatile int now_pos=0;
/* ===== 灰度传感器调试变量，给 Watch 看 ===== */
volatile uint8_t g_track_x1_level = 0;
volatile uint8_t g_track_x2_level = 0;
volatile uint8_t g_track_x3_level = 0;
volatile uint8_t g_track_x4_level = 0;
volatile uint8_t g_track_x5_level = 0;
volatile uint8_t g_track_x6_level = 0;
volatile uint8_t g_track_x7_level = 0;
volatile uint8_t g_track_x8_level = 0;
volatile int is_line_detected = 0;
volatile int active_count=0;
/* ================= 电机底层驱动 ================= */
static void motor_gpio_init(void)
{
    // A轮初始化
    DL_GPIO_clearPins(MOTOR_AIN_PORT, MOTOR_AIN1_PIN | MOTOR_AIN2_PIN);
    DL_GPIO_enableOutput(MOTOR_AIN_PORT, MOTOR_AIN1_PIN | MOTOR_AIN2_PIN);
    // B轮初始化
    DL_GPIO_clearPins(MOTOR_BIN_PORT, MOTOR_BIN1_PIN | MOTOR_BIN2_PIN);
    DL_GPIO_enableOutput(MOTOR_BIN_PORT, MOTOR_BIN1_PIN | MOTOR_BIN2_PIN);
}

/**
 * @brief 差速控制核心函数
 * @param left_speed 左轮速度 (-100 到 100，正数前进，负数后退)
 * @param right_speed 右轮速度 (-100 到 100，正数前进，负数后退)
 */
static void motor_drive(int left_speed, int right_speed)
{
    // 限制速度范围
    if(left_speed > 100) left_speed = 100;
    if(left_speed < -100) left_speed = -100;
    if(right_speed > 100) right_speed = 100;
    if(right_speed < -100) right_speed = -100;

    // --- 控制左轮 (Motor A) ---
    if (left_speed > 0) {
        DL_GPIO_setPins(MOTOR_AIN_PORT, MOTOR_AIN2_PIN);
        DL_GPIO_clearPins(MOTOR_AIN_PORT, MOTOR_AIN1_PIN);
    } else if (left_speed < 0) {
        DL_GPIO_clearPins(MOTOR_AIN_PORT, MOTOR_AIN2_PIN);
        DL_GPIO_setPins(MOTOR_AIN_PORT, MOTOR_AIN1_PIN);
        left_speed = -left_speed; // 转为正数用于PWM
    } else {
        DL_GPIO_clearPins(MOTOR_AIN_PORT, MOTOR_AIN1_PIN | MOTOR_AIN2_PIN);
    }
    uint32_t cmpA = MOTOR_PWM_PERIOD - ((MOTOR_PWM_PERIOD * left_speed) / 100U);
    DL_TimerG_setCaptureCompareValue(PWM_MOTOR_INST, cmpA, DL_TIMER_CC_0_INDEX);

    // --- 控制右轮 (Motor B) ---
    if (right_speed > 0) {
        DL_GPIO_setPins(MOTOR_BIN_PORT, MOTOR_BIN2_PIN);
        DL_GPIO_clearPins(MOTOR_BIN_PORT, MOTOR_BIN1_PIN);
    } else if (right_speed < 0) {
        DL_GPIO_clearPins(MOTOR_BIN_PORT, MOTOR_BIN2_PIN);
        DL_GPIO_setPins(MOTOR_BIN_PORT, MOTOR_BIN1_PIN);
        right_speed = -right_speed;
    } else {
        DL_GPIO_clearPins(MOTOR_BIN_PORT, MOTOR_BIN1_PIN | MOTOR_BIN2_PIN);
    }
    uint32_t cmpB = MOTOR_PWM_PERIOD - ((MOTOR_PWM_PERIOD * right_speed) / 100U);
    DL_TimerG_setCaptureCompareValue(PWM_MOTOR_INST, cmpB, DL_TIMER_CC_1_INDEX);
}

/* ================= 灰度传感器读取与循迹逻辑 ================= */

/**
 * @brief 读取8路灰度值，并拼接成一个字节
 * 假设：黑线输出 0，白地输出 1
 */
static uint8_t read_track_sensor(void)
{
    uint8_t sensor_val = 00000000;
    g_track_x1_level = (DL_GPIO_readPins(GPIO_TRACK_PORT, GPIO_TRACK_X1_PIN) ? 1 : 0);
    g_track_x2_level = (DL_GPIO_readPins(GPIO_TRACK_PORT, GPIO_TRACK_X2_PIN) ? 1 : 0);
    g_track_x3_level = (DL_GPIO_readPins(GPIOB, GPIO_TRACK_X3_PIN) ? 1 : 0);
    g_track_x4_level = (DL_GPIO_readPins(GPIOB, GPIO_TRACK_X4_PIN) ? 1 : 0);
    g_track_x5_level = (DL_GPIO_readPins(GPIO_TRACK_PORT, GPIO_TRACK_X5_PIN) ? 1 : 0);
    g_track_x6_level = (DL_GPIO_readPins(GPIO_TRACK_PORT, GPIO_TRACK_X6_PIN) ? 1 : 0);
    g_track_x7_level = (DL_GPIO_readPins(GPIOB, GPIO_TRACK_X7_PIN) ? 1 : 0);
    g_track_x8_level = (DL_GPIO_readPins(GPIO_TRACK_PORT, GPIO_TRACK_X8_PIN) ? 1 : 0);

    // 按位读取 X1 到 X8。请确保这里的宏与您 SysConfig 中的命名一致
    //独热码 |
    if (!DL_GPIO_readPins(GPIO_TRACK_PORT, GPIO_TRACK_X1_PIN)) sensor_val |= (1 << 7); // 最左，1000 0000 | 原来的值
    if (!DL_GPIO_readPins(GPIO_TRACK_PORT, GPIO_TRACK_X2_PIN)) sensor_val |= (1 << 6); // 0100 0000
    if (!DL_GPIO_readPins(GPIOB, GPIO_TRACK_X3_PIN)) sensor_val |= (1 << 5); // 0010 0000
    if (!DL_GPIO_readPins(GPIOB, GPIO_TRACK_X4_PIN)) sensor_val |= (1 << 4); // 0001 0000
    if (!DL_GPIO_readPins(GPIO_TRACK_PORT, GPIO_TRACK_X5_PIN)) sensor_val |= (1 << 3); // 0000 1000
    if (!DL_GPIO_readPins(GPIO_TRACK_PORT, GPIO_TRACK_X6_PIN)) sensor_val |= (1 << 2); // 0000 0100
    if (!DL_GPIO_readPins(GPIOB, GPIO_TRACK_X7_PIN)) sensor_val |= (1 << 1); // 0000 0010
    if (!DL_GPIO_readPins(GPIO_TRACK_PORT, GPIO_TRACK_X8_PIN)) sensor_val |= (1 << 0); // 最右, 0000 0001

    return sensor_val;
}
static void track_gpio_init(void)                                                                                                                           
{                                                                                                                                                           
      DL_GPIO_initDigitalInput(GPIO_TRACK_X1_IOMUX);                                                                                                          
      DL_GPIO_initDigitalInput(GPIO_TRACK_X2_IOMUX);                                                                                                          
      DL_GPIO_initDigitalInput(GPIO_TRACK_X3_IOMUX);                                                                                                          
      DL_GPIO_initDigitalInput(GPIO_TRACK_X4_IOMUX);                                                                                                          
      DL_GPIO_initDigitalInput(GPIO_TRACK_X5_IOMUX);                                                                                                          
      DL_GPIO_initDigitalInput(GPIO_TRACK_X6_IOMUX);                                                                                                          
      DL_GPIO_initDigitalInput(GPIO_TRACK_X7_IOMUX);                                                                                                          
      DL_GPIO_initDigitalInput(GPIO_TRACK_X8_IOMUX);                                                                                                          
  }

/**
 * @brief 核心循迹任务 (需要在 while(1) 中高频调用)
 */

static void tracking_task(void)
{
    uint8_t sensor = read_track_sensor();
    
    // 给 8 个探头分配位置权重 (负数代表偏左，正数代表偏右)
    static const int weights[8] = {-40, -30, -20, -10, 10, 20, 30, 40}; 
    
    int sum_pos = 0;       
    active_count = 0;  
    int current_pos = 0;   
    // int is_line_detected = 0;

    // 1. 遍历 8 个位，计算加权平均值
    for (int i = 0; i < 8; i++) {
        if (sensor & (1 << (7 - i))) {
            sum_pos += weights[i];
            active_count++;
        }
    }

    // 2. 根据亮灯数量判断状态
    if (active_count > 0) {
        is_line_detected = 1;
        current_pos = sum_pos / active_count; 
        now_pos=current_pos;
    } else {
        is_line_detected = 0; 
        DL_GPIO_setPins(GPIO_LED_PORT, GPIO_LED_LED_PIN); 
    }

    // 3. 更新历史记录 
    if (is_line_detected) {
        last_line_pos = current_pos;
    }
    // 4. 执行电机动作xc
    if (is_line_detected) {
        // --- 正常循迹 (在黑线上) ---
        int turn_error = (current_pos * 8) / 15; // 转向灵敏度系数，可微调
        
        int left_pwm  = BASE_SPEED + turn_error; 
        int right_pwm = BASE_SPEED - turn_error;

        motor_drive(left_pwm, right_pwm);
    } else {
        // 如果刚刚丢线前，车体偏右（黑线在左，负数），则往左找线
        if (last_line_pos < 0) {
            while(!is_line_detected)
            {
                motor_drive(0, TURN_SPEED);
                    for (int i = 0; i < 8; i++) {
                        if (read_track_sensor() & (1 << (7 - i))) {
                            is_line_detected=1;
                            break;
                        }
                    }
            }

            }
        // 如果刚刚丢线前，车体偏左（黑线在右，正数），则往右找线
        else{
            while(!is_line_detected)
            {
                motor_drive(TURN_SPEED, 0);
                    for (int i = 0; i < 8; i++) {
                        if (read_track_sensor() & (1 << (7 - i))) {
                            is_line_detected=1;
                            break;
                        }
                    }
            }
            }
        }
}
//
/* ================= 主函数 ================= */
int main(void)
{
    SYSCFG_DL_init();
    motor_gpio_init();
    track_gpio_init();
    // 启动PWM定时器
    DL_TimerG_setLoadValue(PWM_MOTOR_INST, MOTOR_PWM_PERIOD);
    motor_drive(0, 0); // 初始停止
    DL_TimerG_startCounter(PWM_MOTOR_INST);

    // 可选：等待发车指令 (比如按键按下)，此处直接延时后启动
    // DL_Common_delayCycles(CPUCLK_FREQ * 1); 
    while(DL_GPIO_readPins(GPIO_BUTTON_PORT,GPIO_BUTTON_PIN_S2_PIN));

    while (1) {
        // 主循环中不断执行循迹逻辑
        tracking_task();
        
        // 适当的小延时，防止防抖不足或系统过载 (约1ms)
        DL_Common_delayCycles(CPUCLK_FREQ / 1000); 
    }
}

// //设置圈数
// #include "ti_msp_dl_config.h"
// #include <stdlib.h>

// /* ================= 宏定义区 ================= */
// #define MOTOR_PWM_PERIOD       (1000U)
// #define BASE_SPEED             (30)  // 小车直线行驶的基础占空比 (0-100)
// #define TURN_SPEED             (10)  // 丢线原地旋转时的速度

// /* 左轮 Motor A 引脚定义 (参考之前的配置) */
// #define MOTOR_AIN_PORT         (GPIOA)
// #define MOTOR_AIN1_PIN         (DL_GPIO_PIN_0)
// #define MOTOR_AIN2_PIN         (DL_GPIO_PIN_1)

// /* 右轮 Motor B 引脚定义 (参考之前的配置) */
// #define MOTOR_BIN_PORT         (GPIOB)
// #define MOTOR_BIN1_PIN         (DL_GPIO_PIN_11)
// #define MOTOR_BIN2_PIN         (DL_GPIO_PIN_10)

// /* * 灰度传感器引脚宏定义 (请确保与SysConfig生成的ti_msp_dl_config.h一致)
//  * 这里假设您在SysConfig中建立了一个名为 GPIO_TRACK 的组
//  */
// #define GPIO_TRACK_PORT       (GPIOA)  // 根据实际生成修改

// /* ================= 全局变量区 ================= */
// // 记录上一次检测到黑线的位置 (负数偏左，正数偏右，0为居中)
// static int last_line_pos = 0; 
// //记录转弯数
// uint8_t corner_count = 0;    // 记录已经转过的直角弯数量 (0~3)
// uint8_t in_corner_flag = 0;  // 当前是否处于“过弯中”的状态标志
// //设置圈数
// uint8_t current_laps = 0;
// uint8_t target_laps = 4;

// typedef enum {
//     STATE_RUNNING = 0,     // 正常跑圈中
//     STATE_FINISH       // 跑完停车
// } CarState_t;

// // 2. 然后声明全局变量（必须在 typedef 之后）
// CarState_t car_state = STATE_RUNNING; // 初始状态设为设置模式

// /* ================= 电机底层驱动 ================= */
// static void motor_gpio_init(void)
// {
//     // A轮初始化
//     DL_GPIO_clearPins(MOTOR_AIN_PORT, MOTOR_AIN1_PIN | MOTOR_AIN2_PIN);
//     DL_GPIO_enableOutput(MOTOR_AIN_PORT, MOTOR_AIN1_PIN | MOTOR_AIN2_PIN);
//     // B轮初始化
//     DL_GPIO_clearPins(MOTOR_BIN_PORT, MOTOR_BIN1_PIN | MOTOR_BIN2_PIN);
//     DL_GPIO_enableOutput(MOTOR_BIN_PORT, MOTOR_BIN1_PIN | MOTOR_BIN2_PIN);
// }

// /**
//  * @brief 差速控制核心函数
//  * @param left_speed 左轮速度 (-100 到 100，正数前进，负数后退)
//  * @param right_speed 右轮速度 (-100 到 100，正数前进，负数后退)
//  */
// static void motor_drive(int left_speed, int right_speed)
// {
//     // 限制速度范围
//     if(left_speed > 100) left_speed = 100;
//     if(left_speed < -100) left_speed = -100;
//     if(right_speed > 100) right_speed = 100;
//     if(right_speed < -100) right_speed = -100;

//     // --- 控制左轮 (Motor A) ---
//     if (left_speed > 0) {
//         DL_GPIO_setPins(MOTOR_AIN_PORT, MOTOR_AIN1_PIN);
//         DL_GPIO_clearPins(MOTOR_AIN_PORT, MOTOR_AIN2_PIN);
//     } else if (left_speed < 0) {
//         DL_GPIO_clearPins(MOTOR_AIN_PORT, MOTOR_AIN1_PIN);
//         DL_GPIO_setPins(MOTOR_AIN_PORT, MOTOR_AIN2_PIN);
//         left_speed = -left_speed; // 转为正数用于PWM
//     } else {
//         DL_GPIO_clearPins(MOTOR_AIN_PORT, MOTOR_AIN1_PIN | MOTOR_AIN2_PIN);
//     }
//     uint32_t cmpA = MOTOR_PWM_PERIOD - ((MOTOR_PWM_PERIOD * left_speed) / 100U);
//     DL_TimerG_setCaptureCompareValue(PWM_MOTOR_INST, cmpA, DL_TIMER_CC_0_INDEX);

//     // --- 控制右轮 (Motor B) ---
//     if (right_speed > 0) {
//         DL_GPIO_setPins(MOTOR_BIN_PORT, MOTOR_BIN1_PIN);
//         DL_GPIO_clearPins(MOTOR_BIN_PORT, MOTOR_BIN2_PIN);
//     } else if (right_speed < 0) {
//         DL_GPIO_clearPins(MOTOR_BIN_PORT, MOTOR_BIN1_PIN);
//         DL_GPIO_setPins(MOTOR_BIN_PORT, MOTOR_BIN2_PIN);
//         right_speed = -right_speed;
//     } else {
//         DL_GPIO_clearPins(MOTOR_BIN_PORT, MOTOR_BIN1_PIN | MOTOR_BIN2_PIN);
//     }
//     uint32_t cmpB = MOTOR_PWM_PERIOD - ((MOTOR_PWM_PERIOD * right_speed) / 100U);
//     DL_TimerG_setCaptureCompareValue(PWM_MOTOR_INST, cmpB, DL_TIMER_CC_1_INDEX);
// }

// /* ================= 灰度传感器读取与循迹逻辑 ================= */

// /**
//  * @brief 读取8路灰度值，并拼接成一个字节
//  * 假设：黑线输出 1，白地输出 0 (若模块逻辑相反，请在读引脚处取反)
//  */
// static uint8_t read_track_sensor(void)
// {
//     uint8_t sensor_val = 0;
    
//     // 按位读取 X1 到 X8。请确保这里的宏与您 SysConfig 中的命名一致
//     if (DL_GPIO_readPins(GPIO_TRACK_PORT, GPIO_TRACK_X1_PIN)) sensor_val |= (1 << 7); // 最左
//     if (DL_GPIO_readPins(GPIO_TRACK_PORT, GPIO_TRACK_X2_PIN)) sensor_val |= (1 << 6);
//     if (DL_GPIO_readPins(GPIO_TRACK_PORT, GPIO_TRACK_X3_PIN)) sensor_val |= (1 << 5);
//     if (DL_GPIO_readPins(GPIO_TRACK_PORT, GPIO_TRACK_X4_PIN)) sensor_val |= (1 << 4);
//     if (DL_GPIO_readPins(GPIO_TRACK_PORT, GPIO_TRACK_X5_PIN)) sensor_val |= (1 << 3);
//     if (DL_GPIO_readPins(GPIO_TRACK_PORT, GPIO_TRACK_X6_PIN)) sensor_val |= (1 << 2);
//     if (DL_GPIO_readPins(GPIO_TRACK_PORT, GPIO_TRACK_X7_PIN)) sensor_val |= (1 << 1);
//     if (DL_GPIO_readPins(GPIO_TRACK_PORT, GPIO_TRACK_X8_PIN)) sensor_val |= (1 << 0); // 最右

//     return sensor_val;
// }
// static void track_gpio_init(void)                                                                                                                           
// {                                                                                                                                                           
//       DL_GPIO_initDigitalInput(GPIO_TRACK_X1_IOMUX);                                                                                                          
//       DL_GPIO_initDigitalInput(GPIO_TRACK_X2_IOMUX);                                                                                                          
//       DL_GPIO_initDigitalInput(GPIO_TRACK_X3_IOMUX);                                                                                                          
//       DL_GPIO_initDigitalInput(GPIO_TRACK_X4_IOMUX);                                                                                                          
//       DL_GPIO_initDigitalInput(GPIO_TRACK_X5_IOMUX);                                                                                                          
//       DL_GPIO_initDigitalInput(GPIO_TRACK_X6_IOMUX);                                                                                                          
//       DL_GPIO_initDigitalInput(GPIO_TRACK_X7_IOMUX);                                                                                                          
//       DL_GPIO_initDigitalInput(GPIO_TRACK_X8_IOMUX);                                                                                                          
//   }

// /**
//  * @brief 核心循迹任务 (需要在 while(1) 中高频调用)
//  */

// static void tracking_task(void)
// {
//     uint8_t sensor = read_track_sensor();
    
//     // 给 8 个探头分配位置权重 (负数代表偏左，正数代表偏右)
//     static const int weights[8] = {-40, -30, -20, -10, 10, 20, 30, 40}; 
    
//     int sum_pos = 0;       
//     int active_count = 0;  
//     int current_pos = 0;   
//     int is_line_detected = 0;

//     // 1. 遍历 8 个位，计算加权平均值
//     for (int i = 0; i < 8; i++) {
//         if (sensor & (1 << (7 - i))) {
//             sum_pos += weights[i];
//             active_count++;
//         }
//     }

//     // 2. 根据亮灯数量判断状态
//     if (active_count > 0) {
//         is_line_detected = 1;
//         current_pos = sum_pos / active_count; 
//     } else {
//         is_line_detected = 0; 
//     }

//     // 3. 更新历史记录 
//     if (is_line_detected) {
//         last_line_pos = current_pos;
//     }

//     //计算圈数
//     if (is_line_detected) {
//         // 条件A：如果偏差绝对值大于等于 25 (说明最边缘的探头压线，正在急转弯)
//         if (abs(current_pos) >= 25) {
//             in_corner_flag = 1; // 标记：我进弯了！
//         }
//         // 条件B：如果偏差绝对值小于 10 (说明黑线回到了车头正中间，进入了直道)
//         else if (abs(current_pos) < 10) {
            
//             // 如果之前在弯里，现在出来了，说明成功通过了一个直角弯！
//             if (in_corner_flag == 1) {
//                 in_corner_flag = 0; // 重置标志
//                 corner_count++;     // 弯道数 +1
                
//                 // 跑完 4 个直角弯，就算 1 圈
//                 if (corner_count >= 4) {
//                     corner_count = 0; // 清零弯道计数
//                     current_laps++;   // 圈数 +1
                    
//                     // 检查是否达到目标圈数，完赛停车
//                     if (current_laps >= target_laps) {
//                         car_state = STATE_FINISH;
//                         return; // 直接退出循迹，交给主循环停车
//                     }
//                 }
//             }
//         }
//     } else {
//         // 如果完全丢线了(这在直角弯很常见)，肯定也是在过弯挣扎中
//         in_corner_flag = 1; 
//     }

//     // 4. 执行电机动作
//     if (is_line_detected) {
//         // --- 正常循迹 (在黑线上) ---
//         int turn_error = (current_pos * 8) / 10; // 转向灵敏度系数，可微调
        
//         int left_pwm  = BASE_SPEED + turn_error; 
//         int right_pwm = BASE_SPEED - turn_error;

//         motor_drive(left_pwm, right_pwm);
//     } 
//     else {
//         // 如果刚刚丢线前，车体偏右（黑线在左，负数），则往左找线
//         if (last_line_pos < 0) {
//             motor_drive(0, TURN_SPEED);
//         }
//         // 如果刚刚丢线前，车体偏左（黑线在右，正数），则往右找线
//         else{
//             motor_drive(TURN_SPEED, 0); 
//         }
//     }
// }

// /* ================= 主函数 ================= */
// int main(void)
// {
//     SYSCFG_DL_init();
//     motor_gpio_init();
//     track_gpio_init();
//     // 启动PWM定时器
//     DL_TimerG_setLoadValue(PWM_MOTOR_INST, MOTOR_PWM_PERIOD);
//     motor_drive(0, 0); // 初始停止
//     DL_TimerG_startCounter(PWM_MOTOR_INST);

//     // 可选：等待发车指令 (比如按键按下)，此处直接延时后启动
//     // DL_Common_delayCycles(CPUCLK_FREQ * 1); 
//     while(DL_GPIO_readPins(GPIO_BUTTON_PORT,GPIO_BUTTON_PIN_S2_PIN));

//     while (1) {
//         switch(car_state){
//             case STATE_RUNNING:
//                 tracking_task();
//                 DL_Common_delayCycles(CPUCLK_FREQ / 1000);
//                 break;
//             case STATE_FINISH:
//                 motor_drive(0, 0);
//                 DL_Common_delayCycles(CPUCLK_FREQ);
//                 break;
//         }

//     }
// }

