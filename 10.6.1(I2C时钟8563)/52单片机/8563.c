#include <REGX52.H>
#define uchar unsigned char
#define uint unsigned int
/*** I2C总线引脚定义 ***/
sbit SDA=P3^1;
sbit SCL=P3^0;
/****************启动I2C总线*****************/
void I2CStart(void){
	SDA=1;SCL=1;SCL=1;SCL=1;//准备
	SDA=0;SDA=0;SDA=0;SDA=0;SDA=0; //下跳变起动
	SCL=0;						 //准备发送
} 
/*****************停止I2C总线****************/
void I2CStop(void){
	SDA=0;SDA=0;SDA=0;SDA=0;
	SCL=1;SCL=1;SCL=1;SCL=1;SCL=1;
	SDA=1;				  	 //上跳变停止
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
	CY=SDA;	  	  //应答？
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
/**************I2C读/写函数*******************************
 Address    片内存储器地址
 DatBuf     要读/写的数据缓冲区地址
 BufLen     要读/写数据的字节数量(长度)
 返回值		1=操作失效，0=操作成功
*********************************************************/
//读PCF8563
bit ReI2C(uchar Address,uchar *DatBuf,uchar BufLen)
{
	I2CStart();						//启动I2C总线
	if(I2CWrByte(0xA2))return 1;	//器件地址
	I2CWrByte(Address);				//操作地址
		
	I2CStart();						//重启I2C总线
	I2CWrByte(0xA3);				//方向改为读
	while(--BufLen) *DatBuf++=I2CRdByte(0);//读字节
	*DatBuf=I2CRdByte(1);			//读最后一字节,不应答
	I2CStop();						//停止I2C总线
	return 0;
}
//写PCF8563
bit WrI2C(uchar Address,uchar *DatBuf,uchar BufLen)
{
	I2CStart();						//启动I2C总线
	if(I2CWrByte(0xA2))return 1;	//器件地址
	I2CWrByte(Address);				//操作地址
	while(BufLen--)I2CWrByte(*DatBuf++); //写，并指针加1
	I2CStop();						//停止I2C总线
	return 0;
}