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
void display(viod)		 //数码管动态扫描显示函数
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
	bit bM=MotorOut;  //记录光耦信号线初始状态
	MotorCount=0;	  //计数初值
	MotorCW=MotorOn;  //电机开始转动
	while(1){
		/** 检查光电信号	**/			
		if(bM!=MotorOut&&MotorOut==0){ //孔进入光耦
			bM=MotorOut;
			MotorCount++;				
		}
		if(bM!=MotorOut&&MotorOut==1)  //孔离开光耦
			bM=MotorOut;
		/** 满20转，电机停 **/
		if(MotorCount>=20*8)MotorCW=MotorOff;
		/* 显示处理 */
		buf[0]=MotorCount/100;	 //计数值
		buf[1]=MotorCount/10%10;
		buf[2]=MotorCount%10;
		buf[6]=(MotorCount/8)/10; //转数
		buf[7]=(MotorCount/8)%10;
		display();
	}
}