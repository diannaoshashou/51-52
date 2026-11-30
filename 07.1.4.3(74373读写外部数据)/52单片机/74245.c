#include <REGX52.H>
#include <absacc.h>
main(){
	unsigned char temp;
	while(1){
		temp=PBYTE[0];	//读P0口数据
		PBYTE[0]=temp; //数据通过P0口送U2锁存
	}
}