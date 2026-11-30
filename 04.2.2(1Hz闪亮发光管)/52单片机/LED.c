#include <REGX52.H>
#define off 1
#define on 0
sbit LED=P1^0; 
unsigned char c=0; //定时器溢出计数
main(){
	TL0=(65536-50000)%0x100;
	TH0=(65536-50000)/0x100;
	TMOD=0x01;	  //T0方式1，16位定时
	EA=1;		  //开总中断
	ET0=1;		  //开T0中断
	TR0=1;		  //T0定时开始
	while(1);	  //等待
}
//定时器0中断函数
time0() interrupt 1
{
	TL0=(65536-50000)%0x100;  //重新设置初值
	TH0=(65536-50000)/0x100;
	c++; if(c>=20)c=0;		  //计数，20次为1秒
	if(c<4)LED=on;			  //前4次LED亮
	else LED=off;			  //后16次LED灭
}