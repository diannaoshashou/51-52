/****************************
  “位移指令”实现流水灯
*****************************/
#include <REGX52.H>
#include <intrins.h>
#define	LED	P1
const unsigned char D=0x1f;
delay(unsigned int i){ while(--i);}
void main(){ 	
	while(1)
	{
		LED=_cror_(D, 0);delay(30000);
		LED=_cror_(D, 1);delay(30000);
		LED=_cror_(D, 2);delay(30000);
		LED=_cror_(D, 3);delay(30000);
		LED=_cror_(D, 4);delay(30000);
		LED=_cror_(D, 5);delay(30000);
		LED=_cror_(D, 6);delay(30000);
		LED=_cror_(D, 7);delay(30000);
	}
}

/* 
		LED=(D>>0)|(D<<8);delay(30000);
		LED=(D>>1)|(D<<7);delay(30000);
		LED=(D>>2)|(D<<6);delay(30000);
		LED=(D>>3)|(D<<5);delay(30000);
		LED=(D>>4)|(D<<4);delay(30000);
		LED=(D>>5)|(D<<3);delay(30000);
		LED=(D>>6)|(D<<2);delay(30000);
		LED=(D>>7)|(D<<1);delay(30000);
*/
