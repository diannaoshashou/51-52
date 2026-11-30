#include <REGX52.H>
#define uchar unsigned char
#define uint unsigned int
sbit Q1=P3^0;sbit Q2=P3^1;sbit Q3=P3^2;sbit Q4=P3^3;
#define LEDdat P0
delay(uint i){while(i--);}
uchar code LEDcode[]={
	0xc0,0xf9,0xa4,0xb0,0x99,0x92,0x82,0xf8,0x80,0x90,//0～9
	0x88,0x83,0xc6,0xa1,0x86,0x8e,0xff};//A～F，黑
uchar Buf[4]={16,16,16,16};				//显存，初值为“黑”
/************* 基础显示函数 ************/
display(){
	LEDdat=LEDcode[Buf[3]];Q1=0;delay(50);Q1=1;
	LEDdat=LEDcode[Buf[2]];Q2=0;delay(50);Q2=1;
	LEDdat=LEDcode[Buf[1]];Q3=0;delay(50);Q3=1;
	LEDdat=LEDcode[Buf[0]];Q4=0;delay(50);Q4=1;
}
/************ 送一字节到显存 ***********/
/*参数：n是显示位置，最前为0，最后为3  */
/*      dat是要显示的键值数据          */
keyToBuf(uchar n,dat){
	Buf[n]=dat/0x10;	  //取16进制高位
	Buf[n+1]=dat%0x10;	  //取16进制低位
}
/********* 反转法取键值 ***********
返回：8421键值
***********************************/
#define keyDat P2
uchar key_get(){
	uchar temp=0;
	keyDat=0x0f;	 //拉低行线
	temp=keyDat;	 //读回暂存
	keyDat=0xf0;	 //拉低列线
	return ~(temp^keyDat);//计算键值并返回
}
main(){
	uchar k;		//
	bit bk=0;		//键按下标志
	while(1){
		if(key_get()!=0&&0==bk){
			delay(200);		 //消键抖
			if(key_get()!=0){
				bk=1;		 //置1按下标志
				keyToBuf(0,k); //上次键值送前两位
				k=key_get();   //取本次键值
				keyToBuf(2,k); //本次键值显示在后两位
			}
		}
		if(key_get()==0)bk=0;//待键释放，清为按下标志
		display();			 //扫描显示
	}
}