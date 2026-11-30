#include <REGX52.H>
#include "intrins.h"
/*********** 图2.6.3反转法取键值 **********/
/*返回：0=无键，其它为键值                */
unsigned char key_get(){
	unsigned char k=0;
	P1=0x0f;		  //拉低行线
	k=P1;			  //读回暂存
	P1=0xf0;		  //反转，拉低列线
	return  ~(k^P1);  //拉低行线读回值与拉低列线读回值异或
}
main(){
	while(1){
		P3=~key_get();   //反转键值,送P3口
	}
}