#include <REGX52.H>
#define off 1
#define on 0
sbit LED=P2^0;  /*定义P2.0引脚名为LDE*/
/*函数定义，函数名：delay */
delay(unsigned int i)
{
	while(i>0)i=i-1;  //循环，延时
}
main(){
	unsigned int d;
	d=60000;
	LED=on;
	while(1){
		delay(d);   //延时量由d决定。
		LED=!LED;	//取反
		d = d-1000;	//延时量控制变量减1000
	}
}
