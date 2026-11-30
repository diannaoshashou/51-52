#include <REGX52.H>
#define on 1
#define off 0
sbit SW1=P2^0; sbit SW2=P2^1;
sbit L=P1^0;
main(){
	while(1){
		if((SW1==1&&SW2==0)||(SW1==0&&SW2==1))L=on;//SW1与SW2一开一关时亮
		else L=off;								   //否则灭灯
	}
}