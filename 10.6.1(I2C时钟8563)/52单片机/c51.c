#include <REGX52.H>
#include <intrins.h>
#define uchar unsigned char
#define uint unsigned int
sbit SDA=P3^1;
sbit SCL=P3^0;

uchar g8563_Store[4]; /*时间交换区,全局变量声明*/
uchar code c8563_Store[4]={0x00,0x59,0x07,0x01}; /*写入时间初值：星期一 07:59:00*/

/********************************************
内部函数，延时1
********************************************/
void Delay()
{
    _nop_();
    _nop_(); /*根据晶振频率制定延时时间*/
}
/********************************************
内部函数，I2C开始
********************************************/
void Start()
{  
   SDA=1;  SCL=1;   Delay();
   SDA=0;  Delay();
   SCL=0;
}
/********************************************
内部函数，I2C结束
********************************************/
void Stop()
{
   SDA=0;  SCL=0;	Delay();
   SCL=1;  Delay();
   SDA=1;  Delay();
 
}
/********************************************
内部函数，输出ACK ,每个字节传输完成输出ack=0,结束读ack=1;
********************************************/
void WriteACK(uchar ack)
{
   SDA=ack;	 Delay();
   SCL=1;	 Delay();
   SCL=0;	 
}
/********************************************
内部函数，等待ACK
********************************************/
void WaitACK()
{  uchar errtime=20;
   SDA=1;	Delay(); /*读ACK*/
   SCL=1;   Delay();
   while(SDA)
   {  errtime--;
      if(!errtime) Stop();
   }
   SCL=0;	Delay();
}
/********************************************
内部函数.输出数据字节
入口:B=数据
********************************************/
void wribyte(uchar wdata)
{
   uchar i;
   for(i=0;i<8;i++)
   {
       if(wdata&0x80) SDA=1;
       else SDA=0;
       wdata<<=1;
       SCL=1;
       Delay();
       SCL=0;
   }
   WaitACK();     //I2C器件或通讯出错，将会退出I2C通讯
}
/********************************************
内部函数.输入数据
出口:B
********************************************/
uchar Reabyte()
{
   uchar i,bytedata;
   SDA=1;
   for(i=0;i<8;i++)
   {
      SCL=1; 
      bytedata<<=1;
      bytedata|=SDA;
      SCL=0;
      Delay();
   }
   return(bytedata);
}
/********************************************
输出数据->pcf8563
********************************************/
void wriData(uchar address,uchar mdata)
{
   Start();
   wribyte(0xa2);    /*写命令*/
   wribyte(address); /*写地址*/
   wribyte(mdata);   /*写数据*/
   Stop();
}
/********************************************
输入数据<-pcf8563
********************************************/
uchar RedData(uchar address) /*单字节*/
{  uchar rdata;
   Start();
   wribyte(0xa2); /*写命令*/
   wribyte(address); /*写地址*/
   Start();
   wribyte(0xa3); /*读命令*/
   rdata=Reabyte();
   WriteACK(1);
   Stop();
   return(rdata);
}
void ReadData1(uchar address,uchar count,uchar * buff) /*多字节*/
{  uchar i;
   Start();
   wribyte(0xa2); /*写命令*/
   wribyte(address); /*写地址*/
   Start();
   wribyte(0xa3); /*读命令*/
   for(i=0;i<count;i++)
   {
        buff[i]=Reabyte();
        if(i<count-1) WriteACK(0);
   }
   WriteACK(1);
   Stop();
}
/********************************************
内部函数,读入时间到内部缓冲区
********************************************/
void P8563_Read()
{   uchar time[7];
    ReadData1(0x02,0x07,time);
    g8563_Store[0]=time[0]&0x7f; /*秒*/
    g8563_Store[1]=time[1]&0x7f; /*分*/
    g8563_Store[2]=time[2]&0x3f; /*小时*/
    g8563_Store[3]=time[4]&0x07; /*星期*/
}
/********************************************
读入时间到内部缓冲区----外部调用 
********************************************/
void P8563_gettime()
{
    P8563_Read();
    if(g8563_Store[0]==0)
      P8563_Read(); /*如果为秒=0，为防止时间变化，再读一次*/
}
/********************************************
写时间修改值
********************************************/
void P8563_settime()
{
     uchar i;
     for(i=2;i<=4;i++) { wriData(i,g8563_Store[i-2]); }
     wriData(6,g8563_Store[3]);
}
/********************************************
P8563的初始化-----外部调用
********************************************/
void P8563_init()
{
    uchar i;
    if((RedData(0xa)&0x3f)!=0x8) /*检查是否第一次启动，是则初始化时间*/
    {
        for(i=0;i<=3;i++) g8563_Store[i]=c8563_Store[i]; /*初始化时间*/
        P8563_settime();
        wriData(0x0,0x00);
        wriData(0xa,0x8); /*8:00报警*/
        wriData(0x1,0x12); /*报警有效*/
        wriData(0xd,0xf0);
    }
}
