#include <regx52.h>
#include <absacc.h>
#include <intrins.h>
#include <CH372INC.H>					/* CH372常量声明库 */
#define CH372_CMD_PORT XBYTE[0x7FFF]	/* CH372命令端口的I/O地址 */
#define CH372_DAT_PORT XBYTE[0x7EFF]	/* CH372数据端口的I/O地址 */

unsigned char idata  data_buffer[0x80];	/* 如果有扩展RAM可改为xdata，*/
unsigned char idata *p_xram;			/* 以存贮更多数据 */
unsigned char idata *p_ser;
void delay(unsigned int i ){ while(i--);}

/* CH372初始化子程序 */
void	CH372_Init( )
{
	unsigned char i;
	CH372_CMD_PORT = CMD_SET_USB_MODE;	/* 设置USB工作模式, 必要操作 */
	CH372_DAT_PORT = 2;  		   /* 设置为使用内置固件的USB设备方式 */
	for ( i=100; i!=0; i-- ) {  		/* 等待操作成功,等待10uS-20uS */
		if ( CH372_DAT_PORT==CMD_RET_SUCCESS ) break;
	}
	/*	if(i==0){ CH372/CH372存在硬件错误 }; */
}

/* CH372中断服务程序,使用寄存器组1 */
void	mCH372Interrupt( ) interrupt 0 using 1
{
	unsigned char InterruptStatus;
	unsigned char length;
	CH372_CMD_PORT = CMD_GET_STATUS;  /* 获取中断状态并取消中断请求 */
	
	InterruptStatus = CH372_DAT_PORT;  /* 获取中断状态 */
	if ( InterruptStatus == USB_INT_EP2_OUT ) {  /* 批量端点下传成功 */
		/* 从当前USB中断的端点缓冲区读取数据块,并释放缓冲区 */
		CH372_CMD_PORT = CMD_RD_USB_DATA;  
		length = CH372_DAT_PORT;  	/* 首先读取后续数据长度 */
		if ( length == 0 )    /* 长度为0，说明PC将要开始下传一个文件 */
		{	
			p_xram=data_buffer;		/* 将指针初始化以便接收 */
			p_ser=data_buffer;
		}
		else  /* 长度不为0则说明是下传文件数据,接收到缓冲区中 */
		{	
			do {
				*p_xram = CH372_DAT_PORT;
				p_xram++;
			} while ( --length);
			if ( p_xram >= 0x80 ) p_xram=data_buffer; /* 防止缓冲溢出 */
		}

	}
	else CH372_CMD_PORT = CMD_UNLOCK_USB;  /* 释放当前USB缓冲区 */
}
main( ) {
	delay(5550);	/* 延时等待CH372初始化完成 */
	CH372_Init( );  /* 初始化CH372 */
	/* CH372中断信号连接在INT0 */
	IT0 = 0;  		/* 置外部信号为低电平触发 */
	PCON = 0x80;	/* 波特率加倍 */
	SCON = 0x50;	/* 8位串行数据 */
	TMOD = 0x20;	/* T1模式2 */
	TH1=TL1=0xFF;	/* 57600bps，时钟频率11.0592MHz */
	TR1=1;
	EA=EX0= 1;		/* 允许中断 */
	p_xram=data_buffer;
	p_ser=data_buffer;
	while(1){ 
		if(p_ser<p_xram){  /* 主循环只负责串口发送 */
			SBUF=*p_ser;
			while(!TI);
			TI=0;
			p_ser++;		
		}
	}
} 