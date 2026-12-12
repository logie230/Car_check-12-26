#include "ALLHEAD.H"
extern int DutyR,DutyL;
void Motor(int speed1,speed2)
{
	if(speed1>0)
	{
		IN1=1;
		IN2=0;		
		DutyL=speed1;
	}
	
		else if(speed1<0)
	{
		IN1=0;
		IN2=1;
		DutyL=-speed1;
	}
	else if(speed1==0)
	{
		IN1=1;
		IN2=1;
		DutyL=0;
	}

	
	if(speed2>0)
	{
		IN3=1;
		IN4=0;
		DutyR=speed2;
	}                                                                                                                                                                                                                                                                                                                                                                                     
	
		else if(speed2<0)
	{
		IN3=0;
		IN4=1;
		DutyR=-speed2;
	}
	else if(speed2==0)
	{
		IN3=1;
		IN4=1;
		DutyR=0;
	}
}



