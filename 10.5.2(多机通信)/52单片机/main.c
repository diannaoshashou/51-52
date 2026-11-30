#include <REGX52.H>
sbit LEDR=P1^0;	sbit LEDG=P1^1;	sbit LEDB=P1^2;
sbit BTN1=P3^6;	sbit BTN2=P3^7;	sbit BTNv=P1^7;
extern void delay(unsigned int	a);
unsigned char com1=1,com2=1;
unsigned char c=0,v=4;
char RXbuf1=1,RXbuf2=1;
bit flag=0;

/* 串口数据包处理函数，查询方式 */
//com命令:1=红绿灯交替闪，2=蓝灯闪，3=关灯，4=读开关状态
bit COMcomm(char add,char com,char *dat)
{
	int i;
	TB8=1;SBUF=add;				//寻址
	while(TI==0);				//等待发完
	TI=0;	
	for(i=0;i<1000&&RI==0;i++); //等待回应
	if(RI==0)return 0;			//无回应，失败
	RI=0;					 	//有回应
	if(SBUF!=add)return 0;	 	//但回应不正确
	
	//寻址完成，接下来发送命令，收发数据
	TB8=0;   					//防止其它从机接收
	SBUF=com;		    		//(1)发命令
	while(TI==0);
	TI=0;
	if(com!=4){
		SBUF=*dat;				//(2)取数据发送
		while(TI==0);
		TI=0;
	}else{
		for(i=0;i<1000&&RI==0;i++); //等待数据
		if(RI==0)return 0;		//失败
		RI=0;
		*dat=SBUF;		  		//(2)读数据保存
	}		   
	return 1;		      		//成功
}

void main(void){
	SCON=0xD0;
	TMOD=0x21;
	TH1=TL1=0xfe;	
	EA=ET0=TR1=TR0=1;
	while(1){
	    if((!BTN1||!BTN2||!BTNv)&&!flag){	  //有键按下
			delay(100);flag=1;
			if(!BTN1){COMcomm('1',com1,&v);com1=com1%3+1;}	
			if(!BTN2){COMcomm('2',com2,&v);com2=com2%3+1;}
			if(!BTNv)v=v%32+4;
		}
		if(BTN1&&BTN2&&BTNv&&flag)flag=0;	  //按键全释放

		COMcomm('1',4,&RXbuf1);				  //读从机1开关状态
		COMcomm('2',4,&RXbuf2);				  //读从机2开关状态
		LEDG=RXbuf1; LEDB=RXbuf2;			  //指示灯
	}
}
/* 红灯闪烁定时 */
time0()interrupt 1	{
	TL0=(65526-50000)%256;
	TH0=(65526-50000)/256;
	c++;
	if(c>=v)c=0,LEDR=!LEDR;	
}