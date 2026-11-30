#include <REGX52.H>
#define off 1	/*定义关的值*/
#define on 0	/*定义开的值*/
sbit LED=P2^0;  /*定义P2.0引脚名为LDE*/
unsigned int i; //定义一个无符号的整形变量i
main(){
	while(1){
		LED=on;		 //开LED
		i=0;
		while(i<30000)i=i+1;//i小于30000就加1
		LED=off;            //关LED
		i=30000;
		while(i>0)i=i-1;	//i大于0就减1 		
	}
}
