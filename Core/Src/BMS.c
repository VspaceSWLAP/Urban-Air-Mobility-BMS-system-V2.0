//BMS.c

#include "common.h"
#define RTRTRT 2
float temps[16/*TOTAL_IC*/][3] = {0};

BMS_T m_bms;
extern I2C_HandleTypeDef hi2c2;

void VoltToTemp(){

  const int Beta = 4250;
  float rinf = 0;
  rinf = 100000*exp(-1*(4250/298.15));
  for(int ic_counter = 0;ic_counter < TOTAL_IC;ic_counter++){
    for(int cell_counter = 0;cell_counter < 3;cell_counter++){
      // our setup has no thermistors on IC 1 (the middle one)  
//      if(ic_counter == 1 && cell_counter !=2){
//        continue;
//      }
//      //Only 1 thermistor (Ambient) on IC 0 (bottom of stack)
//      if(ic_counter == 0 && cell_counter == 1){
//        continue;
//      }
      //internal temps are measured differently
      if(cell_counter == 2){  
        temps[ic_counter][cell_counter] = ((temp_temp_codes1[ic_counter][cell_counter])*0.1875)-273.15;
        continue; 
      }
      //For some reason, I'm reading a ~0.34 V offset. Vendor code did it too, so I'm just adding it here. 
      temps[ic_counter][cell_counter] = temp_temp_codes1[ic_counter][cell_counter] * 0.0015 + 0.34;
      /*
      if(ic_counter == 0 && cell_counter == 0){
        Serial.println(temps[ic_counter][cell_counter],4); //Samples to volts
      }*/
      temps[ic_counter][cell_counter] = 100000 * temps[ic_counter][cell_counter]/(3.0625 - temps[ic_counter][cell_counter]);    // Voltage to resistance, Ohms
      temps[ic_counter][cell_counter] = (Beta/(log(temps[ic_counter][cell_counter]/rinf)))-273.15;                              //resistance to temp
      temps[ic_counter][cell_counter] += 9;
    }
  }
}

void Relay_On()
{
	if(m_bms.relayStatus == 0)
	{
		if(m_bms.relayStartTrig == 1)
		{
			HAL_GPIO_WritePin(RELAY_GPIO_Port, RELAY_Pin, GPIO_PIN_RESET); 
		}
	}
	else
	{
		HAL_GPIO_WritePin(RELAY_GPIO_Port, RELAY_Pin, GPIO_PIN_RESET); 
	}


}
void Relay_Off()
{
	HAL_GPIO_WritePin(RELAY_GPIO_Port, RELAY_Pin, GPIO_PIN_SET); 
}

uint32_t adderBuff[80] = {0,};


void Flash_All_Read()
{

	
	for(int i =0 ;i < 38;i++)
	{
		//if(i != 23 && i != 24 &&i != 25)
		//{
			adderBuff[i] = Flash_Read(i);
		//}
		if(adderBuff[i]>60000)
		{
			BMS_Init();
			Flash_All_Write();
			return;
		}
	}
	HAL_Delay(200);

	TOTAL_IC	= Flash_Read(0);
	m_bms.ntcNum				= Flash_Read(1); 
	
	m_bms.OCV.cutOffValue		= (float)Flash_Read(2) / 100.0;
	m_bms.OCV.releseValue		= (float)Flash_Read(3) / 100.0;
	m_bms.OCV.cutOffTime		= Flash_Read(4);
	m_bms.OCVTotal.cutOffValue	= (float)Flash_Read(5) / 100.0;
	m_bms.OCVTotal.releseValue	= (float)Flash_Read(6) / 100.0;
	m_bms.OCVTotal.cutOffTime	= Flash_Read(7);
	
	m_bms.ODCV.cutOffValue		= (float)Flash_Read(8) / 100.0;
	m_bms.ODCV.releseValue		= (float)Flash_Read(9) / 100.0;
	m_bms.ODCV.cutOffTime		= Flash_Read(10);
	m_bms.ODCVTotal.cutOffValue = (float)Flash_Read(11) / 100.0;
	m_bms.ODCVTotal.releseValue = (float)Flash_Read(12) / 100.0;
	m_bms.ODCVTotal.cutOffTime	= Flash_Read(13);
	
	m_bms.chargeSensor			= Flash_Read(14);
	m_bms.currnt.cutOffValue	= (float)Flash_Read(15) / 100.0;
	m_bms.currnt.cutOffTime		= Flash_Read(16);
	m_bms.dischargeSensor		= Flash_Read(17);
	m_bms.discurrnt.cutOffValue	= (float)Flash_Read(18) / 100.0;
	m_bms.discurrnt.cutOffTime	= Flash_Read(19);
	
	m_bms.tempOver.cutOffValue	= (float)Flash_Read(20) / 100.0;
	m_bms.tempOver.releseValue	= (float)Flash_Read(21) / 100.0;
	m_bms.tempOver.cutOffTime	= Flash_Read(22);
	m_bms.tempUnder.cutOffValue = (float)Flash_Read(23) / 100.0;
	m_bms.tempUnder.releseValue = (float)Flash_Read(24) / 100.0;
	m_bms.tempUnder.cutOffTime	= Flash_Read(25);
	
	m_bms.voltGap.cutOffValue	= (float)Flash_Read(26) / 100.0;
	m_bms.voltGap.cutOffTime		= Flash_Read(27);
	
	m_bms.standard0Pro			= (float)Flash_Read(28) / 100.0;
	m_bms.standard20Pro 		= (float)Flash_Read(29) / 100.0;
	m_bms.standard40Pro 		= (float)Flash_Read(30) / 100.0;
	m_bms.standard60Pro 		= (float)Flash_Read(31) / 100.0;
	m_bms.standard80Pro 		= (float)Flash_Read(32) / 100.0;
	m_bms.standard100Pro		= (float)Flash_Read(33) / 100.0;
	m_bms.cellNem				= Flash_Read(34);
	m_bms.lifeSpan				= (float)Flash_Read(35) / 100.0;
	m_bms.relayStatus			= Flash_Read(36);
	m_bms.canDivceId			= Flash_Read(37);


}

