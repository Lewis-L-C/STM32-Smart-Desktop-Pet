#include "stm32f10x.h"                  // Device header
#include "Servo.h"
#include "Delay.h"
#include "BlueTooth.h"

	/*舵机位置
	    1        2
	
	

	
	    3        4
	*/
	
	//舵机充当腿，基于站立角度(前腿20°,后腿160°)调整其他动作

#define Chongfunumber 2  //动作重复次数

uint16_t PAnumbers=Chongfunumber;//动作重复次数

uint16_t TiaoTurn=0;
uint16_t TiaoTurn2=0;

void Action_relaxed_getdowm(void)
{
	Servo_Angle1(20);
	Servo_Angle2(20);
	Delay_ms(80);
	Servo_Angle3(160);
	Servo_Angle4(160);
}

void Action_upright(void)//站立
{
	Servo_Angle1(20);
	Servo_Angle2(20);
	Delay_ms(80);
	Servo_Angle3(160);
	Servo_Angle4(160);
	
	if(WeiBa==1)
	{
		Action_Mode=9;
	}
}

void Action_upright2(void)//站立
{
	Servo_Angle3(160);
	Servo_Angle4(160);
	Delay_ms(80);
	Servo_Angle1(20);
	Servo_Angle2(20);
	
	if(WeiBa==1)
	{
		Action_Mode=9;
	}
}

void Action_getdowm(void)//趴下
{
	Servo_Angle1(20);
	Servo_Angle2(20);
	Delay_ms(80);
	Servo_Angle3(20);    // 后腿也向前
	Servo_Angle4(20);
	
	if(WeiBa==1)
	{
		Action_Mode=9;
	}
}

void Action_Push_Allup(void)//俯卧撑（全下）
{
	Servo_Angle1(20);
	Servo_Angle2(20);
	Delay_ms(80);
	Servo_Angle3(90);    // 后腿中间位置
	Servo_Angle4(90);

	
	if(WeiBa==1)
	{
		Action_Mode=9;
	}
}

void Action_Push_Halfup(void)//俯卧撑（半下）
{
	Servo_Angle1(40);    // 前腿稍抬起
	Servo_Angle2(40);
	Delay_ms(80);
	Servo_Angle3(90);    // 后腿中间位置
	Servo_Angle4(90);

	
	if(WeiBa==1)
	{
		Action_Mode=9;
	}
}

void Action_Push_HalfHalfup(void)//俯卧撑（半半下）
{
	Servo_Angle1(60);    // 前腿更高
	Servo_Angle2(60);
	Delay_ms(80);
	Servo_Angle3(90);    // 后腿中间位置
	Servo_Angle4(90);

	
	if(WeiBa==1)
	{
		Action_Mode=9;
	}
}

void Action_Stomp_Forceful(void)//强力跺脚
{
	while(Action_Mode == 16)
	{
		PAnumbers = Chongfunumber * 2;  // 增加重复次数
		
		while((PAnumbers || Sustainedmove) && Action_Mode == 16)
		{
			// 快速抬起右前腿
			Servo_Angle1(60);
			Delay_ms(100);
			if(Action_Mode != 16) break;
			
			// 快速用力踩下
			Servo_Angle1(0);
			Delay_ms(50);  // 快速踩下制造震动感
			if(Action_Mode != 16) break;
			
			// 短暂停顿
			Delay_ms(100);
			if(Action_Mode != 16) break;
			
			// 快速抬起左前腿
			Servo_Angle2(60);
			Delay_ms(100);
			if(Action_Mode != 16) break;
			
			// 快速用力踩下
			Servo_Angle2(0);
			Delay_ms(50);  // 快速踩下制造震动感
			if(Action_Mode != 16) break;
			
			// 短暂停顿
			Delay_ms(100);
			if(Action_Mode != 16) break;
			
			// 双前腿同时跺脚
			Servo_Angle1(40);
			Servo_Angle2(40);
			Delay_ms(150);
			if(Action_Mode != 16) break;
			
			Servo_Angle1(0);
			Servo_Angle2(0);
			Delay_ms(100);
			if(Action_Mode != 16) break;
			
			// 恢复站立
			Servo_Angle1(20);
			Servo_Angle2(20);
			Delay_ms(200);
			if(Action_Mode != 16) break;
			
			PAnumbers--;
		}
		
		if(Sustainedmove != 1 && Action_Mode == 16)
			Action_Mode = 2;
	}
}

