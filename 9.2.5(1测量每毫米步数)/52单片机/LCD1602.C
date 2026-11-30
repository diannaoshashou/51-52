#include <REGX52.H>
#define uchar unsigned char
#define uint unsigned int
void delay(uint i){while(--i);}

sbit RS=P2^0; //1=数据；0=命令
sbit RW=P2^1; //1=读；0=写
sbit E=P2^2;  //1=使能；0=禁止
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
Init1602(){
	WriteComm(0x38);//8位，两行，5*7点阵
	WriteComm(0x0c);//显示开，光标关
	WriteComm(0x06);//默认，光标右移
	WriteComm(1);	//清显示
} 
sTo1602(char r,char c,uchar *s){
 	 uchar i=0;
	 r%=2;
	 WriteComm(0x80+r*0x40+c);
	 for(;c<40&&s[i]!=0;i++,c++){WriteData(s[i]);}
}
nTo1602(char r,char c,uint num){
	 WriteComm(0x80+r*0x40+c);
	 if(num>=10000)WriteData(num/10000+'0');else WriteData(' ');
	 if(num>=1000)WriteData(num/1000%10+'0');else WriteData(' ');
	 if(num>=100)WriteData(num/100%10+'0');else WriteData(' ');
	 if(num>=10)WriteData(num/10%10+'0');else WriteData(' ');
	 WriteData(num%10+'0');
}