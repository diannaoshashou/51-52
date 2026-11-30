/*** I2C总线引脚定义 ***/
sbit SDA=P1^1;
sbit SCL=P1^0;
/****************启动I2C总线*****************/
void I2CStart(void){
	SDA=1;SCL=1;SCL=1;SCL=1; //准备,重复同一指令起延时作用
	SDA=0;SDA=0;SDA=0;SDA=0;SDA=0;	 //下跳变起动
	SCL=0;							 //准备发送
} 
/*****************停止I2C总线****************/
void I2CStop(void){
	SDA=0;SDA=0;SDA=0;
	SCL=1;SCL=1;SCL=1;SCL=1;SCL=1;
	SDA=1;				  			 //上跳变停止
} 
/*******发送一字节数据 **********/
/* 参数：dat为要发送的字节数据  */
/* 返回：1=无应答，0=有应答     */
bit I2CWrByte(uchar dat){
	uchar i;
	for(i=0;i<8;i++){
		SCL=0;
		dat<<=1;   //移出的位在CY中
		SDA=CY;
		SCL=1;
	}
	SCL=0;SDA=1;  //检查应答
	SCL=1;SCL=1;SCL=1;SCL=1;SCL=1;
	CY=SDA;	  
	SCL=0;
	return CY;
}
/******* 读一字节数据 ***********/
/* 参数：ack=0应答，ack=1不应答 */
/* 返回：读到的一字节数据       */
uchar I2CRdByte(bit ack){
	register temp,i;
	SDA=1;
	for(i=0;i<8;i++){
		SCL=1;
		temp=(temp<<1)|SDA;
		SCL=0;
	}
	SDA=ack;	  //送应答位
	SCL=1;SCL=1;SCL=1;SCL=1;SCL=1;
	SCL=0;
	return(temp);
}

/* 定义枚举变量EEP，以便后续程序根据型号自动选择相应操作 */
enum  EepType{C2401,C2402,C2404,C2408,C2416,C2432,C2464,C24128,C24256}EEP;

/* 对应芯片容量（地址最大值） */
uint code EepLen[]={0x7f,0xff,0x1ff,0x3ff,0x7ff,0xfff,0x1fff,0x3fff,0x7fff};

/* conByte：控制字，形式为(1)(0)(1)(0)(A2)(A1)(A0)(R/W)   */
/* A2,A1,A0为页选或片选地址，R/W=1,为读操作,R/W=0为写操作 */
#define conByte(rw) 0xA0|rw

/**************24CXX写函数********************************************
 Address    EEPROM的片内存储器地址,型号不同，范围不同
 DatBuf     要写的数据缓冲区地址
 BufLen     要写数据的字节数量(长度)
 返回值		1=次操作失效，0=操作成功
**********************************************************************/
bit Wr24XX(uint Address,uchar *DatBuf,uchar BufLen)
{
	I2CStart();		  	//启动I2C总线
	if(EEP<C2432){if(I2CWrByte(conByte((Address>>7)&0x0e)))return 1;}
	else    {if(I2CWrByte(conByte(0)))return 1;}//2432,2464,24128,24256
		
	if(EEP>=C2432)I2CWrByte(Address>>8);//2432,2464,24128,24256
	I2CWrByte(Address);	    //写低位地址
	while(BufLen--)I2CWrByte(*DatBuf++); //写，并指针加1
	I2CStop();
	delay(1000);	//写数据，等10ms
	return 0;
}
/**************24XX读函数**********************************************
 Address    EEPROM的片内存储器地址
 DatBuf     读出数据缓冲地址
 BufLen     要读数据的字节数量(长度)
 返回值		1=次操作失效，0=操作成功
 **********************************************************************/
bit Re24XX(uint Address,uchar *DatBuf,uchar BufLen)
{
	I2CStart();		//启动I2C总线
	if(EEP<C2432){if(I2CWrByte(conByte((Address>>7)&0x0e)))return 1;}
	else     {if(I2CWrByte(conByte(0)))return 1;}//2432,2464,24128,24256
	
	if(EEP>=C2432)I2CWrByte(Address>>8);//2432,2464,24128,24256
	I2CWrByte(Address);	    //写低位地址
		
	I2CStart();				//重启I2C总线
	if(EEP<C2432){I2CWrByte(conByte((Address>>7)&0x0e|1));}
	else I2CWrByte(conByte(1));		//2432,2464,24128,24256
	while(--BufLen) *DatBuf++=I2CRdByte(0);//读字节
	*DatBuf=I2CRdByte(1);  	//读最后一字节,不应答
	I2CStop();
	return 0;
}