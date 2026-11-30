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
		for(i=20;i>0;i=i-1)	//初值；条件；增减
		{
			D1=!D1;	
			delay(5000);    //短延时 			
		}
		for(i=10;i>0;i=i-1)
		{   
			D1=!D1;	   
			delay(30000);   //长延时		
		}
	}
}