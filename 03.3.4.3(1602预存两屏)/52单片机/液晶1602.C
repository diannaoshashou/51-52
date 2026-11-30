#include <REGX52.H>
#include <Fun1602.h>
void main(void){
    uchar i;
	Init1602();		//初始化LCD1602
	showString(0,0,"1602 show 1: ");//第一组内容
	showString(1,2,"$12345.678");
	showString(0,16,"1602 Show 2: ");//第二组内容
	showString(1,19,"$6666.000");
	while(1){	 
		delay(60000);delay(60000);
		for(i=0;i<16;i++)WriteComm(0x1c); //左移16
		delay(60000);delay(60000);
		for(i=0;i<16;i++)WriteComm(0x18); //右移16				
	}
}