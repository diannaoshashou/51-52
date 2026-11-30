#include <REGX52.H>
#include "RTX51tny.h"
#define  uchar unsigned char
#define  uint unsigned int
extern delay(uint i);
extern uchar gStep,gAtMt,stepRunNum,n;
extern bit gzFlag;
extern bdata uchar PA;

sbit DC24M=P3^1;   //直流电机
sbit FMQ=P3^0;	   //蜂鸣器
sbit conP=P1^3;	   //电源开关
sbit POW=P1^2;	   //电源控制
#define M_F_OFF	0
#define M_F_ON	1
#define P_OFF	1
#define P_ON	0

sbit col3=P0^0;sbit col2=P0^1;sbit col1=P0^2;sbit col0=P0^3;
sbit row0=P2^4;sbit row1=P2^5;sbit row2=P2^6;sbit row3=P2^7;
uchar key_get(){
    uchar k=' ';
    col0=col1=col2=col3=row0=row1=row2=row3=1;
    row0=0; k=col0==0?7:col1==0?8:col2==0?9:col3==0?'S':k; row0=1;
    row1=0; k=col0==0?4:col1==0?5:col2==0?6:col3==0?'T':k; row1=1;
    row2=0; k=col0==0?1:col1==0?2:col2==0?3:col3==0?'P':k; row2=1;
    row3=0; k=col0==0?'A':col1==0?0:col2==0?'F':col3==0?'Y':k; row3=1;    
    return k;  //返回键值
}
//发送初始化信息
init_W_S_M(){
   n=0;			 //机械手复位
   stepRunNum=0; //步进电机复位
   DC24M=M_F_OFF;//直流电机停止
   gStep=0;		 //显示初始化
   gAtMt=0;		 //自动模式
   gzFlag=0;	 //清0工作标志
}

uchar k=' ';
bit keyFlag;   //键按下标志
bit pDC24M;	   //暂停现场缓存
uchar pn,pPA;  //暂停现场缓存

void getKey(void) _task_ 2{
  bit bconP=conP;
  while(1){
	//电源控制
	if(conP){
		if(n==4&&gStep==0)POW=P_OFF,gStep=2;
		else if(bconP!=conP&&POW==P_ON){
		   init_W_S_M();
		   bconP=conP;
		}
	}else{
		POW=P_ON;
		if(bconP!=conP){
		   delay(2000);//上电时等待电源稳定
		   bconP=conP;
		   init_W_S_M();
		}
	}
	//4x4键盘
	if(key_get()!=' '&&keyFlag==0&&conP==0){
	  delay(150);
	  if(key_get()!=' '){
		 k=key_get();keyFlag=1;
		 switch(k){
		   case 'A': gAtMt=(gAtMt+1)%2;	break; //自动/手动
		   
		   case 'S':	   //起动
		     gzFlag=1;
			 if(n==255){
				n=pn;PA=pPA;DC24M=pDC24M;TR1=TR2=1;
			 }
			 break;
		   
		   case 'T': init_W_S_M(); break;		//停止键，复位
		   			 
		   case 'P':		//暂停键
		     if(n!=255){
			   pn=n;pPA=PA;pDC24M=DC24M;	//现场保护
			   PA|=0x03;DC24M=M_F_OFF;n=255;TR1=TR2=0;//暂停工作
			 }
		 }
	  }
	}
	if(key_get()==' '&&keyFlag)keyFlag=0; //键释放

	os_switch_task();
  }
}
