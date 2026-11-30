#include <REGX52.H>
sbit D1=P1^0;
/*延时函数*/
delay(unsigned int i){
	 while(--i);
}
/*主函数*/
main(){
	unsigned char i;   //定义一个无符号字节变量
	D1=1;              //使LED开机为关闭状态
	while(1){
		i=20;		   //循环次数20次，LED闪10次
		while(i>0){
			D1=!D1;	   //取反，反两次闪一次
			delay(5000);    //短延时
			i=i-1; 			
		}
		i=10;
		while(i>0){
			D1=!D1;	   
			delay(30000);   //长延时
			i=i-1;		
		}
	}
} 