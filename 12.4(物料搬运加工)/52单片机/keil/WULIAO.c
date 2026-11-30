#include <REGX52.H>
#include "RTX51tny.h"
#define  uchar unsigned char
#define  uint unsigned int
extern void delay(uint i);

sbit WL4  = P3^5;  //行程1 开关传感器
sbit WL5  = P3^6;  //行程2 开关传感器
sbit WL6  = P3^7;  //行程3 开关传感器
sbit WL7  = P2^0;  //升到位 气缸传感器
sbit WL8  = P2^1;  //降到位 气缸传感器
sbit WL9  = P2^2;  //夹到位 气缸传感器
sbit WL10 = P2^3;  //手爪 光纤传感器
sbit WL11 = P2^4;  //一工位 光电传感器
sbit WL12 = P2^5;  //二工位 光电传感器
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

extern bit gMod,kFlag,erFlag;
extern uchar k,c10,t10;
uchar qWL10,qWL11,qWL12; //球，0=无，1=白，2=黄
uchar n=0; //工步
uchar countK1,countK2;	 //计数
bit pause=0;			 //模式二中，机械手暂停

/* 物料搬运工作任务函数，*/
void wuliaobanyun(void) _task_ 2
{
    while(1){
    switch(n){
	 /* 初始定位 */
	 case 0:
		if(k==0)break;		 //等待按键
		if(WL7){UP;break;}	  //没上升就上升
		LEFT;c10=200;n=2;	  //左移并定时
	 case 2:
		if(c10==0){RIGHT;}	 //时间到反向
		if(WL6)break;        //没到行程3就左移
		STOP;n=4;			  //停止
	 case 4:
		if(!WL9){RELAX;break;}//没放松就放松
		n=6;		  //置球类型为空
	 case 6:
		if(WL5){RIGHT;break;} //右移到行程2
		STOP;n=7;			  //停止
	 
	 /* 模式及按键检测，搬运加工部分 */
	 case 7:
		
		if(gMod)n=30; //模式2
		else n=10;    //模式1
		break; 		
	
	/********** 模式1 ***********/	
	case 10:
		if(kFlag&&k==1){n=11;break;} //起动1
		if(kFlag&&k==2){n=20;break;} //起动2
		n=7;
		break;

	case 11:
		if(WL12){erFlag=1;n=7;break;}	 //无球出错
		countK1=(countK1+1)%10;
		n=12;
	case 12:	
		if(WL8){DOWN;break;}  //下降
		n=13;
	case 13:
		delay(5000);	  //等待稳定再识别球
		n=14;
	case 14:
		if(WL10)qWL12=2;  //识别球
		else qWL12=1;
		n=15;
	case 15:
		if(WL9){CLAMP;break;} //夹紧
		qWL10=qWL12;
		if(qWL10==1)t10=5;    //如果是白球等5秒
		n=16;
	case 16:
		if(t10)break;
		if(WL7){UP;break;}	  //没上升就上升
		if(qWL10==2)t10=5;    //如果是黄球等5秒
		n=17;		
	case 17:
		if(t10)break;
		if(WL6){LEFT;break;}  //没到行程3就左移
		STOP;n=18;			  //停止
	 case 18:
		if(!WL9){RELAX;break;}//没放松就放松
		qWL10=0;n=19;		  //置球类型为空
	 case 19:
		if(WL5){RIGHT;break;} //右移到行程2
		STOP;n=7;			  //停止
		break;
	
	case 20:
		if(WL11){erFlag=1;n=7;break;}	 //无球出错
		countK2=(countK2+1)%10;
		n=21;
	case 21:
		if(WL4){RIGHT;break;}  //右移到行程一
		STOP;n=22;
	case 22:	
		if(WL8){DOWN;break;}  //下降
		delay(5000);n=23;	  //等待稳定再识别球
	case 23:
		if(WL10)qWL11=2;  //识别球
		else qWL11=1;
		n=24;
	case 24:
		if(WL9){CLAMP;break;} //夹紧
		qWL10=qWL11;
		if(qWL10==1)t10=5;    //如果是白球等5秒
		n=16;
		break;
	
	/********** 模式2 **********/
	case 30:
		if(kFlag&&k==1){n=31;break;} //起动1
		if(kFlag&&k==2){n=50;break;} //起动2
		n=7;
		break;
				
	case 31:
		if(WL11||WL12){erFlag=1;n=7;break;}	 //无球出错
		countK1=(countK1+1)%10;
		n=32;
	case 32:
		if(WL8){DOWN;break;}
		delay(5000);n=33;
	case 33:
		if(WL10){qWL11=1;qWL12=2;} //识别球
		else {qWL11=2;qWL12=1;} 
		if(qWL12==1){n=40;break;}
		n=34;
	//抓一工位球到二工位
	case 34:
		if(WL4){RIGHT;break;}
		STOP;n=35;
	case 35:
		if(WL9){CLAMP;break;}
		qWL10=qWL11;		//一工位的球到手爪上
		n=36;
	case 36:
		if(WL7){UP;break;}
		if(WL12==0){pause=1;break;}	//等待二工位无球
		pause=0;n=37;
	case 37:
		if(WL5){LEFT;break;}
		STOP;n=38;
	case 38:
		if(WL8){DOWN;break;}
		if(!WL9){RELAX;break;}
		qWL12=qWL10;		//手爪上的球到二工位
		n=39;
	case 39:
		if(WL7){UP;break;}
		n=7;break;
	//抓二工位球到一工位
	case 40:
		if(WL9){CLAMP;break;}
		qWL10=qWL12;
		n=41;
	case 41:
		if(WL7){UP;break;}
		if(WL11==0){pause=1;break;}  //等待一工位无球
		pause=0;n=42;
	case 42:
		if(WL4){RIGHT;break;}
		STOP;n=43;
	case 43:
		if(WL8){DOWN;break;}
		qWL11=qWL10;
		n=44;
	case 44:
		if(!WL9){RELAX;break;}
		if(WL7){UP;break;}
		if(WL5){LEFT;break;}
		STOP;n=7;
		break;
	//抓黄球
	case 50:
		if(WL11||WL12){erFlag=1;n=7;break;}	 //无球出错
		countK2=(countK2+1)%10;
		n=52;
	case 52:
		if(WL8){DOWN;break;}
		delay(5000);n=53;
	case 53:
		if(WL10){qWL11=1;qWL12=2;} //识别球
		else {qWL11=2;qWL12=1;} 
		if(qWL12==1){n=34;break;}
		n=40;
		break; 
    }

	if(WL10)qWL10=0;	//球不存在清空球标志
	if(WL11)qWL11=0;
	if(WL12)qWL12=0;
	//放球后，清除错误标志
	if((qWL11&&qWL12)==0&&(WL11|WL12)==0)erFlag=0;

    os_switch_task();
  }
}