void Action_sit(void)//坐下
{
	Servo_Angle1(90);    // 前腿直立
	Servo_Angle2(90);
	Delay_ms(80);
	Servo_Angle3(20);    // 后腿向前收起
	Servo_Angle4(20);

	
	if(WeiBa==1)
	{
		Action_Mode=9;
	}
}

void Action_advance(void)//前进
{
	while(Action_Mode==4)
	{
		PAnumbers=Chongfunumber;
			while((PAnumbers || Sustainedmove)&& Action_Mode==4)
			{
				Servo_Angle2(60);	// 左前腿抬起
				Servo_Angle3(120); // 右后腿抬起
				Delay_ms(SpeedDelay);
				if(Action_Mode!=4)break;
				Servo_Angle1(0);	// 右前腿向前
				Servo_Angle4(180); // 左后腿向前
				Delay_ms(SpeedDelay);
				if(Action_Mode!=4)break;
				Servo_Angle2(20);	// 左前腿放下
				Servo_Angle3(160); // 右后腿放下
				Delay_ms(SpeedDelay);
				if(Action_Mode!=4)break;
				Servo_Angle1(20);	// 右前腿收回
				Servo_Angle4(160); // 左后腿收回
				Delay_ms(SpeedDelay);
				if(Action_Mode!=4)break;
		
				Servo_Angle1(60);	// 右前腿抬起
				Servo_Angle4(120); // 左后腿抬起
				Delay_ms(SpeedDelay);
				if(Action_Mode!=4)break;
				Servo_Angle2(0);	// 左前腿向前
				Servo_Angle3(180); // 右后腿向前
				Delay_ms(SpeedDelay);
				if(Action_Mode!=4)break;
				Servo_Angle1(20);	// 右前腿放下
				Servo_Angle4(160); // 左后腿放下
				Delay_ms(SpeedDelay);
				if(Action_Mode!=4)break;
				Servo_Angle2(20);	// 左前腿收回
				Servo_Angle3(160); // 右后腿收回
				Delay_ms(SpeedDelay);
				if(Action_Mode!=4)break;
				
				PAnumbers--;
			}
			if(Sustainedmove!=1 && Action_Mode==4)
				Action_Mode=2;
	}
}

void Action_back(void)//后退
{
	while(Action_Mode==5)
	{
		PAnumbers=Chongfunumber;
		while((PAnumbers || Sustainedmove) && Action_Mode==5 )
		{
			Servo_Angle2(0);	// 左前腿向后
			Servo_Angle3(180); // 右后腿向后
			Delay_ms(SpeedDelay);
			if(Action_Mode!=5)break;
			Servo_Angle1(60);	// 右前腿抬起
			Servo_Angle4(120); // 左后腿抬起
			Delay_ms(SpeedDelay);
			if(Action_Mode!=5)break;
			Servo_Angle2(20);	// 左前腿放下
			Servo_Angle3(160); // 右后腿放下
			Delay_ms(SpeedDelay);
			if(Action_Mode!=5)break;
			Servo_Angle1(20);	// 右前腿收回
			Servo_Angle4(160); // 左后腿收回
			Delay_ms(SpeedDelay);
			if(Action_Mode!=5)break;
			
			Servo_Angle1(0);	// 右前腿向后
			Servo_Angle4(180); // 左后腿向后
			Delay_ms(SpeedDelay);
			if(Action_Mode!=5)break;
			Servo_Angle2(60);	// 左前腿抬起
			Servo_Angle3(120); // 右后腿抬起
			Delay_ms(SpeedDelay);
			if(Action_Mode!=5)break;
			Servo_Angle1(20);	// 右前腿放下
			Servo_Angle4(160); // 左后腿放下
			Delay_ms(SpeedDelay);
			if(Action_Mode!=5)break;
			Servo_Angle2(20);	// 左前腿收回
			Servo_Angle3(160); // 右后腿收回
			Delay_ms(SpeedDelay);
			if(Action_Mode!=5)break;
			
			PAnumbers--;
		}
		if(Sustainedmove!=1 && Action_Mode==5)
		Action_Mode=2;
	}
}

