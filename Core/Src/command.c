//command.c

#include "common.h"
#include "usart.h"
extern UART_HandleTypeDef huart2;
uint8_t Rx_data[1] = {0,};
uint8_t Tx_data[1] = {0,};

CMD_T m_cmd;
STEP_T m_step;
void BMS_CMD_Config();

void Cursor_move(int X, int Y)
{

	if(X == CURSOR_X_LEFT && m_cmd.x_cursor > 0) m_cmd.x_cursor --;
	else if(X == CURSOR_X_RIGHT) m_cmd.x_cursor ++;
	else if(0 <= X && X <= 30) m_cmd.x_cursor = X;
	else return;
	
	if(Y == CURSOR_Y_UP && m_cmd.y_cursor > 0) m_cmd.y_cursor --;
	else if(Y == CURSOR_Y_DOWN) m_cmd.y_cursor ++;
	else if(0 <= Y && Y <= 30) m_cmd.y_cursor = Y;
	else return;

	//sprintf(buff, "\033[%d;%dH",m_cmd.y_cursor+1,m_cmd.x_cursor+1);
	//HAL_UART_Transmit(&huart2, buff, strlen(buff),500);
	//HAL_Delay(100);
	
}

uint8_t Extraction_num(char *raw_buff,char *buff)
{
	int num = 0;
	int str_len = strlen(raw_buff);

	if(raw_buff[0]=='{' && raw_buff[str_len-1]=='}')
	{
		for(int i =1 ;i < str_len-1;i++)//{ } 안의 값들을 검사 
		{
			if((raw_buff[i]<'0' ||'9'<raw_buff[i]) && (raw_buff[i]!='-' )) // '0'~'9', '-' 가 아닌 다른값이 들어가면 RESET
			{
				return RESET;
			}
		}

		num = atoi(raw_buff+1);
		sprintf(buff,"%d",num);
		return SET;
	}
	else
	{
		return RESET;
	}
	
}


void Uart_Tx(uint8_t color, uint8_t *buff)
{
	char temp_str[60] = {0,};
	
	char white_str[20] = COLOR_WHITE_STR;
	char red_str[20] = COLOR_RED_STR;
	char green_str[20] = COLOR_GREEN_STR;
	char yellow_str[20] = COLOR_YELLOW_STR;
	char blue_str[20] = COLOR_BLUE_STR;

	switch(color)
	{
		case COLOR_WHITE:   memcpy(temp_str,white_str,20);	break;
		case COLOR_RED:		memcpy(temp_str,red_str,20);	break;
		case COLOR_GREEN:	memcpy(temp_str,green_str,20);	break;
		case COLOR_YELLOW:	memcpy(temp_str,yellow_str,20);	break;				
		case COLOR_BLUE:	memcpy(temp_str,blue_str,20);	break;
	}

	strcat(temp_str, buff); 
	
	HAL_UART_Transmit(&huart2, (uint8_t *)temp_str, strlen(temp_str),500);
	
	HAL_Delay(10);
}




void Uart_Tx_Printf(uint8_t color, uint8_t *buff, ...)
{
	va_list	ap;
	char  str[256] = {0,};

	va_start(ap, buff);
	vsprintf(str, buff, ap);
	
	char temp_str[50] = {0,};
	char white_str[20] = COLOR_WHITE_STR;
	char red_str[20] = COLOR_RED_STR;
	char green_str[20] = COLOR_GREEN_STR;
	char yellow_str[20] = COLOR_YELLOW_STR;
	char blue_str[20] = COLOR_BLUE_STR;

	switch(color)
	{
		case COLOR_WHITE:   memcpy(temp_str,white_str,20);	break;
		case COLOR_RED:		memcpy(temp_str,red_str,20);	break;
		case COLOR_GREEN:	memcpy(temp_str,green_str,20);	break;
		case COLOR_YELLOW:	memcpy(temp_str,yellow_str,20);	break;				
		case COLOR_BLUE:	memcpy(temp_str,blue_str,20);	break;
	}

	strcat(temp_str, str); 
	
	HAL_UART_Transmit(&huart2, (uint8_t *)temp_str, strlen(temp_str),500);
	
	HAL_Delay(10);
	va_end(ap);
}

void Uart_CrLf()
{
	HAL_UART_Transmit(&huart2, "\r\n", 3,500);
}
void CMD_Iint()
{
	HAL_UART_Receive_IT(&huart2, Rx_data, 1);
	m_cmd.CLEAR_flag = 1; 
	m_cmd.polling = 1;

	m_step.master = MASTER_STEP;
	m_step.manu = STEP1;
	m_step.setting = STEP1;
	m_step.overchargeprotection = STEP1;
	m_step.overdischargeprotection = STEP1;
	m_step.overcurrentprotection = STEP1;
	m_step.temperature = STEP1;
	m_step.voltagedifferent = STEP1;
	m_step.autostart = STEP1;
	m_step.setpercentage = STEP1;
	m_step.debug = STEP1;

}

void CMD_Step_Init()
{
	m_step.master = MASTER_STEP;
	m_step.manu = STEP1;
	m_step.setting = STEP1;
	m_step.overchargeprotection = STEP1;
	m_step.overdischargeprotection = STEP1;
	m_step.overcurrentprotection = STEP1;
	m_step.temperature = STEP1;
	m_step.voltagedifferent = STEP1;
	m_step.autostart = STEP1;
	m_step.setpercentage = STEP1;
	m_step.debug = STEP1;
}
void CMD_config()
{
	if(m_cmd.TX_flag)
	{
		m_cmd.TX_flag = RESET;
		//Uart_Tx(Tx_data,COLOR_WHITE);
		HAL_UART_Transmit(&huart2, Tx_data, 1,500);
	}
	
	if(m_cmd.CR_flag)
	{
		m_cmd.CR_flag = RESET;
		m_cmd.polling = 0;
		Cursor_move(0 , CURSOR_Y_DOWN);
		HAL_UART_Transmit(&huart2, "\r\n", 3,500);
		BMS_CMD_Config();

		Cursor_move(0 , CURSOR_Y_DOWN);
		HAL_UART_Transmit(&huart2,"\r\n", 3,500);
		HAL_Delay(100);
		Uart_Tx(COLOR_WHITE, "$ ");
		memset(m_cmd.buff,0,30);
		m_cmd.cnt = 0;	
	}

	if(m_cmd.DELETE_flag)
	{
		m_cmd.DELETE_flag = RESET;
		CMD_DELET_config();
	}

	if(m_cmd.CLEAR_flag)
	{
		m_cmd.CLEAR_flag = RESET;
		m_cmd.polling =1;
		CMD_CLEAR_config();
		CMD_Step_Init();
	}

	if(m_cmd.polling)
	{
		Polling_Config();
		
	}
}

