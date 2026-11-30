#include <REGX52.H>
sbit LED=P2^0;  /*定义P2.0引脚名为LDE*/
main(){
	unsigned int i;	 //在函数内部定义变量
	LED=0;			 //初始化为开机就亮
	while(1){
		i=0;
		while(i<30000)i=i+1; //延时
		LED = !LED;	  		 //然后，取反
	}
}
