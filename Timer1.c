#include  "ALLHEAD.H"

void Timer1Init(void)		//100微秒@11.0592MHz 八位自动重装
{
	AUXR &= 0xBF;		//定时器时钟12T模式
	TMOD &= 0x0F;		//设置定时器模式
	TMOD |= 0x20;		//设置定时器模式
	TL1 = 0xA4;		//设置定时初值
	TH1 = 0xA4;		//设置定时重载值
	TF1 = 0;		//清除TF1标志
	TR1 = 1;		//定时器1开始计时
	
	ET1=1;//定时器0中断使能
	EA=1;//中断使能设置
	PT1=0;//优先级设置
}
