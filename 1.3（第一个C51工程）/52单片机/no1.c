#include <REGX52.H>
/*
第一个C51工程
*/
sbit SW=P3^5;	// 定义P3.5脚的标识符
sbit LED=P3^2;	// 定义P3.2脚的标识符
//主函数
main()
{
	while(1)    //主循环
	{
		LED=SW;	//开关的值赋给发光管 		
	}
}