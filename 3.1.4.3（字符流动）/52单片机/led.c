#include <REGX52.H>
#include <intrins.h>
#define uchar unsigned char
#define uint unsigned int
/********  延时函数  ********/
delay(uint i){while(i--);}
/*****   数码管显示子程序开始   *****/
sbit wr=P3^0;sbit cs1=P3^1;sbit cs2=P3^2;
#define LEDdata P0
uchar code LEDcode[]={0xc0,0xf9,0xa4,0xb0,0x99,0x92,0x82,0xf8,0x80,0x90};
uchar buf[8]={7,6,5,4,3,2,1,0};	 //显示缓存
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
main(){
	uchar i,temp,count=0;
	while(1){
		display();	 //显示测试
		if(++count==50){
			count=0;
			temp=buf[0];
			for(i=0;i<7;i++)buf[i]=buf[i+1];
			buf[7]=temp;
		}
	}
}