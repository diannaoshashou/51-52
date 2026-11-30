#include <REGX52.H>
#include <rtx51tny.h>
sbit LED1=P1^0; sbit LED2=P1^1;
sbit SB=P1^4;   sbit SA=P1^6;
delay(unsigned int i){while(i--);}
unsigned char flag1,flag2;
LED1_task() _task_ 0{	//任务0，默认起点
	flag1=flag2=20;		//速度变量
	os_create_task(1);	//激活任务1～2
	os_create_task(2);
	while(1){			//管理LED1
		 LED1=!LED1;
		 os_wait2(K_TMO,flag1);//挂起当前任务,等待超时
	}
}
LED2_task() _task_ 1{	//任务1，
	while(1){			//管理LED2
		LED2=!LED2;
		os_wait2(K_TMO,flag2);//挂起当前任务,等待超时
	}
}
key_task() _task_ 2{	//任务2
	while(1){			//管理按钮及开关
		if(SB==0){
			delay(1);
			if(SB==0){
				if(flag1>=40)flag1=10; //改变速度
				else flag1=40;
				while(SB==0);
			}
		}
		if(SA)flag2=flag1;
		else  flag2=flag1/2;	
	}
}