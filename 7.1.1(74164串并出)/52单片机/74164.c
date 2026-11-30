#include <REGX52.H>
#include <intrins.h>
sbit datPar=P3^6; sbit clk=P3^7;
delay(unsigned int i){while(--i);}
/** 送16位串行数据到74164 **/
outDat(unsigned int dat){
	unsigned char i;
	clk=0;
	for(i=0;i<16;i++){
		dat>>=1;datPar=CY;clk=1;clk=0;
	}
}
main(){
	unsigned int dat1=0xffef,dat2=0x7fff;	//原始数据
	unsigned char i;
	while(1){
		for(i=0;i<16;i++){
			outDat(_irol_(dat1,i)&_iror_(dat2,i)); //相向
			delay(30000);
		}
		for(i=0;i<16;i++){
			outDat(_irol_(dat1,i)&_irol_(dat2,i)); //同向
			delay(30000);
		}
	}
}