void CMD_CR_config()
{
		char num_str[20] = {0,};
		
		Cursor_move(0 , CURSOR_Y_DOWN);

		if(strcmp(m_cmd.buff,"help")==0)
		{
			Uart_Tx(COLOR_GREEN, "Cmd_name     ");	Uart_Tx(COLOR_RED, "Explanation\r\n");
			Uart_Tx(COLOR_BLUE, "1)help       ");  Uart_Tx(COLOR_WHITE, "Prints descriptions of all commands.	\r\n");
			Uart_Tx(COLOR_BLUE, "2)hello      ");  Uart_Tx(COLOR_WHITE, "Prints Hello, World \r\n");		
			Uart_Tx(COLOR_BLUE, "3)test{n}    ");  Uart_Tx(COLOR_WHITE, "If N is an integer, print N. \r\n\r\n");

			Uart_Tx(COLOR_GREEN, "Key_button   ");	Uart_Tx(COLOR_RED, "Explanation\r\n");
			Uart_Tx(COLOR_BLUE, "1)ENTER      ");    Uart_Tx(COLOR_WHITE, "Enter the command.	\r\n");
			Uart_Tx(COLOR_BLUE, "2)BACK_SPACE ");    Uart_Tx(COLOR_WHITE, "Remove one letter \r\n");		
			Uart_Tx(COLOR_BLUE, "3)DLE        ");    Uart_Tx(COLOR_WHITE, "Clear the entire screen. \r\n");
			
			m_cmd.y_cursor += 9; // \r\n가  총 9번 들어갔으므로
		}
		else if(strcmp(m_cmd.buff,"hello")==0)
		{			
			Uart_Tx(COLOR_BLUE, "Hello, World");
		}
		else if(strncmp(m_cmd.buff,"test",4)==0)
		{
			if(Extraction_num(m_cmd.buff +4,num_str))
			{
				Uart_Tx(COLOR_YELLOW, num_str);
			}
			//else Uart_Tx("test wrong value",COLOR_RED);	
		}
		else
		{
			Uart_Tx(COLOR_RED, "command not found");
		}	
		
		Cursor_move(0 , CURSOR_Y_DOWN);
		
		Uart_Tx(COLOR_WHITE, "$ ");
		
		memset(m_cmd.buff,0,30);
		m_cmd.cnt = 0;
}

void CMD_DELET_config()
{
	m_cmd.x_cursor--;
	Uart_Tx(COLOR_WHITE, DELET_LETTER);
}

void CMD_CLEAR_config()
{
	Uart_Tx(COLOR_WHITE, CLEAR_SCR);
	memset(m_cmd.buff,0,30);
	m_cmd.cnt = 0;
	
	Cursor_move(0 ,0);
	Uart_Tx(COLOR_WHITE, "$ ");
}





uint8_t Master_Cmd_Config(uint8_t mystep)
{
	
	switch(m_step.manu)
	{
		case STEP1 :
			if(strcmp(m_cmd.buff,"cmd")==0 || m_cmd.flag == SET)
			{
				Uart_Tx(COLOR_GREEN, "0. Setting   \r\n");
				Uart_Tx(COLOR_GREEN, "1. OverChargeProtection   \r\n");
				Uart_Tx(COLOR_GREEN, "2. OverDisChargeProtection   \r\n");
				Uart_Tx(COLOR_GREEN, "3. OverCurrentProtection   \r\n");
				Uart_Tx(COLOR_GREEN, "4. Temperature   \r\n");
				Uart_Tx(COLOR_GREEN, "5. voltageDifferent   \r\n");
				Uart_Tx(COLOR_GREEN, "6. AutoStart   \r\n");
				Uart_Tx(COLOR_GREEN, "7. SetPercentage   \r\n");
				Uart_Tx(COLOR_GREEN, "8. Debug\r\n");
				m_cmd.y_cursor +=5;
				m_cmd.flag = SET;
				m_step.manu = STEP2;
			}
		break;

		case STEP2 :
			m_step.manu = STEP1;
			switch(m_cmd.buff[0])
			{
				case '0': 				
					m_cmd.CR_flag = SET;
					return SETTING_STEP;	    
				break;
				
				case '1': 				
					m_cmd.CR_flag = SET;
					return OVERCHARGEPROTECTION_STEP;	    
				break;
				case '2': 
					m_cmd.CR_flag = SET;
					return OVERDISCHARGEPROTECTION_STEP;  
				break;
				case '3': 
					m_cmd.CR_flag = SET;
					return OVERCURRENTPROTECTION_STEP;	
				break;
				case '4': 
					m_cmd.CR_flag = SET;
					return TEMPERATURE_STEP;	            
				break;
				
				case '5': 
					m_cmd.CR_flag = SET;
					return VOLTAGEDIFFERENT_STEP;	            
				break;

				case '6': 
					m_cmd.CR_flag = SET;
					return AUTOSTART_STEP;	            
				break;
				
				case '7': 
					m_cmd.CR_flag = SET;
					return SETPERCENTAGE_STEP;	            
				break;

				case '8': 
					m_cmd.CR_flag = SET;
					return DEBUG_STEP;	            
				break;
			}
		break;

	}


	
	return mystep;	
}


