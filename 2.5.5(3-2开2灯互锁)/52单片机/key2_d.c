#include <REGX52.H>
sbit K1=P2^0;sbit K2=P2^1;
sbit D1=P1^0;sbit D2=P1^1;
delay(unsigned int i){while(i--);}
main(){
	bit bk1=1,bk2=1;
	while(1){
		/*模块一：按键处理部分*/
		if(K1==0&&bk2==1){	 //K1按钮多一个条件
			delay(1110);
			if(K1==0){
				bk1=!bk1;
				while(K1==0);
			}
		}
		if(K2==0&&bk1==1){	 //K2
			delay(1110);
			if(K2==0){
				bk2=!bk2;
				while(K2==0);
			}
		}		
		/*模块二：灯控制功能部分*/
		D1=bk1;				 //若bk1为0,D1亮
		D2=bk2;		
	}
}
