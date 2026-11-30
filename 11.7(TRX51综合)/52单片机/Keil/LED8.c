#include <REGX52.H>
#include "RTX51TNY.H"
#include "intrins.h"
extern delay(unsigned int i);
extern unsigned char c,s,min,hor;	  //外部变量

sbit cp=P1^7;sbit E8=P1^5;sbit E1=P1^4;
unsigned char code dcode[]={
     0xC0,0xF9,0xA4,0xB0,0x99,0x92,0x82,0xF8,0x80,0x90,
     0x40,0x79,0x24,0x30,0x19,0x12,0x02,0x78,0x00,0x10,
     0xFF,0x00,0x7f,0xbf};
void display(void) _task_ 1
{
	unsigned char d8[8]; //显示缓存数组
	unsigned char i=0,j=0x7f;
	while(1){ 
		//获取显示数据
		d8[0]=hor/10; d8[1]=hor%10+10;			//时
		d8[2]=min/10; d8[3]=min%10+10; 			//分
		d8[4]=s/10;d8[5]=s%10;					//秒
		d8[6]=c<10?23:20;d8[7]=c>10?23:20;
		//显示扫描
		for(i=0;i<8;i++){
			E8=0;E1=1;P0=dcode[d8[i]];cp=1;cp=0;//送段码
        	E8=1;E1=0;P0=j;cp=1;cp=0;			//送位码
			j=_cror_(j,1);delay(40);			//延时
			P0=0xff;E8=E1=0;cp=1;cp=0;			//关显示
		}
	    E1=E8=1;
		
		os_switch_task();		//结束自身并运行另一个任务
	}
}