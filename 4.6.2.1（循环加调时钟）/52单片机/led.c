#include <REGX52.H>
#define uchar unsigned char
#define uint unsigned int
delay(uint i){while(i--);}
sbit wr=P2^2;sbit cs1=P2^0;sbit cs2=P2^1;
#define LEDdata P0	 /* 显示数据线 */
uchar code LEDcode[]=  //段码
	{0xc0,0xf9,0xa4,0xb0,0x99,0x92,0x82,0xf8,0x80,0x90,
	 0x40,0x79,0x24,0x30,0x19,0x12,0x02,0x78,0x00,0x10,
	0xff,0xbf,0x7f};
uchar buf[8];	  //显示缓存
void display(void)		 //数码管动态扫描显示函数
{
	uchar i,j=0x7f;
	for(i=0;i<8;i++){
		cs1=0;cs2=1;LEDdata=LEDcode[buf[i]];wr=1;wr=0;
		cs1=1;cs2=0;LEDdata=j;    wr=1;wr=0;
		delay(100);	j=(j>>1)|0x80;
		cs1=cs2=0;	LEDdata=0xff; wr=1;wr=0;
	}					 
}
/******* 按钮定义 *******/
sbit btnH=P1^6; sbit btnM=P1^7;
uchar hour=12,min=0,sec=0,t0count=0;
uchar s=0;
/** 显示数据送缓冲区 **/
toBuf(){
	buf[0]=hour/10;	buf[1]=hour%10;
	buf[3]=min/10; 	buf[4]=min%10;
	buf[6]=sec/10; 	buf[7]=sec%10;
	buf[2]=buf[5]=21;
}
main(){
	TMOD=0x01;
	EA=ET0=TR0=1;
	while(1){
		if(btnH==0||btnM==0){
			delay(200);	  //消抖动
			if(btnH==0){	  //时
				hour=(hour+1)%24;
				s=40;
				while(btnH==0){
					toBuf();display();	 //显示，待键释放
					if(s==0)hour=(hour+1)%24,s=5;//连加
				}				
			}
			if(btnM==0){	 //分
				min=(min+1)%60;
				s=40;
				while(btnM==0){
					toBuf();display();
					if(s==0)min=(min+1)%60,s=5;	//连加
				}
				sec=0;		//校分秒清0
			}
		}
		toBuf(); display();	//显示
	}
}
/******** 定时器0中断处理  ********/
time0()interrupt 1
{
	TL0=(65536-5*110592/12)%256;
	TH0=(65536-5*110592/12)/256;
	t0count++;
	if(s>0)s--;//连加计时
	if(t0count>=20){	 
		t0count=0;sec++;   //秒
		if(sec>=60){
			sec=0;min++;		 //分
			if(min>=60){
				min=0;hour++;		//时
				if(hour>=24)hour=0;
			}
		}
	}
}