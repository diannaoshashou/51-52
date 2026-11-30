#include <REGX52.H>
#include <Fun1602.h> /* 液晶1602操作函数 */
#include <C24xx.h>   /* 包含I2C 操作函数 */
#define OFF 1
#define ON 0
sbit OUT=P3^5;
sbit Set=P1^4; sbit Add=P1^5;sbit Sub=P1^6;sbit Save=P1^7;
uchar c,c2=0,s2=0;	//定时计数变量
char time[6]={10,7,21,12,0,0};//年，月，日，时，分，秒
//星期的英文及数字表示
uchar code WeekEN[7][4]=
	{"Mo1\0","Tu2\0","We3\0","Th4\0","Fr5\0","Sa6\0","Su7\0"};
//每月天数
uchar code MonArr[2][13]={0,31,28,31,30,31,30,31,31,30,31,30,31,
						  0,31,29,31,30,31,30,31,31,30,31,30,31};

//判断是否闰年，返回1=闰年
bit LeapYear(char Year){
   int Y=Year+2000;
   if(!(Y%400)||(!(Y%4) && (Y%100)))return 1;
   else return 0;
}
/**   获取星期,0-5为星期一至六，6为星期日   **/
uchar getWeek(char Year,char Mon,char Day)
{
	char i;
	int  tempDay=0,tempY=2000+Year-1;//tempY为过去了多少年
	for(i=1;i<=Mon-1;i++)tempDay+=MonArr[LeapYear(Year)][i];
	tempDay+=Day-1;
	return (tempY+tempY/4-tempY/100+tempY/400+tempDay)%7;
}
/* 根据“年”，“月”确定当月最大天数 */
setDay(char Year,char Mon,char *Day){
	if(*Day>MonArr[ LeapYear(Year)][Mon])
		*Day=MonArr[ LeapYear(Year)][Mon];
}
/* 初始化24C02 */
init2402(){
	uint i;
	uchar temp[2]={0xff,0xff};
	for(i=0;i<256;i+=2)Wr24XX(i,temp,2);
}
/* 分析当前时间是否打铃 */
uint OUT_OK(){
	uint i=0;
	uchar temp[2];
	for(i=0;i<256;i+=2){   
		Re24XX(i,temp,2);
		if(temp[0]==time[3] && temp[1]==time[4])return i;
	}
	return 256;
}
/* 搜索一个可用位置来存入时间信息 */
SaTime(char *t){
	uint i;
	uchar temp[2];
	for(i=0;i<256;i+=2){
		Re24XX(i,temp,2);	//读一组数据
		if(temp[0]==0xff && temp[1]==0xff)
			{ Wr24XX(i,t,2); return;}
	}
}
/* 中断函数——时钟 */
tim0()interrupt 1
{
	TL0=(65536-50000)%256;
	TH0=(65536-50000)/256;
	if(c2>0)c2--;	   //按键连加，连减计时
	c++;
	if(c==20){
		if(s2>0)s2--;  //设置状态自动退出定时
		c=0;time[5]++;		//秒
		if(time[5]>=60){
			time[5]=0;time[4]++;  //分
			if(time[4]>=60){
				time[4]=0;time[3]++;   //时
				if(time[3]>=24){
					time[3]=0;time[2]++;  //日，处理大小月及闰年问题
					if(time[2]>=MonArr[ LeapYear(time[0])][time[1]]){
						 time[2]=1;time[1]++;   //月
						 if(time[1]>=13){
						 	time[1]=1;time[0]++;   //年
						 }
					}
				}
			}
		}
	}
}
/* 加键功能 */
keyAdd(char k){
	switch(k){
		case 1:				//年加1
		  	if(time[0]<127)time[0]+=1; 
		  	setDay(time[0],time[1],&time[2]); //设置当月天数
			break;
		case 2:			   //月加1
		  	if(time[1]<12)time[1]+=1;  
			setDay(time[0],time[1],&time[2]); //设置当月天数
			break;		   
		case 3:				//日加1		   
		  	if(time[2]<MonArr[LeapYear(time[0])][time[1]])time[2]+=1;
			break;
		case 4:if(time[3]<23)time[3]+=1;break;	//时加1
		case 5:if(time[4]<59)time[4]+=1;break;	//分加1
		case 6:time[5]=0;break;					//秒清0
	}
}
/* 减键功能 */
keySub(char k){
	switch(k){
		case 1:			//年减1
			if(time[0]>-128)time[0]--;
			setDay(time[0],time[1],&time[2]); //设置当月天数
			break;
		case 2:		   //月减1
			if(time[1]>1)time[1]--;
			setDay(time[0],time[1],&time[2]); //设置当月天数
			break;
		case 3:if(time[2]>1)time[2]--;break; //日减1
		case 4:if(time[3]>0)time[3]--;break; //时减1
		case 5:if(time[4]>0)time[4]--;break; //分减1
		case 6:time[5]=0;break;				 //秒清0
	}
}
/* 存储键功能 */
keySa(char *k){
	uint EepAdd;
	uchar temp[2]={0xff,0xff};
	if(*k==4||*k==5){
	 	 EepAdd=OUT_OK(); //搜索当前时间的存储地址
		 if(EepAdd<256)Wr24XX(EepAdd,temp,2);//搜到，删除之
		 else  SaTime(&time[3]);		//未搜到，创建之
	}
	else if(*k==7){init2402(); *k=0;}  //初始化EEPROM
}
void main(void)
{  
	bit keyDown=0;	 //有键按下标志
	uchar keyCount=0; //设置功能计数标志
	uint dat;		  //临时数据
	Init1602();		  //初始化LCD显示器
	TMOD=0x01;		  //定时器初始化
	EA=ET0=TR0=1;
	while(1){
		/********* 按键部分 **********/
		if((!Set||!Add||!Sub||!Save)&&(keyDown==0||c2==0)){
			delay(200);
			if(!Set||!Add||!Sub||!Save){
				keyDown=1;c2=20;s2=20;
				if(Set==0)keyCount=(keyCount+1)%8;	//设置键
				if(Add==0)keyAdd(keyCount);			//加键
				if(Sub==0)keySub(keyCount);			//减键
				if(Save==0)c2=200,keySa(&keyCount);	//存贮键
			}
		}
		if(Set&&Add&&Sub&&Save)keyDown=0;	//键释放
		if(s2==0)keyCount=0;		//定时到，退出设置状态

		/********* 显示部分 **********/
		//固定内容
		showString(0,4,"/");showString(0,7,"/");showString(0,10,"   ");
		showString(1,7,":");showString(1,10,":");showString(1,13," ");
		//年
		if(keyCount==1&&c%10>6)showString(0,0,"    ");
		else{ 
			showNum(0,0,(2000+time[0])/100);
			showNum(0,2,(2000+time[0])%100);
		}
		//月
		if(keyCount==2&&c%10>6)showString(0,5,"  ");
		else showNum(0,5,time[1]);
		//日
		if(keyCount==3&&c%10>6)showString(0,8,"  ");
		else showNum(0,8,time[2]);
		//星期
		dat=getWeek(time[0],time[1],time[2]);
		showString(0,13,WeekEN[dat]);
		//清空打铃时间提示
		if(keyCount==7&&c%10<7)showString(1,0,"Del  ");
		else showString(1,0,"     ");
		//时
		if(keyCount==4&&c%10>6)showString(1,5,"  ");
		else showNum(1,5,time[3]);
		//分
		if(keyCount==5&&c%10>6)showString(1,8,"  ");
		else showNum(1,8,time[4]);
		//秒
		if(keyCount==6&&c%10>6)showString(1,11,"  ");
		else showNum(1,11,time[5]);
		//显示打铃标志OK
		dat=OUT_OK();
		if(dat<256)showString(1,14,"OK");
		else showString(1,14,"  ");
		
		/* 电铃开关控制，每分前15秒为有效响铃时间，Save为手动响铃键 */
		if((time[5]<15&&dat<256)||(keyCount==0&&Save==0))OUT=ON;
		else OUT=OFF;
	}
} 