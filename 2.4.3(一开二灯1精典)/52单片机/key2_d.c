#include <REGX52.H>
sbit SW=P2^0;
sbit D1=P1^0; sbit D2=P1^1;
/*延时函数*/
void delay(unsigned int i){
	 while(i--);
}
main(){
	while(1){
		if(SW==0)	//SW闭合
		{
			D1=0;	//D1亮
			D2=1;	//D2灭
		}
		else		//SW关断
		{
			D1=1;	//D1灭
			D2=!D2;	//D2翻转（闪）
		}
		delay(20000);
	}
}