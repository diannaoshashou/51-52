#include <REGX52.H>
#define	off 1
#define	on  0
sbit D1=P1^0; /*定义P1.0引脚名为D1*/
sbit D2=P1^1; /*定义P1.1引脚名为D2*/
sbit D3=P1^2; /*定义P1.2引脚名为D3*/			  
main(){
	D1=on;	  //D1等于“开”，D1亮
	D2=off;	  //D2等于“关”，D2灭
	D3=on;  //D3等于“开”，D3亮
	while(1); //死循环，让程序停留在此
}

/*
 main(){
	P1=0x02;  //点亮D1,D3,关闭D2
	while(1); //死循环，让程序停留在此
}
*/