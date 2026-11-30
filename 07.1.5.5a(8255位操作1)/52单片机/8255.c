#include <REGX52.H>
#include <absacc.h>
delay(unsigned int i){ while(--i);}
#define PA8255 PBYTE[0x00]
#define PB8255 PBYTE[0x01]
#define PC8255 PBYTE[0x02]
#define PE8255 PBYTE[0x03]
/* 声明可位寻址的变量，然后定义变量每一位的名称 */
unsigned char bdata PA,PC;//PA，PC做8255端口的缓存变量	
sbit D0=PA^0; sbit D1=PA^1; sbit D2=PA^2; sbit D3=PA^3;
sbit D4=PA^4; sbit D5=PA^5;	sbit D6=PA^6; sbit D7=PA^7;
sbit S0=PC^0; sbit S1=PC^1; sbit S2=PC^2; sbit S3=PC^3;
sbit S4=PC^4; sbit S5=PC^5; sbit S6=PC^6; sbit S7=PC^7;
main(){
	unsigned char count=0;
	delay(3000); 	//等待8255复位完成
	PE8255=0x8b; 	//设置PA出，PB，PC入
	while(1){
		PC=PC8255; //开关状态缓存到PC
		if(S0)D0=1;else D0=0;	//可以判断位，设置位
		D1=S1==1?1:0;			//可以用问号语法
		D2=S2; 					//可以直接传递位
		D3=!S3;					//可以取反后传值
		D4=S4^S5;				//异或
		D5=S4|S5;				//或
		D6=S6&S7;				//与
		if(++count>200){D7=!D7;count=0;}// 闪烁D7
		PA8255=PA;              //送出PA的值
		delay(200);
	}
}