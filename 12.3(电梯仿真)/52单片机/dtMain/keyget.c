#include <REGX52.H>
#define uchar unsigned char
#define uint unsigned int
extern delay(uint i);
sbit kb1=P3^0;sbit kb2=P3^1;sbit kb3=P3^2;sbit kb4=P3^3;
uchar code keyNum[4][8]={
  4,8,14,24,18,28,0,0,	//矩阵键值表
  3,7,13,23,17,27,0,0,
  2,6,12,22,16,26,0,0,
  1,5,11,21,15,25,0,0,
};
uchar key_get(){
	uchar temp=0,i;
	kb1=kb2=kb3=kb4=0;P0=0xff;
	if(P0==0xff)goto ret;	//无键返回
	delay(200);				//延时消键抖动
	if(P0==0xff)goto ret;
	kb1=0;kb2=1;kb3=1;kb4=1;
	temp=~P0;
	for(i=0;i<8;i++){
		if((temp<<i)&0x80){temp=keyNum[0][i];goto ret;}
	}
	kb1=1;kb2=0;kb3=1;kb4=1;
	temp=~P0;
	for(i=0;i<8;i++){
		if((temp<<i)&0x80){temp=keyNum[1][i];goto ret;}
	}
	kb1=1;kb2=1;kb3=0;kb4=1;
	temp=~P0;
	for(i=0;i<8;i++){
		if((temp<<i)&0x80){temp=keyNum[2][i];goto ret;}
	}
	kb1=1;kb2=1;kb3=1;kb4=0;
	temp=~P0;
	for(i=0;i<8;i++){
		if((temp<<i)&0x80){temp=keyNum[3][i];goto ret;}
	}
	ret: kb1=kb2=kb3=kb4=1;				
	return temp;
}