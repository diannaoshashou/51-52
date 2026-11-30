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

main(){
	unsigned long count=0; 
	TMOD=0x05;        //T0设置为16位计数方式
	TL0=TH0=0;		  //计数初值为0
	TR0=1;			  //计数开始，光耦信号接P3.4
	while(1){
		count=TH0*0x1000+TL0*0x10+(P1&0x0f);
		buf[0]=count/10000000;
		buf[1]=count/1000000%10;
		buf[2]=count/100000%10;
		buf[3]=count/10000%10;
		buf[4]=count/1000%10;
		buf[5]=count/100%10;
		buf[6]=count/10%10;
		buf[7]=count%10;
		display();
	}
}