void Polling_Config()
{
	static uint32_t timeStemp = 0;
	float totalV = 0;
	float minV = 1000.0, maxV = 0;
	int minVPos = 0,maxVPos = 0;
	float bordVSum = 0, bordVSumMin = 1000.0, bordVSumMax = 0;
	int bordMinPos = 0, bordMaxPos = 0;
	static uint32_t cnt = 0;

	uint8_t hour = 0; 
	uint8_t min = 0; 
	uint8_t sec = 0; 
	uint8_t overVBuff[150] = {0,};
	uint8_t overCnt = 0;
	uint8_t underVBuff[150] = {0,};
	uint8_t underCnt = 0;
	
    hour = HAL_GetTick()/(60*60*1000);
	min = (HAL_GetTick()/(60*1000))%60;
	sec = (HAL_GetTick()%(60*1000))/1000;

	
	if(HAL_GetTick() - timeStemp>2000)
	{
		Uart_Tx(COLOR_YELLOW, "=========================");
		Uart_Tx_Printf(COLOR_YELLOW,"Count :  %d, %d Hour/ %d Min/ %d Sec",cnt, hour, min, sec);
		Uart_Tx(COLOR_YELLOW, "========================= \r\n");
		Uart_Tx_Printf(COLOR_YELLOW,"CAN_ID = %u \r\n",m_bms.canDivceId);
		Uart_Tx_Printf(COLOR_YELLOW,"SUB  = %d EA \r\n", TOTAL_IC);
		
		
		if(m_bms.voltDsp)
		{
			Uart_Tx(COLOR_YELLOW, "cell : \r\n");		
		}
		for(int i =0 ;i < TOTAL_IC;i++)
		{
			for(int j =0 ;j < m_bms.cellNem;j++)
			{
				if(m_bms.voltDsp)
				{
					Uart_Tx_Printf(COLOR_YELLOW,"%.2f ",cell_codes[i][j]);
				}
				totalV += cell_codes[i][j]; 
				bordVSum += cell_codes[i][j]; 
				if(cell_codes[i][j] > maxV)
				{		
					maxV = cell_codes[i][j];
					maxVPos = i*m_bms.cellNem +j +1;
				}
		
				if(cell_codes[i][j] < minV && cell_codes[i][j] != 0)
				{		
					minV = cell_codes[i][j];
					minVPos = i*m_bms.cellNem +j +1;
				}		
				if(m_bms.OCV.flagBuff[i][j]==1)
				{
					overVBuff[overCnt++] = i*m_bms.cellNem + j;
				}
				if(m_bms.ODCV.flagBuff[i][j]==1)
				{
					underVBuff[underCnt++] = i*m_bms.cellNem + j;
				}

			}
			Uart_CrLf();
			
			if(bordVSum >bordVSumMax)	
			{
				bordVSumMax = bordVSum;
				bordMaxPos = i;
			}
			if(bordVSum <bordVSumMin && bordVSum !=0)	
			{
				bordVSumMin = bordVSum;
				bordMinPos = i;
			}
			bordVSum = 0;
		}
	
		m_bms.TotalVolt = totalV;
		m_bms.voltCellAve = totalV/(TOTAL_IC*m_bms.cellNem);
		
		m_bms.voltCellMax = maxV;
		m_bms.voltCellMin = minV;
		
		m_bms.bordVmaxPos = bordMaxPos;
		m_bms.bordVminPos = bordMinPos;
		m_bms.maxVPos = maxVPos;
		m_bms.minVPos = minVPos;

		if(m_bms.voltDsp)
		{
			Uart_Tx_Printf(COLOR_YELLOW,"cell Pack : %.3f\r\n",m_bms.TotalVolt );
			Uart_Tx_Printf(COLOR_YELLOW,"cell voltAvg : %.2f \r\n",m_bms.voltCellAve );
			Uart_Tx_Printf(COLOR_YELLOW,"cell voltMax : %.2f(%d) \r\n",m_bms.voltCellMax,m_bms.maxVPos );
			Uart_Tx_Printf(COLOR_YELLOW,"cell voltMin : %.2f(%d) \r\n",m_bms.voltCellMin, m_bms.minVPos);
			Uart_Tx_Printf(COLOR_YELLOW,"board voltMax :%.2f(%d) \r\n",bordVSumMax, m_bms.bordVmaxPos);
			Uart_Tx_Printf(COLOR_YELLOW,"board voltMin : %.2f(%d) \r\n",bordVSumMin,m_bms.bordVminPos);
			Uart_Tx_Printf(COLOR_YELLOW,"Volt Percent %.3f %%\r\n",m_bms.soc);
			Uart_Tx_Printf(COLOR_YELLOW,"LifeSpan %.3f %%\r\n",m_bms.lifeSpan);
		}

		

		
		
		float tempMin1 = 200, tempMax1 = 0;
		float tempMin2 = 200, tempMax2 = 0;
		
		int tempMin1Pos = 0, tempMax1Pos = 0;
		int tempMin2Pos = 0, tempMax2Pos = 0;
		float tempSum = 0;
		char tempCnt = 0;


		for(int i =0 ;i < TOTAL_IC;i++)
		{
			if(m_bms.tempDsp)
			{
				if(m_bms.ntcNum ==1)
				{
					Uart_Tx_Printf(COLOR_YELLOW,"Temp1 : %.2f(%d)\r\n",temps[i][0], i);
				}
				else if(m_bms.ntcNum ==2)
				{
					Uart_Tx_Printf(COLOR_YELLOW,"Temp1 : %.2f(%d)",temps[i][0],i);
					Uart_Tx_Printf(COLOR_YELLOW,"Temp2 : %.2f(%d)\r\n",temps[i][1],i);
				}
			}
			
			if(temps[i][0]>tempMax1)
			{
				tempMax1 = temps[i][0];
				tempMax1Pos = i;
			}
			if(temps[i][1]>tempMax2)
			{
				tempMax2 = temps[i][1];
				tempMax2Pos = i;
			}
		
			if(temps[i][0]<tempMin1 && temps[i][0] != 0)
			{
				tempMin1 = temps[i][0];
				tempMin1Pos = i;
			}
			if(temps[i][1]<tempMin2&& temps[i][1] != 0)
			{
				tempMin2 = temps[i][1];
				tempMin2Pos = i;
			}
		
			if(temps[i][0] != 0)
			{
				tempSum += temps[i][0];
				tempCnt++;
			}
			if(temps[i][1] != 0)
			{
				tempSum += temps[i][1]; 
				tempCnt++;
			}
			
		}
		
		if(tempMax1 > tempMax2)
		{
			m_bms.tempMax = tempMax1;
			m_bms.tempMaxPos = tempMax1Pos;
		}
		else 
		{
			m_bms.tempMax = tempMax2;
			m_bms.tempMaxPos = tempMax2Pos;
		}
		
		if(tempMin1 < tempMin2)
		{
			m_bms.tempMin = tempMin1;
			m_bms.tempMinPos = tempMin1Pos;
		}
		else 
		{
			m_bms.tempMin = tempMin2;
			m_bms.tempMinPos = tempMin2Pos;
		}
		m_bms.tempAve = tempSum/tempCnt;
		
		if(m_bms.tempDsp)
		{
			Uart_Tx_Printf(COLOR_YELLOW,"Max Main TMP : %.2f \r\n",m_bms.tempMain );
			Uart_Tx_Printf(COLOR_YELLOW,"Max Cell TMP : %.2f(%d)\r\n",m_bms.tempMax, m_bms.tempMaxPos );
			Uart_Tx_Printf(COLOR_YELLOW,"Min Cell TMP : %.2f(%d)\r\n",m_bms.tempMin, m_bms.tempMinPos);
		}

		if(m_bms.currntDsp)
		{
			if(m_bms.chargeCurrnt >= CURRNT_MIN) Uart_Tx_Printf(COLOR_YELLOW,"chargeCurrnt : %.2f  \r\n",m_bms.chargeCurrnt );
			else Uart_Tx_Printf(COLOR_YELLOW,"chargeCurrnt : %.2f  \r\n",0 );

			if(m_bms.dischargeCurrnt >= CURRNT_MIN) Uart_Tx_Printf(COLOR_YELLOW,"dischargeCurrnt : %.2f  \r\n",m_bms.dischargeCurrnt );
			else Uart_Tx_Printf(COLOR_YELLOW,"dischargeCurrnt : %.2f  \r\n",0 );
			
		}
			

		//Uart_CrLf();

		if(m_bms.OCV.flag)
		{
			Uart_Tx(COLOR_RED, "OCV Error  ");
			for(int i =0 ;i < overCnt;i++)
			{
				Uart_Tx_Printf(COLOR_RED, "%d,",overVBuff[i]);
			}

			Uart_Tx(COLOR_RED, "\r\n");
		}

		
		if(m_bms.OCVTotal.flag)Uart_Tx(COLOR_RED, "OCVTotal Error  \r\n");

		if(m_bms.ODCV.flag)
		{
			Uart_Tx(COLOR_RED, "ODCV Error  ");
			for(int i =0 ;i < underCnt;i++)
			{
				Uart_Tx_Printf(COLOR_RED, "%d,",underVBuff[i]);
			}

			Uart_Tx(COLOR_RED, "\r\n");
		}

		
		if(m_bms.ODCVTotal.flag)Uart_Tx(COLOR_RED, "ODCVTotal warning  \r\n");
		
		if(m_bms.tempOver.flag ||m_bms.tempMainOverFlag)Uart_Tx(COLOR_RED, "TempOver warning \r\n");
		if(m_bms.tempUnder.flag)Uart_Tx(COLOR_RED, "TempUnder warning  \r\n");
		if(m_bms.voltGap.flag) Uart_Tx(COLOR_RED, "VoltMaxGap Error  \r\n");
		if(m_bms.currnt.flag) Uart_Tx(COLOR_RED, "chargeCurrnt Error  \r\n");
		if(m_bms.discurrnt.flag) Uart_Tx(COLOR_RED, "dischargeCurrnt Error  \r\n");

		
		CAN_TX_BMS_Summary();
		CAN_TX_BMS_Value();
		CAN_TX_BMS_Voltage();
		HAL_Delay(1);// 이거 안하면 밑에꺼 can 으로 못봄
		CAN_TX_BMS_Temperature();
		CAN_TX_BMS_Err();

		timeStemp = HAL_GetTick();
	}
}

