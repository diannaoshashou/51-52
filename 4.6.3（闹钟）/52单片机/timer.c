#include <REGX52.H>
#define uchar unsigned char
#define uint unsigned int
delay(uint i){	while(--i);}
sbit wr=P2^2;sbit cs1=P2^0;sbit cs2=P2^1;
#define LEDdata P0
uchar code LEDcode[]={
	0xc0,0xf9,0xa4,0xb0,0x99,0x92,0x82,0xf8,0x80,0x90,0xff,
	0x40,0x79,0x24,0x30,0x19,0x12,0x02,0x78,0x00,0x10,0x7f,
	};
uchar buf[8];
display(){
	uchar i,j=0x7f;
	for(i=0;i<8;i++){
		cs1=0;cs2=1; LEDdata=LEDcode[buf[i]]; wr=1;wr=0;
		cs1=1;cs2=0; LEDdata=j;wr=1; wr=0;
		delay(100);
		j=(j>>1)|0x80;
		cs1=cs2=0; LEDdata=0xff; wr=1;wr=0;
	}
	cs1=cs2=1;
}
//取键值,返回：0=无键，非零为键值。
sbit kp0=P0^0;sbit kp1=P0^1;sbit kp2=P0^2;sbit kp3=P0^3;
sbit kp4=P1^7;
uchar key_get(){
    unsigned char k=0;
	kp0=kp1=kp2=kp3=1;
	kp4=0;k=kp3==0?1:kp2==0?2:kp1==0?3:kp0==0?4:0;kp4=1;
	return k;
}
struct  //声明匿名“时分”结构数据类型
{
	uchar h;	 //小时，最高位“闹铃”标志，1=启用
	uchar m;	 //分钟
}t[6];	         //t[0]为时钟，t[1]～t[5]为闹钟时间

uchar c,s,s10;
uchar in;     //操作序号,0-1时钟,2-3闹钟1,4-5闹钟2,…,12常态
sbit LED=P1^0;	//闹铃指示灯						  
bit btnDown;	//键按下标志
//显示处理
unsigned char bell(){	//返回铃开关状态
	if(in>1&&in<12)
		if((t[in/2].h&0x80)==0x80)return 11;
	return 0;	//返回，0=关，11=开
}
ToBuf(){
	if(in==12){		  //正常走时显示
		buf[0]=(t[0].h&0x7f)/10;
		buf[1]=(t[0].h&0x7f)%10+11;
		buf[2]=t[0].m/10;
		buf[3]=t[0].m%10+11;
	}else{			  //调节状态显示
		buf[0]=(c%10<2&&in%2==0)?10:(t[in/2].h&0x7f)/10;
		buf[1]=(c%10<2&&in%2==0)?10:(t[in/2].h&0x7f)%10+11;
		buf[2]=(c%10<2&&in%2==1)?10:t[in/2].m/10;
		buf[3]=(c%10<2&&in%2==1)?10:t[in/2].m%10+11;
	}	
	buf[4]=in>1&&in<12?10:s/10;
	buf[5]=in>1&&in<12?10:s%10;
	buf[6]=10;
	buf[7]=(in==12||in<2?10:in/2)+bell();//bell()添加响铃小数点
}
void main(){
	unsigned char k,j;
	c=s=0;
	in=12;s10=0;
	btnDown=0;
	TMOD=0x01;
	EA=ET0=TR0=1;	
	while(1){
		if(key_get()!=0&&btnDown==0){
			delay(200);
			if(key_get()!=0){
				k=key_get();btnDown=1;s10=10;
				if(k==1)in=(in+1)%13; //set
				else if(k==2&&in!=12) //add 加键
				{	//in偶数加小时，奇数加分
					if(in%2){if(t[in/2].m<59)t[in/2].m+=1;if(in==1)s=0;}
					else   {if((t[in/2].h&0x7f)<23)t[in/2].h+=1;}
				}
				else if(k==3&&in!=12) //sub 减键
				{	//in偶数减小时，奇数减分
					if(in%2){if(t[in/2].m>0)t[in/2].m-=1;if(in==1)s=0;}
					else {if((t[in/2].h&0x7f)>0)t[in/2].h-=1;}				   
				}
				else if(k==4&&in>1&&in<12)  //save 闹钟，启/停
				{
					if((t[in/2].h&0x80)==0x80)t[in/2].h&=0x7f;
					else   t[in/2].h|=0x80;									
				}
			}
		}
		if(0==key_get()&&btnDown){btnDown=0;s10=10;} //按键释放
		if(s10==0)in=12;//10秒定时到，恢复正常显示
		//判断是否闹铃（点亮LED）
		for(j=1;j<6;j++)
			if(t[0].h==(t[j].h&0x7f)&&t[0].m==t[j].m&&t[0].h!=t[j].h)break;
		LED=j<6&&s<30?0:1;	  //0=LED亮

		ToBuf();display(); //显示
	}
}
//时钟
tim0()interrupt	1{
	TL0=(65536-5*110592/12)%256;
	TH0=(65536-5*110592/12)/256;
	c++;
	if(c>=20){
		c=0;s++;
		if(s10>0)s10--;//按键10秒定时
		if(s>=60){
			s=0;t[0].m++;
			if(t[0].m>=60){
				t[0].m=0;t[0].h++;
				if(t[0].h>=24)t[0].h=0;
			}
		}
	}
}
