#include <REGX52.H>
#include "intrins.h"
/* 图2.6.3扫描法取键值      */
/* 返回：0=无键，其它为键值 */
unsigned char key_get(){
	unsigned char i,k;
	for(i=0;i<4;++i)
	{
		k=_cror_(0x7f,i);	//计算要扫描的行，并保存数据
		P1=k;				//送数据，拉低第i行
		if(P1!=k)break;		//不等则有键，提前结束循环
	}
	if(i==4)return 0;		//i=4，说明没有键按下
	else return ~P1;		//返回键值，位反生成8421键值
}
void main(void){  
	while(1){
		P3=~key_get();	   //简易键值显示
	}
}