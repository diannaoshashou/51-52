#include <REGX52.H>
#define uchar unsigned char
#define uint unsigned int
sbit dat=P3^0;sbit clk=P3^1;sbit rst=P3^2;
delay(uint i){while(i--);}
/*段码数组，前10个是数字，后面是符号*/
uchar code LEDcode[]={
0xc0,0xf9,0xa4,0xb0,0x99,0x92,0x82,0xf8,0x80,0x90,//0～9
0xff,0x86};										  //黑,E
/*送一字节出去*/
MovChar(uchar a){	
	uchar i;
	clk=0; //脉冲准备
	for(i=0;i<8;i++){
		a>>=1;dat=CY;clk=1;clk=0;//dat=a&0x01;clk=1;clk=0;a>>=1;	
	}	
}
/****** 只显示数值的显示函数 *******/
display1(uint a){
	MovChar(LEDcode[a%10]);	  	//先送个位
	MovChar(LEDcode[a/10%10]);	//再送十位
	MovChar(LEDcode[a/100%10]);	//再送百位
	MovChar(LEDcode[a/1000%10]);//再送千位	
}
/***** 使用缓存数组的显示函数 ******/
uchar LEDbuf[4];	 //显示缓存
display2(uchar p[]){
	MovChar(LEDcode[p[3]]);   //送数组3号元素
	MovChar(LEDcode[p[2]]);	  //送数组2号元素
	MovChar(LEDcode[p[1]]);	  //送数组1号元素
	MovChar(LEDcode[p[0]]);	  //送数组0号元素
}
main(){
	uint x=5023;   //显示数“5023”
	LEDbuf[0]=11;  //显示“E”
	LEDbuf[1]=10;  //关闭显示
	LEDbuf[2]=1;   //显示“1”
	LEDbuf[3]=2;   //显示“2”
	while(1){
		//交替使用两种显示函数，以测试效果
		display1(x);	 delay(60000);delay(60000);
		display2(LEDbuf);delay(60000);delay(60000);
	}
}