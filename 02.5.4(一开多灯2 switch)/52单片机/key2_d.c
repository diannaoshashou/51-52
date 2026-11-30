#include <REGX52.H>
#define on 0
#define off 1
sbit K=P2^0;
sbit D1=P1^0;sbit D2=P1^1;sbit D3=P1^2;sbit D4=P1^3;
void delay(unsigned int i){	while(i--);} //延时函数
main(){
	unsigned char kCount=0;	   //按键计次变量
	D1=on;D2=D3=D4=off;        //开机
	delay(55550);delay(55550); //延时约1s
	while(1){
		/*按键处理部分*/
		if(K==0){
			delay(1110);	         //延时消抖动
			if(K==0){
				kCount=(kCount+1)%6; //循环加法
				while(K==0);		 //待键释放
			}
		}

		/*灯控制功能部分*/
		switch(kCount){
			case 0:	                      //初始及按第6次
				D1=D2=D3=D4=off;break;	  //全关				
			case 1:	                      //按第1次
				D1=on;D2=D3=D4=off;break; //点亮D1				
			case 2:	                      //按第2次
				D1=D2=on;D3=D4=off;break; //点亮D1，D2				
			case 3:	                      //按第3次
				D1=D3=on;D2=D4=off;break; //点亮D1，D3				
			case 4:	                      //按第4次
				D1=D4=on;D2=D3=off;break; //点亮D1，D4				
			case 5:	                      //按第5次
				D1=D2=D3=D4=on;break;	  //点亮全部				
		} 		
	}
}