#include <REGX52.H>
//#include <MATH.h>
#define uchar unsigned char
#define uint unsigned int
#define ulong unsigned long
/********  延时函数  ********/
delay(uint i){while(i--);}
/*****   数码管显示子程序   *****/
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
/******   4*4键扫描程序   ******/
sbit kC0=P0^0;sbit kC1=P0^1;sbit kC2=P0^2;sbit kC3=P0^3;
sbit kR0=P2^4;sbit kR1=P2^5;sbit kR2=P2^6;sbit kR3=P2^7;
uchar key_get(){
	uchar k=' ';		  //键值暂存，无键返回空格
	kC0=kC1=kC2=kC3=kR0=kR1=kR2=kR3=1; //初始化
	kR0=0;k=kC3==0?7:kC2==0?8:kC1==0?9:kC0==0?'/':k;kR0=1;//第1行
	kR1=0;k=kC3==0?4:kC2==0?5:kC1==0?6:kC0==0?'*':k;kR1=1;//第2行
	kR2=0;k=kC3==0?1:kC2==0?2:kC1==0?3:kC0==0?'-':k;kR2=1;//第3行
	kR3=0;k=kC3==0?'.':kC2==0?0:kC1==0?'=':kC0==0?'+':k;kR3=1;//第4行
	return k;//返回键值
}
//我的浮点数，用长整型数加小数位数的格式存贮“浮点数”
struct myFloat
{
	long a;		 //数值部分
	char len;	 //小数的位数
};
//删除小数末尾0
delEnd0(struct myFloat *x){
	while((*x).a%10==0&&(*x).len>0){(*x).a=(*x).a/10;(*x).len--;}
}
//加法,x1第1操作数，x2第2操作数，*x3存结果
myAdd(struct myFloat x1,struct myFloat x2,struct myFloat *x3){
	while(x1.len>x2.len){x2.a*=10;x2.len++;}
	while(x1.len<x2.len){x1.a*=10;x1.len++;}//小数点对齐
	(*x3).a=x1.a+x2.a;
	(*x3).len=x1.len;
	delEnd0(x3);
}
//减法
mySub(struct myFloat x1,struct myFloat x2,struct myFloat *x3){
	while(x1.len>x2.len){x2.a*=10;x2.len++;}
	while(x1.len<x2.len){x1.a*=10;x1.len++;}//小数点对齐
	(*x3).a=x2.a-x1.a;
	(*x3).len=x1.len;
	delEnd0(x3);
}
//乘法
myMul(struct myFloat x1,struct myFloat x2,struct myFloat *x3){
	(*x3).a=x1.a*x2.a;
	(*x3).len=x1.len+x2.len;
	delEnd0(x3);
}
//除法
myDiv(struct myFloat x1,struct myFloat x2,struct myFloat  *x3){
	(*x3).len=0;
	while(x1.len>0){x2.len--;x1.len--;}//除数和被除数小数点同时右移
	//负数变正数，并记录符号
	if(x2.a>=0)(*x3).a=1;
	else {(*x3).a=-1;x2.a*=-1;}
	//除数尽量增大，减小误差
	while(x2.a<100000000){x2.a*=10;x2.len++;(*x3).len++;}
	if(x1.a==0||x2.len<0)(*x3).a=999999999;	//溢出或除以0
	else (*x3).a*=(x2.a/x1.a);
	delEnd0(x3);	
}
//显存“清空”
clrBuf(){
	buf[0]=buf[1]=buf[2]=buf[3]=buf[4]=buf[5]=buf[6]=buf[7]=20;
}
/*****  显示我的浮点数  ****/
void floatToBuf(struct myFloat *k,char yi){
	struct myFloat x;
	long j=1;
	uchar i=7,xLen;
	x=*k;
	clrBuf();
	if(x.a<0){x.a=-x.a;buf[0]=21;}
	if((buf[0]==21&&x.a>9999999&&x.len<=0)||
		(buf[0]==20&&x.a>99999999&&x.len<=0)){buf[0]=22;return;}
	xLen=x.a<1?0:x.a<10?1:x.a<100?2:x.a<1000?3:x.a<10000?4:x.a<
		100000?5:x.a<1000000?6:x.a<10000000?7:x.a<100000000?8:
		x.a<1000000000?9:x.a<10000000000?10:11;
	if(x.len>=xLen)xLen=x.len+1;
	x.len=xLen-x.len;
	for(i=xLen;i>1;i--)j*=10;
	i=buf[0]==21?1:0;
	for(;i<8&&j!=0;i++){
		buf[i]=x.a/j%10;
		x.len--;
		if(x.len==0)buf[i]+=10;
		j/=10;
	}
	//小数点后末位0消隐,正在输入数字时例外
	for(i=7;i>0&&yi%2==0;i--){
		if(buf[i]!=0&&buf[i]!=20)break;
		buf[i]=20;	//末位是0，消隐
	}	
	//显示靠右对齐
	while(buf[7]==20){for(i=7;i>0;i--)buf[i]=buf[i-1];buf[0]=20;}		
}
//算术运算
struct myFloat a1,a2;
uchar jsf;
js(){
	switch(jsf){
		case '+': myAdd(a1,a2,&a1);	break;
		case '-': mySub(a1,a2,&a1);	break;
		case '*': myMul(a1,a2,&a1);	break;
		case '/': myDiv(a1,a2,&a1);	break;
	}
}
/************/
main(){
	bit keyDown=0,po=0;
	uchar k,i=0;
	uchar count;
	while(1){
		if(keyDown==0&&key_get()!=' '){
			delay(200);
			if(key_get()!=' '){
				keyDown=1;
				k=key_get();
				//数字键
				if(k<10){
					switch(i){
						case 0: a1.a=k; i+=1;break;
						case 2:	a2=a1;a1.a=k;i+=1;break;
						case 1:
						case 3:	a1.a=a1.a*10+k;							
					}
					if(po==1)a1.len++;
					else a1.len=0;										
				}
				//小数点与清屏键
				else if(k=='.'){
					count=50;
					if(po==0){
						po=1;
						if(i==0||i==2){a2=a1;a1.a=0;i++;}
						a1.len=0;
					}
				}
				//运算符键
				else if(k=='+'||k=='-'||k=='*'||k=='/'){
					if(i==1)a2=a1;
					else if(i==3)js();
					jsf=k;po=0;i=2;			
				}
				//等号键
				else if(k=='='){
					js(); jsf=0; i=2; po=0;										
				}				
			}
		}
		if(key_get()==' ')keyDown=0;
		if(count>0)count--;
		if(key_get()=='.' && count==0)	//长按“.”清屏
			{jsf=0 ;i=0; po=0; a1.a=0; a1.len=0;}
		floatToBuf(&a1,i);
		display();
	}
}