void Flash_All_Read2()
{

//		uint8_t cnt = 0;
//		for(int i =0 ;i < 5;i++)
//		{
//			eepWord[i] = eepromReadWord(i*2);
//			if(eepWord[i] == 0)
//			{
//				cnt++;
//			}
//		}
//		if(cnt ==5)
//		{
//			BMS_Init();
//			Flash_All_Write2();
//			return;
//		}

	uint16_t data = 0;
	data = eepromReadWord(100);
	if(data <0 || data>1) eepromWriteWord(100,0);
	
	data = eepromReadWord(102);
	if(data <0 || data>1) eepromWriteWord(102,0);
	
	data = eepromReadWord(104);
	if(data <0 || data>1) eepromWriteWord(104,0);
	
	data = eepromReadWord(106);
	if(data <0 || data>1) eepromWriteWord(106,0);
	
	data = eepromReadWord(108);
	if(data <0 || data>1) eepromWriteWord(108,0);
	
	data = eepromReadWord(110);
	if(data <0 || data>1) eepromWriteWord(110,0);

	
	TOTAL_IC					= eepromReadWord(0);
	if( TOTAL_IC <SUB_NUM_MIN || TOTAL_IC >SUB_NUM_MAX)TOTAL_IC = INIT_TOTAL_IC;
	
	m_bms.ntcNum				= eepromReadWord(2); 
	if( m_bms.ntcNum <NTC_NUM_MIN || m_bms.ntcNum >NTC_NUM_MAX) m_bms.ntcNum = INIT_NTCNUM;

	
	m_bms.OCV.cutOffValue		= (float)eepromReadWord(4) / 100.0;
	if( m_bms.OCV.cutOffValue <CELL_VOLT_MIN || m_bms.OCV.cutOffValue >CELL_VOLT_MAX) m_bms.OCV.cutOffValue = INIT_OCV_CUTOFFVALUE;
	if(eepromReadWord(104) == 1) m_bms.OCV.cutOffValue *= -1;
	
	m_bms.OCV.releseValue		= (float)eepromReadWord(6) / 100.0;
	if( m_bms.OCV.releseValue <CELL_VOLT_MIN || m_bms.OCV.releseValue >CELL_VOLT_MAX) m_bms.OCV.releseValue = INIT_OCV_RELESEVALUE;
	if(eepromReadWord(106) == 1) m_bms.OCV.releseValue *= -1;
	
	m_bms.OCV.cutOffTime		= eepromReadWord(8);
	if( m_bms.OCV.cutOffTime <TIME_MIN || m_bms.OCV.cutOffTime >TIME_MAX) m_bms.OCV.cutOffTime = INIT_OCV_CUTOFFTIME;
	
	m_bms.OCVTotal.cutOffValue	= (float)eepromReadWord(10) / 10.0;
	if( m_bms.OCVTotal.cutOffValue <PACK_VOLT_MIN || m_bms.OCVTotal.cutOffValue >PACK_VOLT_MAX) m_bms.OCVTotal.cutOffValue = INIT_OCVTOTAL_CUTOFFVALUE;
	
	m_bms.OCVTotal.releseValue	= (float)eepromReadWord(12) / 10.0;
	if( m_bms.OCVTotal.releseValue <PACK_VOLT_MIN || m_bms.OCVTotal.releseValue >PACK_VOLT_MAX) m_bms.OCVTotal.releseValue = INIT_OCVTOTAL_RELESEVALUE;
	
	m_bms.OCVTotal.cutOffTime	= eepromReadWord(14);
	if( m_bms.OCVTotal.cutOffTime <TIME_MIN || m_bms.OCVTotal.cutOffTime >TIME_MAX) m_bms.OCVTotal.cutOffTime = INIT_OCVTOTAL_CUTOFFTIME;


	
	m_bms.ODCV.cutOffValue		= (float)eepromReadWord(16) / 100.0;
	if( m_bms.ODCV.cutOffValue <CELL_VOLT_MIN || m_bms.ODCV.cutOffValue >CELL_VOLT_MAX) m_bms.ODCV.cutOffValue = INIT_ODCV_CUTOFFVALUE;
	if(eepromReadWord(108) == 1) m_bms.ODCV.cutOffValue *= -1;
	
	m_bms.ODCV.releseValue		= (float)eepromReadWord(18) / 100.0;
	if( m_bms.ODCV.releseValue <CELL_VOLT_MIN || m_bms.ODCV.releseValue >CELL_VOLT_MAX) m_bms.ODCV.releseValue = INIT_ODCV_RELESEVALUE;
	if(eepromReadWord(110) == 1) m_bms.ODCV.releseValue *= -1;
	
	m_bms.ODCV.cutOffTime		= eepromReadWord(20);
	if( m_bms.ODCV.cutOffTime <TIME_MIN|| m_bms.ODCV.cutOffTime >TIME_MAX) m_bms.ODCV.cutOffTime = INIT_ODCV_CUTOFFTIME;
	
	m_bms.ODCVTotal.cutOffValue = (float)eepromReadWord(22) / 10.0;
	if( m_bms.ODCVTotal.cutOffValue <PACK_VOLT_MIN || m_bms.ODCVTotal.cutOffValue >PACK_VOLT_MAX) m_bms.ODCVTotal.cutOffValue = INIT_ODCVTOTAL_CUTOFFVALUE;
	
	m_bms.ODCVTotal.releseValue = (float)eepromReadWord(24) / 10.0;
	if( m_bms.ODCVTotal.releseValue <PACK_VOLT_MIN || m_bms.ODCVTotal.releseValue >PACK_VOLT_MAX) m_bms.ODCVTotal.releseValue = INIT_ODCVTOTAL_RELESEVALUE;
	
	m_bms.ODCVTotal.cutOffTime	= eepromReadWord(26);
	if( m_bms.ODCVTotal.cutOffTime <TIME_MIN || m_bms.ODCVTotal.cutOffTime >TIME_MAX) m_bms.ODCVTotal.cutOffTime = INIT_ODCVTOTAL_CUTOFFTIME;

	
	m_bms.chargeSensor			= eepromReadWord(28);
	if( m_bms.chargeSensor <CURRNT_ININT_MIN || m_bms.chargeSensor >CURRNT_ININT_MAX) m_bms.chargeSensor = INIT_CHARGE_SENSOR;
	
	m_bms.currnt.cutOffValue		= (float)eepromReadWord(30) / 100.0;
	if( m_bms.currnt.cutOffValue <CURRNT_ININT_MIN || m_bms.currnt.cutOffValue >CURRNT_ININT_MAX) m_bms.currnt.cutOffValue = INIT_CHARGE_MAXCURRNT;
	
	m_bms.currnt.cutOffTime		= eepromReadWord(32);
	if( m_bms.currnt.cutOffTime <TIME_MIN || m_bms.currnt.cutOffTime >TIME_MAX) m_bms.currnt.cutOffTime = INIT_CHARGE_CUTOFFTIME;
	
	m_bms.dischargeSensor		= eepromReadWord(34);
	if( m_bms.dischargeSensor <CURRNT_ININT_MIN || m_bms.dischargeSensor >CURRNT_ININT_MAX) m_bms.dischargeSensor = INIT_DISCHARGE_SENSOR;
	
	m_bms.discurrnt.cutOffValue	= (float)eepromReadWord(36) / 100.0;
	if( m_bms.discurrnt.cutOffValue <CURRNT_ININT_MIN || m_bms.discurrnt.cutOffValue >CURRNT_ININT_MAX) m_bms.discurrnt.cutOffValue = INIT_DISCHARGE_MAXCURRNT;
	
	m_bms.discurrnt.cutOffTime	= eepromReadWord(38);
	if( m_bms.discurrnt.cutOffTime <TIME_MIN || m_bms.discurrnt.cutOffTime >TIME_MAX) m_bms.discurrnt.cutOffTime = INIT_DISCHARGE_CUTOFFTIME;


	
	m_bms.tempOver.cutOffValue	= (float)eepromReadWord(40) / 100.0;
	if( m_bms.tempOver.cutOffValue <TEMP_MIN || m_bms.tempOver.cutOffValue >TEMP_MAX) m_bms.tempOver.cutOffValue = INIT_TEMPOVER_CUTOFFVALUE;
	
	m_bms.tempOver.releseValue	= (float)eepromReadWord(42) / 100.0;
	if( m_bms.tempOver.releseValue <TEMP_MIN || m_bms.tempOver.releseValue >TEMP_MAX) m_bms.tempOver.releseValue = INIT_TEMPOVER_RELESEVALUE;
	
	m_bms.tempOver.cutOffTime	= eepromReadWord(44);
	if( m_bms.tempOver.cutOffTime <TIME_MIN || m_bms.tempOver.cutOffTime >TIME_MAX) m_bms.tempOver.cutOffTime = INIT_TEMPOVER_CUTOFFTIME;
	
	m_bms.tempUnder.cutOffValue = (float)eepromReadWord(46) / 100.0;
	if( m_bms.tempUnder.cutOffValue <TEMP_MIN || m_bms.tempUnder.cutOffValue >TEMP_MAX) m_bms.tempUnder.cutOffValue = INIT_TEMPUNDER_CUTOFFVALUE;
	if(eepromReadWord(100) == 1) m_bms.tempUnder.cutOffValue *= -1;
	
	
	m_bms.tempUnder.releseValue = (float)eepromReadWord(48) / 100.0;
	if( m_bms.tempUnder.releseValue <TEMP_MIN || m_bms.tempUnder.releseValue >TEMP_MAX) m_bms.tempUnder.releseValue = INIT_TEMPUNDER_RELESEVALUE;
	if(eepromReadWord(102) == 1) m_bms.tempUnder.releseValue *= -1;

	
	m_bms.tempUnder.cutOffTime	= eepromReadWord(50);
	if( m_bms.tempUnder.cutOffTime <TIME_MIN || m_bms.tempUnder.cutOffTime >TIME_MAX) m_bms.tempUnder.cutOffTime = INIT_TEMPUNDER_CUTOFFTIME;


	
	m_bms.voltGap.cutOffValue			= (float)eepromReadWord(52) / 100.0;
	if(m_bms.voltGap.cutOffValue <CEL_GAP_MIN || m_bms.voltGap.cutOffValue >CEL_GAP_MAX) m_bms.voltGap.cutOffValue = INIT_VOLT_MAXGAP;
	
	m_bms.voltGap.cutOffTime		= eepromReadWord(54);
	if( m_bms.voltGap.cutOffTime <TIME_MIN || m_bms.voltGap.cutOffTime >TIME_MAX) m_bms.voltGap.cutOffTime = INIT_VOLT_MAXGAPTIME;

	
	m_bms.standard0Pro			= (float)eepromReadWord(56) / 100.0;
	if( m_bms.standard0Pro <SOC_MIN || m_bms.standard0Pro >SOC_MAX) m_bms.standard0Pro = INIT_STANDARD_0PRO;
	
	m_bms.standard20Pro 		= (float)eepromReadWord(58) / 100.0;
	if( m_bms.standard20Pro <SOC_MIN || m_bms.standard20Pro  >SOC_MAX) m_bms.standard20Pro = INIT_STANDARD_20PRO;
	
	m_bms.standard40Pro 		= (float)eepromReadWord(60) / 100.0;
	if( m_bms.standard40Pro <SOC_MIN || m_bms.standard40Pro >SOC_MAX) m_bms.standard40Pro = INIT_STANDARD_40PRO;
	
	m_bms.standard60Pro 		= (float)eepromReadWord(62) / 100.0;
	if( m_bms.standard60Pro <SOC_MIN || m_bms.standard60Pro >SOC_MAX) m_bms.standard60Pro = INIT_STANDARD_60PRO;
	
	m_bms.standard80Pro 		= (float)eepromReadWord(64) / 100.0;
	if( m_bms.standard80Pro <SOC_MIN || m_bms.standard80Pro >SOC_MAX) m_bms.standard80Pro = INIT_STANDARD_80PRO;
	
	m_bms.standard100Pro		= (float)eepromReadWord(66) / 100.0;
	if( m_bms.standard100Pro <SOC_MIN || m_bms.standard100Pro >SOC_MAX) m_bms.standard100Pro = INIT_STANDARD_100PRO;
	
	m_bms.cellNem				= eepromReadWord(68);
	if( m_bms.cellNem <CELL_NUM_MIN || m_bms.cellNem >CELL_NUM_MAX) m_bms.cellNem = INIT_CELLNUM;
	
	m_bms.lifeSpan				= (float)eepromReadWord(70) / 100.0;
	if( m_bms.lifeSpan <-1 || m_bms.lifeSpan >100) m_bms.lifeSpan = INIT_LIFESPAN;
	
	m_bms.relayStatus			= eepromReadWord(72);
	if( m_bms.relayStatus <RELAY_STATUS_MIN || m_bms.relayStatus >RELAY_STATUS_MAX) m_bms.relayStatus = INIT_RELAYSTATUS;
	
	m_bms.canDivceId			= eepromReadWord(74);
	if( m_bms.canDivceId <CAN_ID_MIN || m_bms.canDivceId >CAN_ID_MAX) m_bms.canDivceId = INIT_CANDIVCEID;

}

