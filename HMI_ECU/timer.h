/******************************************************************************
 *
 * Module: Timer
 *
 * File Name: timer.h
 *
 * Description: header file for the ATmega32 Timer driver
 *
 * Author: Kerollos Wagih
 *
 *******************************************************************************/

#ifndef TIMER_H_
#define TIMER_H_

/*******************************************************************************
 *                                 INCLUDES                                    *
 *******************************************************************************/

#include "std_types.h"

/*******************************************************************************
 *                    Extern Public Global Variables                           *
 *******************************************************************************/

extern uint8 g_ticks;

/*******************************************************************************
 *                             DEFINED TYPES                                   *
 *******************************************************************************/

typedef enum{
	TIMER0,TIMER1,TIMER2
}Timer_ID_Type;

typedef enum{
	NO_CLOCK,FCPU,FCPU_8,FCPU_32,FCPU_64,FCPU_128,FCPU_256,FCPU_1024
}Timer_ClockType;

typedef enum{
	OVERFLOW,COMPARE
}Timer_ModeType;

typedef struct
{
	uint16 timer_InitialValue;

	/* it will be used in compare mode only */
	uint16 timer_compare_MatchValue;

	Timer_ID_Type timer_ID;

	Timer_ClockType timer_clock;

	Timer_ModeType timer_mode;

}Timer_ConfigType;


/*******************************************************************************
 *                      Functions Prototypes                                   *
 *******************************************************************************/

/*
 * Description: function responsible for initializing the Timer driver
 * Inputs: pointer to the configuration structure with type Timer_ConfigType.
 * Return: None
 */
void Timer_init(const Timer_ConfigType * Config_Ptr);

/*
 * Description: function responsible for disabling the Timer via Timer_ID.
 * Inputs: Timer_ID
 * Return: None
 */
void Timer_deInit(Timer_ID_Type timer_type);

/*
 * Description: function responsible for setting the Call Back function address to
 * the required Timer.
 * Inputs: pointer to Call Back function and Timer Id you want to set The Callback to it.
 * Return: None
 */
void Timer_setCallBack(void(*a_ptr)(void), Timer_ID_Type a_timer_ID );


#endif /* TIMER_H_ */
