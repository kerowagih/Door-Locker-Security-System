/******************************************************************************
 *
 * Module: Timer
 *
 * File Name: timer.c
 *
 * Description: Source file for the ATmega32 Timer driver
 *
 * Author: Kerollos Wagih
 *
 *******************************************************************************/

/*******************************************************************************
 *                                 INCLUDES                                    *
 *******************************************************************************/

#include "timer.h"
#include <avr\interrupt.h>
#include <avr\io.h>

/*******************************************************************************
 *                             GLOBAL VARIABLE                                 *
 *******************************************************************************/

/* Pointer to call back function */
static volatile void (*g_callBackPtr)(void) = NULL_PTR;

/* Timer configuration structure (using in this file only) */
/* Configure to count 1 seconds then interrupt is occurred */
static Timer_ConfigType timerConfig = { 0 , 31250 , 0 , FCPU_256  , COMPARE };

/* Count the ticks */
uint8 g_ticks = 0;

/*******************************************************************************
 *                      Functions DEFINITIONS                                   *
 *******************************************************************************/

/*
 * Description: function responsible for initializing the Timer driver
 * Inputs: pointer to the configuration structure with type Timer_ConfigType.
 * Return: None
 */
void Timer_init(const Timer_ConfigType * Config_Ptr)
{

	/***************************************************************************************
	 *                            Timer0 Initialization
	 **************************************************************************************/

	if (Config_Ptr->timer_ID == TIMER0)
	{
		/************************** TCCR0 Description **************************
		 * For both modes (Overflow mode or Compare mode).
		 * FOC0      = 1  Non-PWM mode.
		 * COM010:00 = 00 Normal port operation, OC0 disconnected.
		 * CS02:0		  Clock Select (Configured by user)
		 ***********************************************************************/
		TCCR0 = (1<<FOC0);

		if ( (Config_Ptr->timer_clock == NO_CLOCK) || (Config_Ptr->timer_clock == FCPU) || (Config_Ptr->timer_clock == FCPU_8) )
		{
			TCCR0 |= (Config_Ptr->timer_clock);
		}
		else if (Config_Ptr->timer_clock == FCPU_64)
		{
			TCCR0 |= ((Config_Ptr->timer_clock)-1);
		}
		else if (Config_Ptr->timer_clock == FCPU_256 || Config_Ptr->timer_clock == FCPU_1024)
		{
			TCCR0 |= ((Config_Ptr->timer_clock)-2);
		}

		/************************** TCNT0 Description **************************
		 * Initial value of timer0 (Configured by user)
		 ***********************************************************************/
		TCNT0 = Config_Ptr->timer_InitialValue;

		/******************
		 *  OverFlow Mode *
		 *****************/

		if (Config_Ptr->timer_mode == OVERFLOW)
		{

			/************************** TCCR0 Description **************************
			 * For Normal mode (Overflow mode)
			 * WGM01:0   = 00
			 ***********************************************************************/
			TCCR0 &= ~(1<<WGM01) & ~(1<<WGM00);

			/************************** OCR0 Description **************************
			 * Compare value (= 0 for overflow mode)
			 ***********************************************************************/
			OCR0 = 0;

			/************************** TIMSK Description **************************
			 * OCIE0 = 0  	Disable Output Compare Match Interrupt Enable
			 * TOIE0 = 1	Enable Overflow Interrupt Enable
			 ***********************************************************************/
			TIMSK &= ~(1<<OCIE0);
			TIMSK |= (1<<TOIE0);

		}

		/******************
		 *  Compare Mode *
		 *****************/

		else if (Config_Ptr->timer_mode == COMPARE)
		{
			/************************** TCCR0 Description **************************
			 * For Compare mode
			 * WGM01:0   = 10
			 ***********************************************************************/
			TCCR0 &= ~(1<<WGM00);
			TCCR0 |= (1<<WGM01);

			/************************** OCR0 Description **************************
			 * Compare value (Configured by user)
			 ***********************************************************************/
			OCR0 = Config_Ptr->timer_compare_MatchValue;

			/************************** TIMSK Description **************************
			 * OCIE0 = 1  	Enable Output Compare Match Interrupt Enable
			 * TOIE0 = 0	Disable Overflow Interrupt Enable
			 ***********************************************************************/
			TIMSK |= (1<<OCIE0);
			TIMSK &= ~(1<<TOIE0);
		}

	}

	/***************************************************************************************
	 *                            Timer1 Initialization
	 **************************************************************************************/

	else if (Config_Ptr->timer_ID == TIMER1)
	{

		/************************** TCCR1A Description **************************
		 * For both modes (Overflow mode or Compare mode).
		 * COM1A1:0 = 00 Normal port operation, OC1A disconnected.
		 * COM1B1:0 = 00 Normal port operation, OC1B disconnected.
		 * FOC1A	= 1  non-PWM mode (OC1A)
		 * FOC1B	= 1  non-PWM mode (OC1B)
		 * WGM11:0 = 00	 Waveform Generation Mode (Overflow mode or Compare mode).
		 ***********************************************************************/
		TCCR1A = (1<<FOC1A) | (1<<FOC1B);

		/************************** TCCR1B Description **************************
		 * For both modes (Overflow mode or Compare mode).
		 * CS12:0	Clock Select (Configured by user)
		 ***********************************************************************/
		if ( (Config_Ptr->timer_clock == NO_CLOCK) || (Config_Ptr->timer_clock == FCPU) || (Config_Ptr->timer_clock == FCPU_8) )
		{
			TCCR1B |= (Config_Ptr->timer_clock);
		}
		else if (Config_Ptr->timer_clock == FCPU_64)
		{
			TCCR1B |= ((Config_Ptr->timer_clock)-1);
		}
		else if (Config_Ptr->timer_clock == FCPU_256 || Config_Ptr->timer_clock == FCPU_1024)
		{
			TCCR1B |= ((Config_Ptr->timer_clock)-2);
		}

		/************************** TCNT1 Description **************************
		 * Initial value of timer1 (Configured by user)
		 ***********************************************************************/
		TCNT1 = Config_Ptr->timer_InitialValue;

		/******************
		 *  OverFlow Mode *
		 *****************/

		if (Config_Ptr->timer_mode == OVERFLOW)
		{
			/************************** TCCR1B Description **************************
			 * For Normal mode (Overflow mode)
			 * WGM13:2 = 00
			 ***********************************************************************/
			TCCR1B &= ~(1<<WGM13) & ~(1<<WGM12);

			/************************** OCR1A Description **************************
			 * Compare value (= 0 for overflow mode)
			 ***********************************************************************/
			OCR1A = 0;

			/************************** OCR1B Description **************************
			 * Compare value (= 0 for overflow mode)
			 ***********************************************************************/
			OCR1B = 0;

			/************************** TIMSK Description **************************
			 * OCIE1A = 0  	Disable Output Compare A Match Interrupt Enable
			 * OCIE1B = 0  	Disable Output Compare B Match Interrupt Enable
			 * TOIE1 = 1	Enable Overflow Interrupt Enable
			 ***********************************************************************/
			TIMSK &= ~(1<<OCIE1A) & ~(1<<OCIE1B);
			TIMSK |= (1<<TOIE1);

		}

		/******************
		 *  Compare Mode *
		 *****************/

		else if (Config_Ptr->timer_mode == COMPARE)
		{
			/************************** TCCR1B Description **************************
			 * For Compare mode	(Mode 4)
			 * WGM13:2 = 01
			 ***********************************************************************/
			TCCR1B |= (1<<WGM12);
			TCCR1B &= ~(1<<WGM13);

			/************************** OCR1A Description **************************
			 * Compare value (Configured by user)
			 ***********************************************************************/
			OCR1A = Config_Ptr->timer_compare_MatchValue;

			/************************** OCR1B Description **************************
			 * Compare value (Configured by user)
			 ***********************************************************************/
			/* Use another channel if needed */
			/* OCR1B = Config_Ptr->timer_compare_MatchValue; */

			/************************** TIMSK Description **************************
			 * OCIE1A = 1  	Enable Output Compare A Match Interrupt Enable
			 * OCIE1B = 0  	Disable Output Compare B Match Interrupt Enable
			 * TOIE1 = 0	Disable Overflow Interrupt Enable
			 ***********************************************************************/
			TIMSK |= (1<<OCIE1A);
			TIMSK &= ~(1<<TOIE1) & ~(1<<OCIE1B);
		}

	}

	/***************************************************************************************
	 *                            Timer2 Initialization
	 **************************************************************************************/

	else if (Config_Ptr->timer_ID == TIMER2)
	{
		/************************** TCCR2 Description **************************
		 * For both modes (Overflow mode or Compare mode).
		 * FOC2      = 1  Non-PWM mode.
		 * COM21:0   = 00 Normal port operation, OC2 disconnected.
		 * CS22:0		  Clock Select (Configured by user)
		 ***********************************************************************/
		TCCR2 = (1<<FOC2);
		TCCR2 |= (Config_Ptr->timer_clock);

		/************************** TCNT2 Description **************************
		 * Initial value of timer2 (Configured by user)
		 ***********************************************************************/
		TCNT2 = Config_Ptr->timer_InitialValue;


		/******************
		 *  OverFlow Mode *
		 *****************/

		if (Config_Ptr->timer_mode == OVERFLOW)
		{
			/************************** TCCR2 Description **************************
			 * For Normal mode (Overflow mode)
			 * WGM21:0 = 00
			 ***********************************************************************/
			TCCR2 &= ~(1<<WGM21) & ~(1<<WGM21);

			/************************** OCR2 Description **************************
			 * Compare value (= 0 for overflow mode)
			 ***********************************************************************/
			OCR2 = 0;

			/************************** TIMSK Description **************************
			 * OCIE2 = 0  	Disable Output Compare Match Interrupt Enable
			 * TOIE2 = 1	Enable Overflow Interrupt Enable
			 ***********************************************************************/
			TIMSK &= ~(1<<OCIE2);
			TIMSK |= (1<<TOIE2);

		}

		/******************
		 *  Compare Mode *
		 *****************/

		else if (Config_Ptr->timer_mode == COMPARE)
		{
			/************************** TCCR2 Description **************************
			 * For Compare mode
			 * WGM21:0   = 10
			 ***********************************************************************/
			TCCR0 &= ~(1<<WGM20);
			TCCR0 |= (1<<WGM21);

			/************************** OCR2 Description **************************
			 * Compare value (Configured by user)
			 ***********************************************************************/
			OCR2 = Config_Ptr->timer_compare_MatchValue;

			/************************** TIMSK Description **************************
			 * OCIE2 = 1  	Enable Output Compare Match Interrupt Enable
			 * TOIE2 = 0	Disable Overflow Interrupt Enable
			 ***********************************************************************/
			TIMSK |= (1<<OCIE2);
			TIMSK &= ~(1<<TOIE2);
		}

	}

}

