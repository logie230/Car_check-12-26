#include "ALLHEAD.H"
extern volatile int Modle,flag1,avoid=0;
extern volatile int IR_flag;
extern Status;
void Int0_Init_edgedown(void)//红外
{
	IT0=1;//下降沿触发外部中断
	EX0=1;//开启外部中断0
	EA=1;//允许外部中断
	IE0=0;//清零标志位
	PX0=1;//允许开启外部中断0
	
}
//右转一次的限制位
void Round2(void)
{
//	IT0=1;
	avoid =0;
	IR_flag=1;
	while(Modle>1)
	{//可以在这里进行第二圈的初始化
		volatile char test4=0,test5=0;
		Int0_Init_edgedown();
		while(Modle==2||Modle==3||Modle==4||Modle==5)
		{
/*
首先在循迹的基础上加入左转直角第一次先屏蔽，第二次再执行			
*/
					if (((L1==1&&L0==1&&M==1&&R1==0)||(L1==1&&L0==1&&M==1&&R0==0&&R1==0))&&test4==2&&avoid==0)
					{
						Status=0;
						Motor(0,0);
						Delay(5);
						Motor(-5,6);
						while((L1==1||L0==1||M==1||R0==1||R1==1)||(L1==0&&L0==0&&M==0&&R0==0&&R1==0)){if(L1==0&&L0==0&&M==0&&R0==0&&R1==0){Delay(3);if(L1==0&&L0==0&&M==0&&R0==0&&R1==0){break;}}}
						while(L1==0&&L0==0&&M==0&&R0==0&&R1==0);
						Motor(0,0);
					}
					if (((L1==0&&M==1&&R0==1&&R1==1)||(L1==0&&L0==0&&M==1&&R0==1&&R1==1))&&test4==0&&avoid==0)
					{
						Status=1;
						Motor(0,0);
						Delay(5);
						Motor(6,-5);
						while((L1==1||L0==1||M==1||R0==1||R1==1)||(L1==0&&L0==0&&M==0&&R0==0&&R1==0)){if(L1==0&&L0==0&&M==0&&R0==0&&R1==0){Delay(3);if(L1==0&&L0==0&&M==0&&R0==0&&R1==0){break;}}}
						while(L1==0&&L0==0&&M==0&&R0==0&&R1==0);
						Motor(0,0);
						test4++;
					}
					Xun();
					
					if(L1==1&&L0==1&&M==1&&R0==1&&R1==1)
					{
						flag1++;
						switch(flag1)
						{
							case 0:break;
							case 1:Status=0;Motor(0,0);Delay(5);Motor(-5,8);while(M==0);Motor(0,0);break;
							case 2:Delay(2);break;
//						case 3:while(L1==1&&L0==1&&M==1&&R0==1&&R1==1);break;
							case 3:Delay(2);test4++;break;
							case 4:Status=0;Motor(0,0);Delay(5);Motor(-5,8);while(M==0);Motor(0,0);avoid=1;break;			
							case 5:Delay(10);Motor(-3,8);Delay(11);Motor(5,5);Delay(5);IN1=1;IN2=1;IN3=1;IN4=1;while(1);
						}
					}				
		}
		
		
			while(Modle==6||Modle==7||Modle==8||Modle==9)//抽到6点的路线
		{

			while(1)
			{			
				if(L1==1&&L0==1&&M==1&&R0==1&&R1==1)
					{
						flag1++;

						switch(flag1)
						{
							case 0:break;
							case 1:Status=0;Motor(0,0);Delay(5);Motor(-5,8);while(M==0);Motor(0,0);break;
							case 2:Motor(7,7);Delay(2);break;
							case 3:avoid=2;test5=0;Motor(7,7);Delay(2);break;//让他过黑线的时候不要乱转
							case 4:Status=1;Motor(0,0);Delay(5);Motor(8,-5);while(M==0);Motor(0,0);break;			
							case 5:Delay(10);Motor(8,-3);Delay(11);Motor(5,5);Delay(5);IN1=1;IN2=1;IN3=1;IN4=1;while(1);
						}
					}
					if (((L1==1&&L0==1&&M==1&&R0==0&&R1==0))&&avoid==2)//左转、检测到左转先
					{
							_nop_();_nop_();_nop_();_nop_();_nop_();
					if (((L1==1&&L0==1&&M==1&&R0==0&&R1==0))&&avoid==2)
					{

						if(test5==1)
						{
						Status=0;
						Motor(0,0);
							
					  Delay(5);
						Motor(-5,6);
						while((L1==1||L0==1||M==1||R0==1||R1==1)||(L1==0&&L0==0&&M==0&&R0==0&&R1==0)){if(L1==0&&L0==0&&M==0&&R0==0&&R1==0){Delay(3);if(L1==0&&L0==0&&M==0&&R0==0&&R1==0){break;}}}
						while(L1==0&&L0==0&&M==0&&R0==0&&R1==0);                                                                                                  
						Motor(0,0);
						test5++;
						avoid++;
						}
						else if (test5!=1)
						{
							test5++;
						Delay(2);

						}
					}
				}
					if (((L1==0&&M==1&&R0==1&&R1==1)||(L1==0&&L0==0&&M==1&&R0==1&&R1==1))&&(test4==0&&avoid==0))//右转
					{
						_nop_();_nop_();_nop_();_nop_();_nop_();
						if (((L1==0&&M==1&&R0==1&&R1==1)||(L1==0&&L0==0&&M==1&&R0==1&&R1==1))&&(test4==0&&avoid==0))
					  {
							
							
							
							
							avoid++;
							Status=1;
						Motor(0,0);
						Delay(5);
						Motor(6,-5);
						while((L1==1||L0==1||M==1||R0==1||R1==1)||(L1==0&&L0==0&&M==0&&R0==0&&R1==0)){if(L1==0&&L0==0&&M==0&&R0==0&&R1==0){Delay(3);if(L1==0&&L0==0&&M==0&&R0==0&&R1==0){break;}}}
						while(L1==0&&L0==0&&M==0&&R0==0&&R1==0);
						Motor(0,0);
							test4++;
						}
					}
					Xun();
					

				}					
		}
		
	}
}

//预计这个最后的delay会被定时器来代替