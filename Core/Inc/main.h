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
#include "stm32l4xx_hal.h"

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
#define B1_Pin GPIO_PIN_13
#define B1_GPIO_Port GPIOC
#define BAT_STAT_Pin GPIO_PIN_2
#define BAT_STAT_GPIO_Port GPIOC
#define ENKODER3_1_Pin GPIO_PIN_0
#define ENKODER3_1_GPIO_Port GPIOA
#define ENKODER3_2_Pin GPIO_PIN_1
#define ENKODER3_2_GPIO_Port GPIOA
#define USART_TX_Pin GPIO_PIN_2
#define USART_TX_GPIO_Port GPIOA
#define USART_RX_Pin GPIO_PIN_3
#define USART_RX_GPIO_Port GPIOA
#define LD2_Pin GPIO_PIN_5
#define LD2_GPIO_Port GPIOA
#define M2_DIR_Pin GPIO_PIN_6
#define M2_DIR_GPIO_Port GPIOA
#define ENKODER1_1_Pin GPIO_PIN_7
#define ENKODER1_1_GPIO_Port GPIOA
#define TOF1_RESET_Pin GPIO_PIN_4
#define TOF1_RESET_GPIO_Port GPIOC
#define TOF2_RESET_Pin GPIO_PIN_5
#define TOF2_RESET_GPIO_Port GPIOC
#define M3_PWM_Pin GPIO_PIN_14
#define M3_PWM_GPIO_Port GPIOB
#define M4_PWM_Pin GPIO_PIN_15
#define M4_PWM_GPIO_Port GPIOB
#define HCSR_ECHO_Pin GPIO_PIN_6
#define HCSR_ECHO_GPIO_Port GPIOC
#define HCSR_TRIG_Pin GPIO_PIN_8
#define HCSR_TRIG_GPIO_Port GPIOC
#define M4_DIR_Pin GPIO_PIN_8
#define M4_DIR_GPIO_Port GPIOA
#define M3_DIR_Pin GPIO_PIN_9
#define M3_DIR_GPIO_Port GPIOA
#define M1_PWM_Pin GPIO_PIN_10
#define M1_PWM_GPIO_Port GPIOA
#define M2_PWM_Pin GPIO_PIN_11
#define M2_PWM_GPIO_Port GPIOA
#define TMS_Pin GPIO_PIN_13
#define TMS_GPIO_Port GPIOA
#define TCK_Pin GPIO_PIN_14
#define TCK_GPIO_Port GPIOA
#define ENKODER4_2_Pin GPIO_PIN_15
#define ENKODER4_2_GPIO_Port GPIOA
#define ENKODER4_1_Pin GPIO_PIN_3
#define ENKODER4_1_GPIO_Port GPIOB
#define ENKODER1_2_Pin GPIO_PIN_4
#define ENKODER1_2_GPIO_Port GPIOB
#define M1_DIR_Pin GPIO_PIN_5
#define M1_DIR_GPIO_Port GPIOB
#define ENKODER2_1_Pin GPIO_PIN_6
#define ENKODER2_1_GPIO_Port GPIOB
#define ENKODER2_2_Pin GPIO_PIN_7
#define ENKODER2_2_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
