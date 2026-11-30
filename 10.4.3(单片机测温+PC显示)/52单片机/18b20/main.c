#include <REGX52.H>
#define uchar unsigned char
#define uint unsigned int
extern void delay(uint i);
#define OFF 1
#define ON  0
sbit LedRed=P2^7;	sbit LedGreen=P2^6;
uchar count,c0;
//18B20函数声明
bit STA44(uchar i);			  //启动第i个1820的温度转换
bit STAbe(uchar i,uint *tc);  //读第i个1820的温度存到指针tc处
/* 温度发送缓存 */
uchar TCA[4][5];
//串行口初始化
void init_S(void){
	SCON=0x50;	 			//串行口方式1
	TMOD=(TMOD&0x0F)|0x20;	//T/C1 方式2
	TH1=TL1=0xfa;	 		//11.0592M,波特率4800
	TR1=1;					//启动T/C1
	EA=ES=1;		 				
}
main(){
	uchar i;
	uint TC;
	init_S();
	TCA[0][3]=TCA[1][3]=TCA[2][3]=TCA[3][3]='.';//小数点
	while(1)
	{  
		STA44((i+1)%4);			//启动下一路温度转换
		if(STAbe(i,&TC)){			//读上一路温度转换值
			TC=TC*0.625;  //温度换算
			TCA[i][0]=TC/1000%10+'0'; //转存为ASCII码
			TCA[i][1]=TC/100%10+'0';
			TCA[i][2]=TC/10%10+'0';
			TCA[i][4]=TC%10+'0';
		}
		i=(i+1)%(sizeof(TCA)/sizeof(TCA[0]));
		if(count<60){
			 LedGreen=c0%20<10?OFF:ON;	     //通信时绿灯闪烁
			 LedRed=OFF; count++;c0++;		 //红灯灭
		}else {LedRed=ON; LedGreen=OFF;c0=0;}//无通信时红灯亮				
	}   
}
serial()interrupt 4
{	static uchar i,j;
	uchar temp;
	count=0;
	if(TI) {
		TI=0;
		if(j<sizeof(TCA[0])){SBUF=TCA[i][j];j++;} //一组数没发完继续
		else if(j == sizeof(TCA[0]) ){
			SBUF='\n';	j++;					  //一组数完成，回车
		}										  
	}
	else {
		RI=0;
		temp=SBUF;
		if(temp>='a')temp=temp-'a'+'A';	//小写转大写
		switch(temp){
			case 'A':						  //A通道 
				if(j>sizeof(TCA[0]))i=0,j=0;  //上一组数发完才生效
				SBUF='A';break;				  //发回通道号
			case 'B':
				if(j>sizeof(TCA[0]))i=1,j=0;
				SBUF='B';break;
			case 'C':
				if(j>sizeof(TCA[0]))i=2,j=0;
				SBUF='C';break;
			case 'D':
				if(j>sizeof(TCA[0]))i=3,j=0;
				SBUF='D';break;			
		}
	}
}