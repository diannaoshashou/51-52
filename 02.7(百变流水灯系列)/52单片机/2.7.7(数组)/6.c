/****************************
 “数组”实现流水灯 
*****************************/
#include <REGX52.H>
#include "intrins.h"
#define	LED	P1
delay(unsigned int i){ while(--i);}
char code a[6]={0x7e,0xbd,0xdb,0xe7,0xdb,0xbd};
void main(){
	char i=0;
	while(1){
		LED=a[i];delay(30000);
		i=(i+1)%6; 	
	}
}