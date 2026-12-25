/*
如果说小车出去太远，会导致扫到线的时候角度过大，反而会出线

*/
#include "ALLHEAD.H"
extern volatile int Duty,Modle,flag1,avoid=0;
extern volatile int IR_flag;
extern DB,Status;
void self_check(void)//自检程序，让测试舵机是否正常，并让其归位
{
	ET0=0;
	Timer1Init();
	Delay(500);
	Duty =6;
	Delay(500);
	Duty =11;
	Delay(500);
	Duty =13;
	Delay(500);
	Duty =15;
	Delay(500);
	Duty =6;
		Delay(1000);
  ET1=0;
	ET0=1;
}
void Int0_Init_edgedown(void)//红外
{
	IT0=1;//下降沿触发外部中断
	EX0=1;//开启外部中断0
	EA=1;//允许外部中断
	IE0=0;//清零标志位
	PX0=0;//低优先级（让位给舵机 PWM：取球等待期间舵机也能出脉冲）
	
}
//右转一次的限制位
void Round2(void)
{
//	IT0=1;
	avoid =0;
	IR_flag=0;	// 从 0 开始计：第 1 个事件 IR_flag=1（Int0 里先自加再判）
	self_check();
	while(Modle>1)
	{//可以在这里进行第二圈的初始化
		volatile char test4=0,test5=0;
		Int0_Init_edgedown();
		while(Modle==2||Modle==3||Modle==4||Modle==5)
		{
/*
首先在循迹的基础上加入左转直角第一次先屏蔽，第二次再执行			
*/

					if (((L1==0&&L0==0&&M==0&&R0==0&&R1==1)||(L1==0&&L0==0&&M==0&&R0==1&&R1==1))&&test4==2&&avoid==0)//左转
					{
						Status=0;
						Motor(6,6);
//						while(L1==0&&L0==0&&M==0&&R0==0&&R1==0);
//						while(L1==1&&L0==1&&M==1&&R0==1&&R1==1); 
						Delay(1);		
						Motor(0,0);
						Delay(5);
						Motor(-5,6);
						while(L1==0||L0==0||M==0||R0==0||R1==0);
						while(L1==1&&L0==1&&M==1&&R0==1&&R1==1);
						test4++;

					}
					if (((L1==1&&L0==0&&M==0&&R0==0&&R1==0)||(L1==1&&L0==1&&M==0&&R0==0&&R1==0))&&test4==0&&avoid==0)//右转
					{
						Status=1;
						Motor(6,6);

						Delay(1);		
						Motor(0,0);
						Delay(5);
						Motor(6,-5);
						while(L1==0||L0==0||M==0||R0==0||R1==0);
						while(L1==1&&L0==1&&M==1&&R0==1&&R1==1);

						test4++;
					}
					Xun();
					
					if(L1==0&&L0==0&&M==0&&R0==0&&R1==0)
					{
						flag1++;
						switch(flag1)
						{
							case 0:break;
							case 1:Status=0;Motor(6,6);Delay(1);	while(L1==0&&L0==0&&M==0&&R0==0&&R1==0); Motor(0,0);Delay(5);Motor(-5,6);while(L1==0||L0==0||M==0||R0==0||R1==0);Motor(0,0);break;
							case 2:avoid=1;Motor(7,7);Delay(3);break;
//						case 3:while(L1==0&&L0==0&&M==0&&R0==0&&R1==0);break;
							case 3:avoid=0;test4=2;Motor(7,7);Delay(3);break;
							case 4:Status=0;Motor(6,6);Delay(1);	while(L1==0&&L0==0&&M==0&&R0==0&&R1==0); Motor(0,0);Delay(5);Motor(-5,6);while(L1==0||L0==0||M==0||R0==0||R1==0);Motor(0,0);avoid=1;break;			
							case 5:Motor(7,7);Delay(2);break;		
						}
					}				
		}
		
		
		
		
		
		
		
		
			while(Modle==6||Modle==7||Modle==8||Modle==9)//抽到6点的路线
		{
			while(1)
			{			
				if(L1==0&&L0==0&&M==0&&R0==0&&R1==0)
					{
						flag1++;

						switch(flag1)
						{
							case 0:break;
							case 1:Status=0;Motor(6,6);Delay(1);	while(L1==0&&L0==0&&M==0&&R0==0&&R1==0); Motor(0,0);Delay(5);Motor(-5,6);while(L1==0||L0==0||M==0||R0==0||R1==0);Motor(0,0);break;
							case 2:Motor(7,7);Delay(2);break;
							case 3:avoid=2;test5=0;Motor(7,7);Delay(2);break;//让他过黑线的时候不要乱转
							case 4:Status=0;avoid=3;Motor(6,6);Delay(1);	while(L1==0&&L0==0&&M==0&&R0==0&&R1==0); Motor(0,0);Delay(5);Motor(-5,6);while(L1==0||L0==0||M==0||R0==0||R1==0);Motor(0,0);break;	// 6 取球后的 T 字路口：左转（原来右转）；avoid=3 → 之后中间的左转直角不再触发，一直循迹到 A			
							case 5:Motor(7,7);Delay(2);break;		
						}
					}
					if (((L1==0&&L0==0&&M==0&&R0==1&&R1==1)||(L1==0&&L0==0&&M==0&&R0==0&&R1==1))&&avoid==2)//左转、检测到左转先
					{
							_nop_();_nop_();_nop_();_nop_();_nop_();
					if (((L1==0&&L0==0&&M==0&&R0==1&&R1==1)||(L1==0&&L0==0&&M==0&&R0==0&&R1==1))&&avoid==2)
					{

						if(test5==1)
						{
						Status=0;
						Motor(6,6);
Delay(2);
						Motor(0,0);
							
					  Delay(5);
						Motor(-5,6);
						while((L1==0||L0==0||M==0||R0==0||R1==0)||(L1==1&&L0==1&&M==1&&R0==1&&R1==1)){if(L1==1&&L0==1&&M==1&&R0==1&&R1==1){Delay(2);if(L1==1&&L0==1&&M==1&&R0==1&&R1==1){break;}}}
						while(L1==1&&L0==1&&M==1&&R0==1&&R1==1);                                                                                                  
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
					if (((L1==1&&M==0&&R0==0&&R1==0)||(L1==1&&L0==1&&M==0&&R0==0&&R1==0))&&(test4==0&&avoid==0))//右转
					{
						_nop_();_nop_();_nop_();_nop_();_nop_();
						if (((L1==1&&M==0&&R0==0&&R1==0)||(L1==1&&L0==1&&M==0&&R0==0&&R1==0))&&(test4==0&&avoid==0))
					  {
							
							
							
							
							avoid++;
							Status=1;
						Motor(6,6);
						Delay(2);
						Motor(0,0);
						Delay(5);
						Motor(6,-5);
						while((L1==0||L0==0||M==0||R0==0||R1==0)||(L1==1&&L0==1&&M==1&&R0==1&&R1==1)){if(L1==1&&L0==1&&M==1&&R0==1&&R1==1){Delay(2);if(L1==1&&L0==1&&M==1&&R0==1&&R1==1){break;}}}
						while(L1==1&&L0==1&&M==1&&R0==1&&R1==1);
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