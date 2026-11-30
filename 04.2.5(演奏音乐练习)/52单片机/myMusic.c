/** 使用T0时钟信号输出模式产生音频 **/
/** 真机测试通过，仿真不行 **/
#include <REGX52.H>
#include "yf.h"
#define uchar unsigned char
#define uint unsigned int
delay(uint i){while(--i);} //延时函数
//试音表
uchar code music_tab1[] ={//格式为: 音符,节拍
	___de,4,___re,4,___mi,4,___fa,4,___so,4,___la,4,___ti,4,stop,4,
	__de,4,__re,4,__mi,4,__fa,4,__so,4,__la,4,__ti,4,stop,4,
	_de,4,_re,4,_mi,4,_fa,4,_so,4,_la,4,_ti,4,stop,2,
	de,4,re,4,mi,4,fa,4,so,4,la,4,ti,4,stop,4,
	de_,4,re_,4,mi_,4,fa_,4,so_,4,la_,4,ti_,4,stop,2,
	de__,4,re__,4,mi__,4,fa__,4,so__,4,la__,4,ti__,4,stop,2,musicEnd
};
//梁祝
uchar code music_liangzhu[]={
 	stop,8,ti,8,la,8,ti,8,so,12,la,4,fa,8,mi,8,re,4,mi,4,so,12,mi,4,re,4,
	mi,4,so,4,re,4,	mi,4,fa,4,mi,4,re,4,de,24,so,8,_ti,8,re,8,_la,8,de,8,
	_so,24,	_la,4,de,4,_so,32,_mi,16,_so,12,_la,4,de,12,re,4,_la,4,de,4,
	_so,8,so,12,de_,4,la,4,so,4,mi,4,so,4,re,32,re,12,mi,4,_ti,8,_la,8,
	_so,12,_la,4,de,8,	re,8,_mi,8,de,8,_la,4,_so,4,_la,4,de,4,_so,32,
	mi,12,so,4,_ti,8,re,8,_la,4,de,4,_so,16,stop,8,_mi,4,_so,8,_mi,4,
	_so,4,_la,4,_ti,4,re,4,_la,24,_so,4,_la,4,de,12,re,4,so,8,mi,8,re,8,
	mi,4,re,4,de,8,_la,4,_so,4,_mi,16,de,16,_la,6,de,2,_la,4,_so,4,_mi,4,
	_so,4,_la,4,de,4,_so,24,mi,4,so,4,re,4,mi,4,re,4,de,4,_ti,8,_la,8,
	_so,32,musicEnd
};
//雁南飞
uchar code yanlanfe[]={
  so,4,mi,4,de_,16,ti,12,so,4,la,24,la,4,so,4,mi,12,so,4,re,4,_so,4,re,8,
  de,20,_so,4,_la,4,_so,4,mi,20,so,4,la,4,so,4,mi,24,la,4,so,4,mi,12,so,4,
  de,4,_la,4,mi,4,so,4,mi,1,re,23,mi,4,so,4,re,12,mi,4,_la,24,la,4,de_,4,
  ti,12,la,4,so,24,mi,8,so,12,mi,4,re,4,_so,4,re,6,de,2,de,24,la,4,ti,4,
  de_,24,la,4,de_,4,ti,12,so,4,la,24,so,4,la,4,mi,8,so,4,la,4,mi,8, de,4,
  _la,4,so,8,mi,4,so,4,re,24,so,4,mi,4,de_,16,ti,12,so,4,la,24,la,4,so,4,
  mi,12,so,4,re,4,_so,4,re,6,de,2,de,24,musicEnd
};
uchar n=0;  //n为节拍定时变量
//节拍控制,一拍约400ms，8次中断为一拍
time0()  interrupt 1
{  
	TH0=(65536-46210)/256; //  1/8拍定时初值
	TL0=(65536-46210)%256;
	n--;  				   //节拍控制变量
	if(n==0){
		TR0=0;TR2=0;	   //音符时长完，关闭定时与蜂鸣
	}
}
//音乐播放函数，参数PlayTab为谱表，tune为升降调
PlayMusic(uchar *PlayTab,char tune){
	uchar i=0;
	while(PlayTab[i]!=musicEnd){		 //不是结束符就循环
		if(TR0==0){						 //上一音符完成，则进入下一个
			RCAP2H=f_tab[(PlayTab[i]+tune)*2];  //读乐谱,查初值,送重装寄存器
			RCAP2L=f_tab[(PlayTab[i]+tune)*2+1];
			n=PlayTab[i+1];				   	//读节拍长度
			if(PlayTab[i]==stop)TR0=1,i+=2; //休止符,不开T2
			else TR0=TR2=1,i+=2;		    //开始此音符播放
		}
	}
}
void main()
{ 
	TMOD=0x01;
	T2CON=0;
	T2MOD=0x02;
	EA=ET0=1;
	while(1)
	{
		 PlayMusic(music_tab1,0);		//播放测试音,1=C
		 delay(50000);
		 PlayMusic(music_liangzhu,7);	//播放梁祝，1=bB	
		 delay(50000);delay(50000);
		 PlayMusic(yanlanfe,3);			//雁南飞，1=bE
		 delay(50000);delay(50000);delay(50000);delay(50000);                                            		
    }	 
}
