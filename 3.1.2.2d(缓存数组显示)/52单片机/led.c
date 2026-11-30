#include <REGX52.H>
#define uchar unsigned char
#define uint unsigned int
sbit Q1=P3^0;sbit Q2=P3^1;sbit Q3=P3^2;sbit Q4=P3^3;
#define LEDdat P0
delay(uint i){while(i--);}

uchar code LEDcode[]=
{0xc0,0xf9,0xa4,0xb0,0x99,0x92,0x82,0xf8,0x80,0x90,0x86};
uchar Buf[4];       //显存数组
/******** 显示函数只负责显示 *********/
display(){
	LEDdat=LEDcode[Buf[3]];Q1=0;delay(50);Q1=1;
	LEDdat=LEDcode[Buf[2]];Q2=0;delay(50);Q2=1;
	LEDdat=LEDcode[Buf[1]];Q3=0;delay(50);Q3=1;
	LEDdat=LEDcode[Buf[0]];Q4=0;delay(50);Q4=1;
}
/* 测试显示的主函数 */
main(){
	Buf[0]=10;   //准备显示数据 E
	Buf[1]=1;	   //			  1
	Buf[2]=6;	   //			  6
	Buf[3]=8;	   //			  8
	while(1)display();//显示
}