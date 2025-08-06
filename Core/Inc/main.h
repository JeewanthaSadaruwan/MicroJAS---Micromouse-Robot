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
#include "stm32f4xx_hal.h"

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

void HAL_TIM_MspPostInit(TIM_HandleTypeDef *htim);

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define DIP_1_Pin GPIO_PIN_13
#define DIP_1_GPIO_Port GPIOC
#define DIP_2_Pin GPIO_PIN_14
#define DIP_2_GPIO_Port GPIOC
#define DIP_3_Pin GPIO_PIN_15
#define DIP_3_GPIO_Port GPIOC
#define LED3_Pin GPIO_PIN_0
#define LED3_GPIO_Port GPIOC
#define LED4_Pin GPIO_PIN_1
#define LED4_GPIO_Port GPIOC
#define LED5_Pin GPIO_PIN_2
#define LED5_GPIO_Port GPIOC
#define LED6_Pin GPIO_PIN_3
#define LED6_GPIO_Port GPIOC
#define Right_Encoder_CHB_Pin GPIO_PIN_0
#define Right_Encoder_CHB_GPIO_Port GPIOA
#define Right_Encoder_CHA_Pin GPIO_PIN_1
#define Right_Encoder_CHA_GPIO_Port GPIOA
#define Left_Encoder_CHA_Pin GPIO_PIN_2
#define Left_Encoder_CHA_GPIO_Port GPIOA
#define Left_Encoder_CHB_Pin GPIO_PIN_3
#define Left_Encoder_CHB_GPIO_Port GPIOA
#define RF_Receiver_Pin GPIO_PIN_4
#define RF_Receiver_GPIO_Port GPIOA
#define R_Receiver_Pin GPIO_PIN_5
#define R_Receiver_GPIO_Port GPIOA
#define Buzzer_Pin GPIO_PIN_6
#define Buzzer_GPIO_Port GPIOA
#define L_Receiver_Pin GPIO_PIN_0
#define L_Receiver_GPIO_Port GPIOB
#define LF_Receiver_Pin GPIO_PIN_1
#define LF_Receiver_GPIO_Port GPIOB
#define LED7_Pin GPIO_PIN_10
#define LED7_GPIO_Port GPIOB
#define LED8_Pin GPIO_PIN_11
#define LED8_GPIO_Port GPIOB
#define BlueTooth_Enable_Pin GPIO_PIN_13
#define BlueTooth_Enable_GPIO_Port GPIOB
#define LED10_Pin GPIO_PIN_6
#define LED10_GPIO_Port GPIOC
#define L_Emitter_Pin GPIO_PIN_7
#define L_Emitter_GPIO_Port GPIOC
#define R_Emitter_Pin GPIO_PIN_8
#define R_Emitter_GPIO_Port GPIOC
#define Diagonal_Emitter_Pin GPIO_PIN_9
#define Diagonal_Emitter_GPIO_Port GPIOC
#define DIP_4_Pin GPIO_PIN_8
#define DIP_4_GPIO_Port GPIOA
#define LED1_Pin GPIO_PIN_11
#define LED1_GPIO_Port GPIOA
#define LED2_Pin GPIO_PIN_12
#define LED2_GPIO_Port GPIOA
#define LED11_Pin GPIO_PIN_12
#define LED11_GPIO_Port GPIOC
#define AIN1_Pin GPIO_PIN_4
#define AIN1_GPIO_Port GPIOB
#define AIN2_Pin GPIO_PIN_5
#define AIN2_GPIO_Port GPIOB
#define BIN1_Pin GPIO_PIN_6
#define BIN1_GPIO_Port GPIOB
#define BIN2_Pin GPIO_PIN_7
#define BIN2_GPIO_Port GPIOB
#define PWMA_Pin GPIO_PIN_8
#define PWMA_GPIO_Port GPIOB
#define PWMB_Pin GPIO_PIN_9
#define PWMB_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