void Relay_Staus_Init()
{
	static uint8_t ones = 0;
	if(HAL_GetTick()>5000 && ones == 0)
	{
		ones = 1;
		if(m_bms.relayStatus && m_bms.fault == 0) 
		{
			Relay_On();
		}
		else 
		{
			Relay_Off();
		}
	}

}

void Flash_All_Write2()
{
	eepromWriteWord(0, (uint16_t )TOTAL_IC);	//int
	eepromWriteWord(2, (uint16_t )m_bms.ntcNum); // 

	eepromWriteWord(4, (uint16_t )(m_bms.OCV.cutOffValue*100));
	eepromWriteWord(6, (uint16_t )(m_bms.OCV.releseValue*100));
	eepromWriteWord(8,(uint16_t )m_bms.OCV.cutOffTime);
	eepromWriteWord(10,(uint16_t )(m_bms.OCVTotal.cutOffValue*10));
	eepromWriteWord(12,(uint16_t )(m_bms.OCVTotal.releseValue*10));
	eepromWriteWord(14,(uint16_t )m_bms.OCVTotal.cutOffTime);


	eepromWriteWord(16,(uint16_t )(m_bms.ODCV.cutOffValue*100));
	eepromWriteWord(18,(uint16_t )(m_bms.ODCV.releseValue*100));
	eepromWriteWord(20,(uint16_t )m_bms.ODCV.cutOffTime);
	eepromWriteWord(22,(uint16_t )(m_bms.ODCVTotal.cutOffValue*10));
	eepromWriteWord(24,(uint16_t )(m_bms.ODCVTotal.releseValue*10));
	eepromWriteWord(26,(uint16_t )m_bms.ODCVTotal.cutOffTime);

	eepromWriteWord(28,(uint16_t )m_bms.chargeSensor);
	eepromWriteWord(30,(uint16_t )(m_bms.currnt.cutOffValue*100));
	eepromWriteWord(32,(uint16_t )m_bms.currnt.cutOffTime);
	eepromWriteWord(34,(uint16_t )m_bms.dischargeSensor);
	eepromWriteWord(36,(uint16_t )(m_bms.discurrnt.cutOffValue*100));
	eepromWriteWord(38,(uint16_t )m_bms.discurrnt.cutOffTime);

	eepromWriteWord(40,(uint16_t )(m_bms.tempOver.cutOffValue*100));
	eepromWriteWord(42,(uint16_t )(m_bms.tempOver.releseValue*100));
	eepromWriteWord(44,(uint16_t )m_bms.tempOver.cutOffTime);
	eepromWriteWord(46,(uint16_t )(m_bms.tempUnder.cutOffValue*100));
	eepromWriteWord(48,(uint16_t )(m_bms.tempUnder.releseValue*100));
	eepromWriteWord(50,(uint16_t )m_bms.tempUnder.cutOffTime);

	eepromWriteWord(52,(uint16_t )(m_bms.voltGap.cutOffValue*100));
	eepromWriteWord(54,(uint16_t )m_bms.voltGap.cutOffTime);

	eepromWriteWord(56,(uint16_t )(m_bms.standard0Pro*100) );
	eepromWriteWord(58,(uint16_t )(m_bms.standard20Pro*100));
	eepromWriteWord(60,(uint16_t )(m_bms.standard40Pro*100));
	eepromWriteWord(62,(uint16_t )(m_bms.standard60Pro*100));
	eepromWriteWord(64,(uint16_t )(m_bms.standard80Pro*100));
	eepromWriteWord(66,(uint16_t )(m_bms.standard100Pro*100));	
	eepromWriteWord(68,(uint16_t )m_bms.cellNem);
	eepromWriteWord(70,(uint16_t )(m_bms.lifeSpan*100) );
	eepromWriteWord(72,(uint16_t )m_bms.relayStatus);
	eepromWriteWord(74,(uint16_t )m_bms.canDivceId);

}

