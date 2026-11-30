#include <REGX52.H>
#define off 1
#define on 0
sbit LED=P2^0;  /*定义P2.0引脚名为LDE*/
main(){
	unsigned int i;
	while(1){
		LED=on;
		i=10000;  //初值小,亮的时间短
		while(i>0)i=i-1;
		LED=off;
		i=8000;   //以下LED关的时间相同
		while(i>0)i=i-1;
		LED=on;
		i=30000;  //初值增大,亮的时间长
		while(i>0)i=i-1;
		LED=off;
		i=8000; 
		while(i>0)i=i-1;
		LED=on;
		i=30000;  //初值再增大,亮的时间更长
		while(i>0)i=i-1;
		LED=off;
		i=8000; 
		while(i>0)i=i-1;
	}
}