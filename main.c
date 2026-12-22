//一定要先调整灰度，假如出现了容易弧线识别成直角，那么是太容易灭了。假如出现转弯一半脱锁，灰度太不容易灭了。


#include  "ALLHEAD.H"
/*
实现循迹
到达指定地点操作舵机
实现红外避障
*/
volatile int Count0,Count1,flag1,test=1/*黑线扫描次数标志位*/,test2=1,test3,IR_flag;
volatile int Modle,Status;//模式切换
volatile int DutyR,DutyL;
//volatile int PIN1,PIN2,PIN3,PIN4;//拨码开关四个脚的状态，第一位选择第几圈，二到三位选择状态*（第一位0时是第一圈，第一位1时是第三圈）
/*
先扫描拨码器的状态，然后确定常量，然后根据这个选择模式，不用每次判断状态
取盒子要改成红外避障为下降沿有效，进行计次
！！！！装置尽量轻量化，小车载重会影响运行效果！！！！
现在改为delay加上while阻塞的写法，我要循迹写一个标志位，加入while的时候超过一段时间没有进循迹，那么就触发继续转向。
*/


int Modle_Init(int p1,int p2,int p3,int p4)//初始化模式设定
{
	static int Modle_init;
	if (p1==0&&p2==0&&p3==0&&p4==0)
	{
			Modle_init=0;
	}
	else if (p1==0&&p2==0&&p3==0&&p4==1)
	{
			Modle_init=1;
	}
//以上是Pin1为0，第一圈的情况

	else if (p1==1&&p2==0&&p3==0&&p4==0)//
	{
			Modle_init=2;
	}
	else if (p1==1&&p2==0&&p3==0&&p4==1)//
	{
			Modle_init=3;
	}
	else if (p1==1&&p2==0&&p3==1&&p4==0)
	{
			Modle_init=4;
	}
	else if (p1==1&&p2==0&&p3==1&&p4==1)
	{
			Modle_init=5;
	}
	else if (p1==1&&p2==1&&p3==0&&p4==0)
	{
			Modle_init=6;
	}
	else if (p1==1&&p2==1&&p3==0&&p4==1)
	{
			Modle_init=7;
	}
	else if (p1==1&&p2==1&&p3==1&&p4==0)
	{
			Modle_init=8;
	}
		else if (p1==1&&p2==1&&p3==1&&p4==1)
	{
			Modle_init=9;
	}
	else 
	{
	    Modle_init=999;IN1=1;IN2=1;IN3=1;IN4=1;while(1);
	}
//		else if (p1==1&&p2==1&&p3==1&&p4==1)
//	{
//			Modle_init=10;
//	}
//	
	return Modle_init;
}


/*----------------------------外部中断--------------------------------------*/

