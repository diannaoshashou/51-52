#include <REGX52.H>
sbit RL=P2^6;sbit YL=P2^3;sbit GL=P2^0;
sbit RR=P3^7;sbit YR=P3^4;sbit GR=P3^1;
sbit clk=P1^7;
unsigned char c=0,s=0;
main(){
	TMOD=0x01;
	EA=ET0=1;
	while(1){
		while(clk==0&&TR0==0); //等待拉高，同步起动
		if(TR0==0){TR0=1;}
		if(s<47)     {RL=1;YL=1;GL=0; RR=1;YR=1;GR=0;}
		else if(s<50){RL=1;YL=0;GL=1; RR=1;YR=1;GR=0;}
		else if(s<67){RL=0;YL=1;GL=1; RR=1;YR=1;GR=0;}
		else if(s<70){RL=0;YL=1;GL=1; RR=1;YR=0;GR=1;}
		else if(s<82){RL=0;YL=1;GL=1; RR=0;YR=1;GR=1;}
		else if(s<85){RL=0;YL=1;GL=1; RR=0;YR=1;GR=1;}
		else if(s<95){RL=0;YL=1;GL=1; RR=0;YR=1;GR=1;}
		else if(s==95){s=0,c=0,TR0=0;}
		if(s>1&&s<95)clk=0;
		else clk=1;              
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