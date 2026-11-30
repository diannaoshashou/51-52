#include <REGX52.H>
/************最基本的键扫描取键值法*******************
优点: 行、列线可以任意使用单片机引脚；键值可以灵活设置
缺点：代码较长，执行效率不高
入口: 无	  返回:255=无键，其它为键值
*****************************************************/
sbit row0=P1^4;sbit row1=P1^5;sbit row2=P1^6;sbit row3=P1^7;
sbit col0=P1^3;sbit col1=P1^2;sbit col2=P1^1;sbit col3=P1^0;
unsigned char key_get(){
	unsigned char k=255;	   //用255表示无键按下
	row0=row1=row2=row3=col0=col1=col2=col3=1; //复位所有线
	row0=0;					   //拉低第一行
	if(col0==0)k=7;			   //依次判断每一列，为0，则赋值
	else if(col1==0)k=8;
	else if(col2==0)k=9;
	else if(col3==0)k='F';	   //字母键使用ASCII码，也可用数
	row0=1;					   //恢复第一行
   	row1=0;					   //拉低第二行
	if(col0==0)k=4;			   //再次判断每一列
	else if(col1==0)k=5;
	else if(col2==0)k=6;
	else if(col3==0)k='E';
	row1=1;					   //恢复第二行
	row2=0;					   //拉低第三行
	if(col0==0)k=1;
	else if(col1==0)k=2;
	else if(col2==0)k=3;
	else if(col3==0)k='D';
	row2=1;					  //恢复第三行
	row3=0;					  //拉低第四行
	if(col0==0)k=0;
	else if(col1==0)k='A';
	else if(col2==0)k='B';
	else if(col3==0)k='C';
	row3=1;					  //恢复第四行
	return k;				  //完成扫描，返回键值
}
//主函数
void main(void){  
	while(1){
		P3=~key_get();
	}
}


