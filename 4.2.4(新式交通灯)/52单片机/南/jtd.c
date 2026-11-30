#include <REGX52.H>
sbit RL=P2^6;sbit YL=P2^3;sbit GL=P2^0;	//左灯，红黄绿
sbit RR=P3^7;sbit YR=P3^4;sbit GR=P3^1;	//右灯，红黄绿
sbit clk=P1^7;		  //同步线
unsigned char c=0,s=0;
main(){
	TMOD=0x01;
	EA=ET0=1;
	while(1){
		while(clk==0&&TR0==0); //等待拉高，同步起动
		if(TR0==0){TR0=1;}
		if(s<50)     {RL=0;YL=1;GL=1; RR=0;YR=1;GR=1;}//红灯
		else if(s<67){RL=1;YL=1;GL=0; RR=1;YR=1;GR=0;}//右绿灯
		else if(s<70){RL=1;YL=0;GL=1; RR=1;YR=1;GR=0;}//左黄灯,右绿灯
		else if(s<82){RL=0;YL=1;GL=1; RR=1;YR=1;GR=0;}//左红灯,右绿灯
		else if(s<85){RL=0;YL=1;GL=1; RR=1;YR=0;GR=1;}//左红灯,右黄灯
		else if(s<95){RL=0;YL=1;GL=1; RR=0;YR=1;GR=1;}//红灯
		else if(s==95){s=0,c=0,TR0=0;}                //完成一个循环
		if(s>1&&s<95)clk=0;			//2秒后锁住同步线
		else clk=1;					//完成一个循环，释放同步线
	}
}
time0()interrupt 1
{
	TL0=(65536-50000)%256;
	TH0=(65536-50000)/256;
	c++;
	if(c>=20){
		c=0;
		if(s<95)s++;	//定时器95秒计时	
	}
}