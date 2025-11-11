#include "main.h"


int count = 0; 
int mode = 0; 
int latch = 0; 
int hour_latch,min_latch,sec_latch = 0; 
 

unsigned char line;  

char Nhietdo[6],Doam[6] = "";  

unsigned char temp1,temp2,temp3,temp4,temp5; 
unsigned char I_RH,D_RH,I_Temp,D_Temp,CheckSum;
uint8_t hour, minute, second; 
uint8_t a_hour,a_minute,a_second;

void EXTI1_IRQHandler(void);
void EXTI0_IRQHandler(void);
void EXTI2_IRQHandler(void);
void EXTI3_IRQHandler(void);
void RTC_IRQHandler(void);

int main(){
	SystemInit();
	systick_init(); 	
	RTC_Init(); 
	Digital_Output(PB,8); 
	GPIOB->ODR &= ~(1<< 8); 
	lcd_i2c_init(2); 
	lcd_i2c_msg(2,1,0,"Time : "); 
	lcd_i2c_msg(2,2,0,"Date : "); 
	lcd_i2c_msg(2,4,0,"Hum  :"); 
	lcd_i2c_msg(2,3,0,"Temp :"); 
	lcd_i2c_msg(2,3,17,"oC"); 
	lcd_i2c_msg(2,4,17,"%");

	AFIO->EXTICR[0] &= 0x0000;  
	EXTI->IMR |= (1<<0)|(1<<1)|(1<<2)|(1<<3); 
	EXTI->FTSR |= (1<<0)|(1<<1)|(1<<2)|(1<<3); 	
		
	__disable_irq();  
	NVIC_EnableIRQ(RTC_IRQn);
	NVIC_EnableIRQ(EXTI0_IRQn);
	NVIC_EnableIRQ(EXTI1_IRQn);  
	NVIC_EnableIRQ(EXTI2_IRQn); 
	NVIC_EnableIRQ(EXTI3_IRQn);	
	NVIC_SetPriority(EXTI0_IRQn,5); 
	NVIC_SetPriority(EXTI1_IRQn,4); 
	NVIC_SetPriority(EXTI2_IRQn,3); 
	NVIC_SetPriority(EXTI3_IRQn,2); 
	NVIC_SetPriority(RTC_IRQn,1); 
	__enable_irq(); 
	
	lcd_i2c_msg(2,2,7,"04/11/2024");  
	
	while(1){
		if(mode == 0){
			formatData(temp1,temp2,Doam); 
			formatData(temp3,temp4,Nhietdo);		
			lcd_i2c_msg(2,4,7,Doam); 	
			lcd_i2c_msg(2,3,7,Nhietdo); 
			str_empty(Doam);
			str_empty(Nhietdo);
		
			lcd_i2c_mig(2,1,7,hour); 
			lcd_i2c_data(2,'/'); 
			lcd_i2c_mig(2,1,10,minute); 
			lcd_i2c_data(2,'/'); 
			lcd_i2c_mig(2,1,13,second);  
			lcd_i2c_data(2,' ');  
		}		
	}
}

void EXTI0_IRQHandler(){
	if(EXTI->PR & 1){
		DelayUs(50); 
		mode++; 
		lcd_i2c_cmd(2,0x01); 
		DelayUs(10); 
		if(mode == 2){
			line = 2; 
			lcd_i2c_msg(2,1,2,"  *****SET ARALM*****"); 
			lcd_i2c_msg(2,2,1,"  hour   :__"); 
			lcd_i2c_msg(2,3,1,"  mintue : "); 
			lcd_i2c_msg(2,4,1,"  second : "); 
		}
		else if(mode == 4){
			line = 2; 
			lcd_i2c_msg(2,1,2,"  *****SET TIME*****"); 
			lcd_i2c_msg(2,2,1,"  hour   :__"); 
			lcd_i2c_msg(2,3,1,"  mintue : "); 
			lcd_i2c_msg(2,4,1,"  second : "); 
		}
		else if(mode == 6){
			lcd_i2c_msg(2,2,7,"04/11/2024");
			lcd_i2c_msg(2,1,0,"  Time : "); 
			lcd_i2c_msg(2,2,0,"Date : "); 
			lcd_i2c_msg(2,4,0,"Hum  :"); 
			lcd_i2c_msg(2,3,0,"Temp :"); 
			lcd_i2c_msg(2,3,14,"oC"); 
			lcd_i2c_msg(2,4,14,"%");
			mode = 0; 
		}
		EXTI->PR |= 1; 
		}
}


void EXTI1_IRQHandler(){
	if(EXTI->PR & (1<<1)){
		DelayUs(50); 
		count++; 
		if(count == 0) lcd_i2c_msg(2,line,10,"00");
		else if(count == 2) lcd_i2c_msg(2,line,11,"01"); 
		else if(count == 4) lcd_i2c_msg(2,line,11,"02"); 
		else if(count == 6) lcd_i2c_msg(2,line,11,"03"); 
		else if(count == 8) lcd_i2c_msg(2,line,11,"04"); 
		else if(count == 10) lcd_i2c_msg(2,line,11,"05"); 
		else if(count == 12) lcd_i2c_msg(2,line,11,"06"); 
		else if(count == 14) lcd_i2c_msg(2,line,11,"07"); 
		else if(count == 16) lcd_i2c_msg(2,line,11,"08"); 
		else if(count == 18) lcd_i2c_msg(2,line,11,"09"); 
		else if(count == 20){
			lcd_i2c_msg(2,line,11,"00"); 
			count = 0; 
		}
		
		EXTI->PR |= (1<<1); 
	}
}

void EXTI2_IRQHandler(void){
	if(EXTI->PR & (1<<2)){
		DelayUs(50);
		latch++; 
		if(latch == 2){
			line = 3; 
			lcd_i2c_msg(2,3,11,"__"); 
			hour_latch = count/2; 
		}
		else if(latch == 4){
			line = 4; 
			lcd_i2c_msg(2,4,11,"__"); 
			min_latch = count/2; 
		}
		else if(latch == 6){
			lcd_i2c_msg(2,2,13,"done"); 
			lcd_i2c_msg(2,3,13,"done"); 
			lcd_i2c_msg(2,4,13,"done");
			sec_latch = count/2; 
			line = 2;  
			latch = 0; 
			if(mode == 2){ 
				RTC_SetAlam(hour_latch,min_latch,sec_latch); 
			}
			else if(mode == 4){
				RTC_SetTime(hour_latch,min_latch,sec_latch); 
			}
		}
		
		
		EXTI->PR |= (1<<2); 
	}
}

void EXTI3_IRQHandler(void){
	if(EXTI->PR & (1<<3)){
		GPIOB->ODR &= ~(1<<8); 
		EXTI->PR |= (1<<3); 
	}
}

void RTC_IRQHandler(void) {
    if (RTC->CRL & 1) { 
				RTC_GetTime(&hour,&minute,&second); 
				dht11_Start(); 
				temp1 = dht11_read(); 
				temp2 = dht11_read();
				temp3 = dht11_read();
				temp4 = dht11_read();
				temp5 = dht11_read();
				RTC->CRL &= ~1;
    }		
		if(RTC->CRL & (1<<1)){
			GPIOB->ODR |= (1<<8); 
			RTC->CRL &= ~(1<<1); 
		}
}