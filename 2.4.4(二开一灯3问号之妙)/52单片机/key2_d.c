#include <REGX52.H>
#define on 1
#define off 0
sbit SW1=P2^0; sbit SW2=P2^1;
sbit L=P1^0;
main(){
	while(1){
		L=(SW1==SW2?off:on); //相等取off,否则取on
	}
}