#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "Timer.h"
#include "cmath"
#include "Pulse.h"
#include "MatrixKey.h"
#include "stdlib.h"
#include "Pulse2.h"

/*
    1       2       3      4
    5       6       7      8
    9       0       ，     -
   模式    坐标    撤销     确定
*/

uint8_t mode = 0; // 新增变量，用于存储mode的值
volatile uint8_t mode_state = 0;
volatile uint8_t location_state = 0;
uint8_t input_buffer[7] = {0}; // 用于存储输入的数字
uint8_t input_index = 0; // 当前输入的索引

static float r1=0.595;                           //半径
static float r2=0.612;
static float pi=3.1416;                      //pi

static int xa=-55,ya=65,xb=55,yb=65;
int x0=0,y0=0,x1,y1;
int x_now=0,y_now=0,input_x=0,input_y=0;
float L1,L2;
float L1_next,L2_next;
float dL1,dL2,dL;

int x_sign,y_sign;
int comma_inserted = 0; // 逗号是否已插入

int step1=0,step2=0;
int dir1=0,dir2=0;

void ClearDisplayRow(uint8_t row) 
{
    OLED_ShowString(row, 0, "                ");
}

void Calculate(void)
{
		L1=sqrt((x0-xa)*(x0-xa)+(y0-ya)*(y0-ya));
		L1_next=sqrt((x1-xa)*(x1-xa)+(y1-ya)*(y1-ya));
		dL1=L1_next-L1;
		L2=sqrt((x0-xb)*(x0-xb)+(y0-yb)*(y0-yb));
		L2_next=sqrt((x1-xb)*(x1-xb)+(y1-yb)*(y1-yb));
		dL2=L2_next-L2;
		dL=sqrt((x0-x1)*(x0-x1)+(y0-y1)*(y0-y1));
		step1=fabs(dL1/(1.8/360*2*pi*r1));
		step2=fabs(dL2/(1.8/360*2*pi*r2));
		if(dL1>=0){dir1=0;}
		else {dir1=1;}
		if(dL2>=0){dir2=1;}
		else {dir2=0;}
}

void sound_init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);	//开启时钟
	GPIO_InitTypeDef GPIO_InitStructure;					//定义结构体变量
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;		//GPIO模式，赋值为推挽输出模式
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_5;				//GPIO引脚，赋值为第0号引脚
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;		//GPIO速度，赋值为50MHz
	GPIO_Init(GPIOA, &GPIO_InitStructure);					//将赋值后的构体变量传递给GPIO_Init函数
	GPIO_SetBits(GPIOA, GPIO_Pin_5);
}

void sound(void)
{	
	GPIO_ResetBits(GPIOA, GPIO_Pin_5);
	Delay_ms(500);
	GPIO_SetBits(GPIOA, GPIO_Pin_5);
	Delay_ms(500);
	GPIO_ResetBits(GPIOA, GPIO_Pin_5);
	Delay_ms(500);
	GPIO_SetBits(GPIOA, GPIO_Pin_5);
	Delay_ms(500);
	GPIO_ResetBits(GPIOA, GPIO_Pin_5);
	Delay_ms(500);
	GPIO_SetBits(GPIOA, GPIO_Pin_5);
}

void move(int a,int b,int c,int d,float time)
{
	x0=a,y0=b,x1=c,y1=d;
	Calculate();
//	OLED_ShowNum(2,1,step1,5);
//	OLED_ShowNum(2,7,dir1,5);
	
	OLED_ShowNum(4,1,step1,4);
	OLED_ShowNum(4,6,step2,4);
//	OLED_ShowNum(3,7,L1_next,5);

//	OLED_ShowNum(4,1,step1,5);
//	OLED_ShowNum(4,7,step2,5);
//	OLED_ShowNum(4,1,step1,5);
//	OLED_ShowNum(4,7,dir1,5);
	Motor_Move(step1,dir1,step1/time);
	Motor2_Move(step2,dir2,step2/time);
	while(Motor_IsMoving()&&Motor2_IsMoving())
	{Delay_ms(1);}
	x_now=x1;
	y_now=y1;
	if(x_now<0)
	{
		OLED_ShowString(2,10,"-");
		OLED_ShowNum(2,11,abs(x_now),2);
	}
	if(x_now>=0)
	{
		OLED_ShowString(2,10,"+");
		OLED_ShowNum(2,11,x_now,2);
	}
    OLED_ShowChar(2, 13, ',');
	if(y_now<0)
	{
		OLED_ShowString(2,14,"-");
		OLED_ShowNum(2,15,abs(y_now),2);
	}
	if(y_now>=0)
	{
		OLED_ShowString(2,14,"+");
		OLED_ShowNum(2,15,y_now,2);
	}
}

