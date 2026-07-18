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


/*
        驱动电机频率32khz
        舵机频率50Hz
        Y轴舵机0
        X轴舵机1
*/


#include "ti_msp_dl_config.h"
#include "SERVO/SERVO.h"  
#include "PID/PID.h"
/* ================= 宏定义区 ================= */
#define MOTOR_PWM_PERIOD       (1000U)
#define BASE_SPEED             (20)  // 小车直线行驶的基础占空比 (0-100)
#define TURN_SPEED             (40)  // 丢线原地旋转时的速度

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

//UART数组大小（单位Byte）
#define UART_PACKET_SIZE         6

//车辆转弯舵机协同精度：turn_servo_index/51347.7*180°,例如10000约等于18°
#define qei_turn_servo_index         10000.0f
#define qei_turn_servo_precision     500.0f//允许误差范围
/* ================= 全局变量区 ================= */
// 记录上一次检测到黑线的位置 (负数偏左，正数偏右，0为居中)
static int last_line_pos = 0; 
volatile int now_pos=0;
static uint8_t turn_index = 0;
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

/* ==== 舵机 ====*/
volatile float servo_x = 135.0f;
volatile float servo_y = 105.0f;


/* ====UART ====*/
volatile uint32_t uart_rx_raw = 0;
volatile int16_t camera_dx = 0;                                                                                                                               
volatile int16_t camera_dy = 0;                                                                                                                               
volatile uint8_t camera_data_valid = 0; //是否读入的标志
volatile uint8_t pid_update_due = 0;//中断函数

/* ==== QEI ====*/
volatile uint16_t qei_right_count = 0;           
volatile uint16_t qei_right_count_bias = 0;                                                                                                                             
volatile DL_TIMER_QEI_DIRECTION qei_right_dir;  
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
 * 注意GPIOPORT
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
        turn_index = 0;
    }
    // 4. 执行电机动作xc
    if (is_line_detected) {
        // --- 正常循迹 (在黑线上) ---
        int turn_error = (current_pos * 8) / 15; // 转向灵敏度系数，可微调
        
        int left_pwm  = BASE_SPEED + turn_error; 
        int right_pwm = BASE_SPEED - turn_error;

        motor_drive(left_pwm, right_pwm);
    } 
    else {
        //=========舵机与转弯协同函数==========
        if(qei_right_count_bias <qei_turn_servo_precision + qei_turn_servo_index
            &&qei_right_count_bias > qei_turn_servo_index - qei_turn_servo_precision){
                qei_right_count_bias = 0;
                servo_x -= qei_turn_servo_index/51347.7*180 ;
            }
        // 如果刚刚丢线前，车体偏右（黑线在左，负数），则往左找线
        if (last_line_pos < 0) {
                motor_drive(1, TURN_SPEED);
            }
        // 如果刚刚丢线前，车体偏左（黑线在右，正数），则往右找线
        else{
             motor_drive(TURN_SPEED, 1);
            }
        }

}


/*===================舵机+UART=====================*/
/**
 * @brief 数据解析函数
 */      
 /*字节下标    数据        含义
0           0x2C        帧头
1           0x0A        dx 低字节
2           0x00        dx 高字节
3           0xFD        dy 低字节
4           0xFF        dy 高字节
5           0x5B        帧尾*/                                                                                                                  
      // 按小端序还原两个有符号 short  
 static void process_servo_packet(const uint8_t *packet)                                                                                                       
  {                                                                                                                                                             
      int16_t dx;                                                                                                                                               
      int16_t dy;                                                                                                                                               
                                                                                                                                                                
      dx = (int16_t)((uint16_t)packet[1] |                                                                                                                      
                     ((uint16_t)packet[2] << 8));                                                                                                               
                                                                                                                                                                
      dy = (int16_t)((uint16_t)packet[3] |                                                                                                                      
                     ((uint16_t)packet[4] << 8));                                                                                                               

      if(dx <= 1 && dx >= -1) dx = 0;
      if(dy <= 7 && dy >= -7) dy = 0; 
//      if(!is_line_detected && turn_index ==0){
//            servo_x -= 80;
//            turn_index =1;
//            Pid_Servo_Init(0.06f, 0.0f , 0.0f ,0.03f ,0.0f ,0.0f);
//    }                                                                                                                                 
      camera_dx = dx;                                                                                                                                            
      camera_dy = dy;                                                                                                                                           
      camera_data_valid = 1U;                                                                                                                                   
  }

/**
 * @brief 舵机+pid
 */ 
