#ifndef FREQ_H
#define FREQ_H

#include "stm32f0xx_hal.h"
extern volatile uint32_t IC_Val_Period;
extern volatile float Frequency;
extern volatile uint32_t period;
extern float frequency[5];
extern float frequency_medie;
extern void CAN_Send_Frequency(float freq_val);
void CAN_Config_Filter(void);
#endif
