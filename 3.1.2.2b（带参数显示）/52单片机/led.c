#include <REGX52.H>
#define uchar unsigned char
#define uint unsigned int
sbit Q1=P3^0;sbit Q2=P3^1;sbit Q3=P3^2;sbit Q4=P3^3;
#define LEDdat P0
delay(uint i){while(i--);}
/*******  段码数组  *********/
uchar code LEDcode[]=
{0xc0,0xf9,0xa4,0xb0,0x99,0x92,0x82,0xf8,0x80,0x90,0x86};
/*********** 显示函数 **********************/
/* 参数：dat要显示的数据                   */
/* 溢出：参数大于9999时，高位显示“E”     */
/*******************************************/
display(uint dat){
	if(dat<10000)LEDdat=LEDcode[dat/1000];
	else LEDdat=LEDcode[10];		
	Q4=0;delay(50);Q4=1;
	LEDdat=LEDcode[dat/100%10];	Q3=0;delay(50);Q3=1;
	LEDdat=LEDcode[dat/10%10];	Q2=0;delay(50);Q2=1;
	LEDdat=LEDcode[dat%10];		Q1=0;delay(50);Q1=1;
}

/* 测试显示的主函数 */
main(){
	uint a=1234;
	while(1)display(a);//显示变量a
}