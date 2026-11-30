#include <REGX52.H>
#define on 0
#define off 1
sbit K=P1^1;
sbit LED=P1^0;
delay(unsigned int i){
	while(i--);
}
main(){
	while(1){
	   if(K==0){	 //如果K按下就进入
		   delay(1110);  //延时约10毫秒
		   if(K==0){	 //确认按下		   
		  	 	while(K==0); //如果按住，就等待
				LED=!LED;	 //按钮释入，LED反转
		   }		   
	   }
	}
}