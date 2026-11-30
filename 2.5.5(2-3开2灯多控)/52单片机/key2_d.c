#include <REGX52.H>
sbit K1=P2^0; sbit K2=P2^1; sbit K3=P2^2;
sbit D1=P1^0; sbit D2=P1^1;
delay(unsigned int i){ while(i--);}
main(){
	bit bk1=1,bk2=1;		 //标志
	while(1){
		/*按键处理部分，标志创建者*/
		if(K1==0){	 		 //K1被按下
			delay(1110);
			if(K1==0){		 //确认按下
				bk1=!bk1;	 //修改标志
				while(K1==0);
			}
		}
		if(K2==0){	 		//K2
			delay(1110);
			if(K2==0){
				bk2=!bk2;	//修改标志
				while(K2==0);
			}
		}
		if(K3==0){	 		//K3
			delay(1110);
			if(K3==0){
				if(bk1&&bk2)bk1=bk2=0;//修改标志
				else bk1=bk2=1;
				while(K3==0);
			}
		}		
		/*灯控制功能部分，标志使用者*/
		D1=bk1;	
		D2=bk2;	
	}
}