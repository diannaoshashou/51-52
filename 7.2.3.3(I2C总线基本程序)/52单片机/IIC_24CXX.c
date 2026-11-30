#include <REGX52.H>
#define uchar unsigned char
#define uint unsigned int
void delay(uint i){	while(i--);}
#include <C24xx.h> /*包含I2C操作函数*/

void main(void)
{  
	uchar Buf[2];  			//数据缓存
	uint addr;				//读写地址
	EEP=C2402;				//芯片型号
	for(addr=0;addr<EepLen[EEP];addr+=0x80){
		Buf[0]=addr/0x100; Buf[1]=addr%0x100;
		Wr24XX(addr,Buf,2);
	}
	for(addr=0;addr<EepLen[EEP];addr+=0x80){
		Re24XX(addr,Buf,2);
		if(Buf[0]!=addr/0x100||Buf[1]!=addr%0x100)
			{ P1&=0x0f; break;}
	}
	P3=addr/0x100;	P2=addr%0x100;	//通过电平显示最后地址
	while(1);
}