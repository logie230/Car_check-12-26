//#include <REGX52.H>
//sbit SERVO = P0^7;
//volatile int Count=0,Duty=5,ct=0;
//void Timer1Init(void)		//100微秒@11.0592MHz
//{

//	TMOD &= 0x0F;		//设置定时器模式
//	TMOD |= 0x20;		//设置定时器模式
//	TL1 = 0xA4;		//设置定时初值
//	TH1 = 0xA4;		//设置定时重载值
//	TF1 = 0;		//清 除TF1标志
//	TR1 = 1;		//定时器1开始计时
//	
//	EA=1;
//	ET1=1;
//	PT1 = 0; 
//}


//void main()
//{
//	Timer1Init();
//	while(1)
//	{
//		P2_1=0;
//		if(P3_1==0)
//		{
//			while(P3_1==0);
//			ct++;
//			ct%=4;
//			if (ct==0)
//			{
//					Duty =5;
//			}
//			if (ct==1)
//			{
//					Duty =11;
//			}
//				if (ct==2)
//			{
//					Duty =13;
//			}
//				if (ct==3)
//			{
//					Duty =15;
//			}
//		}
//	}

//}


//void time1_Rouine() interrupt 3
//{
//	P2_0=0;
//if (++Count >= 200) Count = 0;
//	if (Count <Duty)
//	{
//	 SERVO=1;
//	}
//	else
//	{
//	 SERVO=0;
//	}
//}