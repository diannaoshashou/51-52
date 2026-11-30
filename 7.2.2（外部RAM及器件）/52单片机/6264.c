#include <REGX52.H>
#include <absacc.h>
delay(unsigned int i){while(--i);}
/* 声明使用扩展RAM的自动变量，并赋初值 */
unsigned char xdata cA=0x0f;
unsigned int xdata iA=0x1234;
/* 扩展器件地址宏定义 */
#define U5 XBYTE[0x6000]  /* 011x xxxx xxxxxxxx */
#define U6 XBYTE[0x8000]  /* 100x xxxx xxxxxxxx */
#define U4(i) XBYTE[0x2000+i] /* i的取值0～0x1fff */
/* 使用指针 */
unsigned char xdata *p=0x3000;
main(){
	while(1){
		U4(20)=U6;		//读开关状态，存入U4的20单元
		*p=U4(20);		//复制U4之20单元到p指向的单元
		U5=*p;	 	 delay(40000); //读p指定地址内容并送U5
		U5=cA;		 delay(40000); //读U4中扩展空间里的变量a1并送U5
		U5=iA/0x100; delay(40000); //取iA高字节送U5	 
		U5=iA%0x100; delay(40000); //取iA低字节送U5
	}
}