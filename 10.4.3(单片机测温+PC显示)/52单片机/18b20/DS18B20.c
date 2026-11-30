#include <REGX52.H>
#define uchar unsigned char
#define uint unsigned int
void delay(uint i){while(--i);}
/* 指定DQ线操作常数表，查表比计算快 */
uchar code DQa[3][4]={{0x00,0x00,0x00,0x00},
					  {0x01,0x02,0x04,0x08},
					  {0xFE,0xFD,0xFB,0xF7}};
/*给指定DQ线赋值*/
#define DQ(i,b)   P1=P1&(DQa[2][i])|DQa[b][i]
/*读指定DQ线*/	
#define DQack(i)  P1&(DQa[1][i])				
/* 初始化DS18B20，成功返回1，失败返回0 */
/* 参数i取值0～3，对应4只DS18B20，下同 */
bit STA_1820(uchar i){
    bit ack;
	DQ(i,1);delay(5);
	DQ(i,0);delay(80);
	DQ(i,1);delay(5);
    ack=DQack(i);delay(50);
    return ack;	
}
//读DS18B20一字节，返回读到的数
char Read_1820(uchar i){
	uchar j,dat=0;
	for(j=0;j<8;j++){
		DQ(i,0); dat>>=1;
		DQ(i,1); if(DQack(i))dat|=0x80;
		delay(7);
	}
	return(dat);
}
//向DS18B20写一字节，参数为要写的数
void Write_1820(uchar i,uchar dat){
	uchar j;
	for(j=0;j<8;j++) {
		DQ(i,0);
		DQ(i,dat&0x01); delay(7);
		DQ(i,1); dat>>=1;
	}
}
/* 启动温度转换，成功返回1 */
bit STA44(uchar i){
	if(!STA_1820(i)){
		Write_1820(i,0xcc);
		Write_1820(i,0x44);
		return 1;
	}
	else return 0;
}
/* 读温度转换值，成功返回1，读到的值存到TC指针处 */
bit STAbe(uchar i,uint *TC){
	uchar TCL,TCH;			//缓存采集值
	if(!STA_1820(i)){		//重新启动总线
		Write_1820(i,0xcc); //跳过ROM
		Write_1820(i,0xbe); //准备读
		TCL = Read_1820(i); //读0号
		TCH = Read_1820(i); //读1号
		*TC=(TCH*0x100+TCL);	
		return 1;		
	}
	else return 0;
}
