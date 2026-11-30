#include <REGX52.H>
#include <intrins.h>
#define uchar unsigned char
#define uint unsigned int
/********  延时函数  ********/
delay(uint i){while(i--);}
#define keyPar P1
uchar key_get(){
	uchar temp=0;
	keyPar=0x0f;
	temp=keyPar;
	keyPar=0xf0;
	return ~(keyPar^temp);
}
/** 发送一字节数据 **/
sbit clock=P3^2;	  //时钟信号线
sbit dat=P3^1;		  //串行数据线
outCHAR(uchar a){
	uchar i;
	bit b=1;   //校验位
	clock=1;   //准备
	dat=0;clock=0;delay(20);clock=1;//起始位
	for(i=0;i<8;i++){				//8bit
		if((a>>i)&0x01){dat=1;b=!b;}else dat=0;
		clock=0;delay(20);clock=1;  
	}
	dat=b;clock=0;delay(20);clock=1;//奇校验
	dat=1;clock=0;delay(20);clock=1;//停止位
}
main(){
	uchar k;
	while(1){
		if(key_get()!=0){	  //有键
			delay(200);
			if(key_get()!=0){ //键确认
				k=key_get();  //取键值保存
				outCHAR(k);	  //发送键值
				while(key_get()!=0); //待键释放
				outCHAR(0x7f);	//发送0x7f
				outCHAR(~k);	//发送键值反码
			}
		}
	}
}