#include  "ALLHEAD.H"

/*
 * 舵机 PWM —— Timer1，16 位定时（模式 1），11.0592MHz / 12T（1 计数 ≈ 1.085us）
 *   周期 20ms = 18432 计数；高电平 0.5ms(461) ~ 2.5ms(2304)，1.5ms(1382) = 90°
 *   每个周期只进 2 次中断（高电平结束 / 低电平结束），对主程序占用很小
 * 引脚：ALLHEAD.h 里的 SERVO（默认 P1^7），按实际接线改
 * 优先级：Timer1 高、Int0 低 —— 取球等待（Int0 里 while(P3_2==0)）和终点 while(1) 期间照样出脉冲
 */
#define SERVO_PERIOD_TICKS   18432u   // 20ms
#define SERVO_MIN_TICKS        461u   // 0.5ms ->   0°
#define SERVO_MAX_TICKS       2304u   // 2.5ms -> 180°
#define SERVO_DEFAULT_ANGLE     90u   // 上电初始角度
#define SERVO_ANGLE_TICKS(deg) (SERVO_MIN_TICKS + ((unsigned int)(deg) * 256u) / 25u)  // 0~180° -> 461~2304（约 10.24 计数/度）

static unsigned int  servo_ticks;     // 当前高电平计数（脉宽）
static unsigned char servo_angle;     // 当前角度 0~180
static bit           servo_high;      // 1 = 正在输出高电平

/* 重装 Timer1：ticks 个计数后溢出（16 位手动重装） */
static void Servo_Reload(unsigned int ticks)
{
	unsigned int v;
	v = (unsigned int)(65536UL - ticks);
	TH1 = v >> 8;
	TL1 = v & 0xFF;
}

void Timer1_Routine(void) interrupt 3
{
	if (servo_high)                    // 高电平结束：拉低，等 (20ms - 脉宽)
	{
		SERVO = 0;
		servo_high = 0;
		Servo_Reload(SERVO_PERIOD_TICKS - servo_ticks);
	}
	else                               // 低电平结束：拉高，高电平持续 servo_ticks
	{
		SERVO = 1;
		servo_high = 1;
		Servo_Reload(servo_ticks);
	}
}

void Servo_Init(void)
{
	TR1 = 0;
	TMOD &= 0x0F;                      // 保留 Timer0 的设置（模式 2）
	TMOD |= 0x10;                      // Timer1：模式 1，16 位定时
	SERVO = 0;
	servo_high = 0;
	servo_angle = SERVO_DEFAULT_ANGLE;
	servo_ticks = SERVO_ANGLE_TICKS(servo_angle);
	Servo_Reload(SERVO_PERIOD_TICKS - servo_ticks);   // 先走完一个低电平再出第一个脉冲
	TF1 = 0;
	ET1 = 1;
	PT1 = 0;                           // 高优先级
	TR1 = 1;
	EA = 1;
}

void Servo_SetAngle(unsigned char angle)
{
	if (angle > 180) angle = 180;
	servo_angle = angle;
	servo_ticks = SERVO_ANGLE_TICKS(angle);   // 下一个周期起生效（最多等 20ms）
}

void Servo_MoveTo(unsigned char angle, unsigned char speed_ms)
{
	if (angle > 180) angle = 180;
	while (servo_angle != angle)
	{
		if (servo_angle < angle) servo_angle++;
		else                     servo_angle--;
		servo_ticks = SERVO_ANGLE_TICKS(servo_angle);
		if (speed_ms) Delay(speed_ms);     // 每度停 speed_ms 毫秒（Delay 约 1ms/单位）
	}
}
