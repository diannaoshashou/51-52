#include <REGX52.H>
#include "intrins.h"
#define	LED	P1
delay(unsigned int i){ while(--i);}
/*流水灯函数。参数dat：亮灯数据*/
lsd(unsigned char dat){
	char i=0;
	for(i=0;i<8;i++){LED=_cror_(dat,i);delay(30000);}	
}
void main(){
	while(1){
		lsd(0x7f);	   //点亮1个灯
		lsd(0x3f);	   //点亮2个灯
		lsd(0x1f);	   //点亮3个灯
		lsd(0x0f);     //点亮4个灯
	}
}