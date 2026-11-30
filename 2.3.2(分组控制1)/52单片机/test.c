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
	Q1=on;		 //开第1组
	Q2=off;		 //关第2组
	D3=off;      //关D3，D6
	while(1){
		D1=on;  D2=off;	  //开D1，关D2
		delay(30000);
		D1=off;	D2=on;	  //关D1，开D2
		delay(30000);
	}
}