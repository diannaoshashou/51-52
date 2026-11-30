#include <REGX52.H>
sbit S1=P1^4;sbit S2=P1^5;sbit S3=P1^6;	  //传感器
sbit M=P1^7;							  //电机
sbit L1=P1^0;sbit L2=P1^1;sbit L3=P1^2;	  //指示灯
delay(unsigned int i){	while(--i);}
extern unsigned char buf[8];			  //显示缓冲
extern display();						  //显示函数
unsigned char c,t10;					  //定时
bit bS1,bS2,bS3;						  //标志
unsigned char wlCount;					  //物料计数
main()
{
	M=1;bS1=bS2=bS3=0;
	wlCount=0;
	TMOD=0x01;
	EA=ET0=TR0=1;
	while(1){
		/*传感器信号处理*/
		if(S1==0&&bS1==0){				 //S1传感器信号
			delay(100);					 //消抖动
			if(S1==0){bS1=1; wlCount++;} //传送带上增加一个物料
		}
		if(S1==1&&bS1==1)bS1=0;
	   	if(S2==0&&bS2==0){				 //S2传感器信号
			delay(100);
			if(S2==0)bS2=1;				 //物料进入S2区域
		}
		if(S2==1&&bS2==1)				 //物料移走
			{bS2=0;wlCount--;t10=200;}	 //传送带上减少一个物料
		bS3=!S3;						 //S3传感器信号
		/*电机控制*/		
		if(wlCount&&(bS2==0||bS3==0))M=0;
		if((bS2&&bS3)||(wlCount==0&&t10==0))M=1;
		/*指示灯控制*/			
		L1=(bS1&&c%10<5)?0:1;
		L2=M;
		L3=(bS3&&c%20<10)?0:1;
		/*显示数据准备*/
		buf[0]=bS1?1:20;
		buf[1]=bS2?2:20;
		buf[2]=bS3?3:20;
		buf[3]=buf[5]=(M==0&&c%10<5)?20:22;
		buf[4]=wlCount;
		buf[7]=t10/20+1;	//换算为“秒”来显示
		buf[6]=(wlCount==0&&t10!=0)?buf[7]/10:20;
		buf[7]=(wlCount==0&&t10!=0)?buf[7]%10:20;
		/*调用显示函数*/
		display();
	}
}
tim0() interrupt 1
{
	TL0=(65536-50000)%256;
	TH0=(65536-50000)/256;
	c++; if(c>=200)c=0;		   //c,循环计时器
	if(wlCount==0&&t10>0)t10--;//t10,倒计时器		
}