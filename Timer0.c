#include  "ALLHEAD.H"

void Timer0Init(void)		//100微秒@11.0592MHz 八位自动重装
{
	AUXR &= 0x7F;		//定时器时钟12T模式
	TMOD &= 0xF0;		//设置定时器模式
	TMOD |= 0x02;		//设置定时器模式
	TL0 = 0xA4;		//设置定时初值
	TH0 = 0xA4;		//设置定时重载值
	TF0 = 0;		//清除TF0标志
	TR0 = 1;		//定时器0开始计时
	
	ET0=1;//定时器0中断使能
	EA=1;//中断使能设置
	PT0=0;//优先级设置
}
