#include <REGX52.H>
sbit SW=P1^1;
sbit LED=P1^0;
/*LED控制函数*/
LED_on_off(bit k){
	LED=k;	 /*LED亮/灭，决定于参数*/
}
main(){
	while(1){
		LED_on_off(SW);//参数传递之妙
	}
}