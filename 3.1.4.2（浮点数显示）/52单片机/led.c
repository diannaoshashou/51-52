#include <REGX52.H>
#include <intrins.h>
#define uchar unsigned char
#define uint unsigned int
#define ulong unsigned long
/********  延时函数  ********/
delay(uint i){while(i--);}
/*****   数码管显示子程序开始   *****/
sbit wr=P3^0;sbit cs1=P3^1;sbit cs2=P3^2;
#define LEDdata P0
uchar code LEDcode[]={
	0xc0,0xf9,0xa4,0xb0,0x99,0x92,0x82,0xf8,0x80,0x90,//0～9
	0x40,0x79,0x24,0x30,0x19,0x12,0x02,0x78,0x00,0x10,//有小数点的0～9
	0xff,0xbf};	//黑，负号
uchar buf[8];	//显示缓存
display(){
	uchar i,j=0x7f;
	for(i=0;i<8;i++){
		cs1=0;cs2=1;			 //选中段码锁存IC  U3
		LEDdata=LEDcode[buf[i]];wr=1;wr=0;	 //送段码
		cs1=1;cs2=0;			 //选中位选锁存IC  U2
		LEDdata=j;wr=1;wr=0;				 //送位选
		delay(100);				 //延时
		j=_cror_(j,1);			 //位选移位
		cs1=cs2=0;				 //选中U2，U3，准备关显示
		LEDdata=0xff;wr=1;wr=0;	 //送0xff，关显示
	}					 
}
/*****  浮点数显示  ****/
void floatToBuf(float *k){
	float k0;
	uchar kn,i;
	ulong k_i,j=1;
	if(*k<0){k0=-*k;buf[0]=21;}	  //正负数处理
	else {k0=*k;buf[0]=20;}
	k_i=k0;		 //整数部分保存在k_i中
	//计算整数的位数
	kn=k_i<1?0:k_i<10?1:k_i<100?2:k_i<1000?3:k_i<10000?4:
	   k_i<100000?5:k_i<1000000?6:k_i<10000000?7:8;
	for(i=kn;i>1;i--)j*=10;
	//整数部分
	i=buf[0]==21?1:0;
	for(;i<8&&j!=0;i++){
		buf[i]=k_i/j%10;
		j/=10;
	}
	buf[i-1]+=10;	  //整数末位，加小数点
	k_i=(k0-k_i)*100000000;	 //小数化整数
	//小数部分
	for(j=10000000;i<8;i++){
		buf[i]=k_i/j%10;
		j/=10;
	}
	//小数点后末位0消隐 
	for(i=7;i>0;i--){
		if(buf[i]!=0)break;	 //末位不是0，退出循环
		buf[i]=20;			 //末位是0，消隐
	}	
	//显示靠右对齐
	while(buf[7]==20){for(i=7;i>0;i--)buf[i]=buf[i-1];buf[0]=20;}	
}
main(){		
	float a=-12.34;
	floatToBuf(&a);
	while(1){		
		display();	 //显示测试			
	}
} 