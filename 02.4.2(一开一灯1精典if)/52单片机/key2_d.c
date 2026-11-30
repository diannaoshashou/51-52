#include <REGX52.H>
#define on 0
#define off 1
sbit SW=P1^1;
sbit LED=P1^0;
main(){
	while(1){
		if(SW==on)LED=on; //如果SW接通，则LED亮
		else LED=off;	  //否则，LED灭
	}
}