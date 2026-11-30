#include <REGX52.H>
#define uchar unsigned char
#define uint unsigned int
sbit Q1=P3^0;sbit Q2=P3^1;sbit Q3=P3^2;sbit Q4=P3^3;
#define LEDdat P0
delay(uint i){while(i--);}
uchar code LEDcode[]={
	0xc0,0xf9,0xa4,0xb0,0x99,0x92,0x82,0xf8,0x80,0x90,
	0xff,0x86,0x8c,0xbf};
uchar Buf1[4]={1,2,3,4}, Buf2[4]={11,13,13,13};
uchar Buf3[8]={10,3,5,7,12,1,10,10};
/************* 显示函数 ************/
/*参数：p[]是数组参数              */
display(uchar p[]){
	LEDdat=LEDcode[p[3]];Q1=0;delay(50);Q1=1;
	LEDdat=LEDcode[p[2]];Q2=0;delay(50);Q2=1;
	LEDdat=LEDcode[p[1]];Q3=0;delay(50);Q3=1;
	LEDdat=LEDcode[p[0]];Q4=0;delay(50);Q4=1;
}
/* 测试显示的主函数 */
main(){
	uchar i;
	while(1){
		for(i=0;i<250;i++)display(Buf1);//显示1234
		for(i=0;i<250;i++)display(Buf2);//显示E---
		for(i=0;i<250;i++)display(Buf3);//显示 357
		for(i=0;i<250;i++)display(Buf3+4);//显示P1
	}
}
/**
display(uchar *p){
	LEDdat=LEDcode[*(p+3)];Q1=0;delay(50);Q1=1;
	LEDdat=LEDcode[*(p+2)];Q2=0;delay(50);Q2=1;
	LEDdat=LEDcode[*(p+1)];Q3=0;delay(50);Q3=1;
	LEDdat=LEDcode[*(p+0)];Q4=0;delay(50);Q4=1;
}
main(){
	uchar i;
	while(1){
		for(i=0;i<250;i++)display(&Buf1[0]);//显示1234
		for(i=0;i<250;i++)display(&Buf2[0]);//显示E---
		for(i=0;i<250;i++)display(&Buf3[0]);//显示 357
		for(i=0;i<250;i++)display(&Buf3[4]);//显示P1
	}
}
**/