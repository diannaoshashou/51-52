#include <REGX52.H>
#define on 0
#define off 1
sbit SW=P2^0;  sbit LED=P1^0;
void delay(unsigned int i){ while(i--);}
unsigned char c=0,t60=0; //定时计数
main(){
	TMOD=0x10;	  //T1方式1，16位定时
	EA=ET1=TR1=1; //开中断，开T1定时
	while(1){
		//按钮程序
		if(SW==0){
			delay(200);
			if(SW==0){
				 while(SW==0);
				 t60=60;  //按下按钮且释放后开始计时60秒
			}
		}
		//灯的控制
		if(t60>0)LED=on;  //计时值大于0，灯就亮
		else LED=off;	  //倒计时为0，灯灭
	}
}
//定时器1中断函数
time1() interrupt 3
{
	TL1=(65536-50000)%0x100;  //重新设置初值
	TH1=(65536-50000)/0x100;
	c++; 					  //计数
	if(c>=20){				  //20次为1秒
		c=0;
		if(t60>0)t60--;	 //60秒倒计时，每秒减1，直到0为止
	}
}