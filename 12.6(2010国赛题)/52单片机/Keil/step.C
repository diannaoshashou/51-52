#include <REGX52.H>
#define uchar unsigned char
#define uint unsigned int

#define moveR 0	  /*右移值*/
#define moveL 1	  /*左移值*/
#define RNUM  1186 /*归0常数*/
sbit dir=P1^0;	  /*方向控制*/
sbit clk=P1^1;	  /*步进脉冲*/
sbit RL=P2^3;	  /*右限位信号*/

uint RunCount,EndNum; //当前步数，目标步数
uint speed=2240;	  //速度系数20～60000(224,672)
uchar stepRunNum=0;   //电机工作，1=回参考点，2=归0，3=跟踪

#define clkOUT clk=0;for(t=0;t<2;t++);clk=1	/*步进脉冲宏*/
/* 步进电机用定时器2来驱动 */
tim2()interrupt 5
{
	uchar t;
	TF2=0;
	switch(stepRunNum){
		case 0:			  //0～2为初始定位
			dir=moveL;
			stepRunNum=1;			
		case 1:			  //去参考点
			if(RL==0){ clkOUT;break;}
			else {dir=moveR;RunCount=RNUM;stepRunNum=2;}			
		case 2:			  //去0mm处
			if(RunCount--){ clkOUT;break;}
			else  {RunCount=0;EndNum=10*137;stepRunNum=3;}//去10mm处
		case 3:			  //跟踪状态
			if(RunCount<EndNum){
				dir=moveR; clkOUT; RunCount++;		
			}
			else if(RunCount>EndNum){
				dir=moveL; clkOUT; RunCount--;
			}
	}	 	
}