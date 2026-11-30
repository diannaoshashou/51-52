#include <REGX52.H>
#include <absacc.h>
//8255端口及控制地址定义
#define PA8255 XBYTE[0x0000]  /* PA口 */
#define PB8255 XBYTE[0x0100]  /* PB口(未用) */
#define PC8255 XBYTE[0x0200]  /* PC口 */
#define PE8255 XBYTE[0x0300]  /* 控制 */
delay(unsigned int i){
	while(--i);
}
main(){
	unsigned char temp;
	delay(3000); //等待8255复位完成
	PE8255=0x8b; //设置PA出，PB，PC入
	while(1){
		temp=PC8255;  //读PC口
		PA8255=temp;  //写PA口
	}
}