#ifndef __ALLHEAD_H_
#define	__ALLHEAD_H_


#include <INTRINS.H>
#include <REGX52.H>
#include "MOTOR.H"
#include "TIMER1.H"
#include "TIMER0.H"
#include "DELAY.H"
#include "ROUND2.H"
#include "XUN.H"

/*---------------- 灰度传感器 ----------------
 * 现在的灰度：扫到黑线输出 0、白地输出 1；
 * XUN.c / Round2.c / main.c 里已按 "0=黑、1=白" 直接写好
 */
sbit L1 = P1^4;   // 灰度：最左
sbit L0 = P1^3;
sbit M  = P1^2;
sbit R0 = P1^1;
sbit R1 = P1^0;   // 灰度：最右

sbit PIN1 = P0^4;
sbit PIN2 = P0^3;
sbit PIN3 = P0^2;
sbit PIN4 = P0^1;


sbit IN1 = P2^0;
sbit IN2 = P2^1;
sbit IN3 = P2^2;
sbit IN4 = P2^3;

sbit ENA = P2^6;//左轮
sbit ENB = P2^7;//右轮

sbit SERVO = P1^7;//舵机信号（按实际接线改；Timer1 输出 20ms 周期 PWM）


#endif

/*
Timer0:控制电机调速，100us        低优先级
Timer1:控制舵机 PWM（20ms 周期）   高优先级（取球等待/终点停车期间也要出脉冲）
Int0：红外避障 低电平有效          低优先级（响应只晚几十 us，不影响停靠）
Int1：控制顺/逆循迹 Key4控制        最高优先级（暂未使用）
*/
