#include <REGX52.H>
sbit G1=P2^7; sbit DIR1=P2^6;
sbit G2=P2^5; sbit DIR2=P2^4;
main(){
	unsigned char tempSW;
	DIR1=1;			//U2方向A→B
	DIR2=0;			//U3方向B→A
	while(1){
		G1=1;		//禁止U2
		G2=0;		//使能U3
		P3=0xff;	//准备读SW状态
		tempSW=P3;	//读SW状态暂存
		G2=1;		//禁止U3
		G1=0;		//使能U2
		P3=~tempSW;	//开关状态取反点亮LED
	}
}