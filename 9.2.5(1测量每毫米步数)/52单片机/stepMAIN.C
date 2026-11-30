#include <REGX52.H>
#define uchar unsigned char
#define uint unsigned int
extern void delay(uint i);
extern Init1602();
extern sTo1602(char r,char c,uchar *s);
extern nTo1602(char r,char c,uint num);

sbit kL=P3^6; sbit kR=P3^7;	 /*按钮*/
#define moveR 0		/*右移值*/
#define moveL 1		/*左移值*/
#define RNUM  1185	/*归0步数*/
sbit dir=P2^3;		/*方向控制*/
sbit clk=P2^4;		/*步进脉冲*/
sbit RL=P2^7;		/*右限位信号*/
uint RunCount;		/*当前步数*/
void stepReset(void);  /* 初始定位 */

main(){		
	Init1602();
	sTo1602(0,0,"RunCount: ");//显示字符串
	sTo1602(1,0,"Num(n/mm):");
	stepReset();			   //归0
	while(1){ 
      	nTo1602(0,10,RunCount);		//显示，前进步数
		nTo1602(1,10,RunCount/150); //满度时即是每变毫米步数
		if(kR==0){		 //右移
		 	dir=moveR;
			clk=0;delay(1);clk=1;delay(100);	
			RunCount++;		
		}
		else if(kL==0){	 //左移
			dir=moveL;
			clk=0;delay(1);clk=1;delay(100);
			RunCount--;
		}		
    }    
}

/* 步进电机初始定位 */
void stepReset(void){
	uint i;
	dir=moveL;   //左移
	while(RL==0)	//没到右参考点，就继续左移
		{clk=0;delay(1);clk=1;delay(30);}
	dir=moveR;          //改方向，根据实际情况取舍此行
	for(i=0;i<RNUM;i++){ //归0
		clk=0;delay(1);clk=1;delay(30);
	}
	RunCount=0;         //完成初始定位，步数归0
}