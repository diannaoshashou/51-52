#include <REGX52.H>
#include "RTX51TNY.H"
#include <absacc.h>
#define  uchar unsigned char
#define  uint unsigned int
extern delay(uint i);
extern uchar c,c10,sec,k,stepRunNum;
extern uint RunCount,EndNum,speed;
extern bit keyFlag;

//8255地址定义
#define  PA8255 XBYTE[0xfcff]
#define  PC8255 XBYTE[0xfeff]
#define  PE8255 XBYTE[0xffff]
bdata uchar PA,PC; //定义可位寻址的变量
sbit WL4  = PC^7;  //行程1
sbit WL5  = PC^6;  //行程2
sbit WL6  = PC^5;  //行程3
sbit WL7  = PC^4;  //升到位
sbit WL8  = PC^3;  //降到位
sbit WL9  = PC^2;  //夹到位
sbit WL10 = P2^2;  //光纤
sbit WL11 = PC^1;  //一工位
sbit WL12 = PC^0;  //二工位
sbit WL13 = PA^0;  //左移
sbit WL14 = PA^1;  //右移
sbit WL15 = PA^2;  //夹紧
sbit WL16 = PA^3;  //放松
sbit WL17 = PA^4;  //下降

#define STOP     { WL13=1;WL14=1;}	/* 电机停止 */
#define LEFT     { WL13=0;WL14=1;}	/* 左移	   */
#define RIGHT    { WL13=1;WL14=0;}	/* 右移	   */
#define CLAMP    { WL15=0;WL16=1;}  /* 夹紧	   */
#define RELAX    { WL15=1;WL16=0;}  /* 放松	   */
#define MAINTAIN { WL15=1;WL16=1;}  /* 保持	   */
#define UP       { WL17=1;}			/* 上	   */
#define DOWN     { WL17=0;}			/* 下	   */

sbit conP=P1^3;
sbit DC24M=P3^1;
sbit FMQ=P3^0;
#define M_F_OFF	0
#define M_F_ON	1
uchar gStep=0,n=0,ni; //工步
/*  gStep:0=复位,1=自检,2=停止,3=进料,4=识别/分拣,5=放料,6=查询
    n，ni：细分的步数，n控制机械工作流程，ni控制显示         */
uchar gw1s=0,gw2s=0;  //工位1，2的运行时间
bit gzFlag=0;		  //起动标志
uchar gAtMt=0; 		  //自动/手动
uchar gwQ[]={0,0,0,0};  //工位上的球,0=未知,1=黑,2=黄,3=白
uchar pw[6];		//密码输入
uchar count;		//废料分拣组数计数

