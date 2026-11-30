#include <REGX52.H>
#include "intrins.h"
/*********** 图2.6.3扫描法取键值  **********/
/*返回：16=无键，其它为键值                 */
unsigned char code ka[4][4]={ 7,   8,   9, 0xF,
						      4,   5,   6, 0xE,
							  1,   2,   3, 0xD,
							  0, 0xA, 0xB, 0xC};//键值数组
unsigned char key_get(){
	unsigned char i,j;
	for(i=0;i<4;++i){
		P1=_crol_(0xef,i);    //送行信号
		for(j=0;j<4;j++){     //检查每一列
			if((P1&_cror_(0x08,j))==0)return ka[i][j];
		}
	}
	return 16;   //无键按下返回的值
}
main(){
	while(1){
		P3=~key_get();   //反转键值,送P3口
	}
}