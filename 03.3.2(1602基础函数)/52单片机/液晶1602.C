#include <REGX52.H>
#define uchar unsigned char
#define uint unsigned int
void delay(uint i){ while(--i);}

sbit RS=P2^5; //1=数据；0=命令
sbit RW=P2^6; //1=读；0=写
sbit E=P2^7;  //1=使能；0=禁止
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
/** 写一字节，参数：_rs=1数据，_rs=0命令 **/
Write1602(uchar dat,bit _rs){  
    while (busy1602());  //忙，则等待
	RS=_rs;RW=0;		 //置模式
    Dat1602=dat;E=1;E=0; //送出数据，并使之有效
}

/** 读1602。 参数：无。返回：一字节数据 **/ 
uchar ReadData(){
	uchar dat;			 
	while (busy1602());  //忙，则等待
	RS=1;RW=1;			 //置“数据、读”模式
    E=1; E=1;            //使能，写两次做短延时
	dat=Dat1602;E=0;	 //读数据，关闭使能
	return dat;			 //返回数据
}

Init1602(){
	WriteComm(0x38);//8位，两行，5*7点阵
	WriteComm(0x0c);//显示开，光标关
	WriteComm(0x06);//默认，光标右移
	WriteComm(1);	//清显示
} 
sTo1602(char r,char c,uchar *s){
 	 uchar i=0;
	 WriteComm(0x80+r*0x40+c);
	 for(;c<40&&s[i]!=0;i++,c++){WriteData(s[i]);}
}
main(){
	Init1602();
	WriteComm(0x80+1);//光标到第1行，第2位
	WriteData('L');WriteData('C');WriteData('D');WriteData(' ');
	WriteData('1');WriteData('6');WriteData('0');WriteData('2');
	WriteComm(0xc0+5);//光标到第2行，第6位
	WriteData('t');WriteData('e');WriteData('s');WriteData('t');
	while(1);
}