int Cmd_Filter_uint32(int min, int max, uint32_t * getData)
{
	char overCBff[30] = {0,};
	int data = 0;

	memcpy(overCBff,m_cmd.buff,strlen(m_cmd.buff));
	data = atoi(overCBff); 

	if(m_cmd.cnt == 0)
	{
		return 1;
	}
	else if(min > data || data > max)
	{
		Uart_Tx_Printf(COLOR_RED,"Please enter %d ~ %d \r\n",min ,max);
		return 0;
	}
	else
	{
		*getData = data;
		return 1;
	}

}


int Cmd_Filter_float(float min, float max, float * getData)
{
	char overCBff[30] = {0,};
	float dataf = 0;

	memcpy(overCBff,m_cmd.buff,strlen(m_cmd.buff));
	dataf = atof(overCBff); 
	
	if(m_cmd.cnt == 0)
	{
		return 1;
	}
	else if(min > dataf || dataf > max)
	{
		Uart_Tx_Printf(COLOR_RED,"Please enter %.2f ~ %.2f \r\n",min ,max);
		return 0;
	}
	else
	{
		*getData = dataf;
		return 1;
	}

}

void Cmd_lange_Filter_Massge(int min, int max)
{
	Uart_Tx_Printf(COLOR_RED," (%d ~ %d) \r\n",min ,max);
}

uint8_t Nomal_Setting(uint8_t mystep)
{
	
	switch(m_step.setting)
	{
		case STEP1 :
			Uart_Tx_Printf(COLOR_YELLOW, "1. Cell number(%u) \r\n",m_bms.cellNem);
			m_step.setting = STEP2;
		break;
		
		case STEP2 :
			if(Cmd_Filter_uint32(CELL_NUM_MIN,CELL_NUM_MAX,&m_bms.cellNem))
			{
				eepromWriteWord(68,(uint16_t )m_bms.cellNem);
				Uart_Tx_Printf(COLOR_YELLOW,"2. Board number (%d)\r\n",TOTAL_IC);
			}
			m_step.setting = STEP3;
		break;

		case STEP3 :

			if(Cmd_Filter_uint32(SUB_NUM_MIN,SUB_NUM_MAX,&TOTAL_IC))
			{
				eepromWriteWord(0, (uint16_t )TOTAL_IC);
				Uart_Tx_Printf(COLOR_YELLOW,"3. NTC number (%d)\r\n",m_bms.ntcNum);
				m_step.setting = STEP4;				
			}
			
		break;
		
		case STEP4 :

			if(Cmd_Filter_uint32(NTC_NUM_MIN,NTC_NUM_MAX,&m_bms.ntcNum))
			{
				eepromWriteWord(2, (uint16_t )m_bms.ntcNum); 
				Uart_Tx_Printf(COLOR_YELLOW,"4. CAN ID (%d)\r\n",m_bms.canDivceId);
				m_step.setting = STEP5;				
			}
			
		break;

		case STEP5 :

			if(Cmd_Filter_uint32(CAN_ID_MIN,CAN_ID_MAX,&m_bms.canDivceId))
			{
				eepromWriteWord(74,(uint16_t )m_bms.canDivceId);
				m_step.setting = STEP1;
				m_cmd.CR_flag = SET;
				return MASTER_STEP;				
			}

		break;
	}
	return mystep;
}



