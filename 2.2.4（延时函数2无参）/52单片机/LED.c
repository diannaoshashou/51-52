#include <REGX52.H>
#define off 1
#define on 0
sbit LED=P2^0;  /*定义P2.0引脚名为LDE*/
/*函数定义，函数名：delay */
delay()
{
	unsigned int i;	  //定义内部变量
	i=30000;		  //赋初值
	while(i>0)i=i-1;  //循环，延时
}
main(){
	while(1){
		LED=on;		//开LED
		delay();    //调用函数
		LED=off;	//关LED
		delay();	//再调用函数
	}
}
