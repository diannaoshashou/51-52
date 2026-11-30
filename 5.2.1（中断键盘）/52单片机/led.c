#include <REGX52.H>
#include <intrins.h>
#define uchar unsigned char
#define uint unsigned int
/********  延时函数  ********/
delay(uint i){while(i--);}
/*****   数码管显示子程序开始   *****/
sbit wr=P3^0;sbit cs1=P3^1;sbit cs2=P3^2;
#define LEDdata P0
uchar code LEDcode[]={
	0xc0,0xf9,0xa4,0xb0,0x99,0x92,0x82,0xf8,
	0x80,0x90,0x88,0x83,0xc6,0xa1,0x86,0x8e,0xff};
uchar buf[8]={16,16,16,16,16,16,16,16}; //显示缓存
display(){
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
}

uchar k;		//全局变量，保存键值
main(){
	EA=EX1=1;	//INT1中断允许，默认为电平触发
	P2=0x0F;	//拉低键盘行线，使按键能产生中断
	while(1){
		buf[7]=k/0x10; 	 //显示16进制键值
		buf[6]=k%0x10;
		display();
	}
}
/** 外部中断1服务程序 **/
int1()interrupt 2
{	uchar temp=255;
	while(temp--);   //延时消抖动
	if(P2!=0x0f){  //确认按下
		temp=P2;   //缓存数据
		P2=0xf0;   //反转
		k=~(temp^P2);	//取键值
		while(P2!=0xf0);//待键释放
	}
	P2=0x0f;	   //为下次中断做准备
}