uint8_t OverChargeProtection_Setting(uint8_t mystep)
{
	
	
	switch(m_step.overchargeprotection)
	{
		case STEP1 :
			Uart_Tx_Printf(COLOR_RED, "1. OverCharge Volt CutOffValue (%.2f)",m_bms.OCV.cutOffValue );
			m_step.overchargeprotection = STEP2;
		break;
		
		case STEP2 :
			if(Cmd_Filter_float(CELL_VOLT_MIN, CELL_VOLT_MAX, &m_bms.OCV.cutOffValue))
			{
				if(m_bms.OCV.cutOffValue<0)
				{
					eepromWriteWord(4,(uint16_t )(m_bms.OCV.cutOffValue*100 *-1));
					eepromWriteWord(104,1);
				}
				else
				{
					eepromWriteWord(4,(uint16_t )(m_bms.OCV.cutOffValue*100));
					eepromWriteWord(104,0);
				}
				
				Uart_Tx_Printf(COLOR_RED, "2. OverCharge Volt ReleseValue (%.2f)",m_bms.OCV.releseValue);
				m_step.overchargeprotection = STEP3;
			}

		break;

		case STEP3 :
			if(Cmd_Filter_float(CELL_VOLT_MIN, CELL_VOLT_MAX, &m_bms.OCV.releseValue))
			{

				if(m_bms.OCV.releseValue<0)
				{
					eepromWriteWord(6,(uint16_t )(m_bms.OCV.releseValue*100 *-1));
					eepromWriteWord(106,1);
				}
				else
				{
					eepromWriteWord(6,(uint16_t )(m_bms.OCV.releseValue*100));
					eepromWriteWord(106,0);
				}
				
				Uart_Tx_Printf(COLOR_RED, "3. OverCharge Volt CutOffTime (%u)",m_bms.OCV.cutOffTime);
				m_step.overchargeprotection = STEP4;
			}
		break;

		case STEP4 :
			if(Cmd_Filter_uint32(TIME_MIN, TIME_MAX, &m_bms.OCV.cutOffTime))
			{
				eepromWriteWord(8,(uint16_t )m_bms.OCV.cutOffTime);
				Uart_Tx_Printf(COLOR_RED, "4. Total OverCharge Volt CutOffValue (%.2f)", m_bms.OCVTotal.cutOffValue);
				m_step.overchargeprotection = STEP5;
			}
				
			
		break;

		case STEP5 :
			if(Cmd_Filter_float(PACK_VOLT_MIN, PACK_VOLT_MAX, &m_bms.OCVTotal.cutOffValue))
			{
				eepromWriteWord(10,(uint16_t )(m_bms.OCVTotal.cutOffValue*10));
				Uart_Tx_Printf(COLOR_RED, "5. Total OverCharge Volt ReleseValue (%.2f)",m_bms.OCVTotal.releseValue );
				m_step.overchargeprotection = STEP6;
			}	
			
		break;

		case STEP6 :
			if(Cmd_Filter_float(PACK_VOLT_MIN, PACK_VOLT_MAX, &m_bms.OCVTotal.releseValue))
			{
				eepromWriteWord(12,(uint16_t )(m_bms.OCVTotal.releseValue*10));
				Uart_Tx_Printf(COLOR_RED, "6. Total OverCharge Volt CutOffTime (%u)",m_bms.OCVTotal.cutOffTime );
				m_step.overchargeprotection = STEP7;
			}
			
		break;

		case STEP7 :
			if(Cmd_Filter_uint32(TIME_MIN, TIME_MAX, &m_bms.OCVTotal.cutOffTime))
			{
				eepromWriteWord(14,(uint16_t )m_bms.OCVTotal.cutOffTime);
				m_step.overchargeprotection = STEP1;
				m_cmd.CR_flag = SET;
				return MASTER_STEP;
			}				
		break;


	}
	return mystep;
}

uint8_t OverDisChargeProtection_Setting(uint8_t mystep)
{
		
	switch(m_step.overdischargeprotection)
	{
		case STEP1 :
			Uart_Tx_Printf(COLOR_RED, "1. OverDisCharge Volt CutOffValue (%.2f)", m_bms.ODCV.cutOffValue);
			m_step.overdischargeprotection = STEP2;
		break;
		
		case STEP2 :
			if(Cmd_Filter_float(CELL_VOLT_MIN, CELL_VOLT_MAX, &m_bms.ODCV.cutOffValue))
			{

				if(m_bms.ODCV.cutOffValue<0)
				{
					eepromWriteWord(16,(uint16_t )(m_bms.ODCV.cutOffValue*100 *-1));
					eepromWriteWord(108,1);
				}
				else
				{
					eepromWriteWord(16,(uint16_t )(m_bms.ODCV.cutOffValue*100));
					eepromWriteWord(108,0);
				}
				
				Uart_Tx_Printf(COLOR_RED, "2. OverDisCharge Volt ReleseValue (%.2f)", m_bms.ODCV.releseValue);
				m_step.overdischargeprotection = STEP3;
			}

		break;

		case STEP3 :
			if(Cmd_Filter_float(CELL_VOLT_MIN, CELL_VOLT_MAX, &m_bms.ODCV.releseValue))
			{

				if(m_bms.ODCV.releseValue<0)
				{
					eepromWriteWord(18,(uint16_t )(m_bms.ODCV.releseValue*100 *-1));
					eepromWriteWord(110,1);
				}
				else
				{
					eepromWriteWord(18,(uint16_t )(m_bms.ODCV.releseValue*100));
					eepromWriteWord(110,0);
				}
				
				Uart_Tx_Printf(COLOR_RED, "3. OverDisCharge Volt CutOffTime (%u)", m_bms.ODCV.cutOffTime);
				m_step.overdischargeprotection = STEP4;
			}
		break;

		case STEP4 :
			if(Cmd_Filter_uint32(TIME_MIN, TIME_MAX, &m_bms.ODCV.cutOffTime))
			{
				eepromWriteWord(20,(uint16_t )m_bms.ODCV.cutOffTime);
				Uart_Tx_Printf(COLOR_RED, "4. Total OverDisCharge Volt CutOffValue (%.2f)", m_bms.ODCVTotal.cutOffValue);
				m_step.overdischargeprotection = STEP5;
			}
				
			
		break;

		case STEP5 :
			if(Cmd_Filter_float(PACK_VOLT_MIN, PACK_VOLT_MAX, &m_bms.ODCVTotal.cutOffValue))
			{
				eepromWriteWord(22,(uint16_t )(m_bms.ODCVTotal.cutOffValue*10));
				Uart_Tx_Printf(COLOR_RED, "5. Total OverDisCharge Volt ReleseValue (%.2f)", m_bms.ODCVTotal.releseValue);
				m_step.overdischargeprotection = STEP6;
			}	
			
		break;

		case STEP6 :
			if(Cmd_Filter_float(PACK_VOLT_MIN, PACK_VOLT_MAX, &m_bms.ODCVTotal.releseValue))
			{
				eepromWriteWord(24,(uint16_t )(m_bms.ODCVTotal.releseValue*10));
				Uart_Tx_Printf(COLOR_RED, "6. Total OverDisCharge Volt CutOffTime (%u)", m_bms.ODCVTotal.cutOffTime);
				m_step.overdischargeprotection = STEP7;
			}
			
		break;

		case STEP7 :
			if(Cmd_Filter_uint32(TIME_MIN, TIME_MAX, &m_bms.ODCVTotal.cutOffTime))
			{
				eepromWriteWord(26,(uint16_t )m_bms.ODCVTotal.cutOffTime);
				m_step.overdischargeprotection = STEP1;
				m_cmd.CR_flag = SET;
				return MASTER_STEP;
			}				
		break;


	}
	return mystep;



}

