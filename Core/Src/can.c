/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    can.c
  * @brief   This file provides code for the configuration
  *          of the CAN instances.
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
  
#include "common.h"
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "can.h"

/* USER CODE BEGIN 0 */
CAN_TxHeaderTypeDef     TxHeader;

#define MAIN_ID        0x12FF3401//0x00000000///0x12FF3401
//#define MAIN_ID        0x33//0x00000000///0x12FF3401

#define	L_BYTE(w)       	((uint8_t)((uint16_t)(w) & 0xFF))
#define	H_BYTE(w)       	((uint8_t)(((uint16_t)(w) >> 8) & 0xFF))

#define	WORD(H,L)           (uint16_t)((uint16_t)((H<<8) & 0xFF00) | (uint16_t)(L & 0xFF))
#define	LONG(B3, B2, B1, B0)(uint32_t)((uint16_t)WORD(B3, B2)<<16) | (uint16_t)(WORD(B1, B0))

#define	BYTE0(w)        	((uint8_t)((long)(w) & 0xFF))
#define	BYTE1(w)        	((uint8_t)(((long)(w) >> 8) & 0xFF))	
#define	BYTE2(w)        	((uint8_t)(((long)(w) >> 16) & 0xFF))
#define	BYTE3(w)        	((uint8_t)(((long)(w) >> 24) & 0xFF))


/* USER CODE END 0 */

CAN_HandleTypeDef hcan1;