void move2(int a,int b,int c,int d)
{
	x0=a,y0=b,x1=c,y1=d;
	Calculate();
//	OLED_ShowNum(2,1,step1,5);
//	OLED_ShowNum(2,7,dir1,5);
	
	OLED_ShowNum(4,1,step1,4);
	OLED_ShowNum(4,6,step2,4);
//	OLED_ShowNum(3,7,L1_next,5);

//	OLED_ShowNum(4,1,step1,5);
//	OLED_ShowNum(4,7,step2,5);
//	OLED_ShowNum(4,1,step1,5);
//	OLED_ShowNum(4,7,dir1,5);
	Motor_Move(step1,dir1,100);
	Motor2_Move(step2,dir2,100);
	while(Motor_IsMoving()&&Motor2_IsMoving())
	{Delay_ms(1);}
	x_now=x1;
	y_now=y1;
	if(x_now<0)
	{
		OLED_ShowString(2,10,"-");
		OLED_ShowNum(2,11,abs(x_now),2);
	}
	if(x_now>=0)
	{
		OLED_ShowString(2,10,"+");
		OLED_ShowNum(2,11,x_now,2);
	}
    OLED_ShowChar(2, 13, ',');
	if(y_now<0)
	{
		OLED_ShowString(2,14,"-");
		OLED_ShowNum(2,15,abs(y_now),2);
	}
	if(y_now>=0)
	{
		OLED_ShowString(2,14,"+");
		OLED_ShowNum(2,15,y_now,2);
	}
}

// 显示初始化函数
void display_init() 
{
    OLED_ShowString(1, 1, "mode:");
    OLED_ShowNum(1, 7, mode, 1);
    OLED_ShowString(2, 1, "location:");
    OLED_ShowNum(2, 10, x1, 3);
    OLED_ShowChar(2, 13, ',');
    OLED_ShowNum(2, 14, y1, 3);
    OLED_ShowString(3, 1, "state:");
    OLED_ShowString(4, 1, "input:");
}

// 清空输入缓冲区
void clear_input_buffer() 
{
    for(int i = 0; i < 7; i++) {
        input_buffer[i] = 0;
    }
    input_index = 0;
    OLED_ShowString(4, 7, "       "); // 清空输入显示区域
}

// 显示当前输入内容
void display_current_input() 
{
    ClearDisplayRow(4);
    
    // 显示x符号
    OLED_ShowChar(4, 1, x_sign > 0 ? '+' : '-');
    
    // 显示x数字
    for(int i = 0; i < 2; i++) {
        if(i < input_index) {
            OLED_ShowNum(4, 2 + i, input_buffer[i], 1);
        } else {
            OLED_ShowChar(4, 2 + i, '_'); // 未输入的位置显示下划线
        }
    }
    
    // 如果已输入逗号，显示y部分
    if(input_index >= 3) {
        OLED_ShowChar(4, 4, ',');
        
        // 显示y符号
        OLED_ShowChar(4, 5, y_sign > 0 ? '+' : '-');
        
        // 显示y数字
        for(int i = 3; i < 5; i++) {
            if(i < input_index) {
                OLED_ShowNum(4, 6 + (i-3), input_buffer[i], 1);
            } else {
                OLED_ShowChar(4, 6 + (i-3), '_'); // 未输入的位置显示下划线
            }
        }
    } else {
        // 如果还没输入逗号，显示空的y部分
        OLED_ShowString(4, 4, ",_ _");
    }
}

void Run(int num)
{
	ClearDisplayRow(4);
	OLED_ShowString(4, 1, "running");
	if(num==1)
	{
		move(x_now,y_now,input_x,input_y,15);
	}
	else if(num==2)
	{
//		int j=1;
		move(x_now,y_now,input_x,input_y,10);
		Delay_s(10);
		if(input_x<=0)
			move(x_now,y_now,input_x+40,input_y,10);
		else
		move(x_now,y_now,input_x-40,input_y,10);
	}
	else if(num==3)
	{
		int j=1;
		move(x_now,y_now,input_x,input_y,10);
		Delay_s(10);
		if(input_y<=0)
			move(x_now,y_now,input_x,input_y+50,10);
		else
			move(x_now,y_now,input_x,input_y-50,10);

		move(x_now,y_now,input_x-20,input_y,30000);
		move(x_now,y_now,input_x,input_y+20,30000);
		move(x_now,y_now,input_x+20,input_y,30000);
		move(x_now,y_now,input_x,input_y-20,30000);
		move(x_now,y_now,input_x-20,input_y,30000);
	}
	ClearDisplayRow(4);
	OLED_ShowString(4, 1, "over");
	sound();
}

