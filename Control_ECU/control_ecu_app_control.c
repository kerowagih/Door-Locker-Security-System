/******************************************************************************
 *
 * File Name: control_ecu_app_control.c
 *
 * Description: Source file for control_ecu_app_control
 *
 * Author: Kerollos Wagih
 *
 *******************************************************************************/

/*******************************************************************************
 *                                  INCLUDES                                   *
 *******************************************************************************/

#include "control_ecu_app_control.h"
#include "pir_sensor.h"
#include "dc_motor.h"
#include "buzzer.h"
#include "external_eeprom.h"
#include "uart.h"
#include "twi.h"
#include "timer.h"
#include <util\delay.h>

/*******************************************************************************
 *                           Global Variables                                  *
 *******************************************************************************/

/* UART configuration structure */
static UART_ConfigType uartConfig ={ _8_BIT , NO_PARITY , _1_BIT , 9600 };

/* TWI configuration structure */
static TWI_ConfigType twiConfig = { 1 , 400000 };

/*******************************************************************************
 *                      Functions Definitions                                  *
 *******************************************************************************/

/*
 * Description:
 * Function responsible for initializing all modules.
 */
void AllModules_init(void)
{
	/* Initialize PIR Sensor Module */
	PIR_init();

	/* Initialize DcMotor Module */
	DcMotor_init();

	/* Initialize Buzzer Module */
	Buzzer_init();

	/* Initialize UART Module */
	UART_init(&uartConfig);

	/* Initialize TWI Module */
	TWI_init(&twiConfig);
}

/*
 * Description :
 * Function responsible for receiving the two passwords from the HMI_ECU
 * through the UART.
 */
void APPLICATION_receive2PasswordsUsingUART(uint8 *pass,uint8 *passAgain)
{
	/* Wait until HMI_ECU is ready to send the data */
	while(UART_recieveByte() != HMI_ECU_READY);

	/* Receive the first password from HMI_ECU through UART */
	UART_receiveData(pass,PASSWORD_INTEGERS);

	/* Receive the second password from HMI_ECU through UART */
	UART_receiveData(passAgain,PASSWORD_INTEGERS);
}

/*
 * Description :
 * Function responsible for receiving the password from the HMI_ECU
 * through the UART.
 */
void APPLICATION_receivePasswordUsingUART(uint8 *pass)
{
	/* Wait until HMI_ECU is ready to send the data */
	while(UART_recieveByte() != HMI_ECU_READY);

	/* Receive the password from HMI_ECU through UART */
	UART_receiveData(pass,PASSWORD_INTEGERS);
}

/*
 * Description :
 * Function responsible for checking the matching between two passwords.
 */
uint8 APPLICATION_checkMatching(uint8 *pass,uint8 *passAgain)
{
	/* if two passwords are matched -> matchFlag = 1 */
	uint8 matchFlag = MATCHED;

	/* For loop counter */
	uint8 forLoopCounter = 0;

	/* Check matching between two passwords */
	for (forLoopCounter = 0 ; forLoopCounter < PASSWORD_INTEGERS ; forLoopCounter++)
	{
		if ( pass[forLoopCounter] != passAgain[forLoopCounter] )
		{
			/* Unmatched passwords */
			matchFlag = UNMATCHED;
		}
	}

	/* Send the confirmation to HMI_ECU if the two passwords are matched or not */
	UART_sendByte(matchFlag);

	/* Return the result of matching */
	return matchFlag;
}

/*
 * Description :
 * Function responsible for storing password in the External EEPROM.
 */
void APPLICATION_storePasswordInEEPROM(uint8 *pass)
{
	/* for loop counter */
	uint8 forLoopCounter = 0;

	/* Store password in the External EEPROM Byte by Byte */
	for ( forLoopCounter = 0 ; forLoopCounter < PASSWORD_INTEGERS ; forLoopCounter++  )
	{
		EEPROM_writeByte( (EEPROM_PASSWORD_ADDRESS + forLoopCounter ) , pass[forLoopCounter] );

		/* Delay = 10 ms between each write in EEPROM  */
		_delay_ms(10);
	}
}

