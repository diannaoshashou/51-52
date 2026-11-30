#include <REGX52.H>
#define on 0
#define off 1
sbit K=P1^1;
sbit LED=P1^0;
main(){
	while(1){
		if(K==0)			 //如果K按下
		{	 				 //就进入
			while(K==0); 	 //如果按住，就等待
			LED=!LED;	 	 //按钮释放,LED反转
		}
	}
}