#include <REGX52.H>	
sbit LEDR=P1^0;	sbit LEDG=P1^1;	sbit LEDB=P1^2;
sbit BTN=P3^7;
//com: 1=红绿灯闪，2=蓝灯闪，3=关灯，4=读开关
unsigned char com=3;
unsigned char c=0,v=2;
#define MyADDR '1'	/*设置本机地址*/
char RXcom;
void main(void){
	int i;
	SCON=0xF0;	 //方式3，SM2=1，REN=1
	TMOD=0x21;
	TH1=TL1=0xfe;
	EA=ET0=TR1=TR0=1;
	while(1){
		if(RI){	 			      //有“信号”
			RI=0;
			if(SBUF!=MyADDR)goto END;//“不是找我”
			
			SM2=0;				  //准备接收
			SBUF=MyADDR; 			  //回应地址
			while(TI==0);
			TI=0;
			for(i=0;i<1000&&RI==0;i++); //等待数据
			if(RI==0)goto END;
			RI=0;
			RXcom=SBUF;
			if(RXcom!=4){
				com=RXcom;
				for(i=0;i<1000&&RI==0;i++);
				if(RI==0)goto END;
				RI=0;
				v=SBUF;
			}
			else {
				if(BTN)SBUF=0xff;	//发送开关状态
				else SBUF=0;
				while(TI==0);
				TI=0;
			}
			END:SM2=1;
		}
	}
}
time0()interrupt 1
{
	TL0=(65526-50000)%256;
	TH0=(65526-50000)/256;
	c++;
	if(c>=v){
		c=0;
		if(com==1){LEDR=!LEDR;LEDG=!LEDR;}
		else if(com==2){LEDR=LEDG=1;LEDB=!LEDB;}
		else if(com==3)LEDR=LEDG=LEDB=1;
	}
}