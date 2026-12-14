/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f3xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdbool.h>
/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */
extern uint8_t echo_buf[];
extern bool is_echo_requested;
extern uint16_t echo_size;
/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define LED_DEBUG6_Pin GPIO_PIN_13
#define LED_DEBUG6_GPIO_Port GPIOC
#define LED_DEBUG7_Pin GPIO_PIN_14
#define LED_DEBUG7_GPIO_Port GPIOC
#define LED_DEBUG8_Pin GPIO_PIN_15
#define LED_DEBUG8_GPIO_Port GPIOC
#define LED_DEBUG1_Pin GPIO_PIN_8
#define LED_DEBUG1_GPIO_Port GPIOC
#define LED_DEBUG2_Pin GPIO_PIN_9
#define LED_DEBUG2_GPIO_Port GPIOC
#define LED_DEBUG3_Pin GPIO_PIN_10
#define LED_DEBUG3_GPIO_Port GPIOC
#define LED_DEBUG4_Pin GPIO_PIN_11
#define LED_DEBUG4_GPIO_Port GPIOC
#define LED_DEBUG5_Pin GPIO_PIN_12
#define LED_DEBUG5_GPIO_Port GPIOC

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
