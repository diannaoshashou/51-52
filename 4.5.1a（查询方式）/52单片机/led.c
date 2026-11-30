#include <REGX52.H>
#define uchar unsigned char
#define uint unsigned int
delay(uint i){while(i--);}

#define MotorOn 1	 /* 电机转 */
#define MotorOff 0	 /* 电机停 */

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
sbit MotorCW=P2^6;	sbit MotorOut=P3^4;
uint T0c;
bit flag=0;
main(){
	unsigned long count;
	TMOD=0x01;        //T0设置为16位定时方式
	EA=ET0=1;
	flag=MotorOut;
	MotorCW=MotorOn;  //电机转动开始
	while(1){
		//定时器关闭时，遇上脉冲下降沿，起动定时
		if(TR0==0&&flag!=MotorOut&&MotorOut==0){
			TL0=TH0=0; T0c=0; TR0=1;
			flag=MotorOut;
		}
		//脉冲上升沿，刷新标志
		if(flag!=MotorOut&&MotorOut==1)flag=MotorOut;
		//定时器开启时，遇上脉冲下降沿，关闭定时，读数
		if(TR0==1&&flag!=MotorOut&&MotorOut==0){
			TR0=0; flag=MotorOut;
			count=T0c*0x10000+TH0*0x100+TL0;//读值
			count=count*12/11059.2;	//换算成毫秒
		}
		//显示处理
		buf[3]=count/10000%10;
		buf[4]=count/1000%10;
		buf[5]=count/100%10;
		buf[6]=count/10%10;
		buf[7]=count%10;
		display();
	}
}
time0()interrupt 1
{
	T0c++;
}