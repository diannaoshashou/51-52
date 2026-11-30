#include <REGX52.H>
sbit SW=P2^0;
sbit D1=P1^0; sbit D2=P1^1;
/*延时函数*/
void delay(unsigned int i){
	 while(i--);
}
main(){
	while(1){
		D1=(SW==0?0:1);	  //根据SW是否为0决定D1的值
		D2=(SW==0?1:!D2); //根据SW是否为0决定D2的值
		delay(20000);
	}
}