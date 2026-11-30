#include <REGX52.H>
#define uchar unsigned char
#define uint unsigned int
extern Init1602();
extern sTo1602(char r,char c,uchar *s);
extern nTo1602(char r,char c,uint num);

sbit k1=P3^5;sbit k2=P3^6;sbit k3=P3^7;
#define moveR 0	  /*右移值*/
#define moveL 1	  /*左移值*/
#define RNUM  1186 /*归0常数*/
sbit dir=P2^3;	  /*方向控制*/
sbit clk=P2^4;	  /*步进脉冲*/
sbit RL=P2^7;	  /*右限位信号*/

uint RunCount,EndNum; //当前步数，目标步数
uint speed=2000;	  //速度系数20～60000
uchar TL,TH;		  //缓存
uchar stepRunNum=0;   //电机工作，1=回参考点，2=归0，3=跟踪

main()
{		
	Init1602();					//LCD初始化
	sTo1602(0,0,"State:");
	sTo1602(1,0,"NumberStep:");
	TMOD=0x01;					//定时器初始化
	EA=ET0=1;
	EndNum=0;
	TR0=1;
    while(1){ 
      	 if(k1==0)EndNum=0*137;	  //按键设定目标
		 if(k2==0)EndNum=60*137;  //137为每毫米脉冲数
		 if(k3==0)EndNum=110*137; 
		 
		 nTo1602(1,11,RunCount);    //显示脉冲计数
		 if(dir)sTo1602(0,6,"CW ");	//显示方向
		 else 	sTo1602(0,6,"CCW");
		 nTo1602(0,11,EndNum/137);	//显示目标位置
		 
		 TL=(65536-speed)%256;	//计算定时器重装值
		 TH=(65536-speed)/256;	//减轻中断函数负担	 
    }    
}

#define clkOUT clk=0;for(t=0;t<2;t++);clk=1	/*步进脉冲宏*/
/* 步进电机用定时器0来驱动 */
tim0()interrupt 1
{
	uchar t;
	TL0=TL;	TH0=TH;	
	switch(stepRunNum){
		case 0:			  //0～2为初始定位
			dir=moveL;
			stepRunNum=1;			
		case 1:			  //去参考点
			if(RL==0){ clkOUT;break;}
			else {dir=moveR;RunCount=RNUM;stepRunNum=2;}			
		case 2:			  //去0点
			if(RunCount--){ clkOUT;break;}
			else  {RunCount=0;stepRunNum=3;}
		case 3:			  //跟踪状态
			if(RunCount<EndNum){
				dir=moveR; clkOUT; RunCount++;		
			}
			else if(RunCount>EndNum){
				dir=moveL; clkOUT; RunCount--;
			}
	}	 	
}