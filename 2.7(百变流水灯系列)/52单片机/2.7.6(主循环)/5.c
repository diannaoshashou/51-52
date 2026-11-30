/****************************
  “主循环”实现流水灯 
*****************************/
#include <REGX52.H>
#define	LED	P1
delay(unsigned int i){ while(--i);}
void main(){
	unsigned char D=0x1f,j=0;	//初值
	while(1)
	{
		LED=(D>>j)|(D<<8-j);delay(30000);
		j=(j+1)%8;	           //循环加
	}
}
