#include <REGX52.H>
delay(unsigned int i){while(--i);}
#define moveR  0	/*右移*/
#define moveL  1	/*左移*/
#define RNUM 1185	/*参考点到0刻度的步数,需实验确定*/
sbit dir=P2^3;	  /*方向控制*/
sbit clk=P2^4;	  /*步进脉冲*/
sbit RL=P2^7;	  /*右限位信号*/
unsigned int RunCount; /*当前步数*/
/* 步进电机初始定位 */
stepReset(){
	unsigned int i;
	dir=moveL;      //左移
	while(RL==0)	//没到右参考点，就继续左移
		{clk=0;delay(1);clk=1;delay(30);}
	dir=moveR;           //改方向，根据实际情况取舍此行
	for(i=0;i<RNUM;i++){ //归零
		clk=0;delay(1);clk=1;delay(30);
	}
	RunCount=0;         //完成初始定位，步数归0
}
main(){
	stepReset();
	while(1);    
}