void Flash_All_Write()
{
//	hal_flash_erase(0);
//	Flash_Write((uint32_t )TOTAL_IC,0);	//int
//	Flash_Write((uint32_t )m_bms.ntcNum,1); // 
//
//	Flash_Write((uint32_t )(m_bms.OCV.cutOffValue*100),2);
//	Flash_Write((uint32_t )(m_bms.OCV.releseValue*100),3);
//	Flash_Write((uint32_t )m_bms.OCV.cutOffTime,4);
//	Flash_Write((uint32_t )(m_bms.OCVTotal.cutOffValue*100),5);
//	Flash_Write((uint32_t )(m_bms.OCVTotal.releseValue*100),6);
//	Flash_Write((uint32_t )m_bms.OCVTotal.cutOffTime,7);
//
//
//	Flash_Write((uint32_t )(m_bms.ODCV.cutOffValue*100),8);
//	Flash_Write((uint32_t )(m_bms.ODCV.releseValue*100),9);
//	Flash_Write((uint32_t )m_bms.ODCV.cutOffTime,10);
//	Flash_Write((uint32_t )(m_bms.ODCVTotal.cutOffValue*100),11);
//	Flash_Write((uint32_t )(m_bms.ODCVTotal.releseValue*100),12);
//	Flash_Write((uint32_t )m_bms.ODCVTotal.cutOffTime,13);
//
//	Flash_Write((uint32_t )m_bms.chargeSensor,14);
//	Flash_Write((uint32_t )(m_bms.chargeMaxCurrnt*100),15);
//	Flash_Write((uint32_t )m_bms.chargeCutOffTime,16);
//	Flash_Write((uint32_t )m_bms.dischargeSensor,17);
//	Flash_Write((uint32_t )(m_bms.dischargeMaxCurrnt*100),18);
//	Flash_Write((uint32_t )m_bms.dischargeCutOffTime,19);
//
//	Flash_Write((uint32_t )(m_bms.tempOver.cutOffValue*100),20);
//	Flash_Write((uint32_t )(m_bms.tempOver.releseValue*100),21);
//	Flash_Write((uint32_t )m_bms.tempOver.cutOffTime,22);
//	Flash_Write((uint32_t )(m_bms.tempUnder.cutOffValue*100),23);
//	Flash_Write((uint32_t )(m_bms.tempUnder.releseValue*100),24);
//	Flash_Write((uint32_t )m_bms.tempUnder.cutOffTime,25);
//
//	Flash_Write((uint32_t )(m_bms.voltMaxGap*100),26);
//	Flash_Write((uint32_t )m_bms.voltMaxGapTime,27);
//
//	Flash_Write((uint32_t )(m_bms.standard0Pro*100) ,28);
//	Flash_Write((uint32_t )(m_bms.standard20Pro*100),29);
//	Flash_Write((uint32_t )(m_bms.standard40Pro*100),30);
//	Flash_Write((uint32_t )(m_bms.standard60Pro*100),31);
//	Flash_Write((uint32_t )(m_bms.standard80Pro*100) ,32);
//	Flash_Write((uint32_t )(m_bms.standard100Pro*100) ,33);	
//	Flash_Write((uint32_t )m_bms.cellNem,34);
//	Flash_Write((uint32_t )(m_bms.lifeSpan*100) ,35);
//	Flash_Write((uint32_t )m_bms.relayStatus,36);
//	Flash_Write((uint32_t )m_bms.canDivceId,37);
}

