#include <REGX52.H>
#define	uint unsigned int
#define	uchar unsigned char
delay(uint i){ while(i--);}
//12864引脚定义
#define lcdDat P0  /* LCD12864 数据线 */
sbit cs2= P2^3;    /* 右屏片选，高电平有效 */
sbit cs1= P2^4;    /* 左屏片选，高电平有效 */
sbit en = P2^5;    /* 读,写使能,高电平有效，下沿锁定数据 */
sbit rw = P2^6;    /* 1读\0写 */
sbit rs = P2^7;    /* 1数据\0指令 */

/** LCM忙检测 **/
busy12864(){
	lcdDat=0xff;    //口线置1，防止干扰
	rs=0; rw=1;	   //置“命令、读”模式
	//en=1; while(lcdDat&0x80); en=0;//忙等待
}
/** 写命令 参数：comDat为要发送的命令 **/
WriteCom(uchar comDat){  
    busy12864();     		//忙，则等待
	rs=0;rw=0;				//置“命令、写”模式
    lcdDat=comDat;en=1;en=0;//送出命令，并使之有效
}
/** 写数据 参数：dat为要发送的数据 **/
WriteDat(uchar dat){  
    busy12864();  		 	//忙，则等待
	rs=1;rw=0;			  	//置“数据、写”模式
    lcdDat=dat;en=1;en=0;	//送出数据，并使之有效
}
//清屏函数
void clrLCD(){
	uchar i,j;
	cs1=cs2=1;			   //同时选中左右屏
	for(i=0;i<8;i++){	   //共8页
		WriteCom(0xB8+i);  //光标到i页
		WriteCom(0x40);	   //光标到页首
		for(j=0;j<64;j++)WriteDat(0); //写0清屏
	}
}
/** 初始化12864 **/
Init12864(){
	lcdDat=0xff;   //口线置1，防止干扰
	rs=0; rw=1;	   //置“命令、读”模式
	//en=1; while(lcdDat&0x10); en=0;//等待复位完成
	WriteCom(0x3f);	  //开显示
	WriteCom(0xc0);	  //设置显示起始行
	clrLCD();		  //清屏
}
uchar code zm5x8_Table[][5]={
	0x3E,0x51,0x49,0x45,0x3E, // -0-
	0x00,0x42,0x7F,0x40,0x00, // -1-
	0x62,0x51,0x49,0x49,0x46, // -2-
};
uchar code zm12x24_Table[][36]={
 	0x00,0x00,0x00,0x00,0xF0,0x0C,0x3C,0xF0,0x00,0x00,0x00,0x00,//-A-
	0x00,0x00,0xF0,0xFF,0x43,0x40,0x40,0x43,0xFF,0xF0,0x00,0x00,
	0x20,0x3E,0x3F,0x20,0x00,0x00,0x00,0x00,0x20,0x3F,0x3E,0x20,
};
/******** 任意尺寸点阵显示 ***********|
|参数：								  |
|显示位置，row页数，col列号， 		  |
|字符型号，x横向像素，y纵向页数		  |
|显示内容，tab字模表            ******/
showXY(uchar row,uchar col,uchar x,uchar y,uchar *tab){
	uchar i,j;
	if(col<64){cs1=1,cs2=0;} //设置左右屏
	else {cs1=0,cs2=1,col-=64;}	
	for(i=0;i<y;i++){
		WriteCom(0xb8+row+i); //行
		WriteCom(0x40+col);   //列
		for(j=0;j<x;j++){
			WriteDat(tab[i*x+j]); //无跨屏检测
		}
	}
}
void main(){
	Init12864();	   //初始化
	showXY(0,10,5,1,zm5x8_Table[2]);  //显示5*8点阵2
	showXY(2,70,12,3,zm12x24_Table[0]);//显示12*24点阵A	
	while(1);
}