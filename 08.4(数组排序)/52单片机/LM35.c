#include <REGX52.H>
#include "intrins.h"
#include<absacc.h>
#define uchar unsigned char
#define uint unsigned int
delay(uint i){	while(--i);}
sbit cp=P3^0; sbit E8=P3^1; sbit E1=P3^2;
#define LED8 P0
uchar code dis_code[]={														
0xC0,0xF9,0xA4,0xB0,0x99,0x92,0x82,0xF8,0x80,0x90,0x88,0x83,0xc6,0xa1,0x86,0x8e, /*0～F无小数点*/
0x40,0x79,0x24,0x30,0x19,0x12,0x02,0x78,0x00,0x10,0x08,0x03,0x46,0x21,0x06,0x0e, /*0～F有小数点*/
0xFF};
uchar Buf[8]={7,2,5,4,3,6,8,1}; //显示缓存数组
//显示子程序
void display(void){
	uchar i,j;
	j=0xFE;
	for(i=0;i<8;i++){
		E8=0;E1=1;	LED8=dis_code[Buf[7-i]];cp=1;cp=0;
		E8=1;E1=0;	LED8=j;	cp=1;cp=0;
		delay(300);	j=(j<<1)+1;
		E8=E1=0; 	LED8=0xff; 	cp=1;cp=0;
	}
	E1=E8=1;
}
/******* 按升序排列将数组元素 *******/
/* 参数：要排序的数组及该数组的长度 */
SortArray(uchar a[],uchar a_len){
	uchar i,temp;
	for(i=1;i<a_len;i++){
		if(a[i-1]>a[i]){   //若前者大于后者
			temp=a[i-1];   //则交换两元素
			a[i-1]=a[i];
			a[i]=temp;
			i=0;	   //重新开始，返回后会i++，所以赋值0
		}
	}
}
void main(){
	SortArray(Buf,sizeof(Buf));
	while(1){		
		display();	   //显示
	}
}

