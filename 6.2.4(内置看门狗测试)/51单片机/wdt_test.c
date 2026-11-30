#include <REGX52.H>
sfr WDTRST=0xA6;//看门狗寄存器定义
delay(unsigned int i){while(--i);}
sbit LED=P2^0;	//发光管
main(){
	unsigned char i;
	for(i=0;i<10;i++){
		LED=!LED;delay(20000);
	}
	while(1){
		delay(2045);  //延时参数<=2045，主循环正常
		WDTRST=0x1E;  //喂狗
		WDTRST=0xE1;
	}
}
/*** 目前ISIS仿真不能仿真AT89S52的看门狗，请在实验台上实验 ***/