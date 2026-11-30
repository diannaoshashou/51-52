#include <REGX52.H>
#define uchar unsigned char
#define uint unsigned int
sbit LED1=P3^6;
sbit LED2=P3^7;
void delay(unsigned int i);
//18B20函数声明
bit STA_1820(void);
char Read_1820(void);
void Write_1820(unsigned char dat);
//LCD1602函数声明
void Init1602(void);
void WriteComm(uchar comDat);
void WriteData(uchar dat);
void sTo1602(char r,char c,uchar *s);
uchar TCL,TCH;	   //记录温度采集值
uchar TH=50,TL=10; //温度上、下限
uint TC;		   //温度值
main(){
	Init1602();
	sTo1602(0,0," DS18B20 TC:");
	while(1)
	{
		if(!STA_1820())	//如果启动总线成功
		{
			Write_1820(0xcc);  //跳过ROM
			Write_1820(0x44);  //启动温度转换
			//delay(5000);	   //等待转换结束		
			STA_1820();		   //重新启动总线
			Write_1820(0xcc);  //跳过ROM
			Write_1820(0xbe);  //读命令
			TCL = Read_1820(); //读0号
			TCH = Read_1820(); //读1号
       }
	   //温度换算，扩大10倍，以便显示一位小数
	   TC=(TCH*0x100+TCL)*0.625;  
	   //显示
	   WriteComm(0xC0+5);	   //定位1602光标
	   WriteData(TC/1000+'0');
	   WriteData(TC/100%10+'0');
	   WriteData(TC/10%10+'0');
	   WriteData('.');
	   WriteData(TC%10+'0');
	   //发光管驱动
	   if(TC/10>=TH)LED1=0;else LED1=1;
	   if(TC/10<TL)LED2=0;else LED2=1;
	   delay(5000);	 
   }   
}