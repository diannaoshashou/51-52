#include <REGX52.H>
#include <Fun1602.h>
//写数据，参数：add地址0～63，dat数据
WrCGRAM(uchar add,uchar dat){
	WriteComm(0x40+add);
	WriteData(dat);
}
//读数据，参数：add地址0～63，返回数据
uchar ReCGRAM(uchar add){
	WriteComm(0x40+add);
	return ReadData();
}
void main(void){
	Init1602();		//初始化LCD1602
	WrCGRAM(5,128);	//初始化add5的内容为128
	while(1){
		 showNum(0,3,ReCGRAM(5));//读出，并显示
		 delay(50000);
		 WrCGRAM(5,ReCGRAM(5)+1);//读出，加1，写回
	}
}