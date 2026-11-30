#include <REGX52.H>
#define uchar unsigned char
#define uint unsigned int
delay(uint i){while(i--);}

sbit MotorCW=P2^6;	  sbit MotorOut=P2^7;
#define MotorOn 1	 /* 电机转 */
#define MotorOff 0	 /* 电机停 */

sbit wr=P2^2;sbit cs1=P2^0;sbit cs2=P2^1;
#define LEDdata P0	 /* 显示数据线 */
uchar code LEDcode[]=  //段码
	{0xc0,0xf9,0xa4,0xb0,0x99,0x92,0x82,0xf8,0x80,0x90,0xff};
uchar buf[8]={10,10,10,10,10,10,10,10};	  //显示缓存
void display(void)		 //数码管动态扫描显示函数
{
	uchar i,j=0x7f;
	for(i=0;i<8;i++){
		cs1=0;cs2=1;LEDdata=LEDcode[buf[i]];wr=1;wr=0;
		cs1=1;cs2=0;LEDdata=j;    wr=1;wr=0;
		delay(100);	j=(j>>1)|0x80;
		cs1=cs2=0;	LEDdata=0xff; wr=1;wr=0;
	}					 
}
uchar MotorCount;  	  //脉冲计数
main(){
	MotorCount=0;	  //计数初值
	TL0=(65536-8)%256;
	TH0=(65536-8)/256;
	TMOD=0x05;		  //T0计数方式1
	EA=ET0=TR0=1;
	MotorCW=MotorOn;  //电机开始转动
	while(1){
		/** 满20转，电机停 **/
		if(MotorCount>=20){
			MotorCW=MotorOff; //关电机
			TR0=0;            //计数停
		}
		/* 显示处理 */
		buf[0]=(MotorCount*8+TL0-256+8)/100; //孔数
		buf[1]=(MotorCount*8+TL0-256+8)/10%10;
		buf[2]=(MotorCount*8+TL0-256+8)%10;
		
		buf[6]=MotorCount/10; //转数
		buf[7]=MotorCount%10;
		display();
	}
}
count0()interrupt 1
{	TL0=(65536-8)%256;//计数8次，中断一次
	TH0=(65536-8)/256;
	MotorCount++;     //每中断一次，计数加1
}				  