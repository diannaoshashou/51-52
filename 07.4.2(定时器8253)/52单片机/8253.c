#include <REGX52.H>
#include <absacc.h>
#define T0_8253 XBYTE[0x0ff]
#define T1_8253 XBYTE[0x1ff]
#define T2_8253 XBYTE[0x2ff]
#define CON_8253 XBYTE[0xffff]
#define MOD_8253(SC,RL,M,BCD) ((SC<<6)|(RL<<4)|(M<<1)|BCD)
main(){
	IT0=1;
	EA=EX0=1;
	CON_8253=MOD_8253(2,1,2,0);//计数器2，只写低字节，方式2
	T2_8253=5;				   //初值5
	while(1);
}
int0()interrupt 0
{
	CON_8253=MOD_8253(0,2,3,1);//计数器0，只写高字节，方式3，十进制
	T0_8253=10;				   //时钟1M时，初值1000，即1M/1K=1KHz输出
	CON_8253=MOD_8253(1,2,2,1);//计数器1，只写高字节，方式2，十进制
	T1_8253=10;				   //时钟来自T0，即1K，初值1000，即定时1秒
	CON_8253=MOD_8253(2,1,2,0);//计数器2，只写低字节，方式2
	T2_8253=5;				   //按5次按钮
}