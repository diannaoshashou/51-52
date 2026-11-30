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
sbit set=P1^5;
uchar hour=12,min=0,sec=0,t0count=0;
uchar btnFlag=0;  //set标志
uchar btnDownTimer;
/** 显示数据送缓冲区， **/
toBuf(){
	buf[0]=hour/10;
	buf[1]=hour%10;
	buf[3]=min/10;
	buf[4]=min%10;
	buf[6]=sec/10;
	buf[7]=sec%10;
	buf[2]=buf[5]=21;
	if(t0count%10<3){	  //设置位闪烁
		switch(btnFlag){
			case 1:buf[0]=buf[1]=20;break;
			case 2:buf[3]=buf[4]=20;break;			
		} 
	}
}
main(){
	TMOD=0x01;
	EA=ET0=TR0=1;
	while(1){
		if(set==0){
			delay(200);	  //消抖动
			if(set==0){
				btnDownTimer=0;	  //按下计时开始
				while(set==0){toBuf(); display();}//等待释放
				if(btnDownTimer>80)btnFlag=0;	  //按下大于4秒
				else if(btnDownTimer>20)btnFlag=(btnFlag+1)%3;
				else{							  //按下1秒以内
				  switch(btnFlag){
					case 1:	hour=(hour+1)%24;break;	   //小时加1
					case 2:	min=(min+1)%60;sec=0;break;//分加1，秒清0
				  }
				}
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
	if(btnDownTimer<200)btnDownTimer++;	 //按键计时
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