void BMS_Init_Temp()
{
	m_bms.OCV.cutOffValue = 4.2;
	m_bms.OCV.cutOffTime= 3000;
	m_bms.OCV.releseValue = 4.19;
	m_bms.OCV.flag = 0;

	m_bms.OCVTotal.cutOffValue = 63; //total은 서브보드 갯수에 따라서 달라져아함
	m_bms.OCVTotal.cutOffTime= 3000;
	m_bms.OCVTotal.releseValue = 62.9;
	m_bms.OCVTotal.flag = 0;

	m_bms.ODCV.cutOffValue = 3.0;
	m_bms.ODCV.cutOffTime= 3000;
	m_bms.ODCV.releseValue = 3.1;
	m_bms.ODCV.flag = 0;

	m_bms.ODCVTotal.cutOffValue = 45;
	m_bms.ODCVTotal.cutOffTime= 3000;
	m_bms.ODCVTotal.releseValue = 46;
	m_bms.ODCVTotal.flag = 0;

	m_bms.tempOver.cutOffValue = 70;
	m_bms.tempOver.cutOffTime= 3000;
	m_bms.tempOver.releseValue = 69;
	m_bms.tempOver.flag = 0;

	m_bms.tempUnder.cutOffValue = 1;
	m_bms.tempUnder.cutOffTime= 3000;
	m_bms.tempUnder.releseValue = 2;
	m_bms.tempUnder.flag = 0;

	m_bms.voltGap.cutOffValue = 2;
	m_bms.voltGap.cutOffTime = 3000;
	m_bms.voltGap.flag = 0;

	m_bms.standard0Pro = 3.2;
	m_bms.standard20Pro = 3.543;
	m_bms.standard40Pro = 3.667;
	m_bms.standard60Pro = 3.826;
	m_bms.standard80Pro = 3.979;
	m_bms.standard100Pro = 4.1;

	m_bms.chargeSensor = 200;
	m_bms.chargeCurrnt = 0;
	m_bms.currnt.cutOffValue =99;
	m_bms.currnt.cutOffTime =3000;
	m_bms.currnt.flag = 0;
	
	m_bms.dischargeSensor = 800;
	m_bms.dischargeCurrnt = 0;
	m_bms.discurrnt.cutOffValue =800;
	m_bms.discurrnt.cutOffTime = 3000;
	m_bms.discurrnt.flag = 0;


	m_bms.voltDsp = 1;
	m_bms.tempDsp = 1;
	m_bms.currntDsp = 1;

	m_bms.lifeSpan = 100.0;
	m_bms.relayStatus = 0;

	m_bms.cellNem = 5;
	TOTAL_IC = 3;
	m_bms.ntcNum = 2;
	m_bms.canDivceId = 1;

}
float xxddd = 3.91;
void BMS_Init()
{
	m_bms.OCV.cutOffValue = 5;
	m_bms.OCV.cutOffTime= 3000;
	m_bms.OCV.releseValue = 3;
	m_bms.OCV.flag = 0;

	m_bms.OCVTotal.cutOffValue = 100; //total은 서브보드 갯수에 따라서 달라져아함
	m_bms.OCVTotal.cutOffTime= 3000;
	m_bms.OCVTotal.releseValue = 90;
	m_bms.OCVTotal.flag = 0;

	m_bms.ODCV.cutOffValue = 1;
	m_bms.ODCV.cutOffTime= 3000;
	m_bms.ODCV.releseValue = 2;
	m_bms.ODCV.flag = 0;

	m_bms.ODCVTotal.cutOffValue = 70;
	m_bms.ODCVTotal.cutOffTime= 3000;
	m_bms.ODCVTotal.releseValue = 80;
	m_bms.ODCVTotal.flag = 0;

	m_bms.tempOver.cutOffValue = 35;
	m_bms.tempOver.cutOffTime= 3000;
	m_bms.tempOver.releseValue = 30;
	m_bms.tempOver.flag = 0;

	m_bms.tempUnder.cutOffValue = 10;
	m_bms.tempUnder.cutOffTime= 3000;
	m_bms.tempUnder.releseValue = 15;
	m_bms.tempUnder.flag = 0;

	m_bms.voltGap.cutOffValue = 2;
	m_bms.voltGap.cutOffTime = 3000;
	m_bms.voltGap.flag = 0;

	m_bms.standard0Pro = 3.2;
	m_bms.standard20Pro = 3.543;
	m_bms.standard40Pro = 3.667;
	m_bms.standard60Pro = 3.826;
	m_bms.standard80Pro = 3.979;
	m_bms.standard100Pro = 4.1;

	m_bms.chargeSensor = 100;
	m_bms.chargeCurrnt = 0;
	m_bms.currnt.cutOffValue =100;
	m_bms.currnt.cutOffTime =3000;
	m_bms.currnt.flag = 0;
	
	m_bms.dischargeSensor = 500;
	m_bms.dischargeCurrnt = 0;
	m_bms.discurrnt.cutOffValue =500;
	m_bms.discurrnt.cutOffTime = 3000;
	m_bms.discurrnt.flag = 0;

	m_bms.ntcNum = 2;

	m_bms.voltDsp = 1;
	m_bms.tempDsp = 1;
	m_bms.currntDsp = 1;

	m_bms.cellNem = 12;
	m_bms.lifeSpan = 100.0;
	m_bms.relayStatus = 0;
	m_bms.canDivceId = 0;
//===================================================

//	for (int i = 0; i < 2; i++)
//	{
//		for (int j = 0; j < 12; j++)
//		{
//				cell_codes[i][j] = xxddd;
//		}
//	}
////
//	temps[0][0] = 22;
//	temps[0][1] = 22;
//
//	temps[1][0] = 22;
//	temps[1][1] = 22;
//
//	m_bms.tempMain = 22;

}
void Compare_Over(float data, SETTING_VALUE_T * setting ,uint8_t dev, uint8_t num)
{

	if(data> setting->cutOffValue)
	{
		if(setting->timeStamp[dev][num] == 0)setting->timeStamp[dev][num] = HAL_GetTick();
	}
	else
	{
		setting->timeStamp[dev][num] = 0;
	}
	
	if(data< setting->releseValue && setting->flagBuff[dev][num] == 1)
	{
		setting->flagBuff[dev][num] = 0;
		setting->timeStamp[dev][num] = 0;
	}
	
	if(setting->timeStamp[dev][num] != 0 && HAL_GetTick() -setting->timeStamp[dev][num]> setting->cutOffTime)
	{
		setting->flagBuff[dev][num] = 1;
		setting->timeStamp[dev][num] = 0;
	}

}

void Compare_Over_Single(float data, SETTING_VALUE_SIG * setting)
{

	if(data> setting->cutOffValue)
	{
		if(setting->timeStamp == 0)setting->timeStamp = HAL_GetTick();
	}
	else
	{
		setting->timeStamp = 0;
		setting->flag = 0;
	}
	
	
	if(setting->timeStamp != 0 && HAL_GetTick() -setting->timeStamp> setting->cutOffTime)
	{
		setting->flag = 1;
		setting->timeStamp = 0;
	}

}

void Compare_Under(float data, SETTING_VALUE_T * setting ,uint8_t dev, uint8_t num )
{

	if(data< setting->cutOffValue)
	{
		if(setting->timeStamp[dev][num] == 0)setting->timeStamp[dev][num] = HAL_GetTick();
	}
	else
	{
		setting->timeStamp[dev][num] = 0;
	}
	
	if(data> setting->releseValue && setting->flagBuff[dev][num] == 1)
	{
		setting->flagBuff[dev][num] = 0;
		setting->timeStamp[dev][num] = 0;
	}
	
	if(setting->timeStamp[dev][num] != 0 && HAL_GetTick() -setting->timeStamp[dev][num]> setting->cutOffTime)
	{
		setting->flagBuff[dev][num] = 1;
		setting->timeStamp[dev][num] = 0;
	}

}




