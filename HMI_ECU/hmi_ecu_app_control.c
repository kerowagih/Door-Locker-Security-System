/******************************************************************************
 *
 * File Name: hmi_ecu_app_control.c
 *
 * Description: Source file for hmi_ecu_app_control
 *
 * Author: Kerollos Wagih
 *
 *******************************************************************************/

/*******************************************************************************
 *                                  INCLUDES                                   *
 *******************************************************************************/

#include "hmi_ecu_app_control.h"
#include "keypad.h"
#include "lcd.h"
#include "uart.h"
#include "timer.h"
#include <util\delay.h>

/*******************************************************************************
 *                           Global Variables                                  *
 *******************************************************************************/

/* UART configuration structure (using in this file only) */
static UART_ConfigType uartConfig ={ _8_BIT , NO_PARITY , _1_BIT , 9600 };

/*******************************************************************************
 *                      Functions Definitions                                  *
 *******************************************************************************/

/*
 * Description:
 * Function responsible for initializing all modules.
 */
void AllModules_init(void)
{
	/* Initialize LCD Module */
	LCD_init();

	/* Initialize UART Module */
	UART_init(&uartConfig);
}

/*
 * Description :
 * Function responsible for getting the password from the user.
 */
void APPLICATION_getPassword (uint8 *pass)
{
	/* For loop counter */
	uint8 forLoopCounter = 0;

	/* Initialize the pressedKey variable with any number greater than 9 or less than 0 */
	sint8 pressedKey = -1;

	/* Get the password from the user */
	for (forLoopCounter = 0 ; forLoopCounter < PASSWORD_INTEGERS ; forLoopCounter++)
	{
		/* Waiting a number from the keypad from 0 to 9 */
		do{
			pressedKey = KEYPAD_getPressedKey();
		} while( (pressedKey < 0) || (pressedKey > 9) );

		/* Store the entered number in password */
		*(pass + forLoopCounter) = pressedKey;

		/* Display * in the screen for each number */
		LCD_displayCharacter('*');

		/* pressedKey = -1 to get the next number */
		pressedKey = -1;

		/* Delay = 0.2 second between each pressedKey */
		_delay_ms(200);
	}

	/* Wait for pressing Enter key (key number 13 in the 4*4 keypad) */
	do{
		pressedKey = KEYPAD_getPressedKey();
	} while( pressedKey != 13 );	/* 13 is the ASCII of Enter key */
}

/*
 * Description :
 * Function responsible for Creating a System Password.
 */
void APPLICATION_createPassword (uint8 *pass , uint8 *passAgain)
{
	/* Clear the LCD */
	LCD_clearScreen();

	/* Display on LCD “Please Enter Password” */
	LCD_displayString("Plz enter Pass:");
	LCD_moveCursor(1,0);

	/* Read the Password from the user */
	APPLICATION_getPassword(pass);

	/* Ask the user to re-enter the same password for confirmation by display this message
	 * “Please re-enter the same Pass:”
	 */
	LCD_clearScreen();
	LCD_displayString("Plz re-enter the");
	LCD_moveCursor(1,0);
	LCD_displayString("same pass:");

	/* Read the Password again from the user */
	APPLICATION_getPassword(passAgain);
}

/*
 * Description :
 * Function responsible for sending the two passwords to
 * the Control_ECU through the UART.
 */
uint8 APPLICATION_send2PasswordsUsingUART(uint8 *pass,uint8 *passAgain)
{
	/* if two passwords are matched -> matchFlag = 1 */
	uint8 matchFlag = MATCHED;

	/* Send HMI_ECU_READY byte to Control_ECU (i am ready to send) */
	UART_sendByte(HMI_ECU_READY);

	/* Send the first password to the control_ecu */
	UART_sendData(pass,PASSWORD_INTEGERS);

	/* Send the second password to the control_ecu */
	UART_sendData(passAgain,PASSWORD_INTEGERS);

	/* Receive confirmation from control_ecu if the two passwords are matched or not */
	matchFlag = UART_recieveByte();

	/* Return the result of matching */
	return matchFlag;
}

