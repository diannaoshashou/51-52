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
	D2=D3=off;          //关闭D2，D3，D5，D6
	D1=on;			    //开D1和D4
	while(1){
		Q1=on;  Q2=off;	//开第1组，关第2组
		delay(30000);
		Q1=off;	Q2=on;	//关第1组，开第2组
		delay(30000);
	}
}