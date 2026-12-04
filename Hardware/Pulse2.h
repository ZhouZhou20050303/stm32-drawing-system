#ifndef __MOTOR2_H
#define __MOTOR2_H

#ifdef __cplusplus
 extern "C" {
#endif

#include "stm32f10x.h"

/* 电机方向定义 */
#define MOTOR2_DIR_CW  0    // 顺时针方向
#define MOTOR2_DIR_CCW 1    // 逆时针方向

/* 函数声明 */
void Motor2_Init(void);                          // 电机初始化
void Motor2_Move(uint32_t steps, uint8_t direction, uint32_t time_ms);  // 控制电机运动
uint8_t Motor2_IsMoving(void);                   // 检查电机是否在运动
void Motor2_Stop(void);                          // 紧急停止电机

#ifdef __cplusplus
}
#endif

#endif /* __MOTOR_H */