/* CAN1 init function */
void MX_CAN1_Init(void)
{

  /* USER CODE BEGIN CAN1_Init 0 */
  CAN_FilterTypeDef 	  sFilterConfig;
  uint32_t ext_id = MAIN_ID;

  /* USER CODE END CAN1_Init 0 */

  /* USER CODE BEGIN CAN1_Init 1 */

  /* USER CODE END CAN1_Init 1 */
  hcan1.Instance = CAN1;
  hcan1.Init.Prescaler = 16;
  hcan1.Init.Mode = CAN_MODE_NORMAL;
  hcan1.Init.SyncJumpWidth = CAN_SJW_1TQ;
  hcan1.Init.TimeSeg1 = CAN_BS1_2TQ;
  hcan1.Init.TimeSeg2 = CAN_BS2_1TQ;
  hcan1.Init.TimeTriggeredMode = DISABLE;
  hcan1.Init.AutoBusOff = DISABLE;
  hcan1.Init.AutoWakeUp = DISABLE;
  hcan1.Init.AutoRetransmission = DISABLE;
  hcan1.Init.ReceiveFifoLocked = DISABLE;
  hcan1.Init.TransmitFifoPriority = DISABLE;
  if (HAL_CAN_Init(&hcan1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN CAN1_Init 2 */
   sFilterConfig.FilterBank = 0;
   sFilterConfig.FilterMode = CAN_FILTERMODE_IDMASK;
   sFilterConfig.FilterScale = CAN_FILTERSCALE_32BIT;
   sFilterConfig.FilterIdHigh = ((ext_id<<3) >>16 &0xffff );
   sFilterConfig.FilterIdLow = (uint16_t) (ext_id<<3) | CAN_ID_EXT;
   sFilterConfig.FilterMaskIdHigh = 0x0000;
   sFilterConfig.FilterMaskIdLow = 0x0000;
   sFilterConfig.FilterFIFOAssignment = 0;
   sFilterConfig.FilterActivation = ENABLE;
   sFilterConfig.SlaveStartFilterBank = 0;
   
   if (HAL_CAN_ConfigFilter(&hcan1, &sFilterConfig) != HAL_OK)
   {
	   /* Filter configuration Error */
	   //Error_Handler();
	   //printf("error HAL_CAN_ConfigFilter \r\n");
   }

  
   HAL_CAN_Start(&hcan1);

   if (HAL_CAN_ActivateNotification(&hcan1, CAN_IT_RX_FIFO0_MSG_PENDING) != HAL_OK)
   {
	   /* Notification Error */
	   //Error_Handler();
	   //printf("error HAL_CAN_ActivateNotification\r\n");
   }

   TxHeader.StdId = 0x00;
   TxHeader.ExtId = MAIN_ID;
   TxHeader.RTR = CAN_RTR_DATA;
   TxHeader.IDE = CAN_ID_EXT;
   TxHeader.DLC = 8;
  /* USER CODE END CAN1_Init 2 */

}

void HAL_CAN_MspInit(CAN_HandleTypeDef* canHandle)
{

  GPIO_InitTypeDef GPIO_InitStruct = {0};
  if(canHandle->Instance==CAN1)
  {
  /* USER CODE BEGIN CAN1_MspInit 0 */

  /* USER CODE END CAN1_MspInit 0 */
    /* CAN1 clock enable */
    __HAL_RCC_CAN1_CLK_ENABLE();

    __HAL_RCC_GPIOB_CLK_ENABLE();
    /**CAN1 GPIO Configuration
    PB8     ------> CAN1_RX
    PB9     ------> CAN1_TX
    */
    GPIO_InitStruct.Pin = GPIO_PIN_8|GPIO_PIN_9;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF9_CAN1;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    /* CAN1 interrupt Init */
    HAL_NVIC_SetPriority(CAN1_RX0_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(CAN1_RX0_IRQn);
    HAL_NVIC_SetPriority(CAN1_RX1_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(CAN1_RX1_IRQn);
  /* USER CODE BEGIN CAN1_MspInit 1 */

  /* USER CODE END CAN1_MspInit 1 */
  }
}

void HAL_CAN_MspDeInit(CAN_HandleTypeDef* canHandle)
{

  if(canHandle->Instance==CAN1)
  {
  /* USER CODE BEGIN CAN1_MspDeInit 0 */

  /* USER CODE END CAN1_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_CAN1_CLK_DISABLE();

    /**CAN1 GPIO Configuration
    PB8     ------> CAN1_RX
    PB9     ------> CAN1_TX
    */
    HAL_GPIO_DeInit(GPIOB, GPIO_PIN_8|GPIO_PIN_9);

    /* CAN1 interrupt Deinit */
    HAL_NVIC_DisableIRQ(CAN1_RX0_IRQn);
    HAL_NVIC_DisableIRQ(CAN1_RX1_IRQn);
  /* USER CODE BEGIN CAN1_MspDeInit 1 */

  /* USER CODE END CAN1_MspDeInit 1 */
  }
}

/* USER CODE BEGIN 1 */
CAN_RxHeaderTypeDef     RxHeader;

uint8_t RxData[8] = {0,};
void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan)
{

	/* Get RX message */
	if (HAL_CAN_GetRxMessage(hcan, CAN_RX_FIFO0, &RxHeader, (uint8_t*)RxData) != HAL_OK)
	{
		/* Reception Error */
	}
	if(m_bms.fault == 0)
	{
		if(RxData[0] == 0x01)
		{
			if(m_bms.relayStatus == 0) m_bms.relayStartTrig = 1;
			Relay_On();
		}
		else
		{
			Relay_Off();
		}
	}

}


uint32_t             	TxMailbox;

void CAN_Transport2()
{
	char Data[8];
	
	Data[0] = 0x06;
	Data[1] = 0x20;
	Data[2] = BMS_ErrBuff[0];
	Data[3] = BMS_ErrBuff[1];
	Data[4] = BMS_ErrBuff[2];
	Data[5] = 0;
	Data[6] = 0;
	Data[7] = 0;
        
	if (HAL_CAN_AddTxMessage(&hcan1, &TxHeader,(uint8_t*)Data , &TxMailbox) != HAL_OK)
	{
		/* Transmition Error */
		//printf("CAN tx error\r\n");
	}
}

void CAN_Transport(uint16_t inst, int32_t value, uint16_t msg)
{
	char Data[8];
	
	Data[0] = H_BYTE(inst);
	Data[1] = L_BYTE(inst);
	Data[2] = BYTE3(value);
	Data[3] = BYTE2(value);
	Data[4] = BYTE1(value);
	Data[5] = BYTE0(value);
	Data[6] = H_BYTE(msg);
	Data[7] = L_BYTE(msg);
        
	if (HAL_CAN_AddTxMessage(&hcan1, &TxHeader,(uint8_t*)Data , &TxMailbox) != HAL_OK)
	{
		/* Transmition Error */
		//printf("CAN tx error\r\n");
	}
}

void CAN_Transport_Msg(uint8_t* data)
{
	
	if (HAL_CAN_AddTxMessage(&hcan1, &TxHeader,(uint8_t*)data , &TxMailbox) != HAL_OK)
	{
		/* Transmition Error */
		//printf("CAN tx error\r\n");
	}
}

uint8_t relayStatus = 0;
void CAN_TX_BMS_Summary()//0x201
{
	uint8_t data[8] = {0,};
	if(HAL_GPIO_ReadPin(RELAY_GPIO_Port, RELAY_Pin)==0) relayStatus = 1;	
	else relayStatus = 0;
		
	
	TxHeader.ExtId = (m_bms.canDivceId<<24) | (m_bms.canDivceId<<12)|BMS_SUMMARY;
	data[0] = ((int)(m_bms.soc*10) >>8)&0xff;
	data[1] = (int)(m_bms.soc*10)&0xff;
	data[2] = 0x00; //ì¶©ë°©? „ ?šŸ?ˆ˜
	data[3] = 0x00; //ì¶©ë°©? „ ?šŸ?ˆ˜
	data[4] = m_bms.fault<<1;
	data[5] = relayStatus;
	data[6] = 0x00;
	data[7] = 0x00;
	
	CAN_Transport_Msg(data);

}
void CAN_TX_BMS_Value()//0x203
{
	uint8_t data[8] = {0,};

	TxHeader.ExtId = (m_bms.canDivceId<<24) | (m_bms.canDivceId<<12)|BMS_VALUE;
	data[0] = ((int)(m_bms.TotalVolt * 10)>>8)&0xff;
	data[1] = (int)(m_bms.TotalVolt * 10)&0xff;

	if(m_bms.chargeCurrnt >= CURRNT_MIN) data[2] = ((int)(m_bms.chargeCurrnt * 10)>>8)&0xff;
	else data[2] = 0x00;

	if(m_bms.chargeCurrnt >= CURRNT_MIN) data[3] = (int)(m_bms.chargeCurrnt * 10)&0xff;
	else data[3] = 0x00;

	if(m_bms.dischargeCurrnt >= CURRNT_MIN) data[4] = ((int)(m_bms.dischargeCurrnt * 10)>>8)&0xff;
	else data[4] = 0x00;

	if(m_bms.dischargeCurrnt >= CURRNT_MIN) data[5] = (int)(m_bms.dischargeCurrnt * 10)&0xff;
	else data[5] = 0x00;

	

	data[6] = 0x00;
	data[7] = 0x00;
	
	CAN_Transport_Msg(data);

}
void CAN_TX_BMS_Voltage()//0x205
{
	uint8_t data[8] = {0,};
	
	TxHeader.ExtId = (m_bms.canDivceId<<24) | (m_bms.canDivceId<<12)|BMS_VOLTAGE;
	
	data[0] = (uint8_t)(m_bms.voltCellMax * 10)&0xff;
	data[1] = (uint8_t)(m_bms.voltCellMin * 10)&0xff;
	data[2] = (uint8_t)(m_bms.voltCellAve * 10)&0xff;
	data[3] = 0x00;
	data[4] = 0x00;
	data[5] = 0x00;
	data[6] = 0x00;
	data[7] = 0x00;
	CAN_Transport_Msg(data);

}
void CAN_TX_BMS_Temperature()//0x207
{
	uint8_t data[8] = {0,};
	
	TxHeader.ExtId = (m_bms.canDivceId<<24) | (m_bms.canDivceId<<12)|BMS_TEMPERATURE;
	data[0] = (int)m_bms.tempMax;
	data[1] = (int)m_bms.tempMin;
	data[2] = (int)m_bms.tempAve; 
	data[3] = 0x00; 
	data[4] = 0x00;
	data[5] = 0x00;
	data[6] = 0x00;
	data[7] = 0x00;
	CAN_Transport_Msg(data);

}


void CAN_TX_BMS_Err()//0x211
{
	uint8_t data[8] = {0,};
	
	TxHeader.ExtId = (m_bms.canDivceId<<24) | (m_bms.canDivceId<<12)|BMS_WARNING;
	data[0] = BMS_ErrBuff[0];
	data[1] = BMS_ErrBuff[1];
	data[2] = BMS_ErrBuff[2];
	data[3] = 0x00;
	data[4] = BMS_ErrBuff[4];
	data[5] = BMS_ErrBuff[5];
	data[6] = 0x00;
	data[7] = 0x00;
	CAN_Transport_Msg(data);

}
























/* USER CODE END 1 */
