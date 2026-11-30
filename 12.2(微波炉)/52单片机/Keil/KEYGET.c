#include <REGX52.H>
#include "RTX51tny.h"
extern void delay(unsigned int i);
extern unsigned char gzFlag,wbFlag;
extern unsigned char c,s,s10,min;
sbit col3=P0^0;sbit col2=P0^1;sbit col1=P0^2;sbit col0=P0^3;
sbit row0=P2^0;sbit row1=P2^1;
unsigned char key_get(){
    unsigned char k=16;
    col0=col1=col2=col3=row0=row1=1;
    row0=0; k=col0==0?0:col1==0?1:col2==0?2:col3==0?3:k; row0=1;
    row1=0; k=col0==0?4:col1==0?5:col2==0?6:col3==0?7:k; row1=1;
    return k;  //返回键值
}
unsigned char k=16;	  //键值缓存全局变量
void getKey(void) _task_ 2{
	bit keyFlag=0;
	while(1){
		if(key_get()!=16&&keyFlag==0){
			delay(200);
			if(key_get()!=16){
				keyFlag=1;
				k=key_get();
				if(k==0&&min<89)min+=10;	//加10分
				if(k==1&&min<99)min+=1;		//加1分
				if(k==2){
					if(min*60+s<99*60+49)s+=10;	//加10秒
					if(s>=60){s-=60;if(min<99)min++;}
				}
				if(k==4)wbFlag=0;	//强火力：10:0
				if(k==5)wbFlag=1;	//中火力：6:4
				if(k==6)wbFlag=2;	//弱火力：4:6
				if(k==3)gzFlag=1;	//起动
				if(k==7){
					gzFlag=0;	    //停止
					c=s=min=0;
				}
			}
		}
		if(key_get()==16&&keyFlag==1)keyFlag=0;	//键释放
		os_switch_task();
	}
}
