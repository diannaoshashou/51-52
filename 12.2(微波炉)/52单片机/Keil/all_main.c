#include <REGX52.H>
#include "RTX51TNY.H"
extern int cx;
sbit Motor=P3^4;	  //转盘电机，1=开
sbit wbLED=P3^3;	  //微波管	，0=开
sbit con=P3^1;		  //门控	，1=开
void delay(unsigned int i){ while(i--);}//公用延时函数
unsigned char c=0,c8,s=0,s10,min=0;		//定时与计数
unsigned char gzFlag=0;	 //工作标志，1=工作
unsigned char wbFlag=0;	 //火力，0=强，1=中，2=弱

void main0() _task_ 0{
	delay(1000);            //等待其它器件复位完成
	TMOD=(TMOD&0x0F)|0x10;	//初始化定时器
    EA=ET1=TR1=1;
	os_create_task(1);		//添加任务到列表
	os_create_task(2);
	os_create_task(3);	
	while(1){
		//微波管控制（LED灯）
		if(!con && gzFlag && (s|min) && cx<95 && 
			(wbFlag==1?(s10<6):(wbFlag==2)?(s10<4):1))wbLED=0;
		else wbLED=1;
		//转盘电机控制
		if(!con&&gzFlag&&(s|min))Motor=1;
		else Motor=0;
		os_switch_task();
	}
}
time1() interrupt 3 {
    TL1=(65536-5*110592/12)%256;
    TH1=(65536-5*110592/12)/256;
    c=(c+1)%20;	c8=(c8+1)%24;
    if(!c&&!con&&gzFlag)
    {
		c=0;s10=(s10+1)%10;
		if(s)s--;
		else {
			s=59;
			if(min)min--;
			else {
				c=s=min=0;
				gzFlag=0;
			}
		}
    }
}