#include <REGX52.H>
#include "intrins.h"
#define uchar unsigned char
#define	uint unsigned int
sbit row0=P3^0;sbit row1=P3^1;sbit col0=P3^2;
sbit col1=P3^3;sbit col2=P3^4;sbit col3=P3^5; 
void delay(uint i){while(--i);}
//字模数组，一个8*8字符占1行
uchar code zm[][8] =
{
	0x1C,0x22,0x32,0x2A,0x26,0x22,0x1C,0x00, // -0-
	0x08,0x0C,0x08,0x08,0x08,0x08,0x1C,0x00, // -1-
	0x1C,0x22,0x20,0x18,0x04,0x02,0x3E,0x00, // -2-
	0x3E,0x20,0x10,0x18,0x20,0x22,0x1C,0x00, // -3-
	0,0,0,0,0,0,0,0,0                        //空格
};
uchar buf[8][2]={{0,0xff},{1,0},{2,0},{3,0},{0,0},{1,0xff},{2,0},{3,0}};
void disp3216(){
	uchar i,n;
	uint row=0x01;
	for(i=0;i<16;i++){
		n=i<8?0:1;
		P0=zm[buf[0+4*n][0]][i-8*n]; 				col0=1;col0=0;
		P0=zm[buf[1+4*n][0]][i-8*n]&buf[1+4*n][1];	col1=1;col1=0;
		P0=zm[buf[2+4*n][0]][i-8*n]|buf[2+4*n][1];	col2=1;col2=0;
		P0=zm[buf[3+4*n][0]][i-8*n]^buf[3+4*n][1];	col3=1;col3=0;
		P0=row%0x100;	row0=1;row0=0;
		P0=row/0x100;	row1=1;row1=0;
		delay(50); 		row=_irol_(row,1);
		P0=0;
		row0=row1=col0=col1=col2=col3=1;
		row0=row1=col0=col1=col2=col3=0;		
	}
}
void main(){
	uchar c;
	uint k0=0,k1=0;  
	while(1){		
		c=(c+1)%64;		 		//循环计数
		buf[4][0]=c<32?1:4;		//“1”与“空格”交替
		buf[1][1]=c<32?0xff:0;	//“&”清0
		buf[6][1]=c<32?0xff:0;	//“|”置1
		buf[3][1]=c<32?0xff:0;	//“^”反转
		disp3216();		
	}
}