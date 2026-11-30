/****************************
   “字节操作”实现流水灯
*****************************/
#include <REGX52.H>
#define	LED	P1
delay(unsigned int i){ while(--i);}
void main(){
	while(1)
	{
		LED=0x1f;delay(30000);
		LED=0x8f;delay(30000);
		LED=0xc7;delay(30000);
		LED=0xe3;delay(30000);
		LED=0xf1;delay(30000);
		LED=0xf8;delay(30000);
		LED=0x7c;delay(30000);
		LED=0x3e;delay(30000);
	}
}
