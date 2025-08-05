 /******************************************************************************
 *
 * Module: PIR Sensor
 *
 * File Name: pir_sensor.h
 *
 * Description: header file for the PIR Sensor driver
 *
 * Author: Kerollos Wagih
 *
 *******************************************************************************/

#ifndef PIR_SENSOR_H_
#define PIR_SENSOR_H_

/*******************************************************************************
 *                                 INCLUDES                                    *
 *******************************************************************************/

#include "std_types.h"

/*******************************************************************************
 *                                Definitions                                  *
 *******************************************************************************/

/* Configure PIN Sensor (PORT and PIN) */
#define PIR_SENSOR_PORT_ID		PORTC_ID
#define PIR_SENSOR_PIN_ID		PIN2_ID

/*******************************************************************************
 *                             DEFINED TYPES                                   *
 *******************************************************************************/

typedef	enum{
	NO_MOTION,MOTION
}PIR_state;

/*******************************************************************************
 *                      Functions Prototypes                                   *
 *******************************************************************************/

/*
 * Description:
 * Function responsible for initializing the PIR driver.
 * Inputs: None
 * Return: None
 */
void PIR_init(void);

/*
 * Description:
 * Function responsible for returning PIR State.
 * Inputs: None
 * Return: uint8
 */
uint8 PIR_getState(void);

#endif /* PIR_SENSOR_H_ */
