sbit set=P3^4; sbit add=P3^3; sbit sub=P3^2;
uchar keyCount=0;
keyCom(){
	if(set==0||add==0||sub==0){
		delay(200);
		if(set==0){		 //设置键
			 keyCount=(keyCount+1)%7; //设置顺序，年月日时分秒
		}
		if(add==0){		 //加键
			 switch(keyCount){
			 	case 1:if(year<199)year++;break;//199为2100年
				case 2:if(mon<12)mon++;break;
				case 3:if(day<MonArr[LeapYear(year)][mon])day++;break;
				case 4:if(hour<23)hour++;break;
				case 5:if(min<59)min++;break;
				case 6:sec=0;break;
			 }
		}
		if(sub==0){		 //减键
			switch(keyCount){
			 	case 1:if(year>0)year--;break;
				case 2:if(mon>1)mon--;break;
				case 3:if(day>1)day--;break;
				case 4:if(hour>0)hour--;break;
				case 5:if(min>0)min--;break;
				case 6:sec=0;break;
			 }
		}
		while(set==0||add==0||sub==0);	//待键释放
		newShow=1;						//显示刷新标志
	}
}