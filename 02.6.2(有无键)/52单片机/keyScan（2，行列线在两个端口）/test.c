#include <REGX52.H>
/*有无键测试函数keyScan()*/
/*返回：1有键按下，0无键 */
bit keyScan(){
	P1&=0x0f;			         //拉低行线
	P0|=0x0f;			         //置1列线
	if((P0&0x0f)!=0x0f)return 1; //P0口低4位不是全1，则有键按下
	else return 0;		         //无键返回0
}
main(){
	while(1){
		P3_0=!keyScan(); //返回值取反赋给引脚
		P3_7=keyScan();	 //返回值赋给引脚
	}
}