/**********************************
	相向流动的流水灯
**********************************/
#include <REGX52.H>
unsigned int d1=0xfffe,d2=0x3fff;
delay(unsigned int i){ while(--i);}
/*扫描显示函数：LED1234()		   */
/*参数dat：显示的数据，决定点灯数量*/
LED1234(unsigned int a){
	P3=(a<<4) & 0xf0|0x08; delay(100);  //显示第1组
	P3=(a>>0) & 0xf0|0x04; delay(100);  //显示第2组
	P3=(a>>4) & 0xf0|0x02; delay(100);  //显示第3组
	P3=(a>>8) & 0xf0|0x01; delay(100);  //显示第4组
}
void main(){
	unsigned char m;
	while(1){
		for(m=0;m<100;m++)LED1234(d1&d2);//扫描100遍
		d1=(d1<<1)|(d1>>15);
		d2=(d2<<15)|(d2>>1);
	}
}



/*
//**********************************
	动态扫描流水灯
//**********************************
#include <REGX52.H>
unsigned int dat=0xfff8;
delay(unsigned int i){ while(--i);}
//*扫描显示函数：LED1234()		   
//*参数dat：显示的数据，决定点灯数量
LED1234(unsigned int a){
	P3=(a<<4) & 0xf0|0x08; delay(100);  //显示第1组
	P3=(a>>0) & 0xf0|0x04; delay(100);  //显示第2组
	P3=(a>>4) & 0xf0|0x02; delay(100);  //显示第3组
	P3=(a>>8) & 0xf0|0x01; delay(100);  //显示第4组
}
void main(){
	unsigned char m;
	while(1){
		for(m=0;m<100;m++)LED1234(dat);//调用100次
		dat=(dat<<1)|(dat>>15);  //数据移位(流水效果)
	}
}
sbit Q1=P3^3;sbit Q2=P3^2;sbit Q3=P3^1;sbit Q4=P3^0;
sbit D1=P3^4;sbit D2=P3^5;sbit D3=P3^6;sbit D4=P3^7;

LED1234(){
	D1=0;delay(30000);D1=1; //点亮D1后关闭
	D2=0;delay(30000);D2=1; //点亮D2后关闭
	D3=0;delay(30000);D3=1; //点亮D3后关闭
	D4=0;delay(30000);D4=1; //点亮D4后关闭
}
main(){
    Q1=Q2=Q3=Q4=0;     //关闭所有灯
	D1=D2=D3=D4=1;
	while(1){
		Q1=1; LED1234();	Q1=0;  //Q1组
		Q2=1; LED1234();	Q2=0;  //Q2组
		Q3=1; LED1234();	Q3=0;  //Q3组
		Q4=1; LED1234();	Q4=0;  //Q4组
	}
}
unsigned char code a1[]={0x08,0x04,0x02,0x01};//低4位，对应Q1～Q4
unsigned char code a2[]={0xe0,0xd0,0xb0,0x70};//高4位，对应D1～D4
delay(unsigned int i){ while(--i);}
void main(){
	unsigned char m,n;
	while(1)	{
		for(m=0;m<4;m++){
			for(n=0;n<4;n++){
				LED = a1[m] | a2[n];//两个数组的数据合成一字节送P3口
				delay(30000);
			}
		}
	}
}
 */
