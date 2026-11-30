#include <REGX52.H>
#include <rtx51tny.h>
sbit LED1=P1^0; sbit LED2=P1^1;
delay(unsigned int i){while(i--);}
LED1_task() _task_ 0{	//任务0，默认起点
	os_create_task(1);	//激活任务1
	while(1){			//管理LED1
		 LED1=!LED1;
		 delay(10000);
	}
}
LED2_task() _task_ 1{	//任务1，
	while(1){			//管理LED2
		LED2=!LED2;
		delay(30000);
	}
}