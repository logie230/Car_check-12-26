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

sbit L1 = P1^4;
sbit L0 = P1^3;
sbit M = P1^2;
sbit R0 = P1^1;
sbit R1 = P1^0;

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


#endif

/*
Timer0:控制电机调速，100us     第二优先级   
Timer1:控制舵机 无需频繁操控	 第二档优先级
Int0：红外避障 低电平有效      最高优先级*
Int1：控制顺/逆循迹 Key4控制	 最高优先级
*/