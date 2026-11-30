#include <REGX52.H>
#define uchar unsigned char
#define uint unsigned int
#define OFF 1
#define ON  0
sbit LedRed=P2^7;
sbit LedGreen=P2^6;
//18B20函数声明
bit STA44(uchar i);			  //启动第i个1820的温度转换
bit STAbe(uchar i,uint *tc);  //读第i个1820的温度存到指针tc处
uint TC;		   //温度采样暂存
/* 温度发送缓存，S起始，ABCD组号，E结束，中间是温度 */
uchar TCA[4][6]={{'S','A',0,0,0,'E'},
				 {'S','B',0,0,0,'E'},
				 {'S','C',0,0,0,'E'},
				 {'S','D',0,0,0,'E'}};
uchar TCArow=0,TCAi=0;	 			//二维数组行、列索引
//串行口初始化
void init_S(void)
{
	SCON=0x50;	 	//串行口方式1
	TMOD=(TMOD&0x0F)|0x20; //T/C1 方式2
	TH1=TL1=0xfe;	 //波特率重装值
	TR1=1;		 //启动T/C1	
}
main(){
	uint count;
	init_S();
	while(1)
	{  
		STA44((TCArow+1)%4);			//启动下一路温度转换
		if(STAbe(TCArow,&TC)){			//读上一路温度转换值
			TC=TC*0.0625;  //温度换算
			TCA[TCArow][2]=TC/100%10+'0'; //转存为ASCII码
			TCA[TCArow][3]=TC/10%10+'0';
			TCA[TCArow][4]=TC%10+'0';
		}
		/* 串行口查询方式 */
		//握手与LED指示，发“O”，回“K”成功
	   	SBUF='O';	  //发送“握手”信号
		while(TI==0); //等待发送完成
		TI=0;		  //清标志
		for(count=0;count<20000&&RI==0;count++);	//定时并等待回应
		if(RI&&SBUF=='K'){							//有回应
			LedRed=OFF; LedGreen=ON; RI=0;			//点绿灯
			//送温度数据
			for(TCAi=0;TCAi<sizeof(TCA[0]);TCAi++){	  
				SBUF=TCA[TCArow][TCAi];	//轮流发送数组TCA中的数据
				while(TI==0);
				TI=0;
				for(count=0;count<20000&&RI==0;count++); //等待回应
				RI=0;
			}
			TCArow=(TCArow+1)%(sizeof(TCA)/sizeof(TCA[0]));//下一组
		}	
		else  {LedRed=ON;LedGreen=OFF;RI=0;}		//无回应，点红灯
	}   
}
