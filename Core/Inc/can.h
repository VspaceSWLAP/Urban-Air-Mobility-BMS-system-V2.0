/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    can.h
  * @brief   This file contains all the function prototypes for
  *          the can.c file
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2023 STMicroelectronics.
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
#ifndef __CAN_H__
#define __CAN_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

extern CAN_HandleTypeDef hcan1;

/* USER CODE BEGIN Private defines */
typedef enum
{
	BMS_SUMMARY 		= 0x201,	
	BMS_VALUE			= 0x203,
	BMS_VOLTAGE 		= 0x205,
	BMS_TEMPERATURE 	= 0x207,
	BMS_POSITION		= 0x209,
	BMS_WARNING 		= 0x211,
	BMS_BALANCING		= 0x217,
	BMS_CURRENT 		= 0x219,
	BMS_MODULE_VOLT_0	= 0x220,
	BMS_MODULE_VOLT_1	,
	BMS_MODULE_VOLT_2	,
	BMS_MODULE_VOLT_3	,
	BMS_MODULE_VOLT_4	,
	BMS_MODULE_VOLT_5	,
	BMS_MODULE_VOLT_6	,
	BMS_MODULE_VOLT_7	,
	BMS_MODULE_VOLT_8	,
	BMS_MODULE_VOLT_9	,
	
	BMS_TEMP_0_7		= 0x290,
	BMS_TEMP_8_15		= 0x291,
	BMS_TEMP_16_23		= 0x292,
	BMS_TEMP_24_31		= 0x293,
	BMS_TEMP_32_39		= 0x294,
	BMS_TEMP_40_47		= 0x295A,

} CAN_MSG_E;
/* USER CODE END Private defines */

void MX_CAN1_Init(void);

/* USER CODE BEGIN Prototypes */
void CAN_Transport(uint16_t inst, int32_t value, uint16_t msg);
void CAN_Transport2();
void CAN_TX_BMS_Summary();//0x201
void CAN_TX_BMS_Value();//0x203
void CAN_TX_BMS_Voltage();//0x205
void CAN_TX_BMS_Temperature();//0x207
void CAN_TX_BMS_Position();//0x209
void CAN_TX_BMS_Err();//0x211

void CAN_TX_BMS_Balancing();//0x217
void CAN_TX_BMS_Current();//0x219
void CAN_TX_BMS_Module_Voltage(uint8_t add);
void CAN_TX_BMS_TEMP_0_7();
void CAN_TX_BMS_TEMP_8_15();
void CAN_TX_BMS_TEMP_16_23();
void CAN_TX_BMS_TEMP_24_31();
void CAN_TX_BMS_TEMP_32_39();
void CAN_TX_BMS_TEMP_40_47();


/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif

#endif /* __CAN_H__ */

