#include <REGX52.H>
#include "RTX51tny.h"
sbit col3=P0^0;sbit col2=P0^1;sbit col1=P0^2;sbit col0=P0^3;
sbit row0=P2^4;sbit row1=P2^5;sbit row2=P2^6;sbit row3=P2^7;
unsigned char key_get(){
    unsigned char k=16;
    col0=col1=col2=col3=row0=row1=row2=row3=1;
    row0=0; k=col0==0?7:col1==0?8:col2==0?9:col3==0?15:k; row0=1;
    row1=0; k=col0==0?4:col1==0?5:col2==0?6:col3==0?14:k; row1=1;
    row2=0; k=col0==0?1:col1==0?2:col2==0?3:col3==0?13:k; row2=1;
    row3=0; k=col0==0?0:col1==0?10:col2==0?11:col3==0?12:k; row3=1;    
    return k;  //返回键值
}

extern bit gzFlag;			 //物料搬运装置起动标志
unsigned char k=16;			 //键值存放，用于12864显示
void getKey(void) _task_ 5{
	while(1){
		k=key_get();		 //取键值
        if(k!=16)gzFlag=1;	 //按下键，置起动物料搬运装置工作
		else gzFlag=0;		 //释放键，清除标志
		os_switch_task();
	}
}
