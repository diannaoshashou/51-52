#include <REGX52.H>
#define uchar unsigned char
#define uint unsigned int
void delay(uint i){ while(--i);}
//LCD显示函数声明
extern Init1602();
extern showString(uchar row,col,uchar code *s);//显示字符串
extern showHEX(uchar row,col,hexNum);//按十六进制显示两位数
//PCF8563读写函数声明
extern bit WrI2C(uchar Address,uchar *DatBuf,uchar BufLen);
extern bit ReI2C(uchar Address,uchar *DatBuf,uchar BufLen);
//PCF8563初始化常数表,|sec|min|hour|day |week|c+mon|year|常数|
uchar code st[16]={0,0,0,0,0x12,0x20,0x5,0x88,0x10,0x35,0,0,0,0,0x3,0};
//显示星期的字符串
uchar code week[][5]={"Sun0"," Mon1","Tue2","Wed3","Thu4","Fri5","Sat6"};
uchar tBuf[16];	//读8563的缓冲区											 
main(){
	delay(5000);
	Init1602();
	if(ReI2C(0,tBuf,16))showString(1,11,"Error");//读一次8563，获取状态
	if((tBuf[9]&0x7F!=0x35)||(tBuf[2]&0x80!=0x80))WrI2C(0,st,16);//初始化
	while(1){
		 ReI2C(0,tBuf,16);								 //读8563数据
		 showHEX(0,0,tBuf[7]&0x80==0x80?0x19:0x20);		 //世纪位
		 showHEX(0,2,tBuf[8]);		showString(0,4,"-"); //年
		 showHEX(0,5,tBuf[7]&0x1F); showString(0,7,"-"); //月
		 showHEX(0,8,tBuf[5]&0x3F); showString(0,10,"  ");//日
		 showString(0,12,week[tBuf[6]&0x07]);			 //星期
		 
		 showString(1,0,"  ");showHEX(1,2,tBuf[4]&0x3F); //时
		 showString(1,4,":"); showHEX(1,5,tBuf[3]&0x7F); //分
		 showString(1,7,":"); showHEX(1,8,tBuf[2]&0x7F); //秒
		 showString(1,10,"     ");
		 delay(1000);
	}
}