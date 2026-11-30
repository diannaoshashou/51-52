#include <REGX52.H>
#include <Fun1602.h>
uchar buf[2][16]; //缓存，两行，每行16个字
disp1602(){		 //显示函数
	uchar i;
	WriteComm(0x80);		//第一行
	for(i=0;i<16;i++)WriteData(buf[0][i]);
	WriteComm(0xc0);		//第二行
	for(i=0;i<16;i++)WriteData(buf[1][i]);
}
void main(void){
	uchar a=123;
    Init1602();		//初始化LCD1602
	buf[0][0]='B';buf[0][1]='u';buf[0][2]='f';//字符处理
	buf[1][2]=a/100+'0';	//数据处理
	buf[1][3]=a/10%10+'0';
	buf[1][4]=a%10+'0';
	disp1602();		//显示
	while(1);
}