/*
 * Description :
 * Function responsible for sending password to
 * the Control_ECU through the UART.
 */
uint8 APPLICATION_sendPasswordUsingUART(uint8 *pass)
{
	/* if two passwords are matched -> matchFlag = 1 */
	uint8 matchFlag = MATCHED;

	/* Send HMI_ECU_READY byte to Control_ECU (i am ready to send) */
	UART_sendByte(HMI_ECU_READY);

	/* Send the password to the control_ecu */
	UART_sendData(pass,PASSWORD_INTEGERS);

	/* Receive confirmation from control_ecu if the two passwords are matched or not */
	matchFlag = UART_recieveByte();

	/* Return the result of matching */
	return matchFlag;
}

/*
 * Description :
 * Function responsible for displaying the main system option on LCD.
 */
uint8 APPLICATION_showMainOptions(void)
{
	/* Initialize the pressedKey variable with any number except '+' or '-' */
	uint8 pressedKey = 0;

	/* Clear the LCD */
	LCD_clearScreen();

	/* Display the main system option while the pressedKey != '+' or '-' */
	while ( (pressedKey != '+') && (pressedKey != '-') )
	{
		LCD_moveCursor(0,0);
		LCD_displayString("+ : Open Door.");
		LCD_moveCursor(1,0);
		LCD_displayString("- : Change Pass.");

		/* Read the pressedKey from keypad */
		pressedKey = KEYPAD_getPressedKey();
	}

	/* Wait until Control_ECU is ready to receive the data */
	while(UART_recieveByte() != CONTROL_ECU_READY){}

	/* Send pressedKey to Control_ECU */
	UART_sendByte(pressedKey);

	/* return pressedKey '+' or '-' only */
	return pressedKey;
}

/*
 * Description :
 * Function responsible for Checking motion.
 */
void APPLICATION_checkMotion(void)
{
	/* Clear the screen */
	LCD_clearScreen();

	/* Display on LCD “Wait for people ” */
	LCD_displayString("Wait for people To Enter");
	LCD_moveCursor(1,3);
	LCD_displayString("To Enter");

	/* Send HMI_ECU_READY byte to Control_ECU */
	UART_sendByte(HMI_ECU_READY);

	/* Wait until receiving NO MOTION from Control_ECU */
	UART_recieveByte();
}

/*
 * Description :
 * Function responsible for warning after 3 wrong passwords are entered.
 */
void APPLICATION_warning(void)
{
	uint8 i = 0;
	/* Send HMI_ECU_READY byte to Control_ECU (i am ready to send) */
	UART_sendByte(HMI_ECU_READY);

	/* Send warning to Control_ECU */
	UART_sendByte(WARNING);

	/* Clear the screen */
	LCD_clearScreen();

	/* Display error message on LCD for 1 minute. */
	LCD_moveCursor(0,1);
	LCD_displayString("System LOCKED");
	LCD_moveCursor(1,0);
	LCD_displayString("wait for 1 min");

	/* Wait 1 minute then resume */

	/* 	Delay 1-minute (60 seconds)  */
	for(i = 0 ; i < 60 ; i++ )
	{
		_delay_ms(1000);
	}
}

/*
 * Description :
 * This is the call-back function for timer.
 */
void LCD_timeCounter(void)
{
	/* Increment the ticks */
	g_ticks++;

	/* Check the timer ends or not */
	if (g_ticks == LCD_DISPLAY_TIME)
	{
		/* De-intializing the timer */
		Timer_deInit(TIMER1);
	}
}

/*
 * Description :
 * Function responsible for counting the displaying messages time on the LCD
 * while opening/closing the door.
 */
void APPLICATION_timeCounter(void)
{
	/* Using Timer1 for counting the displaying messages time on the LCD
	 * while opening/closing the door.
	 */
	Timer_setCallBack(LCD_timeCounter,TIMER1);

	/* Waiting until the timer ends */
	while(g_ticks != LCD_DISPLAY_TIME);

	/* Reset ticks for the next time */
	g_ticks = 0;
}
