#include <REGX52.H>
#define uchar unsigned char
#define uint unsigned int

#define K 2000        /* V/F变换常数 */
uint PressVal,fo;
uchar TH1Val,TL1Val,count;
void display(uint Num);

main(){
	count=0;
	TMOD=0x51;		 //T0定时，T1计数
	TL0=(65536-50000)%256;
	TH0=(65536-50000)/256;
	TL1=TH1=0;
	EA=ET0=1;
	TR0=TR1=1;
	while(1){
		 fo=(TH1Val*0x100+TL1Val)*2; /* 因0.5秒采集一次，乘以2变为1秒 */
		 PressVal=20.*fo/K+9;        /* 气压公式: P=20fo/K+9 */
		 display(PressVal);          /* 显示压力值 */
	}
}
tim0()interrupt 1
{
	TL0=(65536-50000)%256;
	TH0=(65536-50000)/256;
	count++;
	if(count==10){	 //0.5秒采集一次数据
		TR0=TR1=0;
		count=0;
		TL1Val=TL1;	 //读计数值
		TH1Val=TH1;	 
		TL1=TH1=0;	 //重置
		TR0=TR1=1;
	}
}