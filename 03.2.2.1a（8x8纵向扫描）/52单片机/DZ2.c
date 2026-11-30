#include <REGX52.H>
#include "intrins.h"
#define uchar unsigned char
#define uint unsigned int
sbit row0=P3^0;sbit row1=P3^1;sbit col0=P3^2;
sbit col1=P3^3;sbit col2=P3^4;sbit col3=P3^5;
void delay(uint i){while(--i);}
//横向模上下扫描
//“3”的字模数据
uchar code zm[]={0x18,0x24,0x20,0x18,0x20,0x24,0x18,0x00};
void disp8x8_1(){
	uchar i,row=0x01;			
	for(i=0;i<8;i++){
		P0=row;		row0=1;row0=0;	 //送扫描行
		P0=zm[i]; 	col0=1;col0=0;	 //送字模数据
		delay(50);					 //延时
		row=_crol_(row,1);			 //准备扫描下一行
		P0=0;	row0=col0=1;row0=col0=0;  //关显示		
	}
}
void main(){	
	P0=0;
	row0=row1=col0=col1=col2=col3=1;
	row0=row1=col0=col1=col2=col3=0;  //关闭所有显示
	while(1){
		disp8x8_1();	  //测试
	}
}