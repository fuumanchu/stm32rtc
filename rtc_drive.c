#include "rtc_drive.h"


void RTC_Init(void){
	RCC->APB1ENR |= (1<<28)|(1<<27);
	RCC->APB2ENR |= (1<<2);  
	PWR->CR |= (1<<8); 
	RCC->BDCR |= 1; 
	while (!(RCC->BDCR & (1<<1)));
	RCC->BDCR |= (1<<8)|(1<<15);
	
	RTC->CRL &= ~(1<<3);
  while (!(RTC->CRL & (1<<3)));
  RTC->CRL |= (1<<4);
	
	RTC->PRLH = 0; 
	RTC->PRLL = 0x7FFF; 
	
	RTC->CRH = 0; 
	RTC->CRH |= (1<<1)|(1<<0);
	
  RTC->CRL &= ~(1<<4);	
	
	RTC->CRL &= ~(1<<3); 
  while (!(RTC->CRL & (1<<3)));
  while (!(RTC->CRL & (1<<5)));
}


void RTC_SetAlam(uint8_t hours, uint8_t minutes, uint8_t seconds){
	if(hours >= 24 || minutes >= 60 || seconds >= 60){
		return;
	}
	uint32_t total_seconds = hours * 3600 + minutes * 60 + seconds; 
	while (!(RTC->CRL & RTC_CRL_RTOFF));
    RTC->CRL |= RTC_CRL_CNF;
    RTC->ALRL = total_seconds & 0xFFFF;
    RTC->ALRH = total_seconds >> 16;   
    RTC->CRL &= ~RTC_CRL_CNF;
    while (!(RTC->CRL & RTC_CRL_RTOFF));
}

void RTC_SetTime(uint8_t hours, uint8_t minutes, uint8_t seconds) {  
    if (hours >= 24 || minutes >= 60 || seconds >= 60) {
        return; 
    }
    uint32_t total_seconds = hours * 3600 + minutes * 60 + seconds;
		while (!(RTC->CRL & RTC_CRL_RTOFF));
    RTC->CRL |= RTC_CRL_CNF;
    RTC->CNTL = total_seconds & 0xFFFF;
    RTC->CNTH = total_seconds >> 16;   
    RTC->CRL &= ~RTC_CRL_CNF;
    while (!(RTC->CRL & RTC_CRL_RTOFF)); 
}

void RTC_GetTime(uint8_t *hours, uint8_t *minutes, uint8_t *seconds) {
    uint32_t total_seconds;  
    total_seconds = RTC->CNTH << 16;
    total_seconds |= RTC->CNTL;
    *hours = total_seconds / 3600 % 24;
    *minutes = (total_seconds % 3600) / 60;
    *seconds = total_seconds % 60;
}