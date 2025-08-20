/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2022 STMicroelectronics.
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
#include "stm32g0xx_hal.h"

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
#define RX_Pin GPIO_PIN_11
#define RX_GPIO_Port GPIOC
#define A4_Pin GPIO_PIN_12
#define A4_GPIO_Port GPIOC
#define A3_Pin GPIO_PIN_13
#define A3_GPIO_Port GPIOC
#define A2_Pin GPIO_PIN_14
#define A2_GPIO_Port GPIOC
#define A1_Pin GPIO_PIN_15
#define A1_GPIO_Port GPIOC
#define OSC_IN_Pin GPIO_PIN_0
#define OSC_IN_GPIO_Port GPIOF
#define TP2_Pin GPIO_PIN_1
#define TP2_GPIO_Port GPIOC
#define RST_Pin GPIO_PIN_3
#define RST_GPIO_Port GPIOC
#define A5_Pin GPIO_PIN_0
#define A5_GPIO_Port GPIOA
#define A6_Pin GPIO_PIN_1
#define A6_GPIO_Port GPIOA
#define A7_Pin GPIO_PIN_2
#define A7_GPIO_Port GPIOA
#define A17_Pin GPIO_PIN_3
#define A17_GPIO_Port GPIOA
#define DAC_L_Pin GPIO_PIN_4
#define DAC_L_GPIO_Port GPIOA
#define DAC_R_Pin GPIO_PIN_5
#define DAC_R_GPIO_Port GPIOA
#define A18_Pin GPIO_PIN_6
#define A18_GPIO_Port GPIOA
#define BY_Pin GPIO_PIN_7
#define BY_GPIO_Port GPIOA
#define BY_EXTI_IRQn EXTI4_15_IRQn
#define WP_Pin GPIO_PIN_4
#define WP_GPIO_Port GPIOC
#define WE_Pin GPIO_PIN_5
#define WE_GPIO_Port GPIOC
#define A20_Pin GPIO_PIN_0
#define A20_GPIO_Port GPIOB
#define A19_Pin GPIO_PIN_1
#define A19_GPIO_Port GPIOB
#define A8_Pin GPIO_PIN_2
#define A8_GPIO_Port GPIOB
#define A9_Pin GPIO_PIN_10
#define A9_GPIO_Port GPIOB
#define A10_Pin GPIO_PIN_11
#define A10_GPIO_Port GPIOB
#define A11_Pin GPIO_PIN_12
#define A11_GPIO_Port GPIOB
#define CTS_Pin GPIO_PIN_13
#define CTS_GPIO_Port GPIOB
#define RTS_Pin GPIO_PIN_14
#define RTS_GPIO_Port GPIOB
#define A12_Pin GPIO_PIN_15
#define A12_GPIO_Port GPIOB
#define A13_Pin GPIO_PIN_8
#define A13_GPIO_Port GPIOA
#define A14_Pin GPIO_PIN_9
#define A14_GPIO_Port GPIOA
#define A15_Pin GPIO_PIN_6
#define A15_GPIO_Port GPIOC
#define STLED_Pin GPIO_PIN_7
#define STLED_GPIO_Port GPIOC
#define VRES_OE_Pin GPIO_PIN_8
#define VRES_OE_GPIO_Port GPIOD
#define BUF_OE_Pin GPIO_PIN_9
#define BUF_OE_GPIO_Port GPIOD
#define A16_Pin GPIO_PIN_10
#define A16_GPIO_Port GPIOA
#define D15_Pin GPIO_PIN_11
#define D15_GPIO_Port GPIOA
#define D7_Pin GPIO_PIN_12
#define D7_GPIO_Port GPIOA
#define SWDIO_Pin GPIO_PIN_13
#define SWDIO_GPIO_Port GPIOA
#define SWCLK_Pin GPIO_PIN_14
#define SWCLK_GPIO_Port GPIOA
#define D14_Pin GPIO_PIN_15
#define D14_GPIO_Port GPIOA
#define D6_Pin GPIO_PIN_8
#define D6_GPIO_Port GPIOC
#define A0_Pin GPIO_PIN_9
#define A0_GPIO_Port GPIOC
#define CE_Pin GPIO_PIN_0
#define CE_GPIO_Port GPIOD
#define OE_Pin GPIO_PIN_1
#define OE_GPIO_Port GPIOD
#define D0_Pin GPIO_PIN_2
#define D0_GPIO_Port GPIOD
#define D8_Pin GPIO_PIN_3
#define D8_GPIO_Port GPIOD
#define D1_Pin GPIO_PIN_4
#define D1_GPIO_Port GPIOD
#define D9_Pin GPIO_PIN_5
#define D9_GPIO_Port GPIOD
#define D2_Pin GPIO_PIN_6
#define D2_GPIO_Port GPIOD
#define D10_Pin GPIO_PIN_3
#define D10_GPIO_Port GPIOB
#define D3_Pin GPIO_PIN_4
#define D3_GPIO_Port GPIOB
#define D11_Pin GPIO_PIN_5
#define D11_GPIO_Port GPIOB
#define D4_Pin GPIO_PIN_6
#define D4_GPIO_Port GPIOB
#define D12_Pin GPIO_PIN_7
#define D12_GPIO_Port GPIOB
#define D5_Pin GPIO_PIN_8
#define D5_GPIO_Port GPIOB
#define D13_Pin GPIO_PIN_9
#define D13_GPIO_Port GPIOB
#define TX_Pin GPIO_PIN_10
#define TX_GPIO_Port GPIOC

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
