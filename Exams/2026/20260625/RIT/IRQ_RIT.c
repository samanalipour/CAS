/*********************************************************************************************************
**--------------File Info---------------------------------------------------------------------------------
** File name:           IRQ_RIT.c
** Last modified Date:  2014-09-25
** Last Version:        V1.00
** Descriptions:        functions to manage T0 and T1 interrupts
** Correlated files:    RIT.h
**--------------------------------------------------------------------------------------------------------
*********************************************************************************************************/
#include "LPC17xx.h"
#include "RIT.h"
#include "../Main.h"
/******************************************************************************
** Function name:		RIT_IRQHandler
**
** Descriptions:		REPETITIVE INTERRUPT TIMER handler
**
** parameters:			None
** Returned value:		None
**
******************************************************************************/
#include <stdbool.h>
int guess[4];
int secret[4];
int guessFrequency[4];
int secretFrequency[4];
bool sel_flag = 1;
bool secret_flag = 1;
int BullsAndCows(int guess[4], int secret[4], int guessFrequency[4], int secretFrequency[4]);
void RIT_IRQHandler (void)
{			
		if((LPC_GPIO1->FIOPIN & (1<<25)) == 0){			//sel
			if(sel_flag){
				LED_Out(0);
				for(int i=0;i<4;i++)guess[i]=0;
				if(secret_flag){
					uint32_t timer_value = read_timer(0);
					secret[0] = timer_value & 3;
					secret[1] = (timer_value>>4) & 3;
					secret[2] = (timer_value>>8) & 3;
					secret[3] = (timer_value>>12)& 3;
					secret_flag=0;
				}
				sel_flag = 0;
			}else{
				for(int i=0;i<4;i++){
					guessFrequency[i]=0;
					secretFrequency[i]=0;
				}
				int Result = BullsAndCows(guess, secret, guessFrequency, secretFrequency);
				LED_Out(Result);
				Result = Result>>4;
				if(Result==15){
					while(1);
				}else{
					sel_flag = 1;
				}
			}

			
		}	
		if((LPC_GPIO1->FIOPIN & (1<<26)) == 0){			//down
			guess[0]++;
			if(guess[0]==4)guess[0]=0;
			if(guess[0] & 1)LED_On(11-11);
			else LED_Off(11-11);
			if(guess[0] & 2)LED_On(11-10);
			else LED_Off(11-10);
		}
		if((LPC_GPIO1->FIOPIN & (1<<27)) == 0){			//left
			guess[1]++;
			if(guess[1]==4)guess[1]=0;
			if(guess[1] & 1)LED_On(11-9);
			else LED_Off(11-9);
			if(guess[1] & 2)LED_On(11-8);
			else LED_Off(11-8);
		}
		if((LPC_GPIO1->FIOPIN & (1<<28)) == 0){			//right
			guess[2]++;
			if(guess[2]==4)guess[2]=0;
			if(guess[2] & 1)LED_On(11-7);
			else LED_Off(11-7);
			if(guess[2] & 2)LED_On(11-6);
			else LED_Off(11-6);
		}
		if((LPC_GPIO1->FIOPIN & (1<<29)) == 0){			//up
			guess[3]++;
			if(guess[3]==4)guess[3]=0;
			if(guess[3] & 1)LED_On(11-5);
			else LED_Off(11-5);
			if(guess[3] & 2)LED_On(11-4);
			else LED_Off(11-4);
		}
  LPC_RIT->RICTRL |= 0x1;	/* clear interrupt flag */
	
}

/******************************************************************************
**                            End Of File
******************************************************************************/
