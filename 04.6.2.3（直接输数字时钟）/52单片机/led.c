#include <REGX52.H>
#include <intrins.h>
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

/******* 取键值 *******/
unsigned char code ka[4][4]=
	{{7,8,9,15},{4, 5, 6,14},{1, 2, 3,13},{0, 10, 11,12}};
unsigned char keyget(){
	unsigned char i,j;
	for(i=0;i<4;++i){
		P1=_cror_(0x7f,i);
		for(j=0;j<4;j++)if((P1&_cror_(0x08,j))==0)return ka[i][j];				
	}	
	return 16; 
}
uchar hour=12,min=0,sec=0,t0count=0;
uchar btnFlag=0;  //set标志
bit btnDown=0;	  //键按下标志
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
			case 1:buf[0]=20;break;
			case 2:buf[1]=20;break;
			case 3:buf[3]=20;break;
			case 4:buf[4]=20;break;
		} 
	}
}
main(){
	uchar k;
	TMOD=0x01;
	EA=ET0=TR0=1;
	while(1){
		if(16!=keyget()&&btnDown==0){ //键值不为16则有键按下
			delay(200);	btnDown=1;
			if(16!=keyget()){  //键确认
				k=keyget();	   //保存键值到k
				if(k<10){	   //数字键
					switch(btnFlag){
						case 1:		//小时十位
							if(k<3){hour=k*10+hour%10;btnFlag=2;}
							if(hour>23)hour=23;
							break;
						case 2:		//小时个位
							if(hour<20||(hour>=20&&k<4))
								hour=hour/10*10+k,btnFlag=3;
							break;
						case 3:		//分钟十位
							if(k<6)min=k*10+min%10,btnFlag=4;
							break;
						case 4:		//分钟个位
							min=min/10*10+k,btnFlag=0;sec=0;
							break;
					}
				}
				else if(k==10)btnFlag=btnFlag>0?btnFlag-1:4;//set1
				else if(k==11)btnFlag=(btnFlag+1)%5;		//set2
			}			
		}
		if(16==keyget())btnDown=0;		//等待键释放
		toBuf(); display();	//显示
	}
}
/******** 定时器0中断处理  ********/
time0()interrupt 1
{
	TL0=(65536-5*110592/12)%256;
	TH0=(65536-5*110592/12)/256;
	t0count++;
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