uint8_t OverCurrentProtection_Setting(uint8_t mystep)
{
	
	switch(m_step.overcurrentprotection)
	{
		case STEP1 :
			Uart_Tx_Printf(COLOR_RED, "1. Charge Currnt Sensor (%u)\r\n", m_bms.chargeSensor);
			m_step.overcurrentprotection = STEP2;
		break;
		
		case STEP2 :
			if(Cmd_Filter_uint32(CURRNT_ININT_MIN, CURRNT_ININT_MAX, &m_bms.chargeSensor))
			{
				eepromWriteWord(28,(uint16_t )m_bms.chargeSensor);
				Uart_Tx_Printf(COLOR_RED, "2. Max Charge Currnt (%.2f)\r\n", m_bms.currnt.cutOffValue);
				m_step.overcurrentprotection = STEP3;
			}

		break;

		case STEP3 :
			if(Cmd_Filter_float(CURRNT_ININT_MIN, CURRNT_ININT_MAX, &m_bms.currnt.cutOffValue))
			{
				eepromWriteWord(30,(uint16_t )(m_bms.currnt.cutOffValue*100));
				Uart_Tx_Printf(COLOR_RED, "3. Charge Currnt Cutoff Time (%u)\r\n", m_bms.currnt.cutOffTime);
				m_step.overcurrentprotection = STEP4;
			}
		break;

		case STEP4 :
			if(Cmd_Filter_uint32(TIME_MIN, TIME_MAX, &m_bms.currnt.cutOffTime))
			{
				eepromWriteWord(32,(uint16_t )m_bms.currnt.cutOffTime);
				Uart_Tx_Printf(COLOR_RED, "4. DisCharge Currnt Sensor (%u)\r\n", m_bms.dischargeSensor);
				m_step.overcurrentprotection = STEP5;
			}
	
			
		break;

		case STEP5 :
			if(Cmd_Filter_uint32(CURRNT_ININT_MIN, CURRNT_ININT_MAX, &m_bms.dischargeSensor))
			{
				eepromWriteWord(34,(uint16_t )m_bms.dischargeSensor);
				Uart_Tx_Printf(COLOR_RED, "5. Max DisCharge Currnt (%.2f)\r\n", m_bms.discurrnt.cutOffValue);
				m_step.overcurrentprotection = STEP6;
			}

		break;
		
		case STEP6 :
			if(Cmd_Filter_float(CURRNT_ININT_MIN, CURRNT_ININT_MAX, &m_bms.discurrnt.cutOffValue))
			{
				eepromWriteWord(36,(uint16_t )(m_bms.discurrnt.cutOffValue*100));
				Uart_Tx_Printf(COLOR_RED, "6. DisCharge Currnt Cutoff Time (%u)\r\n", m_bms.discurrnt.cutOffTime);
				m_step.overcurrentprotection = STEP7;
			}

		break;

		case STEP7 :
			if(Cmd_Filter_uint32(TIME_MIN, TIME_MAX, &m_bms.discurrnt.cutOffTime))
			{
				eepromWriteWord(38,(uint16_t )m_bms.discurrnt.cutOffTime);
				m_step.overcurrentprotection = STEP1;
				m_cmd.CR_flag = SET;
				return MASTER_STEP;
			}

		break;

	}
	return mystep;

}

uint8_t Temperature_Setting(uint8_t mystep)
{
		
	switch(m_step.temperature)
	{

		case STEP1 :
			Uart_Tx_Printf(COLOR_RED, "1. TempOver CutOffValue (%.2f)\r\n", m_bms.tempOver.cutOffValue);
			m_step.temperature = STEP2;
		break;
		
		case STEP2 :
			if(Cmd_Filter_float(TEMP_MIN, TEMP_MAX, &m_bms.tempOver.cutOffValue))
			{
				eepromWriteWord(40,(uint16_t )(m_bms.tempOver.cutOffValue*100));
				Uart_Tx_Printf(COLOR_RED, "2. TempOver ReleseValue (%.2f)\r\n", m_bms.tempOver.releseValue);
				m_step.temperature = STEP3;
			}

		break;

		case STEP3 :
			if(Cmd_Filter_float(TEMP_MIN, TEMP_MAX, &m_bms.tempOver.releseValue))
			{
				eepromWriteWord(42,(uint16_t )(m_bms.tempOver.releseValue*100));
				Uart_Tx_Printf(COLOR_RED, "3. TempOver CutOffTime (%u)\r\n", m_bms.tempOver.cutOffTime);
				m_step.temperature = STEP4;
			}
		break;


		case STEP4 :

			if(Cmd_Filter_uint32(TIME_MIN, TIME_MAX, &m_bms.tempOver.cutOffTime))
			{
				eepromWriteWord(44,(uint16_t )m_bms.tempOver.cutOffTime);
				Uart_Tx_Printf(COLOR_RED, "4. TempUnder CutOffValue (%.2f)\r\n", m_bms.tempUnder.cutOffValue);
				m_step.temperature = STEP5;
			}

		break;

		case STEP5 :
			if(Cmd_Filter_float(TEMP_MIN, TEMP_MAX, &m_bms.tempUnder.cutOffValue))
			{
				if(m_bms.tempUnder.cutOffValue<0)
				{
					eepromWriteWord(46,(uint16_t )(m_bms.tempUnder.cutOffValue*100 *-1));
					eepromWriteWord(100,1);
				}
				else
				{
					eepromWriteWord(46,(uint16_t )(m_bms.tempUnder.cutOffValue*100));
					eepromWriteWord(100,0);
				}
				Uart_Tx_Printf(COLOR_RED, "5. TempUnder ReleseValue (%.2f)\r\n", m_bms.tempUnder.releseValue);
				m_step.temperature = STEP6;
			}

		break;

		case STEP6 :
			if(Cmd_Filter_float(TEMP_MIN, TEMP_MAX, &m_bms.tempUnder.releseValue))
			{
				if(m_bms.tempUnder.releseValue<0)
				{
					eepromWriteWord(48,(uint16_t )(m_bms.tempUnder.releseValue*100 *-1));
					eepromWriteWord(102,1);
				}
				else
				{
					eepromWriteWord(48,(uint16_t )(m_bms.tempUnder.releseValue*100));
					eepromWriteWord(102,0);
				}
				Uart_Tx_Printf(COLOR_RED, "6. TempUnder CutOffTime (%u)\r\n", m_bms.tempUnder.cutOffTime);
				m_step.temperature = STEP7;
			}
		break;


		case STEP7 :

			if(Cmd_Filter_uint32(TIME_MIN, TIME_MAX, &m_bms.tempUnder.cutOffTime))
			{
				eepromWriteWord(50,(uint16_t )m_bms.tempUnder.cutOffTime);
				m_step.temperature= STEP1;
				m_cmd.CR_flag = SET;
				return MASTER_STEP;
			}
		break;

	}
	return mystep;

}


