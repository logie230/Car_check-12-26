#include<reg52.h>
int i,j;
Delay(int xms){  //11.0592MHZ
	for(i=xms;i>0;i--){
		for(j=100;j>0;j--){
		}
	}
	return 0;
}