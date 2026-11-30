#include <REGX52.H>
#include <absacc.h>
delay(unsigned int i){ while(--i);}
#define PA8255 PBYTE[0x00]
#define PB8255 PBYTE[0x01]
#define PC8255 PBYTE[0x02]
#define PE8255 PBYTE[0x03]
/*------- 获取PC口某位状态 --------*/
/*--- 参数x为位号，返回该位状态 ---*/
bit getPC(char x){
	return PC8255&(0x01<<x);
}
/*--------- 设置PA口某位 ----------*/
/*-- 参数x为位号，F=1置1，F=0清0 --*/
setPA(char x,bit F){
	if(F)PA8255|=(0x01<<x);
	else PA8255&=~(0x01<<x);	
} 
main(){
	delay(3000); 	//等待8255复位完成
	PE8255=0x8b; 	//设置PA出，PB，PC入
	PA8255=0xff;
	while(1){
		setPA(0,getPC(0)); 
		setPA(1,!getPC(1));		
	}
}