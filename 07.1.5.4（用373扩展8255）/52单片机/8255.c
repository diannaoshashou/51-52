#include <REGX52.H>
#include <absacc.h>
delay(unsigned int i){ while(--i);}
main(){
	unsigned char temp;
	delay(3000); 		//等待8255复位完成
	PBYTE[0x03]=0x8b; 	//设置PA出，PB，PC入
	while(1){
		temp=PBYTE[0x02];  //读PC口
		PBYTE[0x00]=temp;  //写PA口
	}
}