/*
 * Description :
 * Function responsible for reading password from the External EEPROM.
 */
void APPLICATION_ReadPasswordFromEEPROM(uint8 *pass)
{
	/* for loop counter */
	uint8 forLoopCounter = 0;

	/* Read password from the External EEPROM Byte by Byte */
	for ( forLoopCounter = 0 ; forLoopCounter < PASSWORD_INTEGERS ; forLoopCounter++  )
	{
		EEPROM_readByte( (EEPROM_PASSWORD_ADDRESS + forLoopCounter) , &(pass[forLoopCounter]) );

		/* Delay = 10 ms between each read from EEPROM  */
		_delay_ms(10);
	}
}

/*
 * Description :
 * Function responsible for receiving Byte from HMI_ECU to
 * choose the next step (step 3 or step 4).
 */
uint8 APPLICATION_step3_OR_4(void)
{
	/* Initialize the pressedKey variable with any number except '+' or '-' */
	uint8 pressedKey = 0;

	/* Send CONTROL_ECU_READY byte to HMI_ECU to ask it to send the two passwords */
	UART_sendByte(CONTROL_ECU_READY);

	/* Receive pressedKey from HMI_ECU */
	pressedKey = UART_recieveByte();

	/* return pressedKey '+' or '-' only */
	return pressedKey;
}

/*
 * Description :
 * Function responsible for opening the door.
 */
void APPLICATION_openTheDoor(void)
{
	/* Rotate motor for 15-seconds CW */
	DcMotor_Rotate(CW,100);

	/* Waiting 15-second */
	APPLICATION_timeCounter();

	/* Stop the motor */
	DcMotor_Rotate(STOP,0);
}

/*
 * Description :
 * Function responsible for closing the door.
 */
void APPLICATION_closeTheDoor(void)
{
	/* Rotate motor for 15-seconds A-CW */
	DcMotor_Rotate(ACW,100);

	/* Waiting 15-second */
	APPLICATION_timeCounter();

	/* Stop the motor */
	DcMotor_Rotate(STOP,0);
}

/*
 * Description :
 * Function responsible for checking motion (if no motion, send to HMI_ECU).
 */
void APPLICATION_checkMotion(void)
{
	/* Waiting until NO MOTION (read PIR Sensor output) */
	while ( PIR_getState() == MOTION );

	/* Wait until HMI_ECU is ready to receive the data */
	while(UART_recieveByte() != HMI_ECU_READY){}

	/* Send NO MOTION to HMI_ECU */
	UART_sendByte(NO_MOTION);
}

/*
 * Description :
 * Function responsible for receiving warning from HMI_ECU.
 */
void APPLICATION_receiveWarning(void)
{
	uint8 i = 0;
	/* Wait until HMI_ECU is ready to send the data */
	while(UART_recieveByte() != HMI_ECU_READY);

	/* Receive the warning from HMI_ECU through UART */
	UART_recieveByte();

	/* Activate Buzzer for 1-minute */
	Buzzer_on();

	/* 	Delay 1-minute (60 seconds)  */
	for(i = 0 ; i < 60 ; i++ )
	{
		_delay_ms(1000);
	}

	/* De-activate the buzzer */
	Buzzer_off();
}

/*
 * Description :
 * This is the call-back function for timer.
 */
void MOTOR_timeCounter(void)
{
	/* Increment the ticks */
	g_ticks++;

	/* Check the timer ends or not */
	if (g_ticks == MOTOR_ROTATION_TIME)
	{
		/* De-intializing the timer */
		Timer_deInit(TIMER1);
	}
}

/*
 * Description :
 * Function responsible for counting the time for controlling the motor.
 */
void APPLICATION_timeCounter(void)
{
	/* Using Timer1 for counting the time for controlling the motor */
	Timer_setCallBack(MOTOR_timeCounter,TIMER1);

	/* Waiting until the timer ends */
	while(g_ticks != MOTOR_ROTATION_TIME);

	/* Reset ticks for the next time */
	g_ticks = 0;
}
