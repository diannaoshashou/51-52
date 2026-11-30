#include <REGX52.H>
void delay(unsigned int i);
sbit DQ=P2^7;
//初始化DS18B20，成功返回0，失败返回1
bit STA_1820(void){
    bit ack;
	DQ=1;delay(5);
	DQ=0;delay(80);	   //拉低总线480～960μS
	DQ=1;delay(5);	   //拉高等待15～60μS
    ack=DQ;delay(50);  //读应答位并延时480μS以上
    return ack;	
}
//读DS18B20一字节，返回读到的数
char Read_1820(void){
	unsigned char i,dat=0;
	for(i=0;i<8;i++){
		DQ=0; dat>>=1;         //拉低，右移兼延时
		DQ=1; if(DQ)dat|=0x80; //拉高，读数据
		delay(7);			   //延时使总时间>60μS
	}
	return(dat);
}
//向DS18B20写一字节，参数为要写的数
void Write_1820(unsigned char dat){
	unsigned char i;
	for(i=0;i<8;i++)
    {
		DQ=0;				  //拉低开始
		DQ=dat&0x01; delay(7);//送数并保持60μS以上
		DQ=1; dat>>=1;		  //拉高，右移准备下一位
	}
}