/*
 * Description: function responsible for disabling the Timer via Timer_ID.
 * Inputs: Timer_ID
 * Return: None
 */
void Timer_deInit(Timer_ID_Type timer_ID)
{
	if (timer_ID == TIMER0)
	{
		/* Stop Timer0 (No Clock) */
		TCCR0 = 0;

		/* Initial value = 0 */
		TCNT0 = 0;

		/* Compare value = 0 */
		OCR0 = 0;

		/* Disable Output Compare Match Interrupt Enable & Overflow Interrupt Enable */
		TIMSK &= ~(1<<OCIE0) & ~(1<<TOIE0);
	}
	else if (timer_ID == TIMER1)
	{
		/* Default configuration */
		TCCR1A = 0;

		/* Stop Timer1 (No Clock) */
		TCCR1B = 0;

		/* Initial value = 0 */
		TCNT1 = 0;

		/* Compare value = 0 */
		OCR1A = 0;
		OCR1B = 0;

		/* Disable Output Compare Match Interrupt Enable & Overflow Interrupt Enable */
		TIMSK &= ~(1<<OCIE1A) & ~(1<<OCIE1B) & ~(1<<TOIE1);
	}
	else if (timer_ID == TIMER2)
	{
		/* Stop Timer2 (No Clock) */
		TCCR2 = 0;

		/* Initial value = 0 */
		TCNT2 = 0;

		/* Compare value = 0 */
		OCR2 = 0;

		/* Disable Output Compare Match Interrupt Enable & Overflow Interrupt Enable */
		TIMSK &= ~(1<<OCIE2) & ~(1<<TOIE2);
	}

	/* Reset the global pointer value */
	g_callBackPtr = NULL_PTR;
}

