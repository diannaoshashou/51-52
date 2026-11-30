#include <REGX52.H>
sbit K=P2^0;
sbit D1=P1^0; sbit D2=P1^1; sbit D3=P1^2; sbit D4=P1^3;
delay(unsigned int i){while(i--);}
main(){
	bit bk;
	bk=K;                     //记录K的原始状态
	while(1){
		if(bk!=K&&K==0){	  //按下
			bk=K;			  //刷新记录
			D1=0;D4=1;		  //D1显示信号
			delay(10000);				  
		}
		else if(bk!=K&&K==1){  //释放
			bk=K;			   //刷新记录
			D2=1;D3=0;		   //D3显示信号
			delay(10000);				  
		}
		if(K==0){D1=D3=D4=1;D2=0;} //接通
		if(K==1){D1=D2=D3=1;D4=0;} //断开
						
	}
} 