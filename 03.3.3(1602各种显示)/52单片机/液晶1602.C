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
/** 初始化 **/
Init1602(){
	WriteComm(0x38);//8位，两行，5*7点阵
	WriteComm(0x0c);//显示开，光标关
	WriteComm(0x06);//默认，光标右移
	WriteComm(1);	//清显示
}
/**------ 函数参数的统一说明 -------**/
/** row代表行号，0为第1行，1为第2行 **/
/** col代表列号，即水平位置         **/

/** 定位光标 **/
cursorPos(uchar row,uchar col){
	row%=2;  col%=40;			//防止越界
	if(row)WriteComm(0xC0+col);	//第2行
	else WriteComm(0x80+col);	//第1行
}
/** 显示字符串 **/ 
showString(uchar row,uchar col,uchar code *s){
 	uchar i=0;
	row%=2;col%=40;				 //防止越界
	WriteComm(0x80+row*0x40+col);//光标定位
	for(;col<40&&s[i]!=0;i++,col++){WriteData(s[i]);}
}
/** 显示一个3位数 **/
showNum(uchar row,uchar col,uchar Num){
	row%=2;	col%=40;			 //防止越界 
	WriteComm(0x80+row*0x40+col);//光标定位
	WriteData(Num/100+'0');	 	 //千位
	WriteData(Num/10%10+'0');	 //十位
	WriteData(Num%10+'0');	 	 //个位
}
/** 转数据为字符ASCII码 **/
uchar getCHAR(uchar a){
	if(a<10)return a+'0';
	else return a-10+'A';
}
/** 显示两位十六进制数 **/
showHEX(uchar row,uchar col,hexNum){
	row%=2;	col%=40;			 //防止越界 
	WriteComm(0x80+row*0x40+col);//光标定位
	WriteData(getCHAR(hexNum/0x10)); //高位
	WriteData(getCHAR(hexNum%0x10)); //低位
} 
void main(void){
    uchar a=123,b=0x7f;		//准备两个变量，并赋初值
	Init1602();				//初始化LCD1602
	while(1){	 
		showString(0,1,"LCD1602 Test-1");//显示字串
		delay(50000);					 //延时
		showNum(1,3,a);	delay(50000);	 //显示a的值
		WriteComm(1);					 //清屏
		showString(0,1,"Test-2 LCD1602");//字串2
		delay(50000);					 
		showHEX(1,8,b);	delay(50000);	 //以16进制显示b的值
		cursorPos(1,12);				 //光标移动
		WriteData('O');WriteData('K');WriteData('!');//显示3个符号
		delay(50000);	WriteComm(1); 	 //清屏
	}
}