//BMS.h

#ifndef BMS_H
#define BMS_H

/*  			include start  			*/

/*  			include end  			*/



/*  			define start  			*/
#define CURRNT_MIN	5.0
#define LIFE_SPAN_DEGREE	0.001

#define INIT_TOTAL_IC 		  		  3

#define INIT_OCV_CUTOFFVALUE 		  4.2
#define INIT_OCV_RELESEVALUE          4.19
#define INIT_OCV_CUTOFFTIME           3000
#define INIT_OCVTOTAL_CUTOFFVALUE     63
#define INIT_OCVTOTAL_RELESEVALUE     62.9
#define INIT_OCVTOTAL_CUTOFFTIME      3000

#define INIT_ODCV_CUTOFFVALUE         3.0
#define INIT_ODCV_RELESEVALUE         3.1
#define INIT_ODCV_CUTOFFTIME          3000
#define INIT_ODCVTOTAL_CUTOFFVALUE    45
#define INIT_ODCVTOTAL_RELESEVALUE    46
#define INIT_ODCVTOTAL_CUTOFFTIME     3000
                            
#define INIT_CHARGE_SENSOR            200
#define INIT_CHARGE_MAXCURRNT 		  99
#define INIT_CHARGE_CUTOFFTIME        3000
#define INIT_DISCHARGE_SENSOR         800
#define INIT_DISCHARGE_MAXCURRNT      800
#define INIT_DISCHARGE_CUTOFFTIME     3000
                            
#define INIT_TEMPOVER_CUTOFFVALUE     70
#define INIT_TEMPOVER_RELESEVALUE     69
#define INIT_TEMPOVER_CUTOFFTIME      3000
#define INIT_TEMPUNDER_CUTOFFVALUE    1
#define INIT_TEMPUNDER_RELESEVALUE    2
#define INIT_TEMPUNDER_CUTOFFTIME     3000
                              
#define INIT_VOLT_MAXGAP              2
#define INIT_VOLT_MAXGAPTIME          3000
                              
#define INIT_STANDARD_0PRO            3.2
#define INIT_STANDARD_20PRO           3.543
#define INIT_STANDARD_40PRO           3.667
#define INIT_STANDARD_60PRO           3.826
#define INIT_STANDARD_80PRO           3.979
#define INIT_STANDARD_100PRO 	      4.1
                              
#define INIT_CELLNUM                  5
#define INIT_LIFESPAN                 100
#define INIT_RELAYSTATUS              0
#define INIT_CANDIVCEID               1
#define INIT_NTCNUM              	  2


/*  			define end  			*/



/*  			enum start  			*/
typedef enum
{
	WARNIG_MODULE_OVP = 0, // 셀 고전압 보호동작
	WARNIG_MODULE_UVP = 1, //셀 저전압 보호동작
	WARNIG_MODULE_C_OTP = 2, //셀 고온 보호동작
	WARNIG_MODULE_C_UTP = 3, //셀 저온보호동작
	WARNIG_MODULE_DIFFERENCE = 6, //셀전압차 보호동작
	WARNIG_OVP = 7, //팩 과전압 보호동작
	
	WARNIG_UVP = 0, //팩 저전압 보호동작
	WARNIG_OTP = 1, //팩 고온 보호동작
	WARNIG_UTP = 2, //팩 저온 보호동작
	WARNIG_C_OCP = 3, //팩 과전류 보호동작
	
	WARNIG_AUX_OTP = 7, //AUX 고온 보호동작

	FAULT_MODULE_OVP = 0, // 셀 고전압 보호동작
	FAULT_MODULE_UVP = 1, //셀 저전압 보호동작
	FAULT_MODULE_DC_OTP = 2, //AUX 고온 보호동작
	FAULT_MODULE_DC_UTP = 3, //AUX 저온 보호동작
	FAULT_MODULE_C_OTP = 4, //셀 고온 보호동작
	FAULT_MODULE_C_UTP = 5, //셀 저온보호동작
	FAULT_MODULE_DIFFERENCE = 6, //셀전압차 보호동작
	FAULT_OVP = 7, //팩 과전압 보호동작
	
	FAULT_UVP = 0, //팩 저전압 보호동작
	FAULT_OTP = 1, //팩 고온 보호동작
	FAULT_UTP = 2, //팩 저온 보호동작
	FAULT_C_OCP = 3, //팩 과전류 보호동작
	
	FAULT_AUX_OTP = 0, //AUX 고온 보호동작
	
}ERROR_E;

