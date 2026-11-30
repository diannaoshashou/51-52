#include <REGX52.H>
#include "intrins.h"
#include<absacc.h>
#define uchar unsigned char
#define uint unsigned int
delay(uint i){	while(--i);}
sbit cp=P3^0; sbit E8=P3^1; sbit E1=P3^2;
#define LED8 P0
uchar code dis_code[]={														
0xC0,0xF9,0xA4,0xB0,0x99,0x92,0x82,0xF8,0x80,0x90,0x88,0x83,0xc6,0xa1,0x86,0x8e, /*0～F无小数点*/
0x40,0x79,0x24,0x30,0x19,0x12,0x02,0x78,0x00,0x10,0x08,0x03,0x46,0x21,0x06,0x0e, /*0～F有小数点*/
0xFF};
uchar Buf[8]={0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20}; //显示缓存数组
//显示子程序
void display(void){
	uchar i,j;
	j=0xFE;
	for(i=0;i<8;i++){
		E8=0;E1=1;	LED8=dis_code[Buf[7-i]];cp=1;cp=0;
		E8=1;E1=0;	LED8=j;	cp=1;cp=0;
		delay(300);	j=(j<<1)+1;
		E8=E1=0; 	LED8=0xff; 	cp=1;cp=0;
	}
	E1=E8=1;
}

/* 定义ADC0809地址 */
#define IN(i) XBYTE[i<<8]
void main(){
	int adNumber=IN(0); //试读，并起动0通道转换
	while(1){	
		adNumber=IN(0); //读0通道数据，并起动下一次转换
		//换算，255——5000mV，50mV对应1度
		adNumber=adNumber*1000./255;
		Buf[0]=adNumber/100%10;
		Buf[1]=adNumber/10%10+16;//添加小数点
		Buf[2]=adNumber%10;		
		display();	   //显示
	}
}

