#include <REG51.H>
#define uchar unsigned char
#define uint unsigned int
delay(uint i){while(i--);}
sbit wr=P2^2;sbit cs1=P2^0;sbit cs2=P2^1;
#define LEDdata P0	 /* 显示数据线 */
uchar code LEDcode[]=  //段码
	{0xc0,0xf9,0xa4,0xb0,0x99,0x92,0x82,0xf8,0x80,0x90,0xff};
uchar buf[8]={10,10,10,10,10,10,10,10};	  //显示缓存
void display(void)		 //数码管动态扫描显示函数
{
	uchar i,j=0x7f;
	for(i=0;i<8;i++){
		cs1=0;cs2=1;LEDdata=LEDcode[buf[i]];wr=1;wr=0;
		cs1=1;cs2=0;LEDdata=j;    wr=1;wr=0;
		delay(100);	j=(j>>1)|0x80;
		cs1=cs2=0;	LEDdata=0xff; wr=1;wr=0;
	}					 
}
sbit KB1=P1^0;sbit KB2=P1^1;sbit KB3=P1^2;
unsigned long T0Count;		//计数值
unsigned char timeCount=20;	//定时值
volatile bit flag=0; 		//时间到标志
volatile unsigned char T0c=0, T2c=0;	//计数，定时溢出计数
init(){
	TR0=TR1=0; TF0=TF1=0;
	TL0=TH0=0;
	TL1=(65536-5*110592L/12)%256;
	TH1=(65536-5*110592L/12)/256;
	T2c=0;T0c=0;
	TR0=TR1=1;
}
main(){
	TMOD=0x15;        //T0计数


	EA=ET0=ET1=1;
	init();	
	while(1){
		//定时档位选择
		if(KB1==0)timeCount=2,init();
		if(KB2==0)timeCount=20,init();
		if(KB3==0)timeCount=200,init();
		//定时到，计数值处理
		if(flag){
			flag=0;
			T0Count=(unsigned long)T0c*65536UL+(unsigned int)TH0*256U+TL0-10;//读计数值
			init();			//重新定时和计数
			if(timeCount==2)T0Count*=10; //0.1秒乘10
			else if(timeCount==200)T0Count/=10;	//10秒除10
			buf[2]=T0Count<100000?10:T0Count/100000; //送显示
			buf[3]=T0Count<10000?10:T0Count/10000%10;
			buf[4]=T0Count<1000?10:T0Count/1000%10;
			buf[5]=T0Count<100?10:T0Count/100%10;
			buf[6]=T0Count<10?10:T0Count/10%10;
			buf[7]=T0Count%10;
		}
		display();
	}
}
time0()interrupt 1
{
	T0c++;	  //累加计数进位
}
void time1(void) interrupt 3
{
	TR1=0;
	TL1=(65536-5*110592L/12)%256;
	TH1=(65536-5*110592L/12)/256;
	TR1=1;
	T2c++;
	if(T2c>=timeCount){	 //时间是否到？
		TR1=TR0=0;
		flag=1;
	}
}