#include <REGX52.H>
#include <RTX51tny.h>

#define uchar unsigned char
#define uint unsigned int
extern uint RunCount,EndNum; //当前步数，目标步数
extern uint speed;	  //速度系数20～60000
sbit RS=P1^4; //1=数据；0=命令
sbit RW=P3^3; //1=读；0=写
sbit E=P3^4;  //1=使能；0=禁止
#define Dat1602 P0 /** 数据端口 **/
sbit BF=Dat1602^7; /** 忙信号线 **/

/** LCM忙检测 **/
bit busy1602(){
	bit busy=0;	   //暂存标志
	Dat1602=0xff;  //口线置1，防止干扰
	RS=0; RW=1;	   //置“命令、读”模式
	E=1;  E=1;     //使能，写两次做短延时
	busy=BF;E=0;   //暂存标志，关闭使能
	return busy;   //返回忙信号，1=忙
}
/** 写命令 参数：comDat为要发送的命令 **/
WriteComm(uchar comDat){  
    while (busy1602());     //忙，则等待
	RS=0;RW=0;				//置“命令、写”模式
    Dat1602=comDat;E=1;E=0;	//送出命令，并使之有效
}
/** 写数据 参数：dat为要发送的数据 **/
WriteData(uchar dat){  
    while (busy1602());  //忙，则等待
	RS=1;RW=0;			 //置“数据、写”模式
    Dat1602=dat;E=1;E=0; //送出数据，并使之有效
}
/** 初始化 **/
Init1602(){
	WriteComm(0x38);//8位，两行，5*7点阵
	WriteComm(0x0c);//显示开，光标关
	WriteComm(0x06);//默认，光标右移
//	WriteComm(1);	//清显示
}
/**------ 函数参数的统一说明 -------**/
/** row代表行号，0为第1行，1为第2行 **/
/** col代表列号，即水平位置         **/
/** 显示字符串 **/ 
showString(uchar row,uchar col,uchar code *s){
 	uchar i=0;
	row%=2;col%=40;				 //防止越界
	WriteComm(0x80+row*0x40+col);//光标定位
	for(;col<40&&s[i]!=0;i++,col++){WriteData(s[i]);}
}
showINT(uchar row,uchar col,uint n){
	WriteComm(0x80+row*0x40+col);//光标定位
	WriteData(n/10000+'0');
	WriteData(n/1000%10+'0');
	WriteData(n/100%10+'0');
	WriteData(n/10%10+'0');
	WriteData(n%10+'0');	
}
void disp1602(void)	_task_ 4 {
    while(1){
		Init1602();	//初始化
		showString(0,0,"O:");showINT(0,2,EndNum);
		showString(0,7,"  N:");showINT(0,11,RunCount);
		showString(1,0,"s:");showINT(1,2,speed);
		showString(1,7,"  m:");showINT(1,11,RunCount/137);
		
		os_switch_task();
	}
}
