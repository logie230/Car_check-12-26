#ifndef __TIMER1_H_
#define __TIMER1_H_ 

/*
 * 舵机 PWM（Timer1，20ms 周期）
 * 脉宽 0.5ms(0°) ~ 1.5ms(90°) ~ 2.5ms(180°)；上电先调 Servo_Init()，之后用下面两个函数
 */
//void Servo_Init(void);                                          // 启动 Timer1 舵机 PWM，初始 90°
//void Servo_SetAngle(unsigned char angle);                       // 直接转到 angle（0~180），舵机按自身最快速度转
//void Servo_MoveTo(unsigned char angle, unsigned char speed_ms); // 匀速转到 angle：每度停 speed_ms 毫秒；speed_ms=0 直接到位

void Drop_Ball();
void Timer1Init(void);


#endif
