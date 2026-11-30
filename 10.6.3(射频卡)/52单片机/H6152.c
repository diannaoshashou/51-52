#include <REGX52.H>
#include <string.h>
#include <intrins.h>
#define uchar unsigned char
#define uint unsigned int

sbit CTRL=P1^0;
sbit BP=P1^1;

/* 密码宏定义 */
#define KEY_A 0xaa
#define KEY_B 0xbb
#define KEY_DEFAULT 0xff

/* 返回值宏定义 */
#define OK 0    	 //操作成功
#define ERR_N  'N'   //无卡
#define ERR_F  'F'   //操作失败
#define ERR_E  'E'   //格式错误
#define ERR_I  'I'   //非数值块
#define ERR_X  'X'   //操作后无法读出
#define ERR_U  'U'   //未知错误
uchar idata hbuf[0x25];    //缓冲区定义
uchar idata block0buf[16];
uchar idata block1buf[16];

bit flagok;       //读写块成功标志位
bit flagfirst;    //第一次选卡标志位
bit flagselok;    //选卡成功标志位
bit flaglogok;    //登录扇区成功标志位
uchar flagwr;     //写块成功标志位
uchar flagrd;     //读块成功标志位
uchar count;

void delay(uint t){	while(t--);}

/* 定时器0中断服务子程序 */
void timer0() interrupt 1 using 1
{
	TR0=0;    //停止计数
	TH0=(65536-5000)/256;    //重设计数初值
	TL0=(65536-5000)%256;
	count++;
	if(count>300){    //第一次检测到卡1.5s后
		count=0;
		if(!flagok){  //如果1.5s后读写标志还是失败,则蜂鸣器报警
			BP=0;
			delay(50000);delay(50000); //报警持续1s
			BP=1;
		}
	}
	else TR0=1;    //启动T0计数
}

