#include <REGX52.H>
#define on 0
#define off 1
sbit K1=P1^1; sbit K2=P1^2;
sbit Motor=P1^0;
main(){
	while(1){
		if(K1==0)Motor=on;  //如果K1按下，电机开
		if(K2==0)Motor=off;	//如果K2按下，电机关
	}
}
