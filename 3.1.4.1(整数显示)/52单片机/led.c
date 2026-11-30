#include <REGX52.H>
#include <intrins.h>
#define uchar unsigned char
#define uint unsigned int
/********  延时函数  ********/
delay(uint i){while(i--);}
/*****   数码管显示子程序开始   *****/
sbit wr=P3^0;sbit cs1=P3^1;sbit cs2=P3^2;
#define LEDdata P0
uchar code LEDcode[]={0xc0,0xf9,0xa4,0xb0,0x99,0x92,0x82,0xf8,0x80,0x90,
					  0x88,0x83,0xc6,0xa1,0x86,0x8e,0xff};
uchar buf[8];	 //显示缓存
display(){
	uchar i,j=0x7f;
	for(i=0;i<8;i++){
		cs1=0;cs2=1;			 //选中段码锁存IC  U3
		LEDdata=LEDcode[buf[i]];wr=1;wr=0;	 //送段码
		cs1=1;cs2=0;			 //选中位选锁存IC  U2
		LEDdata=j;wr=1;wr=0;				 //送位选
		delay(100);				 //延时
		j=_cror_(j,1);			 //位选移位
		cs1=cs2=0;				 //选中U2，U3，准备关显示
		LEDdata=0xff;wr=1;wr=0;	 //送0xff，关显示
	}					 
}
/*****   数码管显示子程序结束   *****/
#define HIDDEN 16   /* 消隐段码号 */
main(){
	uchar a=23;
	uint x=1234;
	buf[0]=x/1000;
	buf[1]=x/100%10;
	buf[2]=x/10%10;
	buf[3]=x%10;
	buf[4]=buf[5]=HIDDEN;
	buf[6]=a/10;
	buf[7]=a%10; 
	while(1){
		display();	 //显示测试
	}
}