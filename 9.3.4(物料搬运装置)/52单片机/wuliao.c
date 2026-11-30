#include <REGX52.H>
#define	uint unsigned int
#define	uchar unsigned char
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

#define STOP     WL13=1;WL14=1	/* 电机停止 */
#define LEFT     WL13=0;WL14=1	/* 左移	   */
#define RIGHT    WL13=1;WL14=0	/* 右移	   */
#define CLAMP    WL15=0;WL16=1  /* 夹紧	   */
#define RELAX    WL15=1;WL16=0  /* 放松	   */
#define MAINTAIN WL15=1;WL16=1  /* 保持	   */
#define UP       WL17=1			/* 上	   */
#define DOWN     WL17=0			/* 下	   */

uchar n=0; //工步
uchar qx=0;//0=?,1=白，2=黄，3=黑，4=无
uint  qCount=0;			   //抓球计数
/* 物料搬运工作函数，*/
void WL_WORK(void){
  switch(n){
	case 0:
		if(WL7){UP;break;}	  //没上升就上升
		n=2;
	case 2:
		if(WL6){LEFT;break;}  //没到行程3就左移
		STOP;n=4;			  //停止
	case 4:
		if(!WL9){RELAX;break;}//没放松就放松
		qx=0;n=6;			  //置球类型为空
	case 6:
		if(WL4){RIGHT;break;} //右移到行程1
		STOP;n=8;			  //停止
	case 8:
		if(WL8){DOWN;break;}  //下降
		n=10;
	case 10:
		if(WL10==0)qx=1;	  //白球
		else if(WL10==1&&WL11==0)qx=2; //黄球
		else qx=0;			  //待定
		n=12;break;
	case 12:
		if(WL9){CLAMP;break;}  //夹紧
		if(WL10==0&&WL11==1&&qx==0)qx=3; //黑球
		else if(WL10==1&&WL11==1)qx=4;	//无球
		if(qx!=0&&qx!=4)qCount++;	 //抓球数加1
		n=0;break;					 //跳到“复位”处
  }
}