#include <REGX52.H>
#define on 0
#define off 1
sbit SW=P1^1;
sbit LED=P1^0;
main(){
	while(1){
		LED=SW;	//将开关SW的值赋给LED
	}
}