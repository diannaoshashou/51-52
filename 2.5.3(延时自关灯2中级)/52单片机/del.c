#include <REGX52.H>
#define on 1
#define off 0
sbit L=P1^0; sbit K=P2^0;
delay(unsigned int i){
	while(i--);
}
main(){
	unsigned char j=120;			  //延时计数，初值120，关灯
	while(1){
		 if(K==0){L=on;j=0;}          //按下K就开灯且计时重新开始
		 if(j<120){delay(55550);j++;} //不到1分钟，就延时且计数加1
		 if(j==120)L=off;		 	  //时间到就关灯
	}
}