static void servo_pid_task(void)                                                                                                                              
  {                                                                                                                                                             
      int16_t dx;                                                                                                                                               
      int16_t dy;                                                                                                                                               
                                                                                                                                                                
      if (camera_data_valid == 0U) {                                                                                                                            
          return;
      }                                                                                                                                                         
                                                                                                                                                                
      dx = camera_dx;                                                                                                                                           
      dy = camera_dy;                                                                                                                                           
                                                                                                                                                                
      Pid_Servo_Update(dx, dy);                                                                                                                                 
     //y轴编号0                                                                                                                                                            
      servo_y += Output_dy;                                                                                                                                     
      set_angle(servo_y - 5, 0);                                                                                                                                    
     //x轴编号1                                                                                                                                                           
      servo_x -= Output_dx;                                                                                                                                     
      set_angle(servo_x, 1);                                                                                                                                    
  }



 /** 
 * @brief  云台读取函数
 */
static void servo_tracking(void)                                                                                                            
  {                                                                                                                                           
      static uint8_t index = 0;                                                                                                               
      static uint8_t packet[UART_PACKET_SIZE];                                                                                                
      static uint8_t data = 0;                                                                                                                                        
      while (!DL_UART_isRXFIFOEmpty(UART_OPENMV_INST)) {                                                                                      
          uart_rx_raw = UART_OPENMV_INST->RXDATA;
          data = (uint8_t)(uart_rx_raw & 0xFFU);                                                                                                                                   
          if (index == 0) {                                                                                                                   
              if (data == 0x2C) {                                                                                                             
                  packet[index++] = data;                                                                                                     
              }                                                                                                                               
          } else {                                                                                                                            
              packet[index++] = data;                                                                                                         
                                                                                                                                              
              if (index >= UART_PACKET_SIZE) {                                                                                                
                  index = 0;                                                                                                                  
                                                                                                                                              
                  if (packet[5] == 0x5B) {                                                                                                    
                      process_servo_packet(packet);                                                                                          
                  }
                                                                                                                                           
              }                                                                                                                               
          }                                                                                                                                   
      }                                                                                                                                       
  }  


/*========== 计时器中断计数函数 ==========*/
 /** 
 * @brief  舵机中断函数，每100ms执行一次舵机调整
 */
void SysTick_Handler(void)                                                                                                                                    
  {                                                                                                                                                             
      pid_update_due = 1U;                                                                                                                                       
  }


/* ================= 主函数 ================= */
//      舵机的定时器PWM_SERVO_INST      TIMERG8
//      舵机的PWM_SERVO_INST_CLK_FREQ   1600000
//      y轴舵机   0
//      x轴舵机   1    


//      电机PWM_MOTOR_INST_CLK_FREQ     32000000
//      右轮是6612上的1
int main(void)
{
    SYSCFG_DL_init();
    motor_gpio_init();
    track_gpio_init();
    DL_SYSTICK_enable();
    // 启动PWM定时器
    DL_TimerG_setLoadValue(PWM_MOTOR_INST, MOTOR_PWM_PERIOD);
    motor_drive(0, 0); // 初始停止
    DL_TimerG_startCounter(PWM_MOTOR_INST);
    //启动舵机定时器
    DL_TimerG_startCounter(PWM_SERVO_INST);
    //启动QEI定时器
    DL_TimerG_startCounter(QEI_RIGHT_INST);

    //舵机 + pid初始化
    servo_x = 160.0f;
    servo_y = 75.0f;
    Pid_Servo_Init(0.051f, 0.0f , 0.0f ,0.025f ,0.0f ,0.0f);
    
    //按下按钮启动
    while(DL_GPIO_readPins(GPIO_BUTTON_PORT,GPIO_BUTTON_PIN_S2_PIN));

    set_angle(servo_y, 0);
    set_angle(servo_x, 1);
    while (1) {
        // 主循环中不断执行循迹逻辑
          tracking_task();
        // 云台循迹
        servo_tracking();
        
        if(pid_update_due){
            pid_update_due = 0U;
            servo_pid_task();
        }

        /* ==== QEI ====*/
        uint16_t qei_right_count_temp = qei_right_count;
        qei_right_count = (uint16_t)DL_TimerG_getTimerCount(QEI_RIGHT_INST);                                                                                                          
        qei_right_dir = DL_TimerG_getQEIDirection(QEI_RIGHT_INST);   
        uint16_t delta_qei_right_count = fabs((double)(qei_right_count_temp - qei_right_count)); 
        qei_right_count_bias += delta_qei_right_count ;
    }
}