void BMS_ChargVoltage_Warning()
{
	uint8_t overCnt = 0, under = 0;
	float voltSum = 0;
	static uint8_t relayOff1 = 0;
	static uint8_t relayOff2 = 0;
	for (int i = 0; i < TOTAL_IC; i++)
	{
		for (int j = 0; j < m_bms.cellNem; j++)
		{
			Compare_Over(cell_codes[i][j], &m_bms.OCV, i, j);
			Compare_Under(cell_codes[i][j], &m_bms.ODCV, i, j);
			if(m_bms.OCV.flagBuff[i][j] == 1) overCnt++;
			if(m_bms.ODCV.flagBuff[i][j] == 1) under++;

			voltSum += cell_codes[i][j];
		}

	}	

	if(overCnt != 0) 
	{
		BMS_SET_ERR0R(0,WARNIG_MODULE_OVP);
		BMS_SET_ERR0R(4,FAULT_MODULE_OVP);
		m_bms.OCV.flag = 1;
		Relay_Off();
		relayOff1 = 1;
	}
	else 
	{
		BMS_CLEAR_ERR0R(0,WARNIG_MODULE_OVP);
		BMS_CLEAR_ERR0R(4,FAULT_MODULE_OVP);
		m_bms.OCV.flag = 0;
		if(relayOff1) 
		{
			relayOff1 = 0;
			Relay_On();
		}
	}

	if(under != 0) 
	{
		BMS_SET_ERR0R(0,WARNIG_MODULE_UVP);
		m_bms.ODCV.flag = 1;
	}
	else
	{
		BMS_CLEAR_ERR0R(0,WARNIG_MODULE_UVP);
		m_bms.ODCV.flag = 0;
	}
	
	Compare_Over(voltSum, &m_bms.OCVTotal, 0, 0);
	Compare_Under(voltSum, &m_bms.ODCVTotal, 0, 0);

	if(m_bms.OCVTotal.flagBuff[0][0])
	{
		BMS_SET_ERR0R(4,FAULT_OVP);
		BMS_SET_ERR0R(0,WARNIG_OVP);
		m_bms.OCVTotal.flag = 1;	
		Relay_Off();
		relayOff2 = 1;
	}
	else 
	{
		BMS_CLEAR_ERR0R(4,FAULT_OVP);
		BMS_CLEAR_ERR0R(0,WARNIG_OVP);
		m_bms.OCVTotal.flag = 0;
		if(relayOff2) 
		{
			relayOff2 = 0;
			Relay_On();
		}
	}
	
	if(m_bms.ODCVTotal.flagBuff[0][0])
	{
		BMS_SET_ERR0R(1,WARNIG_UVP);
		m_bms.ODCVTotal.flag = 1;
	}
	else
	{
		BMS_CLEAR_ERR0R(1,WARNIG_UVP);
		m_bms.ODCVTotal.flag = 0;
	}
}




void BMS_Temperature_Warning()
{
	uint8_t overTempCnt = 0, underTempCnt = 0;
	
	for(int i =0 ;i < TOTAL_IC;i++)
	{
		for(int j =0 ;j < 2;j++)
		{
			Compare_Over(temps[i][j], &m_bms.tempOver, i, j);
			Compare_Under(temps[i][j], &m_bms.tempUnder, i, j);
			if(m_bms.tempOver.flagBuff[i][j] == 1) overTempCnt++;
			if(m_bms.tempUnder.flagBuff[i][j] == 1) underTempCnt++;
			
		}
	}
	
	if(overTempCnt != 0) 
	{
		BMS_SET_ERR0R(0,WARNIG_MODULE_C_OTP);
		m_bms.tempOver.flag = 1;
	}
	else 
	{
		BMS_CLEAR_ERR0R(0,WARNIG_MODULE_C_OTP);
		m_bms.tempOver.flag = 0;
	}
	
	if(underTempCnt != 0) 
	{
		BMS_SET_ERR0R(0,WARNIG_MODULE_C_UTP);
		m_bms.tempUnder.flag = 1;
	}
	else 
	{
		BMS_CLEAR_ERR0R(0,WARNIG_MODULE_C_UTP);
		m_bms.tempUnder.flag = 0;
	}


	Compare_Over(m_bms.tempMain, &m_bms.tempOver, 0, 2);
	if(m_bms.tempOver.flagBuff[0][2] == 1) 
	{
		BMS_SET_ERR0R(2,WARNIG_AUX_OTP);
		m_bms.tempMainOverFlag = 1;
	}
	else 
	{
		BMS_CLEAR_ERR0R(2,WARNIG_AUX_OTP);
		m_bms.tempMainOverFlag = 0;
	}
}


void BMS_Currnt_Warning()
{
	uint8_t flag = 0;
	static uint8_t relayOff1 = 0;
	static uint8_t relayOff2 = 0;


	Compare_Over_Single(m_bms.chargeCurrnt,&m_bms.currnt);
	if(m_bms.currnt.flag)
	{
		BMS_SET_ERR0R(5,FAULT_C_OCP);
		BMS_SET_ERR0R(1,WARNIG_C_OCP);	
		flag = 1;
		Relay_Off();
		relayOff1 = 1;
	}
	else
	{
		BMS_CLEAR_ERR0R(5,FAULT_C_OCP);
		BMS_CLEAR_ERR0R(1,WARNIG_C_OCP);		
		if(relayOff1)
		{
			relayOff1 = 0;
			Relay_On();
		}
	}

	Compare_Over_Single(m_bms.dischargeCurrnt,&m_bms.discurrnt);
	if(m_bms.discurrnt.flag)
	{
		BMS_SET_ERR0R(5,FAULT_C_OCP);
		BMS_SET_ERR0R(1,WARNIG_C_OCP);
		Relay_Off();
		relayOff2 = 1;
	}
	else
	{
		if(flag == 0)
		{
			BMS_CLEAR_ERR0R(5,FAULT_C_OCP);
			BMS_CLEAR_ERR0R(1,WARNIG_C_OCP);	
			if(relayOff2)
			{
				relayOff2 = 0;
				Relay_On();
			}
		}
	}

}


int static compare (const void* first, const void* second)
{
    if (*(int*)first > *(int*)second)
        return 1;
    else if (*(int*)first < *(int*)second)
        return -1;
    else
        return 0;
}

//uint8_t minPos = 0, maxPos = 0;
void BMS_Voltage_Gap_Warrnig()
{
	float minV = 1000.0, maxV = 0;
	float sortV[180] = {0,};
	static uint8_t relayOff1 = 0;
	
	memcpy(sortV,cell_codes, (TOTAL_IC*m_bms.cellNem)*sizeof(float));
	qsort(sortV, TOTAL_IC*m_bms.cellNem, sizeof(float), compare);

	minV = sortV[0];
	maxV = sortV[TOTAL_IC*m_bms.cellNem-1];
	
	Compare_Over_Single(maxV -minV,&m_bms.voltGap);
	if(m_bms.voltGap.flag)
	{
		BMS_SET_ERR0R(0,WARNIG_MODULE_DIFFERENCE);	
		Relay_Off();
		relayOff1 = 1;
	}
	else
	{
		BMS_CLEAR_ERR0R(0,WARNIG_MODULE_DIFFERENCE);		
		if(relayOff1)
		{
			relayOff1 = 0;
			Relay_On();
		}
	}



	
}


