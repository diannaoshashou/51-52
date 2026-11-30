#include <REGX52.H>
#define on 1
#define off 0
sbit SW1=P2^0; sbit SW2=P2^1;
sbit L=P1^0;
main(){
	while(1){
		if(SW1!=SW2)L=on;//SW1与SW2不相等时亮
		else L=off;		 //否则灭灯
	}
}