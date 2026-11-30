#include <REGX52.H>
#include "intrins.h"
#define	LED	P1
sbit SW=P2^0;
unsigned char D,i;
delay(unsigned int i){	while(--i);	}
void main(){
	D=0x1f;		    //初值
	while(1){
		for(i=0;i<8;++i){
			if(SW==0){		 //开关闭合
				LED=_cror_(D,i);delay(30000);
			}
			else{			 //开关断开
				LED=0xff;  
			}
		}		
	}
}

