/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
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
#include "stm32f1xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define GreenLed_Pin GPIO_PIN_13
#define GreenLed_GPIO_Port GPIOC
#define NoiseSource_Pin GPIO_PIN_0
#define NoiseSource_GPIO_Port GPIOA
#define Button5_Pin GPIO_PIN_12
#define Button5_GPIO_Port GPIOB
#define Button6_Pin GPIO_PIN_13
#define Button6_GPIO_Port GPIOB
#define Button7_Pin GPIO_PIN_14
#define Button7_GPIO_Port GPIOB
#define Button8_Pin GPIO_PIN_15
#define Button8_GPIO_Port GPIOB
#define LargeBuzzer_Pin GPIO_PIN_8
#define LargeBuzzer_GPIO_Port GPIOA
#define SmallBuzzer_Pin GPIO_PIN_9
#define SmallBuzzer_GPIO_Port GPIOA
#define Button1_Pin GPIO_PIN_10
#define Button1_GPIO_Port GPIOA
#define Button2_Pin GPIO_PIN_11
#define Button2_GPIO_Port GPIOA
#define Button3_Pin GPIO_PIN_12
#define Button3_GPIO_Port GPIOA
#define Button4_Pin GPIO_PIN_15
#define Button4_GPIO_Port GPIOA
#define LedsControl_Pin GPIO_PIN_8
#define LedsControl_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
