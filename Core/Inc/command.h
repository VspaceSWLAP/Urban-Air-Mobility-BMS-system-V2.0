//command.h

/*  			include start  			*/
#include "main.h"
#include <string.h>
#include <stdlib.h>
#include <stdarg.h>
#include <stdio.h>

#include "common.h"

/*  			include end  			*/



/*  			define start  			*/
#define COLOR_WHITE_STR    "\033[1;37m"
#define COLOR_RED_STR       "\033[1;31m"
#define COLOR_GREEN_STR    "\033[1;32m"
#define COLOR_YELLOW_STR  "\033[1;33m"
#define COLOR_BLUE_STR      "\033[1;34m"

#define DELET_LETTER           "\033[K"
#define CLEAR_SCR               "\033[2J"


/*  			define end  			*/

#define CMD_CR		0x0D
#define CMD_DELETE	0x08
#define CMD_ESC		0x1B//0x7F

/*  			enum start  			*/
typedef enum
{
	STEP1,
	STEP2,
	STEP3,
	STEP4,
	STEP5,
	STEP6,
	STEP7,
	STEP8,
	STEP9,
	STEP10,
	STEP11,
	STEP12,
	STEP13,
	STEP14,
	STEP15,
	
} STEP_E;

typedef enum
{
	MASTER_STEP,
	SETTING_STEP,
	OVERCHARGEPROTECTION_STEP,
	OVERDISCHARGEPROTECTION_STEP,
	OVERCURRENTPROTECTION_STEP,
	TEMPERATURE_STEP,
	VOLTAGEDIFFERENT_STEP,
	AUTOSTART_STEP,
	SETPERCENTAGE_STEP,
	DEBUG_STEP,
	
} MANU_E;


typedef enum
{
	COLOR_WHITE=0,
	COLOR_RED  ,     
	COLOR_GREEN,     
	COLOR_YELLOW,  	
	COLOR_BLUE,      

} COLOR_E;

typedef enum
{
	CURSOR_X_LEFT = -1,
	CURSOR_X_RIGHT = -2,
	CURSOR_Y_UP = -3,
	CURSOR_Y_DOWN = -4,
} CURSOR_E;



/*  			enum end  				*/



/*  			stuct start  			*/
typedef struct
{
	uint8_t CR_flag;
	uint8_t TX_flag;
	uint8_t DELETE_flag;
	uint8_t CLEAR_flag;

	uint8_t x_cursor;
	uint8_t y_cursor;

	char buff[30];
	uint8_t cnt;
	uint8_t flag;

	uint8_t polling;
	
} CMD_T;

typedef struct
{
	uint8_t master;
	uint8_t manu;
	uint8_t setting;
	uint8_t overchargeprotection;
	uint8_t overdischargeprotection;
	uint8_t overcurrentprotection;
	uint8_t temperature;
	uint8_t voltagedifferent;
	uint8_t autostart;
	uint8_t setpercentage;
	uint8_t debug;
} STEP_T;
/*  			stuct end  				*/



/*  			function start  		*/
void Cursor_move(int X, int Y);
uint8_t Extraction_num(char *raw_buff,char *buff);
void Uart_Tx(uint8_t color, uint8_t *buff );

void CMD_Iint();
void CMD_config();
void CMD_CR_config();
void CMD_DELET_config();
void CMD_CLEAR_config();

void Polling_Config();

uint8_t Master_Cmd_Config(uint8_t mystep);
uint8_t Nomal_Setting(uint8_t mystep);
uint8_t OverChargeProtection_Setting(uint8_t mystep);
uint8_t OverDisChargeProtection_Setting(uint8_t mystep);
uint8_t OverCurrentProtection_Setting(uint8_t mystep);
uint8_t Temperature_Setting(uint8_t mystep);
uint8_t VoltageDifferent_Setting(uint8_t mystep);
uint8_t AutoStart_Setting(uint8_t mystep);
uint8_t SetPercentage_Setting(uint8_t mystep);

int hal_flash_erase(uint16_t add);
void Flash_Write( uint32_t data,uint16_t add );
uint32_t Flash_Read(uint16_t add);



/*  			function end  			*/


/*  			extern start  		    */
extern STEP_T m_step;
/*  			extern end  			*/

