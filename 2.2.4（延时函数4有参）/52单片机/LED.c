#include <REGX52.H>
#define off 1
#define on 0
sbit LED=P2^0;  /*定义LED引脚名*/
/*函数定义，函数名：delay */
delay(unsigned int i)
{
	while(i>0)i=i-1;  //循环，延时
}
main(){
	while(1){
		LED=on;		    //开LED
		delay(30000);   //参数大，LED开的时间长
		LED=off;		//关LED
		delay(10000);	//参数小，LED关的时间短
	}
}
