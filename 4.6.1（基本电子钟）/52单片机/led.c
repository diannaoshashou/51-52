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
sbit set=P1^5; sbit add=P1^6; sbit sub=P1^7;
/******* 每月天数表 *******/
uchar code dayArray[13]={0,31,28,31,30,31,30,31,31,30,31,30,31};
uint year=2010;
uchar mon=1,day=1,hour=12,min=0,sec=0,t0count=0;
uchar s30=0;
uchar swCount=0; //设置键,1=年,2=月,3=日,4=时,5=分,6=秒
bit btnDown=0;	 //按钮被按下标志
main(){
	TMOD=0x01;
	EA=ET0=TR0=1;
	while(1){
		/********** 按键处理开始 ************/
		if((set==0||add==0||sub==0)&&btnDown==0){
			delay(200);	  //消抖动
			if(set==0){	  //设置键
				btnDown=1;s30=30;	//置按下标志，重置30秒计时
				swCount=(swCount+1)%7;
			}
			if(add==0){	  //加键
				btnDown=1;s30=30;
				switch(swCount){
					case 1: year++; break;
					case 2: if(mon<12)mon++; break;
					case 3: if(day<dayArray[mon])day++; break;
					case 4: if(hour<23)hour++; break;
					case 5: if(min<59)min++; break;
					case 6: sec=0; break;					
				}
			}
			if(sub==0){	   //减键
				btnDown=1;s30=30;
				switch(swCount){
					case 1: year--; break;
					case 2: if(mon>1)mon--; break;
					case 3: if(day>1)day--; break;
					case 4: if(hour>0)hour--; break;
					case 5: if(min>0)min--; break;
					case 6: sec=0; break;					
				}
			}
		}
		if(set&&add&&sub)btnDown=0;	 //按键全部释放清除按下标志
		/********** 按键处理结束 ************/
		 
		if(s30==0)swCount=0; // 30秒定时完成清0标志

		/********** 显示处理开始 ************/
		if((sec%4<2&&swCount==0)||(swCount>0&&swCount<4)){
			buf[0]=year/1000;	 //年
			buf[1]=year/100%10;
			buf[2]=year/10%10;
			buf[3]=year%10+10;
			buf[4]=mon/10;		 //月
			buf[5]=mon%10+10;
			buf[6]=day/10;		 //日
			buf[7]=day%10;
			if(t0count>15){		 //闪烁消隐
				switch(swCount){
					case 1:buf[0]=buf[1]=buf[2]=20;buf[3]=22;break;
					case 2:buf[4]=20;buf[5]=22;break;
					case 3:buf[6]=buf[7]=20;break;
				}
			}			
		}else{
			buf[0]=(t0count>15&&swCount==4)?20:hour/10;
			buf[1]=(t0count>15&&swCount==4)?20:hour%10;
			buf[3]=(t0count>15&&swCount==5)?20:min/10;
			buf[4]=(t0count>15&&swCount==5)?20:min%10;
			buf[6]=(t0count>15&&swCount==6)?20:sec/10;
			buf[7]=(t0count>15&&swCount==6)?20:sec%10;
			buf[2]=buf[5]=21;
		}
		display();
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
				if(hour>=24){
					hour=0;day++;	   //日
					if(day>dayArray[mon]){
						day=1;mon++;	  //月
						if(mon>12){
							mon=1;year++;  //年
						}
					}
				} 
			}
		}
		if(s30>0&&btnDown==0)s30--;//按键释放后，30秒倒计时
	}
}