void Int0_Init_low(void)//红外
{
	IT0=0;//低电平触发外部中断
	EX0=1;//开启外部中断0
	EA=1;//允许外部中断
	IE0=0;//清零标志位
	PX0=0;//外部中断0设为低优先级（Timer1 舵机 PWM 为高优先级）
	
}
//void Int1_Init(void)
//{
//	IT1=1;//下降沿触发外部中断
//	EX1=1;//开启外部中断1
//	EA=1;//允许外部中断
//	IE1=0;//清零标志位
//	IPH |=0x04;//外部中断1优先级高位置一
//	PX1=1;//外部中断1优先级低位
//}
/*----------------------------主函数--------------------------------------*/
void main()//A点为起点
{
	P0_0=0;
	P1=0xff;//高阻状态输入
	Delay(5);
//检测编码器状态
//	PIN1=0;PIN2=0;PIN3=0;PIN4=0;//手动设置//第二圈第一种可能
	Modle=Modle_Init(PIN1,PIN2,PIN3,PIN4);//初始化模式
			 // 启动舵机 PWM（Timer1，默认 90°）
//	Int1_Init();
	Timer0Init();
	flag1=0;

//  Modle=2;//调试用于固定为某个模式
				Int0_Init_low();
	Delay(10);//防止一开始的干扰、放车的时间
	while(1)
	{
		while(Modle<2)
		{

		while(Modle==0)//A点为起点
		{

					if (((L1==0&&L0==0&&M==0&&R1==1)||(L1==0&&L0==0&&M==0&&R0==1&&R1==1))&&test==2)
					{
						_nop_();_nop_();_nop_();_nop_();_nop_();
					if (((L1==0&&L0==0&&M==0&&R1==1)||(L1==0&&L0==0&&M==0&&R0==1&&R1==1))&&test==2)
					{
						test=3;
						Status=0;
						Motor(6,6);
						Delay(1);		
						Motor(0,0);
						Delay(5);						
						Motor(-5,6);
						while(L1==0||L0==0||M==0||R0==0||R1==0);

						while(L1==1&&L0==1&&M==1&&R0==1&&R1==1);
					}
					}
					if (((L1==1&&M==0&&R0==0&&R1==0)||(L1==1&&L0==1&&M==0&&R0==0&&R1==0))&&test==1)
					{
					_nop_();_nop_();_nop_();_nop_();_nop_();	_nop_();
					if (((L1==1&&M==0&&R0==0&&R1==0)||(L1==1&&L0==1&&M==0&&R0==0&&R1==0))&&test==1)
					{
						Status=1;
						Motor(6,6);
						Delay(1);	
						Motor(0,0);
						Delay(5);						
						Motor(6,-5);
						while(L1==0||L0==0||M==0||R0==0||R1==0);

						while(L1==1&&L0==1&&M==1&&R0==1&&R1==1);
						test=0;//根据题目所示，只需要右转一次，防止T字路口误右转
					}
					}
					Xun();
					
					if(L1==0&&L0==0&&M==0&&R0==0&&R1==0)
					{
						flag1++;
						flag1%=5;//小车在0、1、2、3态之间转化
						switch(flag1)//从A点出发，遇到第一个黑线的时候左转，然后遇到第二次黑线的时候右转，遇到第三次黑线的时候右转
						{
							case 0:break;
							case 1:test=2;Status=0;Motor(6,6);while(L1==0&&L0==0&&M==0&&R0==0&&R1==0);Motor(0,0);Delay(5);Motor(-5,8);while(L1==0||L0==0||M==0||R0==0||R1==0);Motor(0,0);break;
							case 2:Status=1;Motor(6,6);while(L1==0&&L0==0&&M==0&&R0==0&&R1==0);Motor(0,0);Delay(5);Motor(8,-5);while(L1==0||L0==0||M==0||R0==0||R1==0);Motor(0,0);break;
							case 3:Delay(2);break;
//						case 3:while(L1==0&&L0==0&&M==0&&R0==0&&R1==0);break;
							case 4:IN1=1;IN2=1;IN3=1;IN4=1;while(1);
						}
					}				
		}

	/*---------------------------------------------------------------------*/
	/*------------------------------分割线----------------------------------*/
	/*---------------------------------------------------------------------*/
		while(Modle==1)//D点为起点//千万不能在第一个t字路口识别为右转直角
		{

					if (((L1==0&&L0==0&&M==0&&R1==1)||(L1==0&&L0==0&&M==0&&R0==1&&R1==1))&&test2==1)
					{
               _nop_();_nop_();_nop_();_nop_();_nop_();_nop_();
					if (((L1==0&&L0==0&&M==0&&R1==1)||(L1==0&&L0==0&&M==0&&R0==1&&R1==1))&&test2==1)
					{	
						test2=0;
						Status=0;
						Motor(6,6);
Delay(2);		
						Motor(0,0);
						Delay(5);						
						Motor(-5,6);

						while((L1==0||L0==0||M==0||R0==0||R1==0)||(L1==1&&L0==1&&M==1&&R0==1&&R1==1)){if(L1==1&&L0==1&&M==1&&R0==1&&R1==1){Delay(3);if(L1==1&&L0==1&&M==1&&R0==1&&R1==1){break;}}}

						while(L1==1&&L0==1&&M==1&&R0==1&&R1==1);


					}
				}
					if (((L1==1&&L0==0&&M==0&&R0==0&&R1==0)||(L1==1&&L0==1&&M==0&&R0==0&&R1==0))&&test3==1)
					{//有点bug2026年11月29日
						_nop_();_nop_();_nop_();_nop_();_nop_();_nop_();_nop_();_nop_();

						if (((L1==1&&L0==0&&M==0&&R0==0&&R1==0)||(L1==1&&L0==1&&M==0&&R0==0&&R1==0))&test3==1)
						{
							Status=1;
						Motor(6,6);
					Delay(1);									
						Motor(0,0);
						Delay(5);					
					  Motor(6,-5);

						while((L1==0||L0==0||M==0||R0==0||R1==0)||(L1==1&&L0==1&&M==1&&R0==1&&R1==1)){if(L1==1&&L0==1&&M==1&&R0==1&&R1==1){Delay(3);if(L1==1&&L0==1&&M==1&&R0==1&&R1==1){break;}}}
						while(L1==1&&L0==1&&M==1&&R0==1&&R1==1);                                         

							test3=0;
						}
					}
					Xun();
//					if(L1==1&&L0==1&&M==1&&R0==1&&R1==1);//写了这个似乎能避免转弯的时候误扫描出线
					if(L1==0&&L0==0&&M==0&&R0==0&&R1==0)
						{
						flag1++;
//						flag1%=5;//小车在0、1、2、3态之间转化
						switch(flag1)//从A点出发，遇到第一个黑线的时候左转，然后遇到第二次黑线的时候右转，遇到第三次黑线的时候右转
						{
							case 0:break;
							case 1:test3=1;Status=1;Motor(6,6);while(L1==0&&L0==0&&M==0&&R0==0&&R1==0);Motor(0,0);Delay(5);Motor(8,-5);while(L1==0||L0==0||M==0||R0==0||R1==0);test3=1;break;
							case 2:Status=0;Motor(6,6);while(L1==0&&L0==0&&M==0&&R0==0&&R1==0);Motor(0,0);Delay(5);Motor(-5,8);while(L1==0||L0==0||M==0||R0==0||R1==0);break;
						  case 3:Delay(2);break;
							case 4:IN1=1;IN2=1;IN3=1;IN4=1;while(1);
						}	
					}	
		}	
	}
		Round2();//第二圈
	}
	
}

	/*---------------------------------------------------------------------*/
	/*------------------------------中断-----------------------------------*/
	/*---------------------------------------------------------------------*/
