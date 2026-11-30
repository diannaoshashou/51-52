#include <REGX52.H>
#include "RTX51tny.h"
#define	uint unsigned int
#define	uchar unsigned char

extern uchar countK1,countK2;
sbit fmq=P1^6;	//蜂鸣器
bit gMod=0;	   //工作模式，0=模式一，1=模式二
bit kFlag=0;   //键按下标志，1=按下
bit erFlag=0;  //无球起动错误标志
uchar k;	   //键值缓存
uchar c,c10,t10=0;   //定时

void delay(uint i){  while(--i); }

//键盘扫描
sbit col0=P0^3;sbit col1=P0^2;sbit col2=P0^1;
sbit row0=P2^7;
uchar key_get(){
	uchar k=0;
	col0=col1=col2=0;row0=1;
	if(row0)goto end;	//无键跳出
	delay(100);		    //消键抖
	if(row0)goto end;   //键确认
	col0=col1=col2=1;row0=0;
	k=!col0?1:!col1?2:!col2?3:0;//扫描	
  end:
	col0=col1=col2=row0=1;	 //释放I/O线
	return k;
}
//任务0 
void main_task() _task_ 0
{
	TMOD=(TMOD&0x0F)|0x10;
    EA=ET1=TR1=1;
	os_create_task(1);//任务序列
	os_create_task(2);
	while(1)
	{
		k=key_get();
		if(k&&kFlag==0){
			kFlag=1;	//键按住标志		
			if(k==3){
				gMod=!gMod;countK1=countK2=0;
			}
		}			
		if(0==key_get())kFlag=0;

		fmq=!erFlag;		
		os_switch_task();		
	}
}
 //定时
time1()interrupt 3 {
	TL1=(65536-50000)%0x100;
	TH1=(65536-50000)/0x100;
	c++;
	if(c>=20){
		c=0;
		if(t10>0)t10--;		
	}
	if(c10>0)c10--;	
}
