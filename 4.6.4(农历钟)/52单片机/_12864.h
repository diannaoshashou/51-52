delay(uint i){while(--i);}
//12864引脚及常数定义
#define lcdDatPort P0  /* LCD12864 数据线 */
sbit cs2= P2^3;    /* 右屏片选，高电平有效 */
sbit cs1= P2^4;    /* 左屏片选，高电平有效 */
sbit en = P2^5;    /* 读,写使能,高电平有效，下沿锁定数据 */
sbit rw = P2^6;    /* 1读\0写 */
sbit rs = P2^7;    /* 1数据\0指令 */
#define addX0 0xB8       /* x地址（0页） */
#define addY0 0x40       /* y地址（0列） */
#define addZ0 0xC0       /* Z地址（0行开始显示） */
#define lcdDispON 0x3F   /* 开显示命令 */

/** LCM忙检测 **/
busy12864(){
	lcdDatPort=0xff;//口线置1，防止干扰
	rs=0; rw=1;	   	//置“命令、读”模式
	en=1; 
	//while(lcdDatPort&0x80); //忙等待，ISIS仿真没有忙信号
	en=0;
	delay(1);
}
/** 写命令 参数：comDat为要发送的命令 **/
WriteCom(uchar comDat){  
    busy12864();     		//忙，则等待
	rs=0;rw=0;				//置“命令、写”模式
    lcdDatPort=comDat;en=1;en=0;//送出命令，并使之有效
}
/** 写数据 参数：dat为要发送的数据 **/
WriteDat(uchar dat){  
    busy12864();  		 	//忙，则等待
	rs=1;rw=0;			  	//置“数据、写”模式
    lcdDatPort=dat;en=1;en=0;	//送出数据，并使之有效
}
/** 将一字节数据dat写到r行，c列 **/
WriteObjDat(uchar r,uchar c,uchar dat){
	if(c<64)cs1=1,cs2=0;	//选择左屏
	else cs1=0,cs2=1,c-=64;	//选择右屏
	WriteCom(addX0+r);
	WriteCom(addY0+c);
	WriteDat(dat);
}
/** 读当显示数据 **/
uchar ReadDat(uchar r,uchar c){
	uchar temp;
	if(c<64)cs1=1,cs2=0;	//选择左屏
	else cs1=0,cs2=1,c-=64;	//选择右屏
	WriteCom(addX0+r);
	WriteCom(addY0+c);
	busy12864();
	lcdDatPort=0xFF;
	rs=1;rw=1;
	en=1;en=0;delay(1);	  //读空操作
	en=1;temp=lcdDatPort;en=0;//正式读数据
	return temp;
}
//清屏函数
void clrLCD(){
	uchar i,j;
	cs1=cs2=1;			   //同时选中左右屏
	for(i=0;i<8;i++){	   //共8页
		WriteCom(addX0+i);  //光标到i页
		WriteCom(addY0);	   //光标到页首
		for(j=0;j<64;j++)WriteDat(0); //写0清屏
	}
}
/** 初始化12864 **/
Init12864(){
	WriteCom(lcdDispON);  //开显示
	WriteCom(addZ0);	  //设置显示起始行
	clrLCD();		  //清屏
}
/** 绘图函数 **/
//画点数据
uchar code dotDat[8]={0x01,0x02,0x04,0x08,0x10,0x20,0x40,0x80};
//画点函数，r行号（0～63），c列号（0～127）
showDot(uchar r,uchar c){
	WriteObjDat(r/8,c,ReadDat(r/8,c)|dotDat[r%8]);
}
/** 画矩形,参数：r1,c1,左上角行列号，r2,c2右下角行列号 **/
rect(uchar r1,uchar c1,uchar r2,uchar c2){
	uchar i;
	for(i=r1;i<=r2;i++){showDot(i,c1);showDot(i,c2);}//两条竖线
	for(i=c1;i<=c2;i++){showDot(r1,i);showDot(r2,i);}//两条横线
}
/** 反白显示，参数：r为起始页，n为跨页数，c为起始列，w为宽度 **/
notShow(uchar r,uchar n,uchar c,uchar w){
	uchar i,j;
	for(j=r;j<r+n;j++)
		for(i=c;i<c+w;i++)
			WriteObjDat(j,i,~ReadDat(j,i));
}
/******** 任意尺寸点阵显示函数 ************|
|参数：显示位置：row页数，col列号，	 	   |
|	   字符大小：x横向像素，y纵向页数	   |
|	   显示内容：tab字模表,not反白显示  ***/
showXY(uchar row,uchar col,uchar x,uchar y,uchar *tab){
	uchar i,j;
	bit right;
	if(col<64){right=0;} //置左右屏标志
	else {col-=64;right=1;}	
	for(i=0;i<y;i++){
		if(right)cs1=0,cs2=1;
		else  cs1=1,cs2=0;
		WriteCom(0xb8+row+i); //行
		WriteCom(0x40+col);   //列
		for(j=0;j<x;j++){
			if(col+j<64)WriteDat(tab[i*x+j]); //未跨屏
			else if(right==0){		  //从左屏跨右屏
				 cs1=0,cs2=1;		  //选中右屏
				 WriteCom(0xb8+row+i);	   //设置行
				 WriteCom(0x40+(col+j-64));
				 WriteDat(tab[i*x+j]);
			}						 //在右屏越界不显示
		}
	}
}
/* 返回一个中文字符s2,在字符串s1中的索引位置 */
uchar cnN(uchar *s1,uchar *s2){
	uchar i;
	for(i=0;s1[i]!=0;i+=2)
		if(s1[i]==*s2&&s1[i+1]==*(s2+1))break ;
	return i/2;
}
/* 显示字符串 */
void showStr(uchar row,uchar col,uchar *s){
	uchar i;
	for(i=0;s[i]!=0;i++){
		showXY(row,col,15,2,zm15x16_Table[cnN(zm15x16_index,&s[i])]);	
		col+=16;i+=1;		
		if(col>120){	 //换行处理
			col=0;
			row+=2;
		}
	}
}
/** 显示两位5*8点阵字符数据 **/
showNum5x8(uchar row,uchar col,uchar Num){
	showXY(row,col,5,1,zm5x8_Table[Num/10]);
	showXY(row,col+6,5,1,zm5x8_Table[Num%10]);
}
/** 显示两位8*16点阵字符数据 **/
showNum8x16(uchar row,uchar col,uchar Num){
	showXY(row,col,8,2,zm8x16_Table[Num/10]);
	showXY(row,col+8,8,2,zm8x16_Table[Num%10]);
}