float voltage = 0;
float BMS_SOC_Calive()
{
	float buffTemp[101] = {0,};
	float soc = 0;
	float socMagin = (-m_bms.chargeCurrnt/733) + (m_bms.dischargeCurrnt/733) ;
	voltage = m_bms.voltCellAve + socMagin; //0%
	
	buffTemp[0] = m_bms.standard0Pro; //0%
	buffTemp[20] = m_bms.standard20Pro; //20%
	buffTemp[40] = m_bms.standard40Pro; //40%
	buffTemp[60] = m_bms.standard60Pro; //60%
	buffTemp[80] = m_bms.standard80Pro; //80%
	buffTemp[100] = m_bms.standard100Pro; //100%


	for(int i =1 ;i < 20;i++)
	{
		buffTemp[i] = m_bms.standard0Pro + ((m_bms.standard20Pro -m_bms.standard0Pro)/20)*i;
		buffTemp[i+20] = m_bms.standard20Pro + ((m_bms.standard40Pro -m_bms.standard20Pro)/20)*i;
		buffTemp[i+40] = m_bms.standard40Pro + ((m_bms.standard60Pro -m_bms.standard40Pro)/20)*i;
		buffTemp[i+60] = m_bms.standard60Pro + ((m_bms.standard80Pro -m_bms.standard60Pro)/20)*i;
		buffTemp[i+80] = m_bms.standard80Pro + ((m_bms.standard100Pro -m_bms.standard80Pro)/20)*i;
	}


	int i = 0;
	for(i =0 ;i < 101;i++)
	{
		if(voltage < buffTemp[i]) break;
	}
	m_bms.soc = (i-1);

	return soc;
}

void BMS_SOC_Config()
{
	BMS_SOC_Calive();
}



uint8_t BMS_ErrBuff[8] = {0,};

void BMS_SET_ERR0R(uint8_t num, uint8_t error)
{
	BMS_ErrBuff[num] |= (1<<error); 
}

void BMS_CLEAR_ERR0R(uint8_t num, uint8_t error)
{
	BMS_ErrBuff[num] &= ~(1<<error); 
}

void BMS_Err_Config()
{

	if(BMS_ErrBuff[0] != 0 ||BMS_ErrBuff[1] != 0 ||BMS_ErrBuff[2] != 0 ||BMS_ErrBuff[3] != 0 ||BMS_ErrBuff[4] != 0 || BMS_ErrBuff[5] != 0 || BMS_ErrBuff[6] != 0 || BMS_ErrBuff[7] != 0)
	{
		m_bms.fault = 1;
		Buzzer_On(300);
	}
	else
	{
		m_bms.fault = 0;
	}
}

uint32_t calculateExponential(double x) {
//    double coefficient = 245.64;
//    double exponent = -0.209;
//	double coefficient = 37.604;
//	double exponent = -0.042;
	double coefficient = 29.288;
	double exponent = -0.038;



    double R1 = 3.0, R2 = 0.0;
    double Vout = 0, Vcc = 3.3;
    uint32_t VoutAdc = 0;
    R2 =  coefficient * exp(exponent * x);

    Vout = (Vcc * R2)/(R1+R2);

    VoutAdc = (uint32_t )((Vout/Vcc)*4095);
    return VoutAdc;
}

uint32_t Temp_calculateExponential_minus40_0(double x) {
	double coefficient = 31.492;
	double exponent = -0.06;
	
    double R1 = 3.0, R2 = 0.0;
    double Vout = 0, Vcc = 3.3;
    uint32_t VoutAdc = 0;

    
    R2 =  coefficient * exp(exponent * (x/10));

    Vout = (Vcc * R2)/(R1+R2);

    VoutAdc = (uint32_t )((Vout/Vcc)*4095);
    return VoutAdc;
}


uint32_t Temp_calculateExponential_0_30(double x) {
	double coefficient = 32.459;
	double exponent = -0.047;

    double R1 = 3.0, R2 = 0.0;
    double Vout = 0, Vcc = 3.3;
    uint32_t VoutAdc = 0;

    
    R2 =  coefficient * exp(exponent * (x/10));

    Vout = (Vcc * R2)/(R1+R2);

    VoutAdc = (uint32_t )((Vout/Vcc)*4095);
    return VoutAdc;
}

uint32_t Temp_calculateExponential_30_80(double x) {
	double coefficient = 23.324;
	double exponent = -0.037;

    double R1 = 3.0, R2 = 0.0;
    double Vout = 0, Vcc = 3.3;
    uint32_t VoutAdc = 0;

    
    R2 =  coefficient * exp(exponent * (x/10));

    Vout = (Vcc * R2)/(R1+R2);

    VoutAdc = (uint32_t )((Vout/Vcc)*4095);
    return VoutAdc;
}

uint32_t Temp_calculateExponential_80_120(double x) {
	double coefficient = 12.41;
	double exponent = -0.029;

    double R1 = 3.0, R2 = 0.0;
    double Vout = 0, Vcc = 3.3;
    uint32_t VoutAdc = 0;

    
    R2 =  coefficient * exp(exponent * (x/10));

    Vout = (Vcc * R2)/(R1+R2);

    VoutAdc = (uint32_t )((Vout/Vcc)*4095);
    return VoutAdc;
}


void Main_Temp_Config()
{
	uint32_t tempNow = Temp_Get();
	static uint32_t timeStemp = 0;
	uint32_t tempStep = 0;
	int temperatureNow = 0;
	
	if(HAL_GetTick() - timeStemp>500)
	{
		timeStemp = HAL_GetTick();

		for(int i = -400 ;i < 0; i++)
		{
			tempStep = Temp_calculateExponential_minus40_0(i);
			if(tempNow > tempStep)
			{
				temperatureNow = i;
				m_bms.tempMain = (float)temperatureNow/10;
				return;
			}	
		}
		for(int i = 0 ;i < 300; i++)
		{
			tempStep = Temp_calculateExponential_0_30(i);
			if(tempNow > tempStep)
			{
				temperatureNow = i;
				m_bms.tempMain = (float)temperatureNow/10;
				return;
			}	
		}
		for(int i = 300 ;i < 800; i++)
		{
			tempStep = Temp_calculateExponential_30_80(i);
			if(tempNow > tempStep)
			{
				temperatureNow = i;
				m_bms.tempMain = (float)temperatureNow/10;
				return;
			}	
		}
		for(int i = 800 ;i < 1200; i++)
		{
			tempStep = Temp_calculateExponential_80_120(i);
			if(tempNow > tempStep)
			{
				temperatureNow = i;
				m_bms.tempMain = (float)temperatureNow/10;
				return;
			}	
		}		
		
	}
}







void BMS_Warnig_Config()
{

	BMS_ChargVoltage_Warning();
	BMS_Temperature_Warning();
	BMS_Voltage_Gap_Warrnig();
	BMS_Currnt_Warning();
	BMS_Err_Config();
}

void BMS_Temp_Config()
{
	LTC6803_sttmpad();
	LTC6803_rdtmp(TOTAL_IC, temp_temp_codes1);
	VoltToTemp();
	Main_Temp_Config();
}

