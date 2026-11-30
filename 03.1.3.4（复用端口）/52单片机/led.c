#include <REGX52.H>
#define uchar unsigned char
#define uint unsigned int
/********  延时函数  ********/
delay(uint i){while(i--);}
/*****   数码管显示子程序开始   *****/
sbit wr=P2^0;sbit cs1=P2^1;sbit cs2=P2^2;
#define LEDdata P0
uchar code LEDcode[]={0xc0,0xf9,0xa4,0xb0,0x99,0x92,0x82,0xf8,
					  0x80,0x90,0x88,0x83,0xc6,0xa1,0x86,0x8e,0xff};
uchar buf[8]={16,16,16,16,16,16,16,16};
display(){
	uchar i,j=0x7f;
	for(i=0;i<8;i++){
		cs1=0;cs2=1; LEDdata=LEDcode[buf[i]]; wr=1;wr=0;
		cs1=1;cs2=0; LEDdata=j;wr=1; wr=0;
		delay(100);
		j=(j>>1)|0x80;
		cs1=cs2=0; LEDdata=0xff; wr=1;wr=0;
	}
	cs1=cs2=1;     //释放I/O线					 
}
/*------------数码管显示子程序结束-----------/
/******   4*4键扫描程序开始   ******/
sbit keyC0=P0^0;sbit keyC1=P0^1;sbit keyC2=P0^2;sbit keyC3=P0^3;
sbit keyR0=P2^4;sbit keyR1=P2^5;sbit keyR2=P2^6;sbit keyR3=P2^7;
uchar key_get(){
	uchar k=255;		  //键值暂存，无键返回255
	keyC0=keyC1=keyC2=keyC3=keyR0=keyR1=keyR2=keyR3=1; //初始化
	keyR0=0;			  //第1行
	if(keyC3==0)k=0;
	else if(keyC2==0)k=1;
	else if(keyC1==0)k=2;
	else if(keyC0==0)k=3;
	keyR0=1;
	keyR1=0;			  //第2行
	if(keyC3==0)k=4;
	else if(keyC2==0)k=5;
	else if(keyC1==0)k=6;
	else if(keyC0==0)k=7;
	keyR1=1;
	keyR2=0;			  //第3行
	if(keyC3==0)k=8;
	else if(keyC2==0)k=9;
	else if(keyC1==0)k=10;	//0xA
	else if(keyC0==0)k=11;	//0xB
	keyR2=1;
	keyR3=0;			  //第4行
	if(keyC3==0)k=12;		//0xC
	else if(keyC2==0)k=13;	//0xD
	else if(keyC1==0)k=14;	//0xE
	else if(keyC0==0)k=15;	//0xF
	keyR3=1;
	return k;				//返回键值
}
/******   4*4键扫描程序结束   ******/
main(){
	bit keyDown=0;
	uchar k,i;
	while(1){
		if(keyDown==0&&key_get()!=255){
			delay(200);
			if(key_get()!=255){
				k=key_get();
				keyDown=1;
				for(i=0;i<7;i++)buf[i]=buf[i+1];
				buf[7]=k;
			}
		}
		if(key_get()==255)keyDown=0;
		display();	 //显示测试
	}
}
