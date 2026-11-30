#include <REGX52.H>
delay(unsigned int i){	while(--i);	}
/* 8255相关引脚 */
#define _8255_Dat P0
sbit _8255_A0=P2^0; sbit _8255_A1=P2^1;
sbit _8255_WR=P3^6; sbit _8255_RD=P3^7;
/* 写命令到8255 */
wrComm(unsigned char com){
	_8255_A1=1; _8255_A0=1;	 //地址
	_8255_Dat=com;			 //准备数据
	_8255_WR=0; _8255_WR=1;	 //写脉冲
}			   
/* 写8255之PA口 */
wrPA(unsigned char dat){
	_8255_A1=0; _8255_A0=0;	 //地址
	_8255_Dat=dat;			 //准备数据
	_8255_WR=0; _8255_WR=1;	 //写脉冲
}
/* 读8255之PC口 */
unsigned char rdPC(){
	unsigned char temp;
	_8255_A1=1; _8255_A0=0;	 //地址
	_8255_Dat=0xff;			 //读准备
	_8255_RD=0;				 //读开始
	temp=_8255_Dat;			 //存数据
	_8255_RD=1;				 //读结束
	return temp;			 //返回数据
} 
main(){
	delay(3000); //等待8255复位完成
	wrComm(0x8b);//设置PA出，PB，PC入
	while(1){
		wrPA(rdPC());  //读PC口并写到PA口
	}
}