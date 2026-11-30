#include <REGX52.H>
#include "intrins.h"
/*********** 图2.6.4反转法取键值 **********/
/*返回：0=无键，其它为键值                */
unsigned char key_get(){
	unsigned char k=0;
	P0=P1=0x0f;
	k=P0;
	P0=P1=0xf0;
	return ~(k^P1); //返回键值  
}
main(){
	while(1){
		P3=~key_get();   //反转键值,送P3口
	}
}