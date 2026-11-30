#include <REGX52.H>
#include "intrins.h"
#include "string.h"
#include "RTX51TNY.H"
#define  uchar unsigned char
#define  uint unsigned int
extern void delay(uint i);
extern uchar gStep,c;
extern uint qCount;

sbit cs1=P1^5;sbit cs2=P1^6;sbit wr=P1^7;

uchar code Tab_index[]="0123456789 -ErP"; //段码字符索引
uchar code Table[]={				   //段码表
     0xC0,0xF9,0xA4,0xB0,0x99,0x92,0x82,0xF8,0x80,0x90,
     0xFF,0xbf,0x86,0xaf,0x8c
};
uchar Buf[8]; //显示缓存数组
/* 动态扫描显示函数 */
void display() 
{
	uchar i=0,j=0x7f;
	for(i=0;i<8;i++){
		cs1=0;cs2=1;P0=Table[Buf[i]];wr=1;wr=0;
       	cs1=1;cs2=0;P0=j;wr=1;wr=0;
		j=_cror_(j,1);delay(40);
		P0=0xff;cs1=cs2=0;wr=1;wr=0;
	}
	cs1=cs2=1;
}
/* 字符串显示处理，c为起始位置，s指向字符串 */
void strDisp(uchar c,uchar *s){
	uchar i;
	for(i=0;s[i]!=0&&(c+i)<8;i++)
		Buf[c+i]=strpos(Tab_index,s[i]);
}
/* 计数送显示缓冲区 */
countToBuf(){
	Buf[4]=qCount/1000;
	Buf[5]=qCount/100%10;
	Buf[6]=qCount/10%10;
	Buf[7]=qCount%10;
}
/* 工作状态显示任务函数 */
void disp_task() _task_ 1{ 	
	while(1){
		switch(gStep){
			case 0:	 //开机界面
				strDisp(0,"00000000");
				break;
			case 1:	 //设置界面
				strDisp(0,"    ");
				countToBuf();
				break;
			case 2:	//抓球界面
				strDisp(0,"    ");
				countToBuf();
				break;
			case 3:	//停止界面
				strDisp(0,"        ");				
				break;
			case 4:	//暂停界面
				strDisp(0,"PPP ");
				countToBuf();
				break;
			case 5:	//错误界面
				if(c<10)strDisp(0,"Err ");
				else 	strDisp(0,"    ");
				countToBuf();
				break;
		}
		display();
		os_switch_task(); 
	}
}