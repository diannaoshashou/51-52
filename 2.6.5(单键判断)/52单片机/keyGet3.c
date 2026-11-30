#include <REGX52.H>
#include "intrins.h"
#define uchar unsigned char
/*******keyDown() 单键定位判断法*************/
/*入口：row行号，col列号，取值0、1、2、3    */
/*出口：row行、col列的键，1=按下，0=释放    */
bit keyDown(uchar row,uchar col){
	P1=_crol_(0xef,row);
	if((P1&_cror_(0x08,col))==0)return 1;
	return 0; 
}
main(){
	while(1){
		P3_0=!keyDown(0,0);
		P3_1=!keyDown(0,1);
		P3_2=!keyDown(1,0);
		P3_3=!keyDown(1,1);
	}
}