/*
 ================================================================================================
 Name        : hmi_ecu.c
 Author      : Kerollos Wagih
 ================================================================================================
 */

/*******************************************************************************
 *                                  INCLUDES                                   *
 *******************************************************************************/

#include "keypad.h"
#include "lcd.h"
#include <avr/io.h>					/* To use SREG Register */
#include <util\delay.h>/***********************************************************/
#include "hmi_ecu_app_control.h"	/* To control the HMI_ECU functionalities */


int main(void)
{
	/*******************************************************************************
	 *                          Application Initialization                         *
	 *******************************************************************************/

	/* Enable global interrupt enable (I-Bit) */
	SREG |= (1<<7);

	/* Initialize all modules */
	AllModules_init();

	/*---------------------------- Variables definitions -------------------------*/

	/* Array of uint8 to store password */
	uint8 password[PASSWORD_INTEGERS] = {0};

	/* Array of uint8 to store password */
	uint8 passwordAgain[PASSWORD_INTEGERS] = {0};

	/* if two passwords are matched -> matchFlag = 1 */
	uint8 matchFlag = 0;

	/* Read the pressedKey from keypad */
	uint8 pressedKey = 0;

	/* Count consecutive wrong passwords */
	uint8 wrongPasswordCounter = 0;

	/* Control the flow of the system */
	uint8 currentStep = 1;

	while(1)	/*------------------------- Infinite loop --------------------------------*/
	{

		/*******************************************************************************
		 *                               Application Code                              *
		 *******************************************************************************/

		switch (currentStep)	/* Choose the next step based on the flow of the system */
		{

		case 1:

			/********************************************************************************************
			 *                         Step1 – Create a System Password                                 *
			 *******************************************************************************************/

			do{
				/* Create a system password by the user ( the user enter the same passwords twice ) */
				APPLICATION_createPassword(password,passwordAgain);

				/* Send the two passwords to the Control_ECU through the UART and check the matching */
				matchFlag = APPLICATION_send2PasswordsUsingUART(password,passwordAgain);

			} while (matchFlag == UNMATCHED);	/* Repeat this step until a two matched passwords are entered */

			/* After step 1 ( Create a System Password ), go to step 2 ( Main Options ) */
			currentStep = 2;

			break;

		case 2 :

			/********************************************************************************************
			 *                                 Step2 - Main Options                                     *
			 *******************************************************************************************/

			/* Display the main system option and read the pressedKey from keypad ( '+' or '-' only ) */
			pressedKey = APPLICATION_showMainOptions();

			/* if the pressedKey is '+', go to step 3 */
			if (pressedKey == '+')
			{
				currentStep = 3;
			}

			/* if the pressedKey is '+', go to step 4 */
			else if (pressedKey == '-')
			{
				currentStep = 4;
			}

			break;

		case 3:

			/********************************************************************************************
			 *                                 Step3 - Open Door +                                      *
			 *******************************************************************************************/

			/* Clear the screen */
			LCD_clearScreen();

			/* Display on LCD “Please Enter Password:” */
			LCD_displayString("Plz enter Pass:");
			LCD_moveCursor(1,0);

			/* Get the password from the user to open the door */
			APPLICATION_getPassword(password);

			/* Check matching between the input password and the system password by sending the input
			 * password to Control_ECU for checking.
			 */
			matchFlag = APPLICATION_sendPasswordUsingUART(password);

			/* if two passwords are matched, open the door */
			if (matchFlag == MATCHED)
			{
				/*----------------------- Open the door -------------------------*/

				/* Clear the screen */
				LCD_clearScreen();

				/* Display on LCD “Door Unlocking, Please wait” */
				LCD_moveCursor(0,1);
				LCD_displayString("Door Unlocking");
				LCD_moveCursor(1,2);
				LCD_displayString("Please wait");

				/* waiting for 15-seconds while the door is opened */
				APPLICATION_timeCounter();

				/* Still opening the door while people enter through the door */
				APPLICATION_checkMotion();

				/*----------------------- Close the door -------------------------*/

				/* Clear the screen */
				LCD_clearScreen();

				/* Display on LCD “Door Locking” */
				LCD_moveCursor(0,2);
				LCD_displayString("Door Locking");

				/* waiting for 15-seconds while the door is closed */
				APPLICATION_timeCounter();

				/* After step 3 ( open the door ), go to step 2 ( Main Options ) */
				currentStep = 2;

				/* set the consecutive wrong passwords counter = 0 */
				wrongPasswordCounter = 0;
			}

			/* if two passwords are unmatched, give the user two another chances to
			 * enter the right password.
			 * if the user enter 3 wrong passwords consecutively, warning will be occurred.
			 */
			else if (matchFlag == UNMATCHED)
			{
				/* Increment the consecutive wrong passwords counter */
				wrongPasswordCounter++;

				/* Go to the same step (step 3) to give the user another chance to
				 * enter the right password.
				 */
				currentStep = 3;

				/* if the user enter 3 wrong passwords consecutively, warning will be occurred. */
				if (wrongPasswordCounter == 3)
				{
					APPLICATION_warning();

					/* After warning, set the consecutive wrong passwords counter = 0 */
					wrongPasswordCounter = 0;

					/* Go to step 2 ( Main Options ) */
					currentStep = 2;
				}

			}

			break;

		case 4:

			/********************************************************************************************
			 *                               Step 4 - Change Password                                   *
			 *******************************************************************************************/

			/* Clear the screen */
			LCD_clearScreen();

			/* Display on LCD “Please Enter Password” */
			LCD_displayString("Plz enter Pass:");
			LCD_moveCursor(1,0);

			/* Get the password from the user to change the current system password */
			APPLICATION_getPassword(password);

			/* Check matching between the input password and the system password by sending the input
			 * password to Control_ECU for checking.
			 */
			matchFlag = APPLICATION_sendPasswordUsingUART(password);

			/* if two passwords are matched, the user can change the system password now */
			if (matchFlag == MATCHED)
			{
				/* Go to step 1 ( create system password ) to change the password */
				currentStep = 1;

				/* set the consecutive wrong passwords counter = 0 */
				wrongPasswordCounter = 0;
			}

			/* if two passwords are unmatched, give the user two another chances to
			 * enter the right password.
			 * if the user enter 3 wrong passwords consecutively, warning will be occurred.
			 */
			else if (matchFlag == UNMATCHED)
			{
				/* Increment the consecutive wrong passwords counter */
				wrongPasswordCounter++;

				/* Go to the same step (step 4) to give the user another chance to
				 * enter the right password.
				 */
				currentStep = 4;

				/* if the user enter 3 wrong passwords consecutively, warning will be occurred. */
				if (wrongPasswordCounter == 3)
				{

					APPLICATION_warning();

					/* After warning, set the consecutive wrong passwords counter = 0 */
					wrongPasswordCounter = 0;

					/* Go to step 2 ( Main Options ) */
					currentStep = 2;
				}
			}

			break;

		}

		/*******************************************************************************
		 *                             End of Switch Case                              *
		 *******************************************************************************/

	}

	/*******************************************************************************
	 *                         End of Application Code                             *
	 *******************************************************************************/

	return LOGIC_LOW;

}

/*******************************************************************************
 *                           End of main function                              *
 *******************************************************************************/
