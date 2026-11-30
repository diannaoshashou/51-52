/****************************
  “直接位操作”实现流水灯； 
*****************************/
#include <REGX52.H>
sbit D0=P1^0;sbit D1=P1^1;sbit D2=P1^2;sbit D3=P1^3;
sbit D4=P1^4;sbit D5=P1^5;sbit D6=P1^6;sbit D7=P1^7;
#define on 0
#define off 1
delay(unsigned int i){while(--i);}
void main(){
	D7=D6=D5=on;    //最初点亮的灯
	while(1){
		D7=off;D4=on;delay(30000); //关闭前一个，点亮下一个
		D6=off;D3=on;delay(30000);
		D5=off;D2=on;delay(30000);
		D4=off;D1=on;delay(30000);
		D3=off;D0=on;delay(30000);
		D2=off;D7=on;delay(30000);
		D1=off;D6=on;delay(30000);
		D0=off;D5=on;delay(30000);
	}
}
