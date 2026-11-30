#include <REGX52.H>
#define uchar unsigned char
#define uint unsigned int
extern Init1602(); 
extern sTo1602(char r,char c,uchar *s);

//串行口初始化
void init_S(void)
{
	SCON=0x50;	 	//串行口方式1
	TMOD=(TMOD&0x0F)|0x20; //T/C1 方式2
	TH1=TL1=0xfe;	 //波特率重装值
	TR1=1;		 //启动T/C1
	EA=ES=1;	 //开中断
}
/* 接收缓存，4组，每组前3个存ASCII码，后一个存数据*/
uchar sBuf[4][4];
uchar sBuf_j,sBuf_i; //数组索引
/* 串行中断负责收发数据 */
serial()interrupt 4
{
	uchar temp;
	if(TI){	 //发
		TI=0;
	}else{	 //收
		RI=0;
		temp=SBUF;
		if(temp=='S'||temp=='s')sBuf_i=0;	   //起始符，不区分大小写
		else if(temp=='A'||temp=='a')sBuf_j=0; //A组
		else if(temp=='B'||temp=='b')sBuf_j=1; //B组
		else if(temp=='C'||temp=='c')sBuf_j=2; //C组
		else if(temp=='D'||temp=='d')sBuf_j=3; //D组
		else if(temp=='E'||temp=='e')sBuf[sBuf_j][3]=0; //结束符
		else if(temp>='0'&&temp<='9'){		   //是数字ASCII码
			sBuf[sBuf_j][sBuf_i]=temp;		   //保存ASCII码
			sBuf_i++;
		}
		if(temp=='O')SBUF='K';	   //握手回答“K”
		else SBUF='O'; 			   //否则回答“O”
	}
}
/* 主函数负责初始化和显示 */
main(){
	Init1602();
	init_S();
	while(1){
	   sTo1602(0,0,"A...");   sTo1602(0,4,sBuf[0]); 
	   sTo1602(0,7,"  B..."); sTo1602(0,13,sBuf[1]);
	   sTo1602(1,0,"C...");   sTo1602(1,4,sBuf[2]);
	   sTo1602(1,7,"  D..."); sTo1602(1,13,sBuf[3]);	  
	}
}