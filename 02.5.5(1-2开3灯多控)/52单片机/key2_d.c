#include <REGX52.H>
sbit K1=P2^0; sbit K2=P2^1;
sbit D1=P1^0; sbit D2=P1^1; sbit D3=P1^2;
delay(unsigned int i){ while(i--);}
main(){
	bit bk1=1,bk2=1;		 //出通知处（标志）
	while(1){
		/*按键处理部分，标志创建者（通知发出者）*/
		if(K1==0){	 		 //K1被按下
			delay(1110);
			if(K1==0){		 //确认按下
				bk1=!bk1;	 //K1出通知
				while(K1==0);
			}
		}
		if(K2==0){	 		//K2
			delay(1110);
			if(K2==0){
				bk2=!bk2;	//K2出通知
				while(K2==0);
			}
		}		
		/*灯控制功能部分，标志使用者（通知接收者）*/
		D1=bk1;				 //D1只看bk1中的通知
		D2=bk2;				 //D2只看bk2中的通知
		D3=bk1&bk2;			 //D3接收所有通知
	}
}