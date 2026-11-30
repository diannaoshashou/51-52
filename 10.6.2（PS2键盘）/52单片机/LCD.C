#include <REGX52.H>
#define uchar unsigned char
#define uint unsigned int
extern Init1602();
extern showString(uchar row,col,uchar code *s);
extern showHEX(uchar row,col,hexNum);
void delay(uint i){while(--i);}

sbit DataPrt=P3^1;	   //数据接收线
sbit ClockPrt=P3^2;	   //时钟线INT0
uchar Data;			   //键码缓存
bit dataOK;			   //接收成功
uchar T1count=0;	   //定时计数

/*外中断0接收PS2发来的数据*/
int0()interrupt 0
{	static uchar cpCount=0;	//计数，10位数据为一帧
	static bit par=1;		//校验
	static uchar temp;		//数据缓存
	if(cpCount==0){	//起始位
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
		Data=temp;				//送出数据
		cpCount++;
	}
	else if(cpCount==10){		//停止位
		if(DataPrt){cpCount=0;}
	}
}
bit TxComm(uchar com)
{	
	uchar i;
	bit pr=1;		//校验位
	EA=0;DataPrt=1;
	ClockPrt=0;		//屏敝时钟线
	delay(100);		//延时100us以上
	DataPrt=0;		//起动
	ClockPrt=1;		//释放时钟线
	for(i=0;i<8;i++){
		while(ClockPrt);   //等待位低
		if(com&0x01)DataPrt=1,pr=!pr;
		else DataPrt=0;	   
		com>>=1;
		while(!ClockPrt);  //等待拉高
	}
	while(ClockPrt);DataPrt=pr;while(!ClockPrt);//校验位
	while(ClockPrt);DataPrt=1; while(!ClockPrt);//停止位
	while(ClockPrt);pr=DataPrt;while(!ClockPrt);//应答位
	EA=1;
	return pr;		 //返回应答位
}
/* 键盘LED灯控制程序 */
enum  enumLock{CapsLock,NumLock,ScrollLock};/*枚举键名*/
uchar code keyLock[]={0x58,0x77,0x7E}; /*通码*/
uchar code ledLock[]={0x04,0x02,0x01}; /*灯位*/
uchar      couLock[]={0,0,0};		   /*计数*/
LockLED(enum enumLock eL){
	static uchar Lock=0;		//记录LED状态
	if(Data==keyLock[eL] && couLock[eL]==0) couLock[eL]=1;
	else if(Data==0xF0   && couLock[eL]==1) couLock[eL]=2;
	else if(Data==keyLock[eL] && couLock[eL]==2){
		TxComm(0xED);	   //LED灯命令
		Lock^=ledLock[eL]; //LED灯参数
		TxComm(Lock);	   //送参数
		couLock[eL]=0;	   //归0
	}
}
void main(void){
    uchar n=0;
	Init1602();
	TMOD=0x10;IT0=1;//定时器1方式1，INT0跳变触发
	TR1=1;
	EA=ET1=EX0=1;   //开中断
	while(1){	 
		if(dataOK){	   //收到一字节
			dataOK=0;  //每个数据只读一次
			if(T1count==0)n=0,T1count=200;//“通码”开始
			if(Data==0xF0)T1count=3;	  //“断码”开始
			showHEX((n%32)/16,n%16,Data); //按16进制显示数据
			n+=2;
			if(n==2){					  //收到第一个“通码”
				showString(0,2,"              ");//清空上次显示
				showString(1,0,"                ");
			}
			LockLED(CapsLock);	 //大写锁灯
			LockLED(NumLock);	 //数字锁灯
			LockLED(ScrollLock); //滚动锁灯
		}
	}
}

time1()interrupt 3
{
	TL1=(65536-50000)%256;
	TH1=(65536-50000)/256;
	if(T1count>0)T1count--;
}