void Action_Lrotation(void)//向左旋转
{
	while(Action_Mode==6)
	{
		PAnumbers=Chongfunumber;
		PAnumbers=PAnumbers+Chongfunumber;
		while((PAnumbers || Sustainedmove) && Action_Mode==6)
		{
			Servo_Angle2(60);    // 左前腿抬起
			Servo_Angle3(120);   // 右后腿抬起
			Delay_ms(SpeedDelay);
			if(Action_Mode!=6)break;
			Servo_Angle1(60);    // 右前腿抬起
			Servo_Angle4(120);   // 左后腿抬起
			Delay_ms(SpeedDelay);
			if(Action_Mode!=6)break;
			Servo_Angle2(20);    // 左前腿放下
			Servo_Angle3(160);   // 右后腿放下
			Delay_ms(SpeedDelay);
			if(Action_Mode!=6)break;
			Servo_Angle1(20);    // 右前腿放下
			Servo_Angle4(160);   // 左后腿放下
			Delay_ms(SpeedDelay);
			if(Action_Mode!=6)break;
			
			PAnumbers--;
		}
		if(Sustainedmove!=1 && Action_Mode==6)
		Action_Mode=2;
	}
}

void Action_Rrotation(void)//向右旋转
{
	while(Action_Mode==7)
	{
		PAnumbers=Chongfunumber;
		PAnumbers=PAnumbers+Chongfunumber;
		while((PAnumbers || Sustainedmove)  && Action_Mode==7)
		{
			Servo_Angle1(60);    // 右前腿抬起
			Servo_Angle4(120);   // 左后腿抬起
			Delay_ms(SpeedDelay);
			if(Action_Mode!=7)break;
			Servo_Angle2(60);    // 左前腿抬起
			Servo_Angle3(120);   // 右后腿抬起
			Delay_ms(SpeedDelay);
			if(Action_Mode!=7)break;
			Servo_Angle1(20);    // 右前腿放下
			Servo_Angle4(160);   // 左后腿放下
			Delay_ms(SpeedDelay);
			if(Action_Mode!=7)break;
			Servo_Angle2(20);    // 左前腿放下
			Servo_Angle3(160);   // 右后腿放下
			Delay_ms(SpeedDelay);
			if(Action_Mode!=7)break;
			
			PAnumbers--;
		}
		if(Sustainedmove!=1 && Action_Mode==7)
		Action_Mode=2;
	}
}

void Action_Swing(void)//摇摆
{
	while(Action_Mode==8)
	{
		for(uint8_t i=20;i<160;i++)  // 基于站立角度范围
		{
			Servo_Angle1(i);
			Servo_Angle2(i);
			Servo_Angle3(i);
			Servo_Angle4(i);
			Delay_ms(SwingDelay);
			if(Action_Mode!=8)break;
		}
		for(uint8_t i=160;i>20;i--)
		{
			Servo_Angle1(i);
			Servo_Angle2(i);
			Servo_Angle3(i);
			Servo_Angle4(i);
			Delay_ms(SwingDelay);
			if(Action_Mode!=8)break;
		}
		if(Action_Mode!=8)break;
	}
}

void Action_SwingTail(void)//摇尾巴
{
	Delay_ms(60);
	while(Action_Mode==9)
	{
		for(uint8_t i=30;i<150;i++)
		{
			WServo_Angle(i);
			Delay_ms(SwingDelay);
			if(Action_Mode!=9)break;
		}
		for(uint8_t i=150;i>30;i--)
		{
			WServo_Angle(i);
			Delay_ms(SwingDelay);
			if(Action_Mode!=9)break;
		}
		if(Action_Mode!=9)break;
	}
	Delay_ms(100);
}

void Action_JumpU(void)//向前跳
{
	if(TiaoTurn==0)
	{
		Servo_Angle1(0);    // 右前腿向后
		Servo_Angle4(180);  // 左后腿向后
		Delay_ms(SpeedDelay);
		
		Servo_Angle2(0);    // 左前腿向后
		Servo_Angle3(180);  // 右后腿向后
		Delay_ms(SpeedDelay+80);
		
		Action_Mode=2;
		TiaoTurn=1;
	}
	else
	{
		Servo_Angle2(0);    // 左前腿向后
		Servo_Angle3(180);  // 右后腿向后
		Delay_ms(SpeedDelay);
		
		Servo_Angle1(0);    // 右前腿向后
		Servo_Angle4(180);  // 左后腿向后
		Delay_ms(SpeedDelay+80);
		
		Action_Mode=2;
		TiaoTurn=0;
	}
}

