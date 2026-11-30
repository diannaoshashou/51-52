#include <REGX52.H>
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

uint T0c;
main(){
	unsigned long count;
	uchar cTL0,cTH0;
	bit flag=0;
	TMOD=0x09;        //T0设置为16位门控定时方式
	EA=ET0=TR0=1;
	while(1){
		if(INT0==0&&flag==0){
			cTL0=TL0;TL0=0;	 //缓存计数值，尽快清0计数器
			cTH0=TH0;TH0=0;
			count=T0c*0x10000+cTH0*0x100+cTL0;
			T0c=0;
			count=count*12/11059.2;	//换算成毫秒
			flag=1;					//置标志，防止重复读数
		}
		if(flag&&INT0==1)flag=0;
		//显示处理
		buf[3]=count/10000;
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