uint8_t VoltageDifferent_Setting(uint8_t mystep)
{
	
	
	switch(m_step.voltagedifferent)
	{
		case STEP1 :
			Uart_Tx_Printf(COLOR_RED, "1. voltMax Gap (%.2f)\r\n", m_bms.voltGap.cutOffValue);
			m_step.voltagedifferent = STEP2;
		break;
		
		case STEP2 :
			if(Cmd_Filter_float(CEL_GAP_MIN, CEL_GAP_MAX, &m_bms.voltGap.cutOffValue))
			{
				eepromWriteWord(52,(uint16_t )(m_bms.voltGap.cutOffValue*100));
				Uart_Tx_Printf(COLOR_RED, "2. voltMax GapTime (%u)\r\n", m_bms.voltGap.cutOffTime);
				m_step.voltagedifferent = STEP3;				
			}

		break;


		case STEP3 :
			if(Cmd_Filter_uint32(TIME_MIN, TIME_MAX , &m_bms.voltGap.cutOffTime))
			{
				eepromWriteWord(54,(uint16_t )m_bms.voltGap.cutOffTime);
				m_step.voltagedifferent = STEP1;
				m_cmd.CR_flag = SET;
				return MASTER_STEP;				
			}
		break;
	}
	return mystep;

}


uint8_t AutoStart_Setting(uint8_t mystep)
{
	char overCBff[30] = {0,};
	int cmd = 0;
	
	switch(m_step.autostart)
	{
		case STEP1 :
			Uart_Tx(COLOR_RED, "1. AutoStart\r\n");
			m_step.autostart = STEP2;
		break;
		
		case STEP2 :
			memcpy(overCBff,m_cmd.buff,strlen(m_cmd.buff));
				cmd = atoi(overCBff); 
				if(cmd==0)
				{
					m_bms.relayStatus = 0x00;
					eepromWriteWord(72,(uint16_t )m_bms.relayStatus);
				}
				else if(cmd==1)
				{
					m_bms.relayStatus = 0x01;
					eepromWriteWord(72,(uint16_t )m_bms.relayStatus);
				}
				if(cmd == 2)
				{
					MX_WWDG_Init();
				}
			m_step.autostart = STEP1;
			m_cmd.CR_flag = SET;
			return MASTER_STEP;
		break;


	}
	return mystep;

}


uint8_t SetPercentage_Setting(uint8_t mystep)
{
	
	
	switch(m_step.setpercentage)
	{
		case STEP1 :
			Uart_Tx_Printf(COLOR_RED, "1. standard0%% (%.2f)\r\n",m_bms.standard0Pro );
			m_step.setpercentage = STEP2;
		break;
		
		case STEP2 :
			if(Cmd_Filter_float(0, 5000, &m_bms.standard0Pro))
			{
				eepromWriteWord(56,(uint16_t )(m_bms.standard0Pro*100) );
				Uart_Tx_Printf(COLOR_RED, "2. standard20%% (%.2f)\r\n",m_bms.standard20Pro );
				m_step.setpercentage = STEP3;
			}

		break;

		case STEP3 :

			if(Cmd_Filter_float(0, 5000, &m_bms.standard20Pro))
			{
				eepromWriteWord(58,(uint16_t )(m_bms.standard20Pro*100));
				Uart_Tx_Printf(COLOR_RED, "3. standard40%% (%.2f)\r\n",m_bms.standard40Pro );
				m_step.setpercentage = STEP4;
			}
		break;

		case STEP4 :
			if(Cmd_Filter_float(0, 5000, &m_bms.standard40Pro))
			{
				eepromWriteWord(60,(uint16_t )(m_bms.standard40Pro*100));
				Uart_Tx_Printf(COLOR_RED, "4. standard60%% (%.2f)\r\n",m_bms.standard60Pro );
				m_step.setpercentage = STEP5;
			}
			
		break;

		case STEP5 :
			if(Cmd_Filter_float(0, 5000, &m_bms.standard60Pro))
			{
				eepromWriteWord(62,(uint16_t )(m_bms.standard60Pro*100));
				Uart_Tx_Printf(COLOR_RED, "5. standard80%% (%.2f)\r\n",m_bms.standard80Pro );
				m_step.setpercentage = STEP6;
			}
			
		break;

		case STEP6 :
			if(Cmd_Filter_float(0, 5000, &m_bms.standard80Pro))
			{
				eepromWriteWord(64,(uint16_t )(m_bms.standard80Pro*100));
				Uart_Tx_Printf(COLOR_RED, "6. standard100%% (%.2f)\r\n",m_bms.standard100Pro );
				m_step.setpercentage = STEP7;
			}
			
		break;

		case STEP7 :
			if(Cmd_Filter_float(0, 5000, &m_bms.standard100Pro))
			{
				eepromWriteWord(66,(uint16_t )(m_bms.standard100Pro*100));
				m_step.setpercentage = STEP1;
				m_cmd.CR_flag = SET;
				return MASTER_STEP;
			}

		break;
	}

	return mystep;

}

