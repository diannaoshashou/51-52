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
		delay(100);	j=(j<<1)+1;
		E8=E1=0; 	LED8=0xff; 	cp=1;cp=0;
	}
	E1=E8=1;
}

/* 定义ADC0809引脚 */
sbit AD_EOC=P3^3;
sbit AD_ST=P3^6;	sbit AD_OE=P3^7;
sbit ADA=P2^0;sbit ADB=P2^1;sbit ADC=P2^2;
/* I/O法获取A/D转换值 */
/* 参数：Par为通道号  */
/* 返回：转换结果     */
uchar get_0809(uchar Par){
	uchar temp;
	Par>>=1;ADA=CY;	 //选择输入通道
	Par>>=1;ADB=CY;
	Par>>=1;ADC=CY; 
	AD_ST=0;_nop_();AD_ST=1; //起动转换
	while(!AD_EOC);			 //等待转换结束
	AD_OE=0;temp=P0;AD_OE=1; //读数据
	return temp;
}

#define IN(i) XBYTE[i<<8]
uchar get0809(uint Par){ //扩展地址法
	IN(Par)=0xFF;		 //送通道地址并起动转换
	while(!AD_EOC);		 //等待
	return (IN(Par));	 //返回转换结果
}
void main(){
	uint adNumber;
	while(1){
		adNumber=get_0809(0);	 //读数据
		adNumber=adNumber*500./255;//换算，扩大100倍
		Buf[0]=adNumber/100%10+16; //显示电压
		Buf[1]=adNumber/10%10;
		Buf[2]=adNumber%10;
		
		adNumber=get0809(7);	 //读数据
		adNumber=adNumber*500./255;//换算，扩大100倍
		Buf[5]=adNumber/100%10+16; //显示电压
		Buf[6]=adNumber/10%10;
		Buf[7]=adNumber%10;

		display();
	}
}

