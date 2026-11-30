#include <REGX52.H>
#define uchar unsigned char
#define uint unsigned int
sbit clk=P3^6; sbit dir=P3^7;	  		//控制引脚
void delay(uint i);
void Init1602(void);					//初始化1602
void sTo1602(char r,char c,uchar *s);	//显示字符串
void nTo1601(char r,char c,uchar *num);	//显示一字节数

uchar stepCount=0;				 		//步数
uchar code stepABCD[8]={0xF3,0xF1,0xF9,0xF8,0xFc,0xF4,0xF6,0xF2};
main(){
	uchar i=0;
	P3=stepABCD[i];	//初始化
	Init1602();	
	while(1){
		if(clk==0){		//按键步进脉冲
			delay(200);	//防抖动干扰
			if(clk==0){
				if(dir){i=(i+1)%sizeof(stepABCD);stepCount++;}
				else {i=(i==0)?sizeof(stepABCD)-1:--i;stepCount--;}
				P3=stepABCD[i];	   //输出“相”电压
				while(clk==0);
			}
		}		
		//显示部分
		if(dir)sTo1602(0,0,"step CW ");
		else   sTo1602(0,0,"step CCW");
		nTo1601(1,13,&stepCount);
	}
}