#include <REGX52.H>
#define uchar unsigned char
#define uint unsigned int
#define LED_abc P0
#define LED_123 P2
//延时函数
void delay(unsigned int i){while(i--);}
//数码管显示(共阳)：0    1    2    3    4    5    6    7    8    9    A    B    C    D    E    F   
uchar code dis[]={0xC0,0xF9,0xA4,0xB0,0x99,0x92,0x82,0xF8,0x80,0x90,0x88,0x83,0xc6,0xa1,0x86,0x8e,
//				    0.   1.   2.   3.   4.   5.   6.   7.   8.   9.   A.   B.   C.   D.   E.   F.
				  0x40,0x79,0x24,0x30,0x19,0x12,0x02,0x78,0x00,0x10,0x08,0x03,0x46,0x21,0x06,0x0e,
//                  Y    L    J    黑  全亮    点    -  
				  0x91,0xc7,0xe1,0xFF,0x00,  0x7f, 0xbf};
uchar dibu[8];	  //显示缓冲区
//显示子程序
void display(void)
{   uchar i;
    uchar ik;
	ik=0x01;
	for(i=0;i<8;i++){
		LED_abc=dis[dibu[i]];
		LED_123=ik;
		delay(200);
		LED_123=0x00;	  //关闭显示
		ik<<=1;
	}	
}
uint countT0;	//定时器0溢出计次
void testTimeToDisp(){
	unsigned long temp;
	temp=countT0*0x10000+TH0*0x100+TL0-countT0*14;
	dibu[0]=temp<10000000?0x23:temp/10000000;
	dibu[1]=temp<1000000?0x23:temp/1000000%10;
	dibu[2]=temp<100000?0x23:temp/100000%10;
	dibu[3]=temp<10000?0x23:temp/10000%10;
	dibu[4]=temp<1000?0x23:temp/1000%10;
	dibu[5]=temp<100?0x23:temp/100%10;
	dibu[6]=temp<10?0x23:temp/10%10;
	dibu[7]=temp%10;
}
//主函数
void main(void)
{  	
	TMOD=0x01;
	EA=ET0=1;
   	countT0=0;							  
	TL0=TH0=0;
	
	TR0=1;		  //启动计数
	delay(55550); //把要测试的函数放在这里调用
	TR0=0;		  //停止计数

	testTimeToDisp();		//读数据送显示缓冲

	while(1)display();  	//显示测试结果  
   
}			
void T0_fda(void) interrupt 1 using 1
{
	countT0++;
}