#include <REGX52.H>
#define uchar unsigned char
#define uint unsigned int
sbit clk0=P3^0;sbit clk1=P3^1;sbit clk2=P3^2;
sbit clk3=P3^3;sbit clk4=P3^4;sbit clk5=P3^5;
#define LED_data P2
/*段码数组，最后一个是符号“E”*/
uchar code LEDcode[]=
{0xc0,0xf9,0xa4,0xb0,0x99,0x92,0x82,0xf8,0x80,0x90,0x86};
/************显示函数*************/
/* 功能：显示小于10000的整型数据 */
/* 参数：dat要显示的数据         */
/* 溢出：当参数大于10000时显示E  */
/*********************************/
display(uint dat){
	clk0=clk1=clk2=clk3=0;
	if(dat<10000){	//dat不溢出则显示
		LED_data=LEDcode[dat/1000];		clk0=1;clk0=0;
		LED_data=LEDcode[dat/100%10];	clk1=1;clk1=0;
		LED_data=LEDcode[dat/10%10];	clk2=1;clk2=0;
		LED_data=LEDcode[dat%10];		clk3=1;clk3=0;
	}else{			//溢出则最高位显示1
		LED_data=LEDcode[10];clk0=1;clk0=0;//数据溢出时最高位显示“E”
		LED_data=0xff;	//其它位关闭（黑）
		clk1=clk2=clk3=1; clk1=clk2=clk3=0;
	}	
}
/* 测试显示的主函数 */
main(){
	while(1)display(1234);//修改参数值，测试，以体会程序功能
}