#include <REGX52.H>
#include "RTX51TNY.H"
#include <absacc.h>
//8255地址定义
#define  PA8255 XBYTE[0xfcff]
#define  PC8255 XBYTE[0xfeff]
#define  PE8255 XBYTE[0xffff]
extern unsigned char bdata PA,PC; //变量缓存8255端口
void P8255(void) _task_	7{
	PE8255=0x89;	 //初始化
    PA=0xff;
	while(1){
		PA8255=PA;	 //送变量“PA”数据到8255的“PA口”
		PC=PC8255;	 //读8255数据到变量“PC”
		os_switch_task();
	}
}