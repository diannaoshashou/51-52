#include <REGX52.H>
#define uchar unsigned char
#define uint unsigned int
#define ulong unsigned long
/********  延时函数  ********/
delay(uint i){while(i--);}
/*****   数码管显示子程序开始   *****/
sbit wr=P2^0;sbit cs1=P2^1;sbit cs2=P2^2;
#define LEDdata P0
uchar code LEDcode[]={
	0xc0,0xf9,0xa4,0xb0,0x99,0x92,0x82,0xf8,0x80,0x90,
	0x40,0x79,0x24,0x30,0x19,0x12,0x02,0x78,0x00,0x10,
	0xff,0xbf,0x86};
uchar buf[8];
display(){
	uchar i,j=0x7f;
	for(i=0;i<8;i++){
		cs1=0;cs2=1; LEDdata=LEDcode[buf[i]]; wr=1;wr=0;
		cs1=1;cs2=0; LEDdata=j;wr=1; wr=0;
		delay(100);
		j=(j>>1)|0x80;
		cs1=cs2=0; LEDdata=0xff; wr=1;wr=0;
	}
}
/******   4*4键扫描程序开始   ******/
sbit kC0=P0^0;sbit kC1=P0^1;sbit kC2=P0^2;sbit kC3=P0^3;
sbit kR0=P2^4;sbit kR1=P2^5;sbit kR2=P2^6;sbit kR3=P2^7;
uchar key_get(){
	uchar k=' ';		  //键值暂存，无键返回空格
	kC0=kC1=kC2=kC3=kR0=kR1=kR2=kR3=1; //初始化
	kR0=0;k=kC3==0?7:kC2==0?8:kC1==0?9:kC0==0?'/':k;kR0=1;//第1行
	kR1=0;k=kC3==0?4:kC2==0?5:kC1==0?6:kC0==0?'*':k;kR1=1;//第2行
	kR2=0;k=kC3==0?1:kC2==0?2:kC1==0?3:kC0==0?'-':k;kR2=1;//第3行
	kR3=0;k=kC3==0?'C':kC2==0?0:kC1==0?'=':kC0==0?'+':k;kR3=1;//第4行
	return k;//返回键值
}
/*****  整数显示处理  ****/
void NumToBuf(long *k){
	ulong k0;
	uchar i=7;
	if(*k<0){
		k0=-*k;buf[0]=21;
		if(k0<10000000){   //负数小于8位才显示
			buf[1]=k0<1000000?20:k0/1000000;
			buf[2]=k0<100000?20:k0/100000%10;
			buf[3]=k0<10000?20:k0/10000%10;
			buf[4]=k0<1000?20:k0/1000%10;
			buf[5]=k0<100?20:k0/100%10;
			buf[6]=k0<10?20:k0/10%10;
			buf[7]=k0%10;
		}else{
			for(i=7;i>0;i--)buf[i]=20; //溢出处理
			buf[0]=22;			
		}
	}else{
		k0=*k;
		if(k0<100000000){  //正数小于9位才显示
			buf[0]=k0<10000000?20:k0/10000000;
			buf[1]=k0<1000000?20:k0/1000000%10;
			buf[2]=k0<100000?20:k0/100000%10;
			buf[3]=k0<10000?20:k0/10000%10;
			buf[4]=k0<1000?20:k0/1000%10;
			buf[5]=k0<100?20:k0/100%10;
			buf[6]=k0<10?20:k0/10%10;
			buf[7]=k0%10;
		}else{
			for(i=7;i>0;i--)buf[i]=20; //溢出处理
			buf[0]=22;			
		}
	}	
}
//计算
long a1=0,a2=0,a3=0;  //a1第一操作数，a2第二操作数，a3结果
uchar jsf;			  //计算符
js(long x1,long x2){
	switch(jsf){
		case '+': a3=x1+x2;break;
		case '-': a3=x1-x2;break;
		case '*': a3=x1*x2;break;
		case '/':
			if(x2==0)a3=999999999;//除0处理
			else a3=x1/x2; break;
	}
}
main(){
	bit keyDown=0;
	uchar k,i=0;	   //k记录键值,i铵键输入“步数”
	while(1){
		if(keyDown==0&&key_get()!=' '){
			delay(200);
			if(key_get()!=' '){
				keyDown=1;	  //按下标志
				k=key_get();
				//数字键
				if(k<10){
					switch(i){
						case 0: 
						case 6: a1=k; i++;break;
						case 1:	
						case 7:	a1=a1*10+k; break;
						case 2:	
						case 4: a2=k; i++;break;
						case 3:							
						case 5:	a2=a2*10+k; break;
					}										
				}
				//清0键
				else if(k=='C'){jsf=0;i=0;a1=a2=a3=0;}
				//运算符键
				else if(k=='+'||k=='-'||k=='*'||k=='/'){
					if(i==0||i==1||i==7){i=2;}
					else if(i==3){js(a1,a2);i=4;}
					else if(i==5){js(a3,a2);i=4;}
					else if(i==6){a1=a3;i=2;}
					jsf=k;									
				}
				//等号键
				else if(k=='='){
					if(i==2){a2=a1;js(a1,a1);i=6;}
					else if(i==3||i==7){js(a1,a2);i=6;} 
					else if(i==5){js(a3,a2);i=6;} 
					else if(i==6){js(a1,a1);a1=a3;i=2;}
				}				
			}
		}
		if(key_get()==' ')keyDown=0;   //键释放清标志
		//显示
		if(i<3||i==7)NumToBuf(&a1);
		else if(i==3||i==5)NumToBuf(&a2);
		else if(i==4||i==6)NumToBuf(&a3);
		display();	 //显示测试
	}
} 