void BMS_Voltage_Config()
{
	init_cfg1();
	LTC6803_wrcfg(TOTAL_IC, tx_cfg);
	HAL_Delay(5);
	LTC6803_stcvad();
	HAL_Delay(15);
	LTC6803_rdcv(TOTAL_IC,temp_cell_codes);
	
	for (int i = 0; i < TOTAL_IC; i++)
	{
		for (int j = 0; j < 12; j++)
		{
				cell_codes[i][j] = temp_cell_codes[i][j] * 0.0015;
		}
	}
}
void BMS_Config()
{
	static uint32_t timeStemp = 0;

	Relay_Staus_Init();
	
	if(HAL_GetTick() - timeStemp > 300)
	{
		BMS_Voltage_Config();
		BMS_Warnig_Config();
		BMS_Temp_Config();
		Crrunt_Config();
		BMS_SOC_Config();

		timeStemp = HAL_GetTick();
	}
	
}

void Buzzer_On(uint16_t data)
{
	BUZZER_ON();
	m_bms.buzzerOnFlag = 1;
	m_bms.buzzerOnTime = data;
}

void eepromWriteByte(unsigned int eeaddress, uint8_t  data)
{
    uint8_t aTxBuffer[3];

    aTxBuffer[0] = (unsigned char) ((eeaddress & 0xFF00) >> 8); //MSB
    aTxBuffer[1] = (unsigned char) (eeaddress & 0x00FF);	  //LSB
    aTxBuffer[2] = (unsigned char) (data);

    HAL_I2C_Master_Transmit(&hi2c2, (unsigned char) 0x50 << 1, aTxBuffer, 3, 1000);

    //	HAL_I2C_Master_Transmit_DMA(&hi2c1, (unsigned char)0x50<<1, (unsigned char*)aTxBuffer, 3);
    //	while (HAL_I2C_GetState(&hi2c1) != HAL_I2C_STATE_READY)
    //	{
    //	}
}
void eepromWriteWord(unsigned int eeaddresspage, uint16_t  data)
{
    uint8_t aTxBuffer[34] = { 0 };



    aTxBuffer[0] = (unsigned char) ((eeaddresspage & 0xFF00) >> 8); //MSB
    aTxBuffer[1] = (unsigned char) (eeaddresspage & 0x00FF);	  //LSB
	aTxBuffer[2] = (data >>8)&0xff;
	aTxBuffer[3] = (data)&0xff;


    HAL_I2C_Master_Transmit(&hi2c2, (unsigned char) 0x50 << 1, (unsigned char*) aTxBuffer, 4, 1000);
	HAL_Delay(10);

}

void eepromWriteWord_Minus(unsigned int eeaddresspage, float  data)
{
    uint8_t aTxBuffer[34] = { 0 };
	

	if(data<0)
	{
		data *= -1;
		
	    aTxBuffer[0] = (unsigned char) ((eeaddresspage & 0xFF00) >> 8); //MSB
	    aTxBuffer[1] = (unsigned char) (eeaddresspage & 0x00FF);	  //LSB
		aTxBuffer[2] = (((uint16_t )data >>8)&0xff)|0x80;
		aTxBuffer[3] = ((uint16_t )data)&0xff;

	}
	else
	{
	    aTxBuffer[0] = (unsigned char) ((eeaddresspage & 0xFF00) >> 8); //MSB
	    aTxBuffer[1] = (unsigned char) (eeaddresspage & 0x00FF);	  //LSB
		aTxBuffer[2] = ((uint16_t )data >>8)&0xff;
		aTxBuffer[3] = ((uint16_t )data)&0xff;
	}

    HAL_I2C_Master_Transmit(&hi2c2, (unsigned char) 0x50 << 1, (unsigned char*) aTxBuffer, 4, 1000);
	HAL_Delay(10);

}


uint8_t eepromReadByte(unsigned int eeaddress)
{
    uint8_t aTxBuffer[2] = {0,};
    uint8_t aRxBuffer;

    aTxBuffer[0] = (unsigned char) ((eeaddress & 0xFF00) >> 8); //MSB
    aTxBuffer[1] = (unsigned char) (eeaddress & 0x00FF);	  //LSB

    HAL_I2C_Master_Transmit(&hi2c2, (unsigned char) 0x50 << 1,aTxBuffer, 2,1000);
    while (HAL_I2C_GetState(&hi2c2) != HAL_I2C_STATE_READY)
    {
    }
    HAL_I2C_Master_Receive(&hi2c2, (unsigned char) 0x50 << 1,&aRxBuffer, 1,1000);
    while (HAL_I2C_GetState(&hi2c2) != HAL_I2C_STATE_READY)
    {
    }

    return aRxBuffer;
}

uint16_t eepromReadWord(unsigned int eeaddress)
{
    uint8_t aTxBuffer[2] = {0,};
    uint8_t aRxBuffer[2] = {0,};
	uint16_t readWord = 0;
    aTxBuffer[0] = (unsigned char) ((eeaddress & 0xFF00) >> 8); //MSB
    aTxBuffer[1] = (unsigned char) (eeaddress & 0x00FF);	  //LSB

    HAL_I2C_Master_Transmit(&hi2c2, (unsigned char) 0x50 << 1,  aTxBuffer, 2, 1000);
    
    //	HAL_I2C_Master_Transmit_DMA(&hi2c1, (unsigned char)0x50<<1, (unsigned char*)aTxBuffer, 2);
    	while (HAL_I2C_GetState(&hi2c2) != HAL_I2C_STATE_READY)
    	{
    	}

    HAL_I2C_Master_Receive(&hi2c2, (unsigned char) 0x50 << 1,  aRxBuffer, 2, 1000);
    //	HAL_I2C_Master_Receive_DMA(&hi2c1, (unsigned char)0x50<<1, (unsigned char*)aRxBuffer, length);
    	while (HAL_I2C_GetState(&hi2c2) != HAL_I2C_STATE_READY)
    	{
    	}
    readWord = (aRxBuffer[0]<<8)|aRxBuffer[1];
    return readWord;
    HAL_Delay(10);
}


int eepromReadWord_Minus(unsigned int eeaddress)
{
    uint8_t aTxBuffer[2] = {0,};
    uint8_t aRxBuffer[2] = {0,};
	uint16_t readWord = 0;
	int trueData = 0;
    aTxBuffer[0] = (unsigned char) ((eeaddress & 0xFF00) >> 8); //MSB
    aTxBuffer[1] = (unsigned char) (eeaddress & 0x00FF);	  //LSB

    HAL_I2C_Master_Transmit(&hi2c2, (unsigned char) 0x50 << 1,  aTxBuffer, 2, 1000);
    
    //	HAL_I2C_Master_Transmit_DMA(&hi2c1, (unsigned char)0x50<<1, (unsigned char*)aTxBuffer, 2);
    	while (HAL_I2C_GetState(&hi2c2) != HAL_I2C_STATE_READY)
    	{
    	}

    HAL_I2C_Master_Receive(&hi2c2, (unsigned char) 0x50 << 1,  aRxBuffer, 2, 1000);
    //	HAL_I2C_Master_Receive_DMA(&hi2c1, (unsigned char)0x50<<1, (unsigned char*)aRxBuffer, length);
    	while (HAL_I2C_GetState(&hi2c2) != HAL_I2C_STATE_READY)
    	{
    	}
    readWord = (aRxBuffer[0]<<8)|aRxBuffer[1];

    trueData = (int)readWord;
    return trueData;
    HAL_Delay(10);

}


