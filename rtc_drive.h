
#include "../lib/lcd_1602_drive.h"
#include "../lib/i2c_drive.h"
#include "../lib/PCF8574_drive.h"
#include "../lib/help_func.h"

void RTC_Init(void); 
void RTC_SetAlam(uint8_t hours, uint8_t minutes, uint8_t seconds); 
void RTC_SetTime(uint8_t hours, uint8_t minutes, uint8_t seconds); 
void RTC_GetTime(uint8_t *hours, uint8_t *minutes, uint8_t *seconds); 
