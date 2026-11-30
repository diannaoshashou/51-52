#include <REGX52.H>
#define on 0
#define off 1
sbit SW=P1^1;
sbit LED=P1^0;
void delay(unsigned int i){
	while(--i);
}
main(){
	bit bSW;
	LED=on;			  //开机亮
	delay(55550);	  //延时约0.5秒
	LED=off;		  //关闭
	bSW=SW;			  //记录开关状态
	while(1){
		if(bSW!=SW){  //如果开关状态改变
			LED=!LED; //翻转LED
			bSW=SW;	  //刷新状态记忆
		}
	}
}