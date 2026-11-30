#include <REGX52.H>
#include <Fun1602.h>
//自定义字符列表
uchar code myChar[][8]={
0x08,0x0f,0x12,0x0f,0x0a,0x1f,0x02,0x02, //年
0x0f,0x09,0x0f,0x09,0x0f,0x09,0x0b,0x11, //月
0x0f,0x09,0x09,0x0f,0x09,0x09,0x0f,0x00, //日
0x1D,0x17,0x15,0x1F,0x15,0x15,0x1D,0x03, //时
0x0E,0x0A,0x11,0x0E,0x0A,0x0A,0x0A,0x16, //分
0x0A,0x0A,0x17,0x1B,0x0F,0x1B,0x0A,0x0C, //秒
};
/********* 显示自定义字符*********************/
/** 参数：charN字模行号；   cgramN存入位置  **/
/**       row显示到行：0-1；col显示到列0-39	**/
void mychar(uchar charN,uchar cgramN,uchar row,uchar col)
{
	uchar add = 0x40|(cgramN<<3); 
	uchar i;
	for(i=0;i<8;i++){		  //写入点阵数据
		WriteComm(add+i);	  //地址
		WriteData(myChar[charN][i]); //数据
	}
	WriteComm(0x80+row*0x40+col);	//定位光标 
	WriteData(cgramN);   			//显示字符 
}
void main(void){
    uchar i;
	Init1602();		//初始化LCD1602
	showString(0,0,"MyChar: 2010-01-");
	showString(1,0,"23- 12-34-56-");
	mychar(0,0,0,12);	 //年
	mychar(1,1,0,15);	 //月
	mychar(2,2,1,2);	 //日
	mychar(3,3,1,6);	 //时
	mychar(4,4,1,9);	 //分
	mychar(5,5,1,12);	 //秒
	while(1);
}