typedef enum
{
	TEMP_MIN = -30,
	TEMP_MAX = 100,

	CELL_VOLT_MIN = -10,
	CELL_VOLT_MAX = 100,

	PACK_VOLT_MIN = 1,
	PACK_VOLT_MAX = 6500,

	CELL_NUM_MIN = 1,
	CELL_NUM_MAX = 12,

	SUB_NUM_MIN = 1,
	SUB_NUM_MAX = 16,

	NTC_NUM_MIN = 1,
	NTC_NUM_MAX = 2,

	CURRNT_ININT_MIN = 10,
	CURRNT_ININT_MAX = 1000,

	RELAY_STATUS_MIN = 0,
	RELAY_STATUS_MAX = 1,

	CAN_ID_MIN = 0,
	CAN_ID_MAX = 10,

	SOC_MIN = 0,
	SOC_MAX = 5,

	CEL_GAP_MIN = 1,
	CEL_GAP_MAX = 100,

	TIME_MIN = 500,
	TIME_MAX = 5000,
} MIN_MAX_E;
/*  			enum end  				*/



/*  			stuct start  			*/
typedef struct
{
	float cutOffValue;	  // COV
	uint32_t cutOffTime;  //	
	float releseValue;	  //
	uint8_t flag;
	uint8_t flagBuff[15][12];
	uint32_t timeStamp[15][12];
} SETTING_VALUE_T;


typedef struct
{
	float cutOffValue;	  // COV
	uint32_t cutOffTime;  //	
	uint32_t timeStamp;
	uint8_t flag;
} SETTING_VALUE_SIG;

typedef struct
{

	SETTING_VALUE_T OCV; 	
	SETTING_VALUE_T OCVTotal; 
	SETTING_VALUE_T ODCV; 
	SETTING_VALUE_T ODCVTotal;
	SETTING_VALUE_T tempOver;	
	SETTING_VALUE_T tempUnder;
	

	SETTING_VALUE_SIG voltGap;
	uint32_t dischargeSensor;
	float dischargeCurrnt;
	SETTING_VALUE_SIG currnt;
	uint32_t chargeSensor;
	float chargeCurrnt;
	SETTING_VALUE_SIG discurrnt;

	float voltCellMax;
	float voltCellMin;
	float voltCellAve;
	
	float tempMax;
	float tempMin;
	float tempAve;
	float tempMain;
	int tempMaxPos;
	int tempMinPos;
	uint8_t tempMainOverFlag;
	
	float standard0Pro;
	float standard20Pro;
	float standard40Pro;
	float standard60Pro;
	float standard80Pro;
	float standard100Pro;
	float soc;	

	float TotalVolt;
	uint8_t fault;
	uint32_t ntcNum;
	int bordVmaxPos;
	int bordVminPos;
	int maxVPos;
	int minVPos;

	uint8_t voltDsp;
	uint8_t tempDsp;
	uint8_t currntDsp;

	uint8_t buzzerOnFlag;
	uint8_t buzzerOnTime;

	uint32_t cellNem;

	float lifeSpan;
	uint8_t relayStatus;
	uint8_t relayStartTrig;
	uint32_t canDivceId;
} BMS_T;      
/*  			stuct end  				*/



/*  			function start  		*/
void Relay_On();
void Relay_Off();
void Flash_All_Read();
void BMS_SET_ERR0R(uint8_t num, uint8_t error);
void BMS_CLEAR_ERR0R(uint8_t num, uint8_t error);
void Main_Temp_Config();
void BMS_SOC_Config();
void BMS_Err_Config();
void BMS_Config();
void BMS_Init();
void Flash_All_Read();
void Flash_All_Write();
void Relay_Staus_Init();


void VoltToTemp();
void Buzzer_On(uint16_t data);
void eepromWriteByte(unsigned int eeaddress, uint8_t data);
uint8_t eepromReadByte(unsigned int eeaddress);
void eepromWriteWord(unsigned int eeaddresspage, uint16_t  data);
uint16_t eepromReadWord(unsigned int eeaddress);
void Flash_All_Write2();


/*  			function end  			*/



/*  			extern start  		    */
extern SPI_HandleTypeDef hspi1;
extern BMS_T m_bms;
extern uint8_t BMS_ErrBuff[8];
extern int TOTAL_IC;
/*  			extern end  			*/
#endif