/* 串口发送命令函数 */
void sendcmd(uchar *str)
{
	while(*str!=0){
		TI=0;       //清发送标志位
		SBUF=*str;  //发送数据
		str++;
		while(!TI); //等待发送完成
	}
}
/* 二进制转ASCII码函数,ASCII码附接在给定字符串后 */
/* 参数:byte数组地址,len数组长度,str转换后字符串   */
void Byte2ASCII(uchar *byte,uchar len,uchar *str)
{
	uchar i,j,tmp;
	j=strlen(str);		   //计算字符串长度
	for(i=0;i<len;i++)
	{
		tmp=((*byte)>>4)&0x0f;    //字节高位
		if(tmp<0x0a) *(str+j)=tmp+0x30;
    	else         *(str+j)=tmp-0x0a+'a';
    	str++;
		tmp=(*byte)&0x0f;   //字节低位
		if(tmp<0x0a) *(str+j)=tmp+0x30;
		else         *(str+j)=tmp-0x0a+'a';
		str++;
	}
	*(str+j)=0;    //字符串结束
}
/* ASCII码转二进制函数,srt待转换字串,byte转后地址 */
/* 若str长度不为偶数,则转换后最后一个字节高位补0  */
void ASCII2Byte(uchar *str,uchar *byte)
{
	uchar tmp;
	while(*str!=0){
		tmp=((*str)<<4)&0xf0;    //字节高位
		str++;
		if(*str==0){    //若str长度为奇数,则转换后最后一个字节高位补0
			*byte=(tmp>>4)&0x0f;
    		return;
		}
		tmp+=(*str)&0x0f;    //字节低位
		*byte=tmp;
		byte++;
	}
}
/* 串口初始化 */
void serial_init()
{
	/*9600,n,8,1,外部晶振11.0592MHz,查询方式*/
	TMOD=0x20;    //T1使用工作方式2
	TH1=250;      //设置T1初值
	TL1=250;
	TR1=1;    	  //T1开始计数
	PCON=0x80;    //SMOD=l
	SCON=0x50;    //工作方式I,波特率9600bps,允许接收
	ES=0;    	  //关闭串行中断
}
/* H6152复位函数 */
void H6152Rst()
{
	strcpy(hbuf,"x");
	sendcmd(hbuf);    //发送命令“x”
	delay(30000);     //延时300ms确保H6152复位完毕
}
/* 卡片检测函数,检测到有卡在读写器有效区域内返回 */
void cardcheck()
{
	strcpy(hbuf,"c");
	sendcmd(hbuf);    //发送命令“c”,进入“连续读”模式
	delay(1000);      //延时10ms
	/*一旦发现串口接收到数据就立即返回,
	表示检测到读写器有效区域内有卡片*/
	RI=0; while(!RI);   //等待
	delay(1000);    		//延时10ms，待卡进入稳定区
	RI=0; while(!RI);   //确认
}
/* 停止卡片检测函数,即取消“连续读”模式 */
void endcheck()
{
	strcpy(hbuf," ");
	sendcmd(hbuf);    //发送“空格”取消连续读模式
	delay(1000);    //延时10ms
}
/* 自动选卡函数,读取所有卡片,随机选中 */
/* 并返回其序列号,主要用于第一次选卡  */
uchar autoselect(uchar *buf)
{
	uchar i;
	strcpy(hbuf,"m\r");
	sendcmd(hbuf);    //发送“m\r”
	for(i=0;i<8;i++)    //接收第一张卡的序列号
	{
		RI=0; while(!RI);
		*(hbuf+i)=SBUF;
    	/*如果接收到错误信息则返回错误代码*/
    	if((*(hbuf+i)>0x39)&&(*(hbuf+i)<'a')) return *(hbuf+i);
	}
	*(hbuf+i)=0;
	ASCII2Byte(hbuf,buf); //第一张卡片序列号由16进制字符串转换为字节数组

	strcpy(hbuf,'m');
	Byte2ASCII(buf,4,hbuf);
	delay(1000);
	sendcmd(hbuf);    //发送“m<SN>”,选中第一张卡片
	for(i=0;i<8;i++){    //接收选中卡片的序列号
    	RI=0; while(!RI);
		*(hbuf+i)=SBUF;
    	/*如果接收到错误信息则返回错误代码*/
		if((*(hbuf+i)>0x39)&&(*(hbuf+i)<'a'))return *(hbuf+i);
	}
	return 0;    //成功
}
/* 指定选卡函数,根据指定序列号选卡 */
uchar snselect(uchar *sn)
{
	uchar i;
	strcpy(hbuf,'m');
	Byte2ASCII(sn,4,hbuf); //将序列号sn转换为16进制字符串
	delay(1000);
	sendcmd(hbuf);    //发送“m<SN>”,选中第一张卡片
	for(i=0;i<8;i++){   //接收选中卡片的序列号
		RI=0;
		while(!RI);
		*(hbuf+i)=SBUF;
		/*如果接收到错误信息则返回错误代码*/
		if((*(hbuf+i)>0x39)&&(*(hbuf+i)<'a'))return *(hbuf+i);
	}
	return 0;    //成功
}
/* ==================登录扇区函数======================== */
/* 参数：sect扇区号,keytype密码类型,keyvalue密码内容	  */
/*       keyvalue为NULL使用默认密码;keytype为0xlO～0x2f和 */
/*       0x30～0x4f之间或者0xff时,程序忽略keyvalue的内容  */
uchar loginsect(uchar sect,uchar keytype,uchar *keyvalue)
{
	uchar tmp;
	if(sect>16)return ERR_E;    //扇区号超过16报错
	strcpy(hbuf,'1');
	Byte2ASCII(&sect,1,hbuf);  //将sect转换为16进制字符串
	if(((keytype>0x10)&&(keytype<0x2f))||((keytype>0x30)&&(keytype<0x4f)))
		Byte2ASCII(&keytype,1,hbuf);  //“l<sect><reg>”
	else if((keytype==KEY_A)||(keytype==KEY_B))  //使用密码A或B登录
	{
		Byte2ASCII(&keytype,1,hbuf);
		if(keyvalue==NULL)
			strcat(hbuf,'\r');  //“l<sect>aa<CR>”或"l<sect>bb<CR>”
		else
			Byte2ASCII(keyvalue,6,hbuf);
			//“l<seet>aa<value>”或“l<sect>bb<value>”
    }
    else if(keytype==KEY_DEFAULT)  //使用默认密码登录
    	strcat(hbuf,'\r');    //“l<seet><CR>”
	else return ERR_U;    //未知错误
	sendcmd(hbuf);    //发送命令
	RI=0; while(!RI);
	tmp=SBUF;
	if(tmp=='L')return 0;    //登录成功
	else return tmp;    //返回错误
}
/* 读块函数,将块中内容读至缓冲区,缓冲区长度应为16B */
uchar readblock(uchar block,uchar *buf)
{
	uchar i;
    if(block>64) return ERR_E;   //块号超过64报错
    strcpy(hbuf,'r');
	Byte2ASCII(&block,1,hbuf);    //block转换为16进制字符串
	sendcmd(hbuf);    //“r<block>”
	for(i=0;i<32;i++){    //接收块数据
		RI=0; while(!RI);
		*(hbuf+i)=SBUF;
    	/*如果接收到错误信息则返回错误代码*/
		if((*(hbuf+i)>0x39)&&(*(hbuf+i)<'a'))return  *(hbuf+i);
	}
	*(hbuf+32)=0;
	ASCII2Byte(hbuf,buf);  //将块内容由16进制字符串转换为字节数组
	return 0;    //成功
}
/* 写块函数,将缓冲区中内容写入块,缓冲区长度16B */
uchar writeblock(uchar block,uchar *buf)
{
	uchar i;
	if(block>64)return ERR_E; //块号超过64报错
	strcpy(hbuf,'w');
	Byte2ASCII(&block,1,hbuf);  //block转换为16进制字符串
	Byte2ASCII(buf,16,hbuf);    //将要写入块的内容转换为16进制字符串
	sendcmd(hbuf);    		  //“w<block><data>”
	for(i=0;i<32;i++){    	  //接收返回数据,为写入的内容
		RI=0; while(!RI);
		*(hbuf+i)=SBUF;
    	/*如果接收到错误信息则返回错误代码*/
    	if((*(hbuf+i)>0x39)&&(*(hbuf+i)<'a'))return *(hbuf+i);
	}
	return 0;    //成功
}
/* ==========主---程---序=========== */
void main()
{
	char sn[4];
	uchar sectno,blockno;  //扇区号、块号
	uchar blockbuf[16];    //要写入块的内容缓冲区
	uchar i;
	sectno=1;              //扇区1
	blockno=0;             //块0
	flagok=0;  flagfirst=1;
	flagselok=0; flaglogok=0;
	count=0;
	for(i=0;i<16;i++)blockbuf[i]=i;//写入O～15共16B
    CTRL=0;       //H6152正常工作
	BP=1;         //红色发光管不亮
	TMOD=0x01;    //模式1,T0为16位定时/计数器
	TH0=(65536-5000)/256;    //设置计数初值
	TL0=(65536-5000)%256;
	EA=ET0=1;        //打开TO中断
	serial_init();   //串口初始化
	H6152Rst();      //H6152复位
	while(!flagok)
	{
    	cardcheck();    //卡片检测
    	endcheck();     //停止检测
    	if(flagfirst){  //如果是第一次选卡
    		flagfirst=0;
    		if(autoselect(sn)==0){ //第一张卡片选择成功,并保存序列号sn
    			flagselok=1;
    			TR0=1;             //TO开始计时
    		}
		}else{
			if(snselect(sn)==0)flagselok=1;//指定序列号sn的卡片选择成功
		}
		if(flagselok){
			if(loginsect(sectno,KEY_DEFAULT,NULL)=='L')    
				flaglogok=1;	//登录成功
			else{
				flagselok=0;    //登录不成功,重新去选卡
				flaglogok=0;
			}
			if(flaglogok){
				flagwr=writeblock(blockno,blockbuf);
				if(flagwr!=0)flagselok=0;            //写块错误,重新去选卡
				else{
					flagrd=readblock(blockno,block0buf);
					if(flagrd!=0)flagselok=0;        //读块错误,重新去选卡
					else {
						flagwr=writeblock(blockno+1,block0buf);
						if(flagwr!=0)flagselok=0;    //写块错误,重新去选卡
						else{
							flagwr=writeblock(blockno+1,block0buf);
							if(flagwr!=0)flagselok=0;//读块错误,重新去选卡
							else flagok=1;           //读写成功
						}
					}
				}
			}
		}
	}
}