/*
 * Description: function responsible for setting the Call Back function address to
 * the required Timer.
 * Inputs: pointer to Call Back function and Timer Id you want to set The Callback to it.
 * Return: None
 */
void Timer_setCallBack(void(*a_ptr)(void), Timer_ID_Type a_timer_ID )
{
	timerConfig.timer_ID = a_timer_ID;

	Timer_init(&timerConfig);

	/* Save the address of the Call back function in a global variable */
	g_callBackPtr = a_ptr;
}

/*******************************************************************************
 *                                   ISRs                                      *
 *******************************************************************************/

/*******************************************************************************
 *                          Timer0_OverFlow Mode                               *
 *******************************************************************************/

ISR(TIMER0_OVF_vect)
{
	if(g_callBackPtr != NULL_PTR)
	{
		/* Call the Call Back function in the application */
		(*g_callBackPtr)(); /* another method to call the function using pointer to function g_callBackPtr(); */
	}
}

/*******************************************************************************
 *                          Timer0_Compare Mode                               *
 *******************************************************************************/

ISR(TIMER0_COMP_vect)
{
	if(g_callBackPtr != NULL_PTR)
	{
		/* Call the Call Back function in the application */
		(*g_callBackPtr)(); /* another method to call the function using pointer to function g_callBackPtr(); */
	}
}

