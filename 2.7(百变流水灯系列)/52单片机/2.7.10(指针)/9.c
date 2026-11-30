/****************************
  “指针”实现流水灯 
*****************************/
#include <REGX52.H>
#define	LED	P1
unsigned char code a[]={0x1f,0x8f,0xc7,0xe3,0xf1,0xf8,0x7c,0x3e};
unsigned char *pa;	   //指针pa
delay(unsigned int i){while(--i);}
void main(){
	pa=&a[0];		   //初始时，让指针pa指向数组第1个元素
	while(1){
		LED=*pa;	   //将指针所指向的数据送LED
		delay(30000);
		pa++;		          //指针加1，指向下一个位置
		if(pa>&a[7])pa=&a[0]; //如果指针超出了数组范围，则回指第1个
	}
}