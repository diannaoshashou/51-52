#include <REGX52.H>
sbit LED=P1^0;		   //在P1.0引脚接发光二极管
void main()
{   unsigned int i=0,j;  //变量i控制亮/灭时间比例实现调节亮度
	while(1){
		LED=0;               //点亮LED
		for(j=0;j<i;j++);    //当j从0递增到i的时间内，LED亮
		LED=1;               //关闭LED
		for(j=i;j<1000;j++);  //当j从i递增到500的时段，LED灭
		i++;			     //i自增1
		while(i>=1000);
	}
} 