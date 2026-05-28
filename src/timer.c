#include <msp430.h>
#include "../include/timer.h"

volatile uint32_t currentTime = 0;

#pragma vector=TIMER0_A0_VECTOR
__interrupt void Timer_A0_ISR(void)
{
    currentTime ++;
}

void TimerInit(void)
{
    // Configure Timer A0
    TA0CCTL0 = CCIE;       // Enable compare interrupt
    TA0CCR0 = 999;          // Set count to 1000 ticks
    TA0CTL = TASSEL__SMCLK | MC__UP | ID__1;    // SMCLK, Up mode, Divider = 1
}
