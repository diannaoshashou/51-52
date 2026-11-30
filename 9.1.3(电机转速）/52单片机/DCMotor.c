#include <REGX52.H>
#define	uchar unsigned char
#define	uint unsigned int
extern void disp3216(void);
extern void strDisp(uchar n,uchar *s);
extern void numDisp(uchar n,uint Num,uchar w);

sbit mOUT =P3^2;
sbit wl =P3^6; sbit btn=P3^7;
#define stop {P2_0=1;P2_1=1;}	/*电机停止*/
#define MCCW {P2_0=0;P2_1=1;}	/*电机反转*/
#define MCW  {P2_0=1;P2_1=0;}	/*电机正转*/
bit inFlag=0;					/*电机信号标志*/
uchar cwFlag; /* 电机状态：0=停止，1=CW，2=CCW */
uint c=0;     /* 定时计数 */
uchar MBuf[8]={0,0,0,0,0,0,0,0}; /* 采样值缓存 */
uchar MBuf_i=0;					 /* 滑动记录索引 */

main(){
	uint temp;
	uchar i;
	TMOD=0x01;
	EA=ET0=TR0=1;
	while(1){
		if(wl==0){ MCW;cwFlag=1;}	 /* 电机正反转 */
		if(btn==0){MCCW;cwFlag=2;}
		/* 求采样值总和 */
		temp=MBuf[0];
		for(i=1;i<sizeof(MBuf);i++)temp+=MBuf[i];
		/* 显示部分 */
		if(cwFlag==0)strDisp(0,"STOP");		 //显示字串
		else if(cwFlag==1)strDisp(0,"CW  ");
		else if(cwFlag==2)strDisp(0,"CCW ");
		numDisp(4,temp/sizeof(MBuf),4);		 //显示平均值
		disp3216();							 //显示扫描
	}
}
time0()interrupt 1
{
	TL0=(65536-1000)%256;
	TH0=(65536-1000)/256;
	c++;
	if(mOUT==0&&inFlag==0){
		 MBuf[MBuf_i]=(60000/8)/c;		 //计算速度
		 c=0;inFlag=1;					 //重置
		 MBuf_i=(MBuf_i+1)%sizeof(MBuf);
	}else if(mOUT==1&&inFlag==1){
		 inFlag=0;
	}
}