void Action_JumpD(void)//向后跳
{
	if(TiaoTurn2==0){
		Servo_Angle4(180);  // 左后腿向后
		Servo_Angle1(0);    // 右前腿向后
		Delay_ms(SpeedDelay);
	
		Servo_Angle3(180);  // 右后腿向后
		Servo_Angle2(0);    // 左前腿向后
		Delay_ms(SpeedDelay);
	
		Action_Mode=12;
		TiaoTurn2=1;
	}
	else
	{
		Servo_Angle3(180);  // 右后腿向后
		Servo_Angle2(0);    // 左前腿向后
		Delay_ms(SpeedDelay);
	
		Servo_Angle4(180);  // 左后腿向后
		Servo_Angle1(0);    // 右前腿向后
		Delay_ms(SpeedDelay);
	
		Action_Mode=12;
		TiaoTurn2=0;
	}
}

void Action_Hello(void)
{
	Servo_Angle3(20);      // 右后腿向前
	Servo_Angle4(45);      // 左后腿稍向前
	Delay_ms(80);
	Servo_Angle1(90);      // 右前腿直立
	while(Action_Mode==13)
	{
		if(Action_Mode!=13)break;
		for(int i=20;i<=90;i++)  // 左前腿挥手
		{
			if(Action_Mode!=13)break;
			Servo_Angle2(i);
			Delay_ms(SwingDelay);
		}
		for(int i=90;i>20;i--)
		{
			if(Action_Mode!=13)break;
			Servo_Angle2(i);
			Delay_ms(SwingDelay);
		}
		if(Action_Mode!=13)break;
	}
}

void Action_stretch(void)//伸懒腰
{
	Servo_Angle3(90);      // 后腿中间位置
	Servo_Angle4(90);
	Delay_ms(80);
	for(int i=90;i>20;i--)  // 前腿向前伸展
	{
		Servo_Angle1(i);
		Servo_Angle2(i);
		if(Action_Mode!=14)break;
		Delay_ms(15);
	}
	for(int i=20;i<90;i++)  // 前腿收回
	{
		Servo_Angle1(i);
		Servo_Angle2(i);
		if(Action_Mode!=14)break;
		Delay_ms(15);
	}
	for(int i=90;i<160;i++) // 后腿向后伸展
	{
		Servo_Angle3(i);
		Servo_Angle4(i);
		if(Action_Mode!=14)break;
		Delay_ms(15);
	}
	
	for(int i=160;i>90;i--) // 后腿收回
	{
		Servo_Angle3(i);
		Servo_Angle4(i);
		if(Action_Mode!=14)break;
		Delay_ms(15);
	}
	if(Action_Mode==14)
	Action_Mode=15;
}

void Action_Lstretch(void)//后腿拉伸
{
	int breakvalue=1;
	int temp=3;
	while(breakvalue)
	{
		Servo_Angle1(90);      // 右前腿直立
		Servo_Angle2(20);      // 左前腿向前
		Delay_ms(60);
		Servo_Angle4(110);     // 左后腿准备
		for(int i=90;i<180;i++) // 右后腿向后伸展
		{
			if(Action_Mode!=15)break;
			Servo_Angle3(i);
			Delay_ms(6);
		}
		while(temp && Action_Mode==15)
		{
			for(int i=180;i>150;i--) // 右后腿小幅运动
			{
				if(Action_Mode!=15)break;
				Servo_Angle3(i);
				Delay_ms(15);
			}
			temp--;
		}
		if(Action_Mode!=15)break;
		Delay_ms(100);
		Servo_Angle1(90);
		Servo_Angle2(90);
		if(Action_Mode!=15)break;
		Delay_ms(80);
		Servo_Angle3(90);
		Servo_Angle4(90);
		Delay_ms(100);
		if(Action_Mode!=15)break;
		
		temp=3;
		
		Servo_Angle2(90);      // 左前腿直立
		Servo_Angle1(20);      // 右前腿向前
		if(Action_Mode!=15)break;
		Delay_ms(60);
		Servo_Angle3(110);     // 右后腿准备
		for(int i=90;i<180;i++) // 左后腿向后伸展
		{
			if(Action_Mode!=15)break;
			Servo_Angle4(i);
			Delay_ms(6);
		}
		while(temp && Action_Mode==15)
		{
			for(int i=180;i>150;i--) // 左后腿小幅运动
			{
				if(Action_Mode!=15)break;
				Servo_Angle4(i);
				Delay_ms(15);
			}
			temp--;
		}
		if(Action_Mode==15)
		Action_Mode=2;
		
		breakvalue=0;
	}
}
