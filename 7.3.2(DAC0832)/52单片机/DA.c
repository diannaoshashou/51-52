#include <REGX52.H>
#include<absacc.h>
#define uchar unsigned char
#define uint unsigned int

#define DA0832 XBYTE[0xfeff]  /* DAC0832地址名 */
#define Flag_off  0			  /* 关闭输出标志 */
#define Flag_tri  1			  /* 三角波标志 */
#define Flag_sin  2			  /* 正弦波标志 */

sbit key_off  = P3^0;		  /* 关闭键 */
sbit key_tri  = P3^1;		  /* 三角波键 */
sbit key_sin  = P3^2;		  /* 正弦波键 */

/* 三角波数据，取值由小到大，再由大到小 */
uchar code tab_tri[40]={
	0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,
	20,19,18,17,16,15,14,13,12,11,10,9,8,7,6,5,4,3,2,1
};
/* 正弦波数据，y=128*sin(x*PI/180)+127,x=0～360，△x=10 */
uchar code tab_sin[36]={
	127,149,171,191,209,225,238,247,253,255,253,247,238,225,209,191,
	171,149,127,105,83,63,45,29,16,7,1,0,1,7,16,29,45,63,83,104
};
delay(uint i){while(--i);}	   //延时函数

void main(){
	uchar waveFlag=0;	//波形标志
	uchar i;
	while(1){
		/* 按键部分 */
		if(!key_off)     waveFlag = Flag_off;
		else if(!key_tri)waveFlag = Flag_tri;
		else if(!key_sin)waveFlag = Flag_sin;
		/* 波形产生部分 */
		switch(waveFlag){
			case Flag_tri:	 //三角波
			   for(i=0;i<sizeof(tab_tri);i++)
			   		{ DA0832=tab_tri[i]*255/20; delay(10); }
			   break;
			case Flag_sin:	 //正弦波
			   for(i=0;i<sizeof(tab_sin);i++)
			   		{ DA0832=tab_sin[i]; delay(10); }
			   break;
			default :		 //关闭输出
				DA0832=0; 
		}				
	}
}

