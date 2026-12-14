#ifndef SERVO_H_
#define SERVO_H_

#include <stdint.h>
#include "stm32f3xx_hal.h"

typedef enum
{
	SERVO_OK,
	SERVO_CURRENT_LIM,
	SERVO_RX_ERR
} ServoStatus_t;

typedef struct {
	// Can be set
	float target_deg;
	uint16_t period_ms;		// time to execute the movement, 0 to 65535 in 10*ms so 0 to 6 seconds.
	float current_lim_mA;	// current limit in mA
	
	// Internal
	uint16_t pwm;
	uint16_t pwm_target;
	int16_t pwm_increment;

	// Status
	float current_mA;
	ServoStatus_t status;

	// For update
	TIM_HandleTypeDef* timer;
	uint32_t timer_channel;
} Servo_t;

void servo_init(void);
void servo_updateParams(Servo_t* servo);
void servo_handleCommandDEG(uint8_t *ptr_data);
void servo_handleCommandPER(uint8_t *ptr_data);
void servo_handleCommandLIM(uint8_t *ptr_data);
void servo_handleCommandSTP(void);

#endif /* SERVO_H_ */
