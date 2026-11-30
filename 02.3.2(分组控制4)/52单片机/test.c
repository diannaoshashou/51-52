#include <REGX52.H>
/*定义常量名*/
#define on 0
#define off 1
/*定义引脚*/
sbit Q1=P1^0; sbit Q2=P1^1;
sbit D1=P1^2; sbit D4=P1^2;
sbit D2=P1^3; sbit D5=P1^3;
sbit D3=P1^4; sbit D6=P1^4;
/*延时函数*/
void delay(unsigned int i){
	while(--i);
}
/*主函数*/
void main(void){
	D2=off;
	while(1){
		D1=on;  Q1=on;	 //开D1
		D6=off; Q2=off;	 //关D6
		delay(300);	 	 //很短延时
		D1=off;  Q1=off; //关D1
		D6=on; Q2=on;	 //开D6
		delay(300);	 	 //很短延时
	}
}