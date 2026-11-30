#include <REGX52.H>
sbit D1=P1^0;
/*延时函数*/
delay(unsigned int i){
	 while(--i);
}
/*****************************
闪烁LED的函数，
参数：i为闪烁次数，t为延时参数
******************************/
LED(unsigned char i,unsigned int t)
{	i=i*2;           //换算为循环次数
	while(i>0){
		D1=!D1;
		delay(t);	 //延时
		i=i-1;
	}
}
/*******主函数*******/
main(){
	D1=1;              //初始LED为“关”
	while(1){
		LED(10,5000);  //快闪10次
		LED(5,30000);  //慢闪5次
	}
}