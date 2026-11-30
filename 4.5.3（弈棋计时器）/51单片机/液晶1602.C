#include <REG51.H>
#include <Fun1602.h>
#define uchar unsigned char
#define uint unsigned int

uint tim0,tim1,tim2;  		//总用时
uchar sec0,sec1,sec2; 		//计时
uchar count1,count2,s2;	  	//定时变量
bit bSet=0;				  	//设置标志
uchar tag=0;			  	//左右计时标志
bit btnDown=0;            	//键按下标志
sbit set=P3^2;sbit startA=P3^1;sbit startB=P3^0;
sbit BUZZER=P2^0;
/** 显示设置界面 **/
init_Show1(){
	showString(0,0,"SET_Min:"); showString(0,10,":");
	showString(0,13,"   ");
	showString(1,0,"SET_Sec:   "); showString(1,13,"   ");
}
/** 显示计时界面 **/
init_Show2(){
	showString(0,0,"A --:"); showString(0,7," B --:");
	showString(0,15," "); showString(1,0,"  ");
	showString(1,4,":"); showString(1,7,"   ");
	showString(1,12,":"); showString(1,15," ");
}
void main(void){
	Init1602();		//初始化LCD1602
	BUZZER=0;		//关蜂鸣器
	TL1=(65536-1000)%256; //T1初值，用于产生蜂鸣音
	TH1=(65536-1000)/256;
	tim0=600;sec0=10;
	tim1=tim2=sec1=sec2=count1=count2=0;
	TMOD=0x11;
	EA=ET0=ET1=1;
	TR0=1;
	while(1){
		if((set==0||startA==0||startB==0)&&btnDown==0){
		 	delay(200);
			btnDown=1;s2=40;//按下标志，按下计时
			BUZZER=0;TR1=0; //关蜂鸣器
			if(set==0){	    //设置键
				bSet=!bSet; tag=0;
				tim1=tim2=sec1=sec2=count1=count2=0;				
			}
			if(startA==0){//A键
				if(bSet)tag=2,sec1=0; //B计时开始，A的秒数清0 
				else tim0=(tim0+60)%(91*60); //总时间设置
			}
			if(startB==0){//B键
				if(bSet)tag=1,sec2=0; //A计时开始，B的秒数清0
				else sec0=(sec0+1)%60;		//每步限制时间设置
			}
		}
		if(set&&startA&&startB)btnDown=0;	//键释放
		if(bSet==0&&btnDown&&s2==0){		//连加管理
			if(startA==0)tim0=(tim0+60)%(91*60),s2=5;
			if(startB==0)sec0=(sec0+1)%60,s2=5;
		}
		if(bSet){			 //计时状态，显示处理
			init_Show2();
			showNum(0,5,sec1);     showNum(0,13,sec2);
			showNum(1,2,tim1/60);  showNum(1,5,tim1%60);
			showNum(1,10,tim2/60); showNum(1,13,tim2%60);
		}else{				//设置状态，显示处理
			init_Show1();
			showNum(0,8,tim0/60);  showNum(0,11,tim0%60);
			showNum(1,11,sec0);
		}
		if(sec1>=sec0||sec2>=sec0)TR1=1;	//超时
		if(tim1>=tim0||tim2>=tim0)TR1=1,tag=0;//总时间到
		delay(10000);	
	}
}
time0()interrupt 1
{
	TL0=(65536-50000)%256;
	TH0=(65536-50000)/256;
	if(tag==1){	      //A的计时
		count1++;		 
		if(count1==20){	
			count1=0; tim1++;sec1++;			
		}
	} 
	else if(tag==2){  //B的计时
		count2++; 	  
		if(count2==20){
			count2=0; tim2++; sec2++;			
		}
	}
	if(s2>0)s2--;	 //连加计时
}
void time1(void) interrupt 3
{
	TR1=0;
	TL1=(65536-1000)%256;
	TH1=(65536-1000)/256;
	TR1=1;
	BUZZER=!BUZZER;	//蜂鸣
}