#include "dht11.h"

unsigned char dht11_Start(){
	unsigned char response = 0; 
	init_GP(PA,8,OUT50,O_GP_PP);
	W_GP(PA,8,0); 
	TDelay_Micro(18000);
	init_GP(PA,8,IN,I_PP);
	TDelay_Micro(80);
	if(R_GP(PA,8) == 0){
		TDelay_Micro(80);
		if(R_GP(PA,8)){
			response = 1; 
		}
		else response = 0; 
	}
	while(R_GP(PA,8)); 
	return response;
}

unsigned char dht11_read(){
	unsigned char val,i = 0; 
	init_GP(PA,8,IN,I_PP);
	for(i = 0; i < 8; i++){
		while(R_GP(PA,8) == 0);
		TDelay_Micro(35);
		if(R_GP(PA,8) == 0){
			val &= ~(1<<(7-i));
		}else{
			val |= 1<<(7-i);
		}
		while(R_GP(PA,8) == 1); 
	}
	
	return val; 
}
