#include <REGX52.H>
sbit D1=P2^0; sbit D2=P2^1;
main(){
	TH2=TL2=RCAP2H=RCAP2L=0xff;//初值及重装值
	C_T2=1;		//T2计数
	EXEN2=1;	//允许捕捉
	TR2=1;      //开始计数
	EA=ET2=1;   //允许中断
	while(1);
}
KB1_T2()interrupt 5
{
	if(TF2){   //按KB1,溢出
		TF2=0;
		D1=0;D2=1;
	}else{	   //按KB2，捕捉
		EXF2=0;
		D1=1;D2=0;
	}
}  