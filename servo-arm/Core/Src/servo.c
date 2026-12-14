#include <acs712.h>
#include "servo.h"
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include "tim.h"

#define MIN(a, b)						((a) < (b) ? (a) : (b))
#define MAX(a, b)						((a) > (b) ? (a) : (b))
#define CLIP(val, min_val, max_val)	MAX(MIN(val, max_val), min_val)

#define TICKS_PER_S 6000000ULL	/*72 MHz clock and 11 PSC = 72_000_000 / (11 + 1)*/
#define MIN_TICKS				((uint32_t)((1ULL * TICKS_PER_S) / 1000ULL))    /* 1 ms = 6000 ticks */
#define MAX_TICKS				((uint32_t)((25ULL * TICKS_PER_S) / 10000ULL))  /* 2.5 ms = 15000 ticks */
#define TARGET_DEG_MIN	0.0f
#define TARGET_DEG_MAX	270.0f

#define ANGLE_TO_TICKS(angle) \
    ((uint32_t)((float)MIN_TICKS + \
    (((angle) - TARGET_DEG_MIN) / (TARGET_DEG_MAX - TARGET_DEG_MIN)) * \
    (float)(MAX_TICKS - MIN_TICKS)))


Servo_t servo1;
Servo_t servo2;
Servo_t servo3;
Servo_t servo4;
Servo_t servo5;

static void _servo_struct_init(Servo_t *servo, TIM_HandleTypeDef *timer, uint32_t timer_channel)
{
	memset(servo, 0, sizeof(*servo));

	servo->period_ms = 1000;
	servo->current_lim_mA = 1000;
	servo->timer = timer;
	servo->timer_channel = timer_channel;
}

void servo_init(void)
{
	// TODO: servos generally do not behave ideally and need calibration (require different pulses for the same degree)
	_servo_struct_init(&servo1, &htim1, TIM_CHANNEL_1);
	_servo_struct_init(&servo2, &htim1, TIM_CHANNEL_2);
	_servo_struct_init(&servo3, &htim1, TIM_CHANNEL_3);
	_servo_struct_init(&servo4, &htim8, TIM_CHANNEL_1);
	_servo_struct_init(&servo5, &htim8, TIM_CHANNEL_2);

	HAL_TIM_PWM_Start(servo1.timer, servo1.timer_channel);
	HAL_TIM_PWM_Start(servo2.timer, servo2.timer_channel);
	HAL_TIM_PWM_Start(servo3.timer, servo3.timer_channel);
	HAL_TIM_PWM_Start(servo4.timer, servo4.timer_channel);
	HAL_TIM_PWM_Start(servo5.timer, servo5.timer_channel);

	// Servo update loop timer
	HAL_TIM_Base_Start_IT(&htim2);
}

void servo_updateParams(Servo_t* servo)
{
	// Refresh period in ms at 100Hz update loop
	const int16_t time_const = 10;

	servo->pwm_target = ANGLE_TO_TICKS(servo->target_deg);

	// Find difference and divide by ms / 10, set as increment
	// Rest is implemented in timer interrupt (every 10 ms)
	if(servo->pwm != servo->pwm_target)
	{
		int16_t diff = servo->pwm_target - servo->pwm;
		// TODO: small changes with long periods can be rounded to 0 increment
		servo->pwm_increment = (diff * time_const) / (int16_t)servo->period_ms;
	}
}

static void _servo_updateLoop(Servo_t* servo, float current_mA)
{
	//	TODO: display this properly, make it work both ways?
	// Does not flatline the PWM??????

//	servo->current_mA = current_mA;
//	if(current_mA > servo->current_lim_mA)
//	{
//		servo->status = SERVO_CURRENT_LIM;
//		servo->pwm_target = 0;
//		servo->pwm = 0;
//		servo->pwm_increment = 0;
//		__HAL_TIM_SET_COMPARE(servo->timer, servo->timer_channel, 0);
//	}

	if(servo->pwm != servo->pwm_target)
	{
		servo->pwm += servo->pwm_increment;

		bool reached = (servo->pwm_increment > 0) ? (servo->pwm >= servo->pwm_target) : (servo->pwm <= servo->pwm_target);
		if(reached)
		{
			servo->pwm = servo->pwm_target;
			servo->pwm_increment = 0;
		}

		__HAL_TIM_SET_COMPARE(servo->timer, servo->timer_channel, servo->pwm);
	}
}