int main(void) 
{
    /* 模块初始化 */
    OLED_Init();        // OLED初始化
    MatrixKey_Init();   // 矩阵键盘初始化
    display_init();     // 初始化显示
	sound_init();
	Motor_Init();
	Motor2_Init();
	

		int j=0;
		move2(0,0,-20,25);
		Delay_s(30);
		while(j<=39)
		{
			move(-20+j,25,-20+j+1,25,0.5);
			Delay_ms(300);
			j++;
		}
		j=0;

	while (1) {
//		OLED_ShowNum(1,1,Location_Get(),4);
		uint8_t key = MatrixKey_Get();
		if (key != 0) {
			Delay_ms(30);  // 按键消抖
			
			// 模式选择
			if(key == 13) { // 进入模式设置
				mode_state = 1;
				location_state = 0;
				clear_input_buffer();
				OLED_ShowString(3, 7, "mode_set ");
				ClearDisplayRow(4);
				OLED_ShowString(4, 1, "1-8:num 16:ok");
			}
			else if(key == 14) { // 进入坐标设置
				mode_state = 0;
				location_state = 1;
				clear_input_buffer();
				// 初始化符号为正（1表示正，-1表示负）
				x_sign = 1;
				y_sign = 1;
				input_index = 0;
				OLED_ShowString(3, 7, "loc_set  ");
				ClearDisplayRow(4);
				display_current_input(); // 显示初始状态，带'+'号
			}            
			if(mode_state==0&&location_state==0&&key == 16) {
				Run(mode);
			}
			
			// 模式设置处理
			if(mode_state) {
				if(key >= 1 && key <= 8) { // 用1-8设置模式值
					mode = key;
					OLED_ShowNum(1, 7, mode, 1);
					ClearDisplayRow(4);
					OLED_ShowString(4, 1, "set to:");
					OLED_ShowNum(4, 14, mode, 1);
				}
				else if(key == 16) { // 确认设置
					mode_state = 0;
					OLED_ShowString(3, 7, "         ");
					ClearDisplayRow(4);
					OLED_ShowString(4, 1, "mode set! ");
					Delay_ms(1000);
					ClearDisplayRow(4);
					OLED_ShowString(4, 1, "         ");
				}
			}
			// 坐标设置处理
			else if(location_state) {
				// 符号切换（12号键）
				if(key == 12) {
					if(input_index < 2) { // 切换x符号
						x_sign *= -1;
					} 
					else if(input_index >= 3 && input_index < 5) { // 切换y符号
						y_sign *= -1;
					}
					display_current_input();
				}
				// 数字输入处理
				else if((key >= 1 && key <= 9) || key == 10) { // 数字1-9和0
					// x坐标输入（第0-1位）
					if(input_index < 2) {
						input_buffer[input_index++] = (key == 10) ? 0 : key;
						display_current_input();
					}
					// 逗号输入（第2位）
					else if(input_index == 2) {
						// 这里不能输入数字，需要先输入逗号
						ClearDisplayRow(4);
						OLED_ShowString(4, 1, "error");
						Delay_ms(1000);
						display_current_input();
					}
					// y坐标输入（第3-4位）
					else if(input_index >= 3 && input_index < 5) {
						input_buffer[input_index++] = (key == 10) ? 0 : key;
						display_current_input();
					}
				}
				// 逗号输入
				else if(key == 11) {
					if(input_index == 2) { // 只有x输入完成后才允许输入逗号
						input_buffer[input_index++] = 11; // 逗号占位符
						display_current_input();
					} else {
						ClearDisplayRow(4);
						OLED_ShowString(4, 1, "input x");
						Delay_ms(1000);
						display_current_input();
					}
				}
				// 退格
				else if(key == 15) { // 撤销
					if(input_index > 0) {
						input_index--;
						if(input_buffer[input_index] == 11) { // 如果是逗号
							input_index--; // 再退一位
						}
						input_buffer[input_index] = 0;
						display_current_input();
					}
				}
				// 确认
				else if(key == 16) { // 确认
					if(input_index == 5) { // 确保格式完整：2位x，逗号，2位y
						// 解析x坐标
						input_x = input_buffer[0] * 10 + input_buffer[1];
						input_x *= x_sign; // 应用符号
						
						// 解析y坐标
						input_y = input_buffer[3] * 10 + input_buffer[4];
						input_y *= y_sign; // 应用符号
						
						// 显示设置结果
						OLED_ShowChar(2, 10, x_sign > 0 ? '+' : '-');
						OLED_ShowNum(2, 11, abs(input_x), 2);
						OLED_ShowChar(2, 13, ',');
						OLED_ShowChar(2, 14, y_sign > 0 ? '+' : '-');
						OLED_ShowNum(2, 15, abs(input_y), 2);
						
						location_state = 0;
						OLED_ShowString(3, 7, "         ");
						ClearDisplayRow(4);
						OLED_ShowString(4, 7, "loc set!");
						Delay_ms(1000);
						ClearDisplayRow(4);
					} else {
						ClearDisplayRow(4);
						OLED_ShowString(4, 7, "error");
						Delay_ms(1000);
						display_current_input();
					}
				}
			}
			// 非设置状态下的按键处理
			if(!mode_state && !location_state) {
				OLED_ShowString(3, 7, "ready    ");
			}
		}

//			int test=Location_Get();
//			OLED_ShowNum(1,1,test,4);

	}
}
