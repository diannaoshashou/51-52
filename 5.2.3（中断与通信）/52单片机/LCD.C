#include <REGX52.H>
#define uchar unsigned char
#define uint unsigned int
extern Init1602();
extern showString(uchar row,col,uchar code *s);
extern showHEX(uchar row,col,hexNum);
//时钟线使用INT0
sbit DataPrt=P3^1;	   //数据接收线
uchar Data;			   //数据缓存
bit dataOK;			   //接收成功
uchar c=0;
void main(void){
    uchar col=0;
	Init1602();
	IT0=1; EA=EX0=1;   //设置INT0
	while(1){	 
		if(dataOK){	   //收到一字节
			dataOK=0;  //每个数据只读一次
			showHEX(0,col,Data); //按16进制显示数据
			col=(col+2)%6;;
			if(col==2)showString(0,2,"    ");
		}
	}
}
int0()interrupt 0
{	static uchar cpCount=0;	//计数，10位数据为一帧
	static bit par=1;		//校验
	static uchar temp;		//数据缓存
	if(cpCount==0){				//起始位
		if(DataPrt==0){cpCount++;temp=0;par=0;}
	}	
	else if(cpCount<9){			//数据位
		temp=(temp>>1);
		if(DataPrt){temp|=0x80;	par=!par;}
		cpCount++; 
	}
	else if(cpCount==9){		//奇校验位
		if(par==DataPrt)dataOK=0;
		else dataOK=1;
		Data=temp;cpCount++;	//送出数据
	}
	else if(cpCount==10){		//停止位
		if(DataPrt){cpCount=0;}
	}
}