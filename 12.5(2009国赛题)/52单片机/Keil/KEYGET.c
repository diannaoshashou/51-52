#include <REGX52.H>
sbit col0=P0^3;sbit col1=P0^2;sbit col2=P0^1;
sbit row0=P2^6;sbit row1=P2^7;
/*  取键值函数  */
/* +为加键，-为减键,s为设置 */
/* Y为运行，T为停止,P为暂停,返回空格无键， */
unsigned char key_get(){
    unsigned char k=' ';
    col0=col1=col2=row0=row1=1;
    row0=0; k=col0==0?'+':col1==0?'-':col2==0?'s':k; row0=1;
    row1=0; k=col0==0?'Y':col1==0?'T':col2==0?'P':k; row1=1;
    return k;  //返回键值
}