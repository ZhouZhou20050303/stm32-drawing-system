#include "stm32f10x.h"                  // Device header
#include "Delay.h"

uint8_t Matrix_KeyNumber;  // 矩阵按键键码

/**
  * 函    数：矩阵按键初始化
  * 参    数：无
  * 返 回 值：无
  * 说    明：R1~R4对应PA9~PA12，C1~C4对应PB15~PB12
  */
void MatrixKey_Init(void)
{
    // 启用GPIOA和GPIOB的时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOB, ENABLE);

    GPIO_InitTypeDef GPIO_InitStructure;

    // 初始化行（PA9-PA12）为开漏输出
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_OD;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9 | GPIO_Pin_10 | GPIO_Pin_11 | GPIO_Pin_12;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    // 初始化列（PB15-PB12）为上拉输入
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_12 | GPIO_Pin_13 | GPIO_Pin_14 | GPIO_Pin_15;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB, &GPIO_InitStructure);
}

/**
  * 函    数：扫描R1行（PA9）是否有按键按下
  * 返 回 值：按键键码1-4（对应C1-C4）
  */
uint8_t MatrixKey_GetRow1(void)
{
    GPIO_ResetBits(GPIOA, GPIO_Pin_9);   // R1低电平
    GPIO_SetBits(GPIOA, GPIO_Pin_10 | GPIO_Pin_11 | GPIO_Pin_12); // 其他行高

    if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_15) == 0)   // 检查C1（PB15）
    {
        Delay_ms(20);
        while (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_15) == 0);
        Delay_ms(20);
        Matrix_KeyNumber = 1;
    }
    else if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_14) == 0) // C2（PB14）
    {
        Delay_ms(20);
        while (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_14) == 0);
        Delay_ms(20);
        Matrix_KeyNumber = 2;
    }
    else if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_13) == 0) // C3（PB13）
    {
        Delay_ms(20);
        while (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_13) == 0);
        Delay_ms(20);
        Matrix_KeyNumber = 3;
    }
    else if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_12) == 0) // C4（PB12）
    {
        Delay_ms(20);
        while (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_12) == 0);
        Delay_ms(20);
        Matrix_KeyNumber = 4;
    }

    return Matrix_KeyNumber;
}

/**
  * 函    数：扫描R2行（PA10）是否有按键按下
  * 返 回 值：按键键码5-8（对应C1-C4）
  */
uint8_t MatrixKey_GetRow2(void)
{
    GPIO_ResetBits(GPIOA, GPIO_Pin_10);  // R2低电平
    GPIO_SetBits(GPIOA, GPIO_Pin_9 | GPIO_Pin_11 | GPIO_Pin_12); 

    if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_15) == 0)
    {
        Delay_ms(20);
        while (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_15) == 0);
        Delay_ms(20);
        Matrix_KeyNumber = 5;
    }
    else if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_14) == 0)
    {
        Delay_ms(20);
        while (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_14) == 0);
        Delay_ms(20);
        Matrix_KeyNumber = 6;
    }
    else if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_13) == 0)
    {
        Delay_ms(20);
        while (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_13) == 0);
        Delay_ms(20);
        Matrix_KeyNumber = 7;
    }
    else if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_12) == 0)
    {
        Delay_ms(20);
        while (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_12) == 0);
        Delay_ms(20);
        Matrix_KeyNumber = 8;
    }

    return Matrix_KeyNumber;
}

/**
  * 函    数：扫描R3行（PA11）是否有按键按下
  * 返 回 值：按键键码9-12（对应C1-C4）
  */
uint8_t MatrixKey_GetRow3(void)
{
    GPIO_ResetBits(GPIOA, GPIO_Pin_11);  // R3低电平
    GPIO_SetBits(GPIOA, GPIO_Pin_9 | GPIO_Pin_10 | GPIO_Pin_12); 

    if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_15) == 0)
    {
        Delay_ms(20);
        while (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_15) == 0);
        Delay_ms(20);
        Matrix_KeyNumber = 9;
    }
    else if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_14) == 0)
    {
        Delay_ms(20);
        while (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_14) == 0);
        Delay_ms(20);
        Matrix_KeyNumber = 10;
    }
    else if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_13) == 0)
    {
        Delay_ms(20);
        while (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_13) == 0);
        Delay_ms(20);
        Matrix_KeyNumber = 11;
    }
    else if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_12) == 0)
    {
        Delay_ms(20);
        while (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_12) == 0);
        Delay_ms(20);
        Matrix_KeyNumber = 12;
    }

    return Matrix_KeyNumber;
}

/**
  * 函    数：扫描R4行（PA12）是否有按键按下
  * 返 回 值：按键键码13-16（对应C1-C4）
  */
uint8_t MatrixKey_GetRow4(void)
{
    GPIO_ResetBits(GPIOA, GPIO_Pin_12);  // R4低电平
    GPIO_SetBits(GPIOA, GPIO_Pin_9 | GPIO_Pin_10 | GPIO_Pin_11); 

    if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_15) == 0)
    {
        Delay_ms(20);
        while (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_15) == 0);
        Delay_ms(20);
        Matrix_KeyNumber = 13;
    }
    else if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_14) == 0)
    {
        Delay_ms(20);
        while (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_14) == 0);
        Delay_ms(20);
        Matrix_KeyNumber = 14;
    }
    else if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_13) == 0)
    {
        Delay_ms(20);
        while (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_13) == 0);
        Delay_ms(20);
        Matrix_KeyNumber = 15;
    }
    else if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_12) == 0)
    {
        Delay_ms(20);
        while (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_12) == 0);
        Delay_ms(20);
        Matrix_KeyNumber = 16;
    }

    return Matrix_KeyNumber;
}

/**
  * 函    数：获取矩阵按键键码
  * 返 回 值：按下的按键值（1-16），无按键时返回0
  */
uint8_t MatrixKey_Get(void)
{
    Matrix_KeyNumber = 0;

    Matrix_KeyNumber = MatrixKey_GetRow1();
    Matrix_KeyNumber = MatrixKey_GetRow2();
    Matrix_KeyNumber = MatrixKey_GetRow3();
    Matrix_KeyNumber = MatrixKey_GetRow4();

    return Matrix_KeyNumber;
}