/*******************************************************************************
 *                          Timer1_OverFlow Mode                               *
 *******************************************************************************/

ISR(TIMER1_OVF_vect)
{
	if(g_callBackPtr != NULL_PTR)
	{
		/* Call the Call Back function in the application after the time is end */
		(*g_callBackPtr)(); /* another method to call the function using pointer to function g_callBackPtr(); */
	}
}

/*******************************************************************************
 *                          Timer1_Compare Mode                               *
 *******************************************************************************/

ISR(TIMER1_COMPA_vect)
{
	if(g_callBackPtr != NULL_PTR)
	{
		/* Call the Call Back function in the application */
		(*g_callBackPtr)(); /* another method to call the function using pointer to function g_callBackPtr(); */
	}
}

/*******************************************************************************
 *                          Timer2_OverFlow Mode                               *
 *******************************************************************************/

ISR(TIMER2_OVF_vect)
{
	if(g_callBackPtr != NULL_PTR)
	{
		/* Call the Call Back function in the application */
		(*g_callBackPtr)(); /* another method to call the function using pointer to function g_callBackPtr(); */
	}
}

/*******************************************************************************
 *                          Timer2_Compare Mode                               *
 *******************************************************************************/

ISR(TIMER2_COMP_vect)
{
	if(g_callBackPtr != NULL_PTR)
	{
		/* Call the Call Back function in the application */
		(*g_callBackPtr)(); /* another method to call the function using pointer to function g_callBackPtr(); */
	}
}
