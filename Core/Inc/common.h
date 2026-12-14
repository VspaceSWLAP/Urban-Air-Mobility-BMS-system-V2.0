//common.h

#ifndef COMMON_H
#define COMMON_H

/*  			include start  			*/
#include "LTC6803.h"
#include "can.h"
#include "command.h"
#include "adc.h"
#include "BMS.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include<math.h>

/*  			include end  			*/



/*  			define start  			*/

/*  			define end  			*/



/*  			enum start  			*/

/*  			enum end  				*/



/*  			stuct start  			*/

/*  			stuct end  				*/



/*  			function start  		*/

/*  			function end  			*/



/*  			extern start  		    */
extern float cell_codes[16/*TOTAL_IC*/][12];
extern float temps[16/*TOTAL_IC*/][3];
extern int temperatureNow;
extern uint16_t temp_cell_codes[16/*TOTAL_IC*/][12];
extern uint16_t temp_temp_codes1[16/*TOTAL_IC*/][3];
extern uint8_t tx_cfg[16/*TOTAL_IC*/][6];

/*  			extern end  			*/
#endif
