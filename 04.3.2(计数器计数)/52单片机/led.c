#include <REGX52.H>
#define uchar unsigned char
#define uint unsigned int
delay(uint i){while(i--);}

sbit MotorCW=P2^6;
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
main(){
	TMOD=0x05;        //T0设置为16位计数方式
	TL0=TH0=0;		  //计数初值为0
	TR0=1;			  //计数开始，光耦信号接P3.4
	MotorCW=MotorOn;  //电机转动开始
	while(1){
		/** 满20转，电机停，计数停 **/
		if(TL0>=20*8){MotorCW=MotorOff;TR0=0;}
		/* 显示处理,因最大只有160，所以不计算 TH0 */
		buf[0]=TL0/100;	 //计数值
		buf[1]=TL0/10%10;
		buf[2]=TL0%10;
		buf[6]=(TL0/8)/10; //转数
		buf[7]=(TL0/8)%10;
		display();
	}
}