// "deg1:deg2:deg3:deg4:deg5\r\n"
void servo_handleCommandDEG(uint8_t *ptr_data)
{
	float target_deg[5];

	char *token = strtok((char *)ptr_data, ":\r\n");
	for (int i = 0; i < 5; i++)
	{
		if (token == NULL) return;
		target_deg[i] = atof(token);
		token = strtok(NULL, ":\r\n");
	}

	servo1.target_deg = CLIP(target_deg[0], TARGET_DEG_MIN, TARGET_DEG_MAX);
	servo2.target_deg = CLIP(target_deg[1], TARGET_DEG_MIN, TARGET_DEG_MAX);
	servo3.target_deg = CLIP(target_deg[2], TARGET_DEG_MIN, TARGET_DEG_MAX);
	servo4.target_deg = CLIP(target_deg[3], TARGET_DEG_MIN, TARGET_DEG_MAX);
	servo5.target_deg = CLIP(target_deg[4], TARGET_DEG_MIN, TARGET_DEG_MAX);

	servo_updateParams(&servo1);
	servo_updateParams(&servo2);
	servo_updateParams(&servo3);
	servo_updateParams(&servo4);
	servo_updateParams(&servo5);
}

// "period1:period2:period3:period4:period5\r\n"
void servo_handleCommandPER(uint8_t *ptr_data)
{
	uint16_t period_ms[5];

	char *token = strtok((char *)ptr_data, ":\r\n");
	for (int i = 0; i < 5; i++)
	{
		if (token == NULL) return;
		period_ms[i] = (uint16_t)strtoul(token, NULL, 10);
		token = strtok(NULL, ":\r\n");
	}

	servo1.period_ms = MAX(period_ms[0], 10);
	servo2.period_ms = MAX(period_ms[1], 10);
	servo3.period_ms = MAX(period_ms[2], 10);
	servo4.period_ms = MAX(period_ms[3], 10);
	servo5.period_ms = MAX(period_ms[4], 10);

	servo_updateParams(&servo1);
	servo_updateParams(&servo2);
	servo_updateParams(&servo3);
	servo_updateParams(&servo4);
	servo_updateParams(&servo5);
}

// "lim1:lim2:lim3:lim4:lim5\n"
void servo_handleCommandLIM(uint8_t *ptr_data)
{
	float current_lim_mA[5];

	char *token = strtok((char *)ptr_data, ":\r\n");
	for (int i = 0; i < 5; i++)
	{
		if (token == NULL) return;
		current_lim_mA[i] = atof(token);
		token = strtok(NULL, ":\r\n");
	}

	servo1.current_lim_mA = current_lim_mA[0];
	servo2.current_lim_mA = current_lim_mA[1];
	servo3.current_lim_mA = current_lim_mA[2];
	servo4.current_lim_mA = current_lim_mA[3];
	servo5.current_lim_mA = current_lim_mA[4];
}

void servo_handleCommandSTP(void)
{
	servo1.pwm_target = servo1.pwm;
	servo1.pwm_increment = 0;

	servo2.pwm_target = servo2.pwm;
	servo2.pwm_increment = 0;

	servo3.pwm_target = servo3.pwm;
	servo3.pwm_increment = 0;

	servo4.pwm_target = servo4.pwm;
	servo4.pwm_increment = 0;

	servo5.pwm_target = servo5.pwm;
	servo5.pwm_increment = 0;
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef* htim)
{
	if(htim == &htim2)
	{
		float currents[5];
		acs712_getCurrents(currents);

		_servo_updateLoop(&servo1, currents[0]);
		_servo_updateLoop(&servo2, currents[1]);
		_servo_updateLoop(&servo3, currents[2]);
		_servo_updateLoop(&servo4, currents[3]);
		_servo_updateLoop(&servo5, currents[4]);
	}
}
