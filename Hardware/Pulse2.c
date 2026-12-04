#include "stm32f10x.h"
#include "math.h"
#include "stdlib.h"

#define MOTOR2_STEP_PIN     GPIO_Pin_6  // PA6 (TIM3_CH1)
#define MOTOR2_DIR_PIN      GPIO_Pin_7  // PA7

volatile int32_t remaining_steps2 = 0;   // 剩余步数计数器
volatile uint8_t is_moving2 = 0;         // 运动状态标志

// 初始化函数
void Motor2_Init(void) {
    // 1. 时钟使能
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);

    // 2. GPIO初始化
    GPIO_InitTypeDef GPIO_InitStruct = {
        .GPIO_Pin = MOTOR2_STEP_PIN,
        .GPIO_Mode = GPIO_Mode_AF_PP,
        .GPIO_Speed = GPIO_Speed_50MHz
    };
    GPIO_Init(GPIOA, &GPIO_InitStruct);
    
    GPIO_InitStruct.GPIO_Pin = MOTOR2_DIR_PIN;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_Init(GPIOA, &GPIO_InitStruct);

    // 3. 定时器配置
    TIM_DeInit(TIM3);
    TIM_TimeBaseInitTypeDef TIM_InitStruct = {
        .TIM_Period = 999,              // 初始ARR
        .TIM_Prescaler = 71,            // 72MHz/(71+1)=1MHz
        .TIM_CounterMode = TIM_CounterMode_Up,
        .TIM_ClockDivision = TIM_CKD_DIV1,
        .TIM_RepetitionCounter = 0
    };
    TIM_TimeBaseInit(TIM3, &TIM_InitStruct);

    // 4. PWM配置
    TIM_OCInitTypeDef TIM_OC_InitStruct = {
        .TIM_OCMode = TIM_OCMode_PWM1,
        .TIM_OutputState = TIM_OutputState_Enable,
        .TIM_Pulse = 500,               // 初始占空比50%
        .TIM_OCPolarity = TIM_OCPolarity_High
    };
    TIM_OC1Init(TIM3, &TIM_OC_InitStruct);
    TIM_OC1PreloadConfig(TIM3, TIM_OCPreload_Enable);

    // 5. 中断配置
    TIM_ITConfig(TIM3, TIM_IT_Update, DISABLE);
    NVIC_InitTypeDef NVIC_InitStruct = {
        .NVIC_IRQChannel = TIM3_IRQn,
        .NVIC_IRQChannelPreemptionPriority = 0,
        .NVIC_IRQChannelSubPriority = 1,
        .NVIC_IRQChannelCmd = ENABLE
    };
    NVIC_Init(&NVIC_InitStruct);

    // 6. 初始状态
    TIM_Cmd(TIM3, DISABLE);
    TIM_CtrlPWMOutputs(TIM3, DISABLE);
    TIM_CCxCmd(TIM3, TIM_Channel_1, TIM_CCx_Disable);
    GPIO_ResetBits(GPIOA, MOTOR2_STEP_PIN);
}

// 中断服务函数
void TIM3_IRQHandler(void) {
    if (TIM_GetITStatus(TIM3, TIM_IT_Update) != RESET) {
        if (remaining_steps2 > 0) {
            remaining_steps2--;
            if (remaining_steps2 == 0) {
                // 运动完成，停止定时器
                TIM_ITConfig(TIM3, TIM_IT_Update, DISABLE);
                TIM_Cmd(TIM3, DISABLE);
                TIM_CtrlPWMOutputs(TIM3, DISABLE);
                TIM_CCxCmd(TIM3, TIM_Channel_1, TIM_CCx_Disable);
                GPIO_ResetBits(GPIOA, MOTOR2_STEP_PIN);
                is_moving2 = 0;
            }
        }
        TIM_ClearITPendingBit(TIM3, TIM_IT_Update);
    }
}

// 电机运动控制函数
// steps: 要移动的步数（正数）
// direction: 方向 (0或1)
// time_ms: 完成运动所需时间(毫秒)
void Motor2_Move(uint32_t steps, uint8_t direction, uint32_t frequency) {
    if (steps == 0 || frequency == 0 || is_moving2) {
        return; // 无效参数或电机正在运动
    }

    // 设置方向
    GPIO_WriteBit(GPIOA, MOTOR2_DIR_PIN, direction ? Bit_SET : Bit_RESET);
    
    // 计算步进频率
    
//    // 限制频率范围
//    if (frequency_hz < 10) frequency_hz = 10;
//    if (frequency_hz > 100000) frequency_hz = 100000;
    
    // 配置定时器
    uint32_t arr = (1000000 / frequency) - 1; // 1MHz时钟
    TIM_SetAutoreload(TIM3, arr);
    TIM_SetCompare1(TIM3, arr / 2);
    
    // 设置剩余步数
    remaining_steps2 = steps;
    is_moving2 = 1;
    
    // 启动定时器
    TIM_Cmd(TIM3, DISABLE);
    TIM_SetCounter(TIM3, 0);
    TIM_ClearITPendingBit(TIM3, TIM_IT_Update);
    TIM_ITConfig(TIM3, TIM_IT_Update, ENABLE);
    TIM_Cmd(TIM3, ENABLE);
    TIM_CtrlPWMOutputs(TIM3, ENABLE);
    TIM_CCxCmd(TIM3, TIM_Channel_1, TIM_CCx_Enable);
}

// 检查电机是否正在运动
uint8_t Motor2_IsMoving(void) {
    return is_moving2;
}

// 紧急停止
void Motor2_Stop(void) {
    remaining_steps2 = 0;
    is_moving2 = 0;
    TIM_ITConfig(TIM3, TIM_IT_Update, DISABLE);
    TIM_Cmd(TIM3, DISABLE);
    TIM_CtrlPWMOutputs(TIM3, DISABLE);
    TIM_CCxCmd(TIM3, TIM_Channel_1, TIM_CCx_Disable);
    GPIO_ResetBits(GPIOA, MOTOR2_STEP_PIN);
}
