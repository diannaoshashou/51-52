#define uchar unsigned char
#define uint unsigned int

void delay(uint i){ 
	while(--i);
}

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

/** 显示字符串 **/ 
showString(uchar row,col,uchar code *s){
 	uchar i=0;
	row%=2;col%=40;				 //防止越界
	WriteComm(0x80+row*0x40+col);//光标定位
	for(;col<40&&s[i]!=0;i++,col++){WriteData(s[i]);}
}
/** 显示一个3位数 **/
showNum(uchar row,col,Num){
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
showHEX(uchar row,col,hexNum){
	row%=2;	col%=40;			 //防止越界 
	WriteComm(0x80+row*0x40+col);//光标定位
	WriteData(getCHAR(hexNum/0x10)); //高位
	WriteData(getCHAR(hexNum%0x10)); //低位
} 