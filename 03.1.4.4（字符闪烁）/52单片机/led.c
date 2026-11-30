#include <REGX52.H>
#include <intrins.h>
#define uchar unsigned char
#define uint unsigned int
delay(uint i){while(i--);}
sbit wr=P2^0;sbit cs1=P2^1;sbit cs2=P2^2;
sbit KB1=P2^3;
#define LEDdata P0
uchar code LEDcode[]={
	0xc0,0xf9,0xa4,0xb0,0x99,0x92,0x82,0xf8,0x80,0x90,
	0xff,0xbf};
uchar buf[8];	 //显示缓存
void display(void){
	uchar i,j=0x7f;
	for(i=0;i<8;i++){
		cs1=0;cs2=1;			 //选中段码锁存IC  U3
		LEDdata=LEDcode[buf[i]];wr=1;wr=0;	 //送段码
		cs1=1;cs2=0;			 //选中位选锁存IC  U2
		LEDdata=j;wr=1;wr=0;				 //送位选
		delay(100);				 //延时
		j=_cror_(j,1);			 //位选移位
		cs1=cs2=0;				 //选中U2，U3，准备关显示
		LEDdata=0xff;wr=1;wr=0;	 //送0xff，关显示
	}					 
}	  //显示函数，实现方法同前面
void NumToBuf(uchar n,a){	  //送数据a到显存的指定位置
	buf[n]=a/10;
	buf[n+1]=a%10;	
}
uchar count=0;
void main(void){
	uchar KB1count=0;
	bit bKB1=0;
	uchar a=12,b=34,c=56;	 //要显示的数据
	buf[2]=buf[5]=11;
	TMOD=0x01;
	EA=ET0=TR0=1;
	while(1){
		//按键部分
		if(bKB1==0&&KB1==0){
			delay(200);
			if(KB1==0){
				bKB1=1;		 //按下标志
				KB1count=(KB1count+1)%4; //按键次数加1
			}
		}
		if(KB1)bKB1=0;
		//显示处理
		buf[0]=(count<10&&KB1count==1)?10:a/10;
		buf[1]=(count<10&&KB1count==1)?10:a%10;
		buf[3]=(count<10&&KB1count==2)?10:b/10;
		buf[4]=(count<10&&KB1count==2)?10:b%10;
		buf[6]=(count<10&&KB1count==3)?10:c/10;
		buf[7]=(count<10&&KB1count==3)?10:c%10;
		display();		
	}
}
time0()interrupt 1
{
	TL0=(65536-50000)%256;//12M时钟，此初值每50ms中断1次
	TH0=(65536-50000)/256;
	count=(count+1)%20;   //20次，为1秒钟	
}

/*
void NumToBuf(uchar n,a){	  //送数据a到显存的指定位置
	buf[n]=a/10;
	buf[n+1]=a%10;	
}
void main(void){
	uchar count=0,KB1count=0;
	bit bKB1=0;
	uchar a=12,b=34,c=56;	 //要显示的数据
	buf[2]=buf[5]=11;
	while(1){
		//按键部分
		if(bKB1==0&&KB1==0){
			delay(200);
			if(KB1==0){
				bKB1=1;		 //按下标志
				KB1count=(KB1count+1)%4; //按键次数加1
			}
		}
		if(KB1)bKB1=0;
		//显示处理
		if(count>35&&KB1count!=0){
			switch(KB1count){
				case 1:buf[0]=buf[1]=10;break;
				case 2:buf[3]=buf[4]=10;break;
				case 3:buf[6]=buf[7]=10;break;
			}
		}else{
			NumToBuf(0,a);	NumToBuf(3,b); 	NumToBuf(6,c);
		}
		display();
		//循环计数
		count=(count+1)%50;
	}
}
*/