void Timer0_Routine (void) interrupt 1//pwm，感觉可以优化成十挡的形式，会不会减少一点定时器对单片机的占用
{
	Count0++;
	Count0 %=10;
	if(Count0 < DutyR)
	{
		ENB = 1;
	}
	else if(Count0<10)
	{
		ENB = 0;
	}
	if(Count0 < DutyL)
	{
		ENA = 1;
	}
	else if(Count0<10)
	{
		ENA = 0;
	}			
}
/* 第二圈：取球点停靠 = 刹车后等裁判拿走盒子再继续；放球区终点 = 刹车后一直停住 */
void Int0_Routine(void) interrupt 0
{
	IR_flag++;                       // 第 N 次扫到盒子（取球盒或放球区盒子）→ IR_flag = N（Round2 里初值置 0）
	if (Modle == 0||Modle == 1)      // 第一圈：红外只做避障，直接刹停
	{
		IN1=1;IN2=1;IN3=1;IN4=1;
	}
	else                             // 第二圈：按模式在对应事件序号上停车
	{
		/*
		 * 事件序号 = 第几次扫到盒子（右侧红外；1 个盒子 = 1 次事件，被取走后不再触发）
		 * 放球区盒子在 A、D 之间：跑的过程中经过右端会扫到 1 次（只计数、不停），
		 * 最后到终点再扫到 1 次（停住 = 终点）；其余取球点扫到后停住、等盒子被拿走再走。
		 * Modle 2 = 125 : 取球 1,2,6；终点 7
		 * Modle 3 = 135 : 取球 1,3,6；终点 7
		 * Modle 4 = 245 : 取球 2,5,6；终点 7
		 * Modle 5 = 345 : 取球 3,5,6；终点 7
		 * --- 抽到6（新路线）：6 取球后 T 字路口左转 -> 左上直道 -> 左弧 -> 底部东行 -> 经 A -> 右端弧 -> 放球区盒子终点停
		 * 抽到6 事件：1=6(开局上中缝,路过) 2=1 3=2 4=3 5=放球区盒子(A->D 途中,路过) 6=4 7=1(仅没抽到1时,路过) 8=6(取球停)
		 * Modle 6 = 126 : 取球 2,3,8；终点 9   （1,2,3 都已取走，回程没有别的盒子）
		 * Modle 7 = 136 : 取球 2,4,8；终点 10  （回程经过 2 的盒子：事件9，路过不停）
		 * Modle 8 = 246 : 取球 3,6,8；终点 11  （回程经过 1、3 的盒子：事件9、10，路过不停）
		 * Modle 9 = 346 : 取球 4,6,8；终点 11  （回程经过 1、2 的盒子：事件9、10，路过不停）
		 */
		switch (Modle)
		{
			case 2:  // 125
				if (IR_flag==1||IR_flag==2||IR_flag==6) { IN1=1;IN2=1;IN3=1;IN4=1; while(P3_2==0); }
				if (IR_flag==8) { IN1=1;IN2=1;IN3=1;IN4=1; while(1); }
				break;
			case 3:  // 135
				if (IR_flag==1||IR_flag==3||IR_flag==6) { IN1=1;IN2=1;IN3=1;IN4=1; while(P3_2==0); }
				if (IR_flag==8) { IN1=1;IN2=1;IN3=1;IN4=1; Servo_Init();while(1); }
				break;
			case 4:  // 245
				if (IR_flag==2||IR_flag==5||IR_flag==6) { IN1=1;IN2=1;IN3=1;IN4=1; while(P3_2==0); }
				if (IR_flag==8) { IN1=1;IN2=1;IN3=1;IN4=1;Servo_Init(); while(1); }
				break;
			case 5:  // 345
				if (IR_flag==3||IR_flag==5||IR_flag==6) { IN1=1;IN2=1;IN3=1;IN4=1; while(P3_2==0); }
				if (IR_flag==8) { IN1=1;IN2=1;IN3=1;IN4=1;Servo_Init(); while(1); }
				break;
				
				
				
			case 6:  // 126
				if (IR_flag==2||IR_flag==3||IR_flag==8) { IN1=1;IN2=1;IN3=1;IN4=1; while(P3_2==0); }
				if (IR_flag==9) { IN1=1;IN2=1;IN3=1;IN4=1; Servo_Init();while(1); }
				break;
			case 7:  // 136
				if (IR_flag==2||IR_flag==4||IR_flag==8) { IN1=1;IN2=1;IN3=1;IN4=1; while(P3_2==0); }
				if (IR_flag==10) { IN1=1;IN2=1;IN3=1;IN4=1; Servo_Init();while(1); }
				break;
			case 8:  // 246
				if (IR_flag==3||IR_flag==6||IR_flag==8) { IN1=1;IN2=1;IN3=1;IN4=1; while(P3_2==0); }
				if (IR_flag==11) { IN1=1;IN2=1;IN3=1;IN4=1;Servo_Init(); while(1); }
				break;
			case 9:  // 346
				if (IR_flag==4||IR_flag==6||IR_flag==8) { IN1=1;IN2=1;IN3=1;IN4=1; while(P3_2==0); }
				if (IR_flag==11) { IN1=1;IN2=1;IN3=1;IN4=1; Servo_Init();while(1); }
				break;
			default: break;
		}
	}
}
//看能不能结合Modle的条件来分情况执行不同的停车策略

	/*---------------------------------------------------------------------*/
	/*------------------------------分界线---------------------------------*/
	/*---------------------------------------------------------------------*/


