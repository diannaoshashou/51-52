#include <REGX52.H>
sbit LE1=P3^7;sbit LE0=P3^6;
delay(unsigned int i){ while(i--);}
main(){
	unsigned int a=1234;	 //a保存要显示的数字
	while(1){
		P1=(a/10%10<<4)|(a%10);   //取低2位BCD码送P1口
		LE0=0; LE0=1;			  //送低二位锁存信号
		P1=(a/1000<<4)|(a/100%10);//取高2位BCD码送P1口
		LE1=0; LE1=1;			  //送高二位锁存信号
		delay(20000);	 //延时
		a=(a+1)%9999;	 //a加1，0～9999循环
	}
}




