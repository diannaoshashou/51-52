#include <REGX52.H>
#define	uchar unsigned char
#define	uint unsigned int
extern void delay(uint i);
extern uchar buf[8];
extern void disp3216(void);
extern void strDisp(uchar n,uchar *s);
extern void numDisp(uchar n,uint Num,uchar w);

sbit in =P3^2;
sbit wl =P3^6; sbit btn=P3^7;
bit bin;						/*带盘孔在光耦处*/
#define stop {P2_0=1;P2_1=1;}	/*电机停止*/
#define Mccw {P2_0=0;P2_1=1;}	/*电机反转*/
#define Mcw  {P2_0=1;P2_1=0;}	/*电机正转*/
#define mMax  10				/*最大转数*/
uchar cwFlag; //电机状态标志：0=停止，1=CW，2=CCW
uchar Mcount; //电机光耦输出脉冲计数

main(){
	Mcount=0;
	while(1){
		/* 按键及电机控制 */
		if(wl==0&&Mcount==0){ Mcw;cwFlag=1;}
		if(btn==0&&Mcount==mMax*8){Mccw;cwFlag=2;}
		if((Mcount==mMax*8||Mcount==0)&&(wl&&btn)){stop;cwFlag=0;}
		/* 带盘孔经过光耦时计数 */
		if(in==0&&bin==0){
			bin=1;
			if(cwFlag==1)Mcount++;		//正转 +
			else if(cwFlag==2)Mcount--;	//反转 -
		}
		else if(in&&bin)bin=0;			//孔离开光耦
		/* 显示部分 */
		if(cwFlag==0)strDisp(0,"STOP");		 //显示字串
		else if(cwFlag==1)strDisp(0,"CW  ");
		else if(cwFlag==2)strDisp(0,"CCW ");
		numDisp(6,Mcount/8,2);				//显示转数
		
		disp3216();							//显示扫描
	}
}