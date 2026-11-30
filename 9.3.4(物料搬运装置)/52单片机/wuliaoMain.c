#include <REGX52.H>
#define	uint unsigned int
#define	uchar unsigned char
extern Init12864();	   //12864初始化
extern nToShow(uchar row,uchar col,uint num); //显示数字
extern sToShow(uchar row,uchar col,uchar *s); //显示字串
extern sToShow1(uchar row,uchar col,uchar n); //显示一个字
extern void WL_WORK(void);					  //物料搬运工作
extern uchar n,qx;
extern uint qCount;
main(){
	Init12864();
	while(1){
		 sToShow(0,0,"抓球颜色：");sToShow1(0,80,qx);
		 sToShow(3,0,"抓球总数：");nToShow(3,80,qCount);
		 sToShow(6,0,"当前工步：");nToShow(6,80,n);
		 WL_WORK();
	}
}