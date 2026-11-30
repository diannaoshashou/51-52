#include <REGX52.H>
sbit OE1=P2^0; sbit LE1=P2^1;
sbit OE2=P2^2; sbit LE2=P2^3; 
main(){
	unsigned char temp;
	OE1=0;	   //U2输出使能，并一直有效
	while(1){
		P0=0xff;		 //读准备
		LE2=1; LE2=0;	 //锁存脉冲
		OE2=0; temp=P0;	 //U3输出使能，并读数据
		OE2=1;			 //U3禁止输出

		P0=temp;		 //数据送P0口
		LE1=1;LE1=0;	 //锁存到U2
	}
}