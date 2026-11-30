#include <REGX52.H>
#include "math.h"
#include "intrins.h"
#define uchar unsigned char
#define	uint unsigned int
#define	ulong unsigned long
sbit row0=P3^0;sbit row1=P3^1;sbit col0=P3^2;
sbit col1=P3^3;sbit col2=P3^4;sbit col3=P3^5; 
delay(uint i){while(i--);}
char x=0,y=0;
void sFuncttion(){
	uchar c0,c1,c2,c3;
	uint  r;
	ulong c;
	r=_iror_(0x8000,15-y);
	c=_lror_(0x00000001,x);
	c0=c%0x100;
	c1=c/0x100%0x100;
	c2=c/0x10000%0x100;
	c3=c/0x1000000;
	P0=0;
	row0=row1=col0=col1=col2=col3=1;
	row0=row1=col0=col1=col2=col3=0;
    P0=c0;	col0=1;col0=0;
    P0=c1;	col1=1;col1=0;
    P0=c2;	col2=1;col2=0;
    P0=c3;	col3=1;col3=0;
    P0=r/0x100;	row1=1;row1=0;
    P0=r%0x100;	row0=1;row0=0;
	//delay(200);
}			

void main(){
	uchar sinArray[32];
	uchar i;
	for(i=0;i<32;i++)
		sinArray[i]=8*sin(i*3.14/16)+8;
	while(1){		
		sFuncttion();
		x=(x+1)%32;
		y=sinArray[x];
	}	
}