#include <REGX52.H>
#include "RTX51TNY.H"
extern unsigned int speed;
void delay(unsigned int i){ while(i--);}//公用延时函数
unsigned char c=0,sec=0,c10=0;	//定时变量
void main0() _task_ 0{
	delay(20000);//8255，12864等器件需要等待复位
	RCAP2L=(65536-speed)%256;	//计算定时器重装值
	RCAP2H=(65536-speed)/256;
	TMOD=(TMOD&0x0F)|0x10;	 //初始化定时器
    EA=ET1=TR1=ET2=TR2=1;
	//任务序列
    os_create_task(1);		//12864显示
	os_create_task(2);		//按键
	os_create_task(3);		//物料搬运
	os_create_task(4);		//1602显示（附加，可取消）
	os_delete_task(0);		//初始化完成
	while(1);
}
time1() interrupt 3 {
    TL1=(65536-5*110592/12)%256;
    TH1=(65536-5*110592/12)/256;
    c++;
    if(c>=20){
		c=0;if(sec>0)sec--;
    }
	if(c10>0)c10--;
}