/* 物料搬运工作任务函数，*/
void wuliaobanyun(void)	_task_ 3{
  uchar i;
  PE8255=0x89;	 //初始化
  PA=0xff;
  FMQ=M_F_OFF;
  DC24M=M_F_OFF;
  gw1s=gw2s=0;
  while(1){
    PC=PC8255;	 //读8255数据到变量“PC”
	switch(n){
	 //复位
	 case 0:
		if(WL7){UP;break;}	//没上升就上升
		ni=n=1;LEFT;c10=200;	//10s计时
	 case 1:
		if(c10==0)RIGHT;	//超时反转
		if(WL6)break;  		//没到行程3
		STOP;n=2;	//停止
	 case 2:
		if(!WL9){RELAX;break;}//没放松就放松
		n=3;
	 case 3:		  //等待步进电机复位完成
	    if(RunCount!=EndNum||RunCount!=10*137||stepRunNum!=3)break;
		c10=40;n=4;			  //计时2秒
	 case 4:	
		if(conP)break;
		if(c10)break;
		gwQ[0]=gwQ[1]=gwQ[2]=0;
		gStep=1;ni=n=6;c10=200;count=0;
	
	//自检			  
	 case 6:
		if(WL4){RIGHT;break;}
		STOP;ni=n=7;
	 case 7:
		if(WL8){DOWN;break;}
		n=8;
	 case 8:
	    if(WL9){CLAMP;break;}
		n=9;
	 case 9:
	    if(WL7){UP;break;}
		n=10;
	 case 10:
	    if(WL6){LEFT;break;}
		STOP;n=11;
	 case 11:
	    if(!WL9){RELAX;break;}
		gw1s=(200-c10)/2; //往返工位一的时间
		c10=200;		  //重新开始
		ni=n=12;
	 case 12:
		if(WL5){RIGHT;break;}
		STOP;ni=n=13;
	 case 13:
		if(WL8){DOWN;break;}
		n=14;
	 case 14:
	    if(WL9){CLAMP;break;}
		n=15;
	 case 15:
	    if(WL7){UP;break;}
		n=16;
	 case 16:
	    if(WL6){LEFT;break;}
		STOP;n=17;
	 case 17:
	    if(!WL9){RELAX;break;}
		gw2s=(200-c10)/2; //往返工位二的时间
		c10=40;ni=n=18;			  //计时2秒
	 case 18:	
		if(c10)break;
		ni=n=20;gStep=2;	 //停止
	 //等待起动
	 case 20:
	    if(k=='F'&&keyFlag){n=80;break;}
		if(!gzFlag)break;
		gStep=3;ni=n=21;	 
	 //进料
	 case 21:
	 	DC24M=M_F_ON;
		c10=40;ni=n=22;	  //2秒定时
	 case 22:
	    if(c10)break;	  //直流24V电机工作2秒
		DC24M=M_F_OFF;
		c10=60;n=23;
	 case 23:
	    if(c10==0){
		   if(c<10)FMQ=M_F_ON;	 //超过3秒无球
		   else    FMQ=M_F_OFF;	 //蜂鸣报警
		}
		if(WL11&&WL12)break;
		FMQ=M_F_OFF;
		c10=40;n=24;			 
	 case 24:
	    if(c10)break;			 //显示保持2秒
		gStep=4;ni=n=25;i=0;
	 //识别
	 case 25:		 //自动/手动？
	 	if(gAtMt){
		  if(k>=1&&k<=3&&keyFlag){
			gwQ[i]=k;i=(i+1)%3;	  //1～3键输入球代号
			k=' ';				  //消毁键值，防止重复输入
		  }
		  if(k=='Y'&&keyFlag&&(gwQ[0]+gwQ[1]+gwQ[2])==6&&
		  		(gwQ[0]|gwQ[1]|gwQ[2])==3)ni=n=32; //等待确认
		  break;
		}	 
	 case 26:
	    if(WL5){RIGHT;break;}	 //到二工位
		STOP;ni=n=27;
	 case 27:
	    if(WL8){DOWN;break;}
		delay(5000);n=28;
	 case 28:
		if(WL10==0)gwQ[1]=3;	  //白球
		else if(WL10==1&&WL12==0)gwQ[1]=2; //黄球
		else gwQ[1]=1;			  //黑球
		n=29;
	 case 29:
		if(WL4){RIGHT;break;}	//到一工位
		STOP;delay(5000);
		ni=n=30;
	 case 30:
	    if(WL10==0)gwQ[2]=3;	  //白球
		else if(WL10==1&&WL11==0)gwQ[2]=2; //黄球
		else gwQ[2]=1;			  //黑球
		gwQ[0]=6-gwQ[1]-gwQ[2];
		ni=n=31;
	 case 31:
	    if(WL7){UP;break;}		 //归位
		if(WL6){LEFT;break;}
		STOP;c10=40;ni=n=32;
	 case 32:
	    if(c10)break;
		if(gwQ[0]==1&&gwQ[1]==2&&gwQ[2]==3)sec=0;	  //计算分拣时间
		else if(gwQ[0]==2&&gwQ[1]==1&&gwQ[2]==3)sec=(gw2s+5)/10; //4舍5入
		else if(gwQ[0]==2&&gwQ[1]==3&&gwQ[2]==1)sec=(gw1s+5)/10;
		else if(gwQ[0]==1&&gwQ[1]==3&&gwQ[2]==2)sec=(gw1s+gw2s+5)/10;
		else if(gwQ[0]==3&&gwQ[1]==1&&gwQ[2]==2)sec=(gw1s+gw1s+5)/10;
		else if(gwQ[0]==3&&gwQ[1]==2&&gwQ[2]==1)sec=(gw1s+gw2s+5)/10;
		ni=n=40;
	 //分拣
	 case 40:	 
		if(gwQ[0]==1&&gwQ[1]==2&&gwQ[2]==3)c10=40,ni=n=48;
		else if(gwQ[0]==2&&gwQ[1]==1&&gwQ[2]==3)n=45;
		else if(gwQ[0]==2&&gwQ[1]==3&&gwQ[2]==1)n=41;
		else if(gwQ[0]==1&&gwQ[1]==3&&gwQ[2]==2)n=41;
		else if(gwQ[0]==3&&gwQ[1]==1&&gwQ[2]==2)n=41;
		else if(gwQ[0]==3&&gwQ[1]==2&&gwQ[2]==1)n=45;
		else {n=26;break;}
		break;
	 case 41:
	 	if(WL4){RIGHT;break;}
		STOP;
	    if(WL8){DOWN;break;}
		if(WL9){CLAMP;break;}
		n=43;
	 case 43:
		if(WL7){UP;break;};
		if(WL6){LEFT;break;}
		STOP;
		if(!WL9){RELAX;break;}
		gwQ[3]=gwQ[2];gwQ[2]=gwQ[1];
	    gwQ[1]=gwQ[0];gwQ[0]=gwQ[3];
		n=40;
		break;
	 case 45:
	  	if(WL5){RIGHT;break;}
		STOP;
	    if(WL8){DOWN;break;}
		if(WL9){CLAMP;break;}
		n=46;
	 case 46:
		if(WL7){UP;break;};
		if(WL6){LEFT;break;}
		STOP;
		if(!WL9){RELAX;break;}
		gwQ[3]=gwQ[1];gwQ[1]=gwQ[0];gwQ[0]=gwQ[3];
		ni=n=40;
		break;		
	 case 48:   
		if(c10)break;
		gStep=5;ni=n=50;
	//放料
	 case 50:
	    speed=2240;
		EndNum=60*137;
		RCAP2L=(65536-speed)%256;	//计算定时器重装值
		RCAP2H=(65536-speed)/256;
		n=51;
	 case 51:
	    if(RunCount!=EndNum)break;
		speed=6000;
		EndNum=80*137;
		RCAP2L=(65536-speed)%256;	//计算定时器重装值
		RCAP2H=(65536-speed)/256;		
		n=52;
	 case 52:
	    if(RunCount!=EndNum)break;
		c10=40;
		n=53;
	 case 53:
	    if(c10)break;
		if(WL11==0||WL12==0){FMQ=M_F_ON;break;}
		gwQ[0]=gwQ[1]=gwQ[2]=0;
		FMQ=M_F_OFF;
		speed=2240;
		EndNum=10*137;
		RCAP2L=(65536-speed)%256;	//计算定时器重装值
		RCAP2H=(65536-speed)/256;
		n=55;
	 case 55:
	    if(RunCount!=EndNum)break;
		gStep=2;gzFlag=0;
		count++;       //完成一组，计数加1
		n=20;
		break;
	 //密码输入与验证，数据查询
	 case 80:
	    gStep=6;
		for(i=0;i<sizeof(pw);i++)pw[i]=' ';
		i=0;ni=n=81;
	 case 81:
	    if(k<=9&&keyFlag){
		   if(i<6)pw[i]=k;	 //输入密码
		   k=' ';
		   if(i<6)i++;
		}else if(k=='Y'&keyFlag){ //确认
		   if(pw[0]==9&&
		      pw[1]==8&&
			  pw[2]==7&&
			  pw[3]==6&&
			  pw[4]==5&&
			  pw[5]==4){ni=n=82,c10=40;} //正确
		   else {ni=n=20,gStep=2;}	  	 //错误
		}
		break;
	 case 82:
		if(c10)break;	  //2秒后自动返回
		ni=n=20,gStep=2;
		break;
    }
	PA8255=PA;	 //送变量“PA”数据到8255的“PA口”
    os_switch_task();
  }
}