uint8_t Debug_Setting(uint8_t mystep)
{
	char overCBff[30] = {0,};
	int debugFlag = 0;
	switch(m_step.debug)
	{
		case STEP1 :
			Uart_Tx(COLOR_WHITE, "1 : CV o \r\n");
			Uart_Tx(COLOR_WHITE, "2 : CV x \r\n");
			Uart_Tx(COLOR_WHITE, "3 : TMP o \r\n");
			Uart_Tx(COLOR_WHITE, "4 : TMP x \r\n");
			Uart_Tx(COLOR_WHITE, "5 : Current o \r\n");
			Uart_Tx(COLOR_WHITE, "6 : Current x \r\n");
			Cmd_lange_Filter_Massge(1,6);
			m_step.debug = STEP2;
		break;

		case STEP2 :
			memcpy(overCBff,m_cmd.buff,strlen(m_cmd.buff));
			debugFlag = atoi(overCBff);
			switch(debugFlag)
			{
				case 1:
					m_bms.voltDsp = 1;
				break;

				case 2:
					m_bms.voltDsp = 0;
				break;

				case 3:
					m_bms.tempDsp = 1;
				break;

				case 4:
					m_bms.tempDsp = 0;
				break;

				case 5:
					m_bms.currntDsp = 1;
				break;

				case 6:
					m_bms.currntDsp = 0;
				break;
			}
			
			m_step.debug = STEP1;
			m_cmd.CR_flag = SET;
			return MASTER_STEP;
		break;
	}

	return mystep;
}

void BMS_CMD_Config()
{

    
	switch(m_step.master)
	{
		case MASTER_STEP :
			m_step.master = Master_Cmd_Config(MASTER_STEP);
		break;

		case SETTING_STEP :
			m_step.master = Nomal_Setting(SETTING_STEP);
		break;
		case OVERCHARGEPROTECTION_STEP :
			m_step.master = OverChargeProtection_Setting(OVERCHARGEPROTECTION_STEP);
		break;

		case OVERDISCHARGEPROTECTION_STEP :
			m_step.master = OverDisChargeProtection_Setting(OVERDISCHARGEPROTECTION_STEP);
		break;

		case OVERCURRENTPROTECTION_STEP :
			m_step.master = OverCurrentProtection_Setting(OVERCURRENTPROTECTION_STEP);
		break;

		case TEMPERATURE_STEP :
			m_step.master = Temperature_Setting(TEMPERATURE_STEP);
		break;

		case VOLTAGEDIFFERENT_STEP :
			m_step.master = VoltageDifferent_Setting(VOLTAGEDIFFERENT_STEP);
		break;

		case AUTOSTART_STEP :
			m_step.master = AutoStart_Setting(AUTOSTART_STEP);
		break;
		case SETPERCENTAGE_STEP :
			m_step.master = SetPercentage_Setting(SETPERCENTAGE_STEP);
		break;

		case DEBUG_STEP :
			m_step.master = Debug_Setting(DEBUG_STEP);
		break;
	}

	
}

static int check_flash_sector( uint32_t addr )
{
    if( (uint32_t)addr < 0x08000000 )
        return -1;
    else if( (uint32_t)addr < 0x08000000 + 64*1024 )
        return FLASH_SECTOR_0 + ((uint32_t)addr-0x08000000)/(16*1024);
    else if( (uint32_t)addr < 0x08000000 + 128*1024 )
        return FLASH_SECTOR_4;
    else
        return FLASH_SECTOR_5 + ((uint32_t)addr-0x08020000)/(128*1024);
}



int hal_flash_erase(uint16_t add)
{
    HAL_StatusTypeDef status;
    FLASH_EraseInitTypeDef erase; 
    uint32_t error;
    
	//uint32_t addr = (0x08010000-0x1400) + (add * 0x4000) ;
	//uint32_t addr = 0x0800C000;
	uint32_t addr = 0x08000000;
    FLASH_WaitForLastOperation(1);
    HAL_FLASH_Unlock();

    erase.TypeErase = FLASH_TYPEERASE_SECTORS;
    erase.Sector = FLASH_SECTOR_3;//check_flash_sector(addr);
    erase.NbSectors = 1;
    erase.VoltageRange = FLASH_VOLTAGE_RANGE_3;
    error = 0;
    status = HAL_FLASHEx_Erase( &erase, &error );

    HAL_FLASH_Lock();
    return (status == HAL_OK) ? 1 : 0;
}

//int hal_flash_erase2( void *addr, int bytes )
//{
//    HAL_StatusTypeDef status;
//    FLASH_EraseInitTypeDef erase; 
//    uint32_t error;
//    int sbytes;
//    
//    FLASH_WaitForLastOperation(1);
//    HAL_FLASH_Unlock();
//    while( bytes )
//    {
//        erase.TypeErase = FLASH_TYPEERASE_SECTORS;
//        erase.Sector = check_flash_sector(addr);
//        erase.NbSectors = 1;
//        erase.VoltageRange = FLASH_VOLTAGE_RANGE_3;
//        error = 0;
//        status = HAL_FLASHEx_Erase( &erase, &error );
//        if( status != HAL_OK )
//            break;
//        sbytes = sector_bytes(erase.Sector);
//        if( sbytes >= bytes )
//            bytes = 0;
//        else
//            bytes -= sbytes;
//        addr = (void*)( (uint32_t)addr + sbytes );
//    }
//    HAL_FLASH_Lock();
//    return (status == HAL_OK) ? 1 : 0;
//}


void Flash_Write( uint32_t data, uint16_t add )
{
	//uint32_t addr = 0x08010000-0x1400;
	uint32_t addr = 0x0800C000;
	//uint32_t addr = 0x08000000;
    uint32_t address=(uint32_t)addr;

	//hal_flash_erase(add);

    FLASH_WaitForLastOperation(1);
    HAL_FLASH_Unlock();
    if( HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, address +4*add, (uint32_t)data) != HAL_OK )
    {

    }
    HAL_FLASH_Lock();
}

uint32_t Flash_Read(uint16_t add)
{
	//uint32_t Address = 0x08010000-0x1400;
	uint32_t Address = 0x0800C000;
	//uint32_t Address = 0x08000000;
	uint32_t readData = 0;

	readData = *(__IO uint32_t *)(Address+4*add);
	return readData;
}

