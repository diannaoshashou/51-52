#include <REGX52.H>
#include <intrins.h>
#define uchar unsigned char
#define uint unsigned int
/********  声明  ********/
extern delay(uint i);
sbit M=P1^7;
/*****   数码管显示子程序开始   *****/
sbit wr=P3^0;sbit cs1=P3^1;sbit cs2=P3^2;
#define LEDdata P0
uchar code LEDcode[]={
	0xC0,0xF9,0xA4,0xB0,0x99,0x92,0x82,0xF8,0x80,0x90,
	0x40,0x79,0x24,0x30,0x19,0x12,0x02,0x78,0x00,0x10,
	0xFF,0x00,0xbf};
uchar buf[8];	 //显示缓存
display(){
	uchar i,j=0x7f;	
	for(i=0;i<8;i++){
		cs1=0;cs2=1;
		LEDdata=LEDcode[buf[i]];wr=1;wr=0;
		cs1=1;cs2=0;
		LEDdata=j;wr=1;wr=0;
		delay(100);
		j=_cror_(j,1);
		cs1=cs2=0;
		LEDdata=0xff;wr=1;wr=0;
	}					 
}