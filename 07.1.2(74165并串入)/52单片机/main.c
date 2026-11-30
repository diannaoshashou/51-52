#include <REGX52.H>
sbit SO=P3^0; sbit CLK=P3^7; sbit LOAD=P3^6;
/** 读16位开关数据 **/
unsigned int RdDat(){
	unsigned int temp;
	char i;
	CLK=0; SO=1;
	LOAD=0;	 //读入并行数据到74165
	LOAD=1;
	for(i=0;i<16;i++){
		 temp=(temp<<1)|SO;//读一位
		 CLK=1;	CLK=0;   //移位
	}
	return temp;
}
void main(void){
	unsigned int dat;	
	while(1){
		dat=RdDat();    //读16位数据		
		P2=dat/0x100;	//数据位对应LED
		P0=dat%0x100;
	}
}
