#include <REGX52.H> 
#define LED P1
sbit s1=P3^7;//模式开关
sbit k1=P3^6;//保存按钮
unsigned char a[]={0x7F,0xBF,0xDF,0xEF,0xF7,0xFB,0xFD,0xFE};//流水灯数据
unsigned char c=0,ai=0;		 //c定时计数，ai数组下标
delay(unsigned int i){ while(--i); }	   //延时
void main(){
	char k1_count=0;		 //数据保存次数记录
	TMOD=0x01;				 //T0工作模式
	EA=ET0=1;				 //允许中断
	while(1){
		/******保存按钮部分******/
		if(k1==0&&k1_count<8&&s1==0){ //按钮按下并且计数不足8次才进入
			delay(200);				  //延时消键抖动
			if(k1==0){				  //确认键按下
				a[k1_count]=LED;	  //记录一个数据到数组中
				k1_count++;			  //计数加1
				while(k1==0);		  //等待铵键释放
			}
		}		
		/*****流水灯开关控制*****/
		if(s1||k1_count>=8){ TR0=1;}//开关断开或者记录了8个数据开始“流水”
		else{ LED=0xff;TR0=0; }		//否则关闭LED和定时器

		if(s1)k1_count=0;       //开关断开时清0计数，以便重新设置流水灯效果
	}
}
time0()interrupt 1
{
	TL0=(65536-50000)%256;
	TH0=(65536-50000)/256;
	c++;
	if(c==10){		//每0.5秒（12M时钟）流动一次
		c=0;
		LED=a[ai];
		ai=(ai+1)%8;
	}
}