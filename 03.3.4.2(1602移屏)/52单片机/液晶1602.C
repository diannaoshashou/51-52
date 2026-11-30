#include <REGX52.H>
#include <Fun1602.h>
void main(void){
    uchar count=0;			//移动计数
	bit dir=0;				//方向标志
	Init1602();				//初始化LCD1602
	showString(0,0,"  LCD1602 String Move Test-1 2010-01-01 ");
	showString(1,0,"  -**-----0123456789-9876543210-----**- ");
	while(1){	 
		if(dir==0){
			WriteComm(0x1c);     //左移命令
			count++;		     
			if(count==30)dir=1;	 //加到30，方向改右
		}else{
			WriteComm(0x18);     //右移命令
			count--;
			if(count==0)dir=0;	 //减到0，方向改左
		}
		delay(30000);
	}
}