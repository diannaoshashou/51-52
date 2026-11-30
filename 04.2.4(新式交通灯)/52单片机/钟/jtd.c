#include <REGX52.H>
sbit D1=P3^2;sbit D2=P3^3;
sbit clk=P1^7;
unsigned char c=0,s=0;
//延时子程序
void delay(unsigned int a){
  while(--a);
}
//数码管显示(共阳)： 0    1    2    3    4    5    6    7    8    9 
unsigned char code dArr[]={0xC0,0xF9,0xA4,0xB0,0x99,0x92,0x82,0xF8,0x80,0x90};
//显示子程序
void display(void)
{   P2=dArr[s/10];D1=1;D2=0;delay(200);D1=0;		
	P2=dArr[s%10];D1=0;D2=1;delay(200);D2=0;
}
main(){
	TMOD=0x01;
	EA=ET0=1;
	while(1){
		while(clk==0&&TR0==0)display(); //等待拉高，同步起动
		if(TR0==0){TR0=1;}
		if(s==95){s=0,TR0=0;}
		display();
	}
}
time0()interrupt 1
{
	TL0=(65536-50000)%256;
	TH0=(65536-50000)/256;
	c++;
	if(c>=20){
		c=0;
		if(s<95)s++;		
	}
}