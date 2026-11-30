#include <REGX52.H>
sbit D1=P1^0;sbit D2=P1^1;sbit D3=P1^2;
sbit P32=P3^2;
unsigned char MOD_count;
delay(unsigned int i){while(--i);}
main(){
	char i;
	EA=EX0=1;  //开启INT0中断，默认电平触发
	while(1){
		if(PCON&0x10){			//初始上电，POF为1
			for(i=0;i< 4;i++){D1=!D1;delay(60000);}//首次上电
			PCON&=0xef;			//清0标志：POF
		}else{
			for(i=0;i<10;i++){D1=!D1;delay(10000);}//非掉电复位
		}
		PCON|=0x01;		//置位IDL,进入空闲模式
		for(i=0;i<10;i++){D2=!D2;delay(30000);}	//D2闪烁
		PCON|=0x02;		//置位PD,进入掉电模式
		for(i=0;i<10;i++){D3=!D3;delay(30000);}	//D3闪烁
	}
}
/** 外中断0，什么事也不做，只为了将CPU从节电模式中唤醒 **/
int0_interrupt()interrupt 0
{  ; }