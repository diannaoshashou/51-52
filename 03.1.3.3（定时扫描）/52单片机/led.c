#include <REGX52.H>
#include <intrins.h>
#define uchar unsigned char
#define uint unsigned int
/*****   数码管显示子程序开始   *****/
sbit wr=P3^0;sbit cs1=P3^1;sbit cs2=P3^2;
#define LEDdata P0
uchar code LEDcode[]={0xc0,0xf9,0xa4,0xb0,0x99,0x92,0x82,0xf8,0x80,0x90};
uchar buf[8]={7,6,5,4,3,2,1,0};	 //显示缓存
main(){
	TMOD=0x10;	EA=ET1=TR1=1;  //初始化定时器1，打开中断及启动定时
	while(1);				   //主程序不需要扫描
}
/** 定时1中断函数，负责扫描。每中断一次，移一位 **/
time1()interrupt 3
{
	static uchar LEDi=0;	  //静态变量，记录扫描位置
	TL1=(65536-1000)%0x100;	  //定时器初值，决定扫描速度
	TH1=(65536-1000)/0x100;	
	cs1=cs2=0;
	LEDdata=0xff;wr=1;wr=0;	 //关上次的显示，必须先关显示
	cs1=0;cs2=1;
	LEDdata=LEDcode[buf[LEDi]];wr=1;wr=0;//送段码
	cs1=1;cs2=0;
	LEDdata=_cror_(0x7f,LEDi);wr=1;wr=0;//送位选 
	LEDi=(LEDi+1)%8; //0～7循环
}
