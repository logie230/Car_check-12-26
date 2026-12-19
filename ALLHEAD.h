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
 * 现在换的灰度：扫到黑线输出 0（白线 1）；旧的是 黑=1、白=0。
 * 这里统一换算成 "1=黑、0=白"，所以 XUN.c / Round2.c / main.c 里所有判断都不用改。
 * 若换回旧传感器，把 GRAY_BLACK_IS_LOW 改成 0 即可。
 */
#define GRAY_BLACK_IS_LOW 1

sbit L1_PIN = P1^4;   // 灰度：最左
sbit L0_PIN = P1^3;
sbit M_PIN  = P1^2;
sbit R0_PIN = P1^1;
sbit R1_PIN = P1^0;   // 灰度：最右

#if GRAY_BLACK_IS_LOW
#define L1 (L1_PIN == 0)
#define L0 (L0_PIN == 0)
#define M  (M_PIN  == 0)
#define R0 (R0_PIN == 0)
#define R1 (R1_PIN == 0)
#else
#define L1 (L1_PIN == 1)
#define L0 (L0_PIN == 1)
#define M  (M_PIN  == 1)
#define R0 (R0_PIN == 1)
#define R1 (R1_PIN == 1)
#endif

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
