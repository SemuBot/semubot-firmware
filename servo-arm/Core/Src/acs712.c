#include "acs712.h"
#include <string.h>
#include "adc.h"
#include "tim.h"

#define ZERO_CURRENT_V 			2.540f
#define SENSITIVITY_V_PER_mA	0.000185f
#define ZERO_CURRENT_COUNTS 	(ZERO_CURRENT_V * 4096.0f / 3.3f)
#define SENSITIVITY_COUNTS 		(SENSITIVITY_V_PER_mA * 4096.0f / 3.3f)

static volatile uint16_t adc_values[5];

void acs712_init(void)
{
	HAL_ADCEx_Calibration_Start(&hadc1, ADC_SINGLE_ENDED);
	HAL_ADCEx_Calibration_Start(&hadc2, ADC_SINGLE_ENDED);

	HAL_ADC_Start_DMA(&hadc1, (uint32_t*)&adc_values[0], 4);
	HAL_ADC_Start_DMA(&hadc2, (uint32_t*)&adc_values[4], 1);

	// ADC start conversion trigger timer
	HAL_TIM_Base_Start(&htim3);
}

// TODO
// what if the array is shorter
void acs712_getValues(uint16_t* buf)
{
	for(uint8_t i = 0; i < 5; i++)
	{
		buf[i] = (uint16_t)(adc_values[i]);
	}
}

// TODO
// what if the array is shorter
void acs712_getCurrents(float* buf)
{
	for(uint8_t i = 0; i < 5; i++)
	{
		buf[i] = ((float)adc_values[i] - ZERO_CURRENT_COUNTS) / SENSITIVITY_COUNTS; 
	}
}
