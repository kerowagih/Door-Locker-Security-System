 /*
 ================================================================================================
 Name        : control_ecu.c
 Author      : Kerollos Wagih
 ================================================================================================
 */

/*******************************************************************************
 *                                  INCLUDES                                   *
 *******************************************************************************/

#include "pir_sensor.h"
#include "dc_motor.h"
#include "buzzer.h"
#include "external_eeprom.h"
#include <avr/io.h>						/* To use SREG Register */
#include "control_ecu_app_control.h"	/* To control the Control_ECU functionalities */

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

	/* Array of uint8 to read password from EEPROM */
	uint8 passEEPROM[PASSWORD_INTEGERS] = {0};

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

			do {
				/* Receive two passwords from the HMI_ECU through the UART */
				APPLICATION_receive2PasswordsUsingUART(password,passwordAgain);

				/* Check the matching between them*/
				matchFlag = APPLICATION_checkMatching(password,passwordAgain);

			} while (matchFlag == UNMATCHED);	/* Repeat this step until a two matched passwords are entered */

			/* After checking, Store the system password in the External EEPROM */
			APPLICATION_storePasswordInEEPROM(password);

			/* After step 1 ( Create a System Password ), go to step 2 ( Main Options ) */
			currentStep = 2;

			break;

		case 2:

			/********************************************************************************************
			 *                                 Step2 - Main Options                                     *
			 *******************************************************************************************/

			/* Receive PressedKey From HMI_ECU ( '+' or '-' only) */
			pressedKey = APPLICATION_step3_OR_4();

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

			/* Receive the password from HMI_ECU to open the door */
			APPLICATION_receivePasswordUsingUART(password);

			/* Read the system password from External EEPROM */
			APPLICATION_ReadPasswordFromEEPROM(passEEPROM);

			/* Check matching between them */
			matchFlag = APPLICATION_checkMatching(password,passEEPROM);

			/* if two passwords are matched, open the door */
			if (matchFlag == MATCHED)
			{
				/*----------------------- Open the door -------------------------*/
				APPLICATION_openTheDoor();

				/* Still opening the door while people enter through the door */
				APPLICATION_checkMotion();

				/*----------------------- Close the door -------------------------*/
				APPLICATION_closeTheDoor();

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

					APPLICATION_receiveWarning();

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

			/* Receive the password from HMI_ECU to change the system password */
			APPLICATION_receivePasswordUsingUART(password);

			/* Read the system password from External EEPROM */
			APPLICATION_ReadPasswordFromEEPROM(passEEPROM);

			/* Check matching between them */
			matchFlag = APPLICATION_checkMatching(password,passEEPROM);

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

					APPLICATION_receiveWarning();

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

