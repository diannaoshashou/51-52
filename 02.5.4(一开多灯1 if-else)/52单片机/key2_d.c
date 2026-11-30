#include <REGX52.H>
#define on 0
#define off 1
sbit K=P2^0;
sbit D1=P1^0;sbit D2=P1^1;sbit D3=P1^2;sbit D4=P1^3;
void delay(unsigned int i){	while(i--);} //延时函数
main(){
	unsigned char kCount=0;	   //按键计次变量
	D1=on;D2=D3=D4=off;        //开机D1亮
	delay(55550);delay(55550); //延时约1s
	while(1){
		/*按键处理部分*/
		if(K==0){
			delay(200);	      //延时消抖动
			if(K==0){
				kCount=(kCount+1)%6; //循环加法
				while(K==0);		 //待键释放
			}
		}
		/*灯控制功能部分*/
		if(kCount==0){D1=D2=D3=D4=off;}	         //初始及按第6次, 全关
		else if(kCount==1){ D1=on;D2=D3=D4=off;} //按第1次,点亮D1
		else if(kCount==2){ D1=D2=on;D3=D4=off;} //按第2次,点亮D1，D2
		else if(kCount==3){ D1=D3=on;D2=D4=off;} //按第3次,点亮D1，D3
		else if(kCount==4){ D1=D4=on;D2=D3=off;} //按第4次,点亮D1，D4
		else if(kCount==5){ D1=D2=D3=D4=on;}	 //按第5次,点亮全部
	}
}