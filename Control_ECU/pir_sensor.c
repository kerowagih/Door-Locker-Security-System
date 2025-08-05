/******************************************************************************
 *
 * Module: PIR Sensor
 *
 * File Name: pir_sensor.c
 *
 * Description: source file for the PIR Sensor driver
 *
 * Author: Kerollos Wagih
 *
 *******************************************************************************/

/*******************************************************************************
 *                                 INCLUDES                                    *
 *******************************************************************************/

#include "pir_sensor.h"
#include "gpio.h"

/*******************************************************************************
 *                           Functions Definitions                             *
 *******************************************************************************/


/*
 * Description:
 * Function responsible for initializing the PIR driver.
 * Inputs: None
 * Return: None
 */
void PIR_init(void)
{
	/* Configure the PIR pin as input pin */
	GPIO_setupPinDirection(PIR_SENSOR_PORT_ID, PIR_SENSOR_PIN_ID, PIN_INPUT);
}

/*
 * Description:
 * Function responsible for returning PIR State.
 * Inputs: None
 * Return: uint8
 */
uint8 PIR_getState(void)
{
	uint8 status = 0;

	/* Get PIR state */
	status = GPIO_readPin(PIR_SENSOR_PORT_ID, PIR_SENSOR_PIN_ID);

	/* return PIR state */
	return status;
}
