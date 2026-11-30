#include <REGX52.H>
#include "RTX51TNY.H"
void delay(unsigned int i){ while(i--);}//公用延时函数
unsigned char c=0,s=0,min=59,hor=12;	//时钟变量

void main0() _task_ 0{
	delay(20000);//8255，12864等器件需要等待复位
	TMOD=(TMOD&0x0F)|0x10;	 //初始化定时器
    EA=ET1=TR1=1;
	//任务序列
    os_create_task(1);		//添加任务到列表
	os_create_task(2);
	os_create_task(3);
	os_create_task(4);
	os_create_task(5);
	os_create_task(6);
	os_create_task(7);
	os_create_task(8);
	os_delete_task(0);	   //完成初始化，删除自身
	while(1);
}
time1() interrupt 3 {
    TL1=(65536-5*110592/12)%256;
    TH1=(65536-5*110592/12)/256;
    c++;
    if(c>=20)
    {
		c=0;s++;
        if(s>=60){
			s=0;min++;
			if(min>=60){
				min=0;hor++;
				if(hor>=24)hor=0;
			}
		}        
    }
}