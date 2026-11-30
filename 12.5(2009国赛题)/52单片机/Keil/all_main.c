#include <REGX52.H>
#include "RTX51TNY.H"
#define  uchar unsigned char
#define  uint unsigned int
extern uchar key_get();
extern display(uchar *buf);
//公用延时函数
void delay(uint i){ while(i--);}

sbit WL4  = P3^5;  //行程1
sbit WL5  = P3^6;  //行程2
sbit WL6  = P3^7;  //行程3
sbit WL7  = P2^0;  //升到位
sbit WL8  = P2^1;  //降到位
sbit WL9  = P2^2;  //夹到位
sbit WL10 = P2^3;  //光纤
sbit WL11 = P2^4;  //一工位
sbit WL12 = P2^5;  //二工位
sbit WL13 = P3^0;  //左移
sbit WL14 = P3^1;  //右移
sbit WL15 = P3^2;  //夹紧
sbit WL16 = P3^3;  //放松
sbit WL17 = P3^4;  //下降

#define STOP     { WL13=1;WL14=1;}	/* 电机停止 */
#define LEFT     { WL13=0;WL14=1;}	/* 左移	   */
#define RIGHT    { WL13=1;WL14=0;}	/* 右移	   */
#define CLAMP    { WL15=0;WL16=1;}  /* 夹紧	   */
#define RELAX    { WL15=1;WL16=0;}  /* 放松	   */
#define MAINTAIN { WL15=1;WL16=1;}  /* 保持	   */
#define UP       { WL17=1;}			/* 上	   */
#define DOWN     { WL17=0;}			/* 下	   */

uchar c=0,c10;			//定时变量
bit kFlag;				//键按下标志
uchar keyNum;		 	//键值存放
bit fWL13,fWL14;		//暂停时缓存电机状态
uchar fn;				//暂停时工步缓存n
uchar n=0;      //工步
uint qCount=0;  //抓球计数
uchar gStep=0;	//工步,0=开机,1=设置,2=工作,3=停止,4=暂停,5=错误

/* 按键处理任务 */
void key_task() _task_ 0{
  TMOD=(TMOD&0x0F)|0x10;	 //初始化定时器
  EA=ET1=TR1=1;
  os_create_task(1);		//添加任务到列表
  os_create_task(2);
  while(1){
	keyNum=key_get();
	if(' '!=key_get()&&kFlag==0){	 //有键
	  delay(150);					 //去抖
	  if(' '!=key_get()){			 //键确认
		kFlag=1;				 //键按下
		keyNum=key_get();		 //键值刷新
		if(keyNum=='+'&&gStep==1&&qCount<10000)qCount++;  //加键
		if(keyNum=='-'&&gStep==1&&qCount>0)qCount--;	  //减键
		if(keyNum=='s'){		                          //设置键
			if(gStep==0)gStep=1;
			else if(gStep==3||gStep==5){n=0;gStep=1;}
		}
		if(keyNum=='Y'&&(gStep==1||gStep==4)){ //运行键
			gStep=2;
			if(n==255){				         //若暂停，则
				n=fn; WL13=fWL13; WL14=fWL14;//恢复现场
			}
		}
		if(keyNum=='T'&&gStep==2){		 //停止键
			gStep=3;WL13=WL14=1;n=254;
		}
		if(keyNum=='P'&&gStep==2){		//暂停键
			gStep=4;
			fn=n;fWL13=WL13;fWL14=WL14;	//暂停前保存现场
			n=255;
		}
	  }
	}
    if(' '==key_get()&&kFlag)kFlag=0;//键释放
	os_switch_task();
  }
}
/* 物料搬运工作任务函数，*/
void wuliaobanyun(void)	_task_ 2{
  while(1){
    switch(n){
	  case 0:
		if(WL7){UP;break;}	  //没上升就上升
		c10=200;n=2;			  //定时10秒
	  case 2:
	 	if(WL6&&c10==0)  {RIGHT;break;}	//超时则右移
		else if(WL6&&c10){LEFT;break;}  //左移
		STOP;n=4;			  //停止
	  case 4:
		if(!WL9){RELAX;break;}//没放松就放松
		if(qCount>0)qCount--; //每放一个球，剩余抓球数减1
		if(qCount==0&&gStep!=0)gStep=1;
		n=6;			  	  
	  case 6:
		if(WL5){RIGHT;break;} //右移到行程二
		STOP;n=7;			  //停止
	  
	  case 7:
		if(gStep!=2||qCount==0)break; //非工作状态或计数为0
		n=8;
	  case 8:
	  	if(WL4){RIGHT;break;}
		STOP;c10=60;n=10;	  //3s定时开始
	  case 10:
	    if(c10==0)gStep=5;	  //超时报警
		if(WL11)break;
		if(WL8){DOWN;break;}  //下降
		n=12;
	  case 12:
		if(c10==0)gStep=5;	  //超时报警
		if(WL9){CLAMP;break;} //夹紧
		gStep=2;n=0;		  //跳到“复位”处
		break;
	//暂停处		  
	  case 255: STOP; break;
    }
    os_switch_task();
  }
}
/* 定时 */
time1() interrupt 3 {
    TL1=(65536-5*110592/12)%256;
    TH1=(65536-5*110592/12)/256;
    c++;  if(c>=20)c=0;		 // 按1/20秒速率计时，1秒循环    
    if(c10>0&&n!=255)c10--;	 // 按1/20秒速率到计时
}