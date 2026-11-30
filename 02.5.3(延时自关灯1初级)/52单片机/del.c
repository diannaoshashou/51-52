#include <REGX52.H>
#define on 1
#define off 0
sbit L=P1^0; sbit K=P2^0;
delay(unsigned int i){
	while(i--);
}
main(){
	unsigned char j;	
	L=off;              //开机L呈关闭状态
	while(1){
		if(K==0){		//如果按下
		 	L=on;		//就开灯
			for(j=0;j<120;j++)delay(55550);	//延时1分钟
			L=off;							//然后关灯
		}
	}
}