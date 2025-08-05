 /******************************************************************************
 *
 * File Name: hmi_ecu_app_control.h
 *
 * Description: Header file for hmi_ecu_app_control
 *
 * Author: Kerollos wagih
 *
 *******************************************************************************/

#ifndef HMI_ECU_APP_CONTROL_H_
#define HMI_ECU_APP_CONTROL_H_

/*******************************************************************************
 *                                  INCLUDES                                   *
 *******************************************************************************/

#include "std_types.h"

/*******************************************************************************
 *                                Definitions                                  *
 *******************************************************************************/

/* Configure the number of Password integers */
#define PASSWORD_INTEGERS	5

/* Check if the hmi_ecu is ready for sending or receiving data from to control_ecu */
#define HMI_ECU_READY 0x11

/* Check if the control_ecu is ready for sending or receiving data from hmi_ecu */
#define CONTROL_ECU_READY 0x10

/* Check matching */
#define MATCHED		1
#define UNMATCHED	0

/* Warning when the user enter 3 wrong passwords consecutively */
#define WARNING		0

#define LCD_DISPLAY_TIME	15		/* In seconds */

/*******************************************************************************
 *                      Functions Prototypes                                   *
 *******************************************************************************/

/*
 * Description:
 * Function responsible for initializing all modules.
 */
void AllModules_init(void);

/*
 * Description :
 * Function responsible for getting the password from the user.
 */
void APPLICATION_getPassword (uint8 *pass);

/*
 * Description :
 * Function responsible for Creating a System Password.
 */
void APPLICATION_createPassword (uint8 *pass , uint8 *passAgain);

/*
 * Description :
 * Function responsible for sending the two passwords to
 * the Control_ECU through the UART.
 */
uint8 APPLICATION_send2PasswordsUsingUART(uint8 *pass,uint8 *passAgain);

/*
 * Description :
 * Function responsible for sending password to
 * the Control_ECU through the UART.
 */
uint8 APPLICATION_sendPasswordUsingUART(uint8 *pass);

/*
 * Description :
 * Function responsible for displaying the main system option on LCD.
 */
uint8 APPLICATION_showMainOptions(void);

/*
 * Description :
 * Function responsible for Checking motion.
 */
void APPLICATION_checkMotion(void);

/*
 * Description :
 * Function responsible for warning after 3 wrong passwords are entered.
 */
void APPLICATION_warning(void);

/*
 * Description :
 * This is the call-back function for timer.
 */
void LCD_timeCounter(void);

/*
 * Description :
 * Function responsible for counting the displaying messages time on the LCD
 * while opening/closing the door.
 */
void APPLICATION_timeCounter(void);

#endif /* HMI_ECU_APP_CONTROL_H_ */
