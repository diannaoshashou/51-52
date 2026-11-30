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

uint T2c;
unsigned long count;
bit flag=0;
main(){
	T2CON=0x09;        //T2设置为捕捉方式
	EA=ET2=TR2=1;
	while(1){
		if(flag){		   //有新的数据则处理
			flag=0;
			count=count*0x10000+RCAP2H*0x100+RCAP2L;
			//count=count*12/11059.2;	//换算成毫秒
		}
		//显示处理//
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
time2()interrupt 5
{
	if(TF2)TF2=0,T2c++;	//定时溢出中断
	else{				//捕捉中断
		TL2=0;	//清空计数值，原值已被捕捉到RCAP2L中
		TH2=0;	//清空计数值，原值已被捕捉到RCAP2H中
		count=T2c;T2c=0; //计进位值，再清空
		flag=1;			//传出标志
		EXF2=0;			//清除中断标志
	}
}