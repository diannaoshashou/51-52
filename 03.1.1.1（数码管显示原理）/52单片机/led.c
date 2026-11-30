#include <REGX52.H>
#define uchar unsigned char
#define uint unsigned int
uchar code LEDcode[]={0xc0,0xf9,0xa4,0xb0,0x99,0x92,0x82,0xf8,0x80,0x90};
delay(uint i){ while(i--);}
main(){
	unsigned char a=0;	 //a保存要显示的数字
	while(1){
		 P1=LEDcode[a];  //送a的段码点亮LED
		 delay(55550);	 //延时
		 a=(a+1)%10;	 //a加1，0～9循环
	}
}




