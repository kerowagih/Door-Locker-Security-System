 /******************************************************************************
 *
 * File Name: control_ecu_app_control.h
 *
 * Description: Header file for control_ecu_app_control
 *
 * Author: Kerollos wagih
 *
 *******************************************************************************/

#ifndef CONTROL_ECU_APP_CONTROL_H_
#define CONTROL_ECU_APP_CONTROL_H_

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

/* Address to store the system password in it in the External EEPROM */
#define EEPROM_PASSWORD_ADDRESS		0x0311		/* 16-Bit address */

#define MOTOR_ROTATION_TIME		15		/* In seconds */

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
 * Function responsible for receiving the two passwords from the HMI_ECU
 * through the UART.
 */
void APPLICATION_receive2PasswordsUsingUART(uint8 *pass,uint8 *passAgain);

/*
 * Description :
 * Function responsible for receiving the password from the HMI_ECU
 * through the UART.
 */
void APPLICATION_receivePasswordUsingUART(uint8 *pass);


/*
 * Description :
 * Function responsible for checking the matching between two passwords.
 */
uint8 APPLICATION_checkMatching(uint8 *pass,uint8 *passAgain);

/*
 * Description :
 * Function responsible for storing password in the External EEPROM.
 */
void APPLICATION_storePasswordInEEPROM(uint8 *pass);

/*
 * Description :
 * Function responsible for reading password from the External EEPROM.
 */
void APPLICATION_ReadPasswordFromEEPROM(uint8 *pass);

/*
 * Description :
 * Function responsible for receiving Byte from HMI_ECU to
 * choose the next step (step 3 or step 4).
 */
uint8 APPLICATION_step3_OR_4(void);

/*
 * Description :
 * Function responsible for opening the door.
 */
void APPLICATION_openTheDoor(void);

/*
 * Description :
 * Function responsible for closing the door.
 */
void APPLICATION_closeTheDoor(void);

/*
 * Description :
 * Function responsible for checking motion (if no motion, send to HMI_ECU).
 */
void APPLICATION_checkMotion(void);

/*
 * Description :
 * Function responsible for receiving warning from HMI_ECU.
 */
void APPLICATION_receiveWarning(void);

/*
 * Description :
 * This is the call-back function for timer.
 */
void MOTOR_timeCounter(void);

/*
 * Description :
 * Function responsible for counting the time for controlling the motor.
 */
void APPLICATION_timeCounter(void);

#endif /* CONTROL_ECU_APP_CONTROL_H_ */
