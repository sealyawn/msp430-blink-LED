#include <msp430.h>
#include "./include/timer.h"
#include "./include/button.h"
#include "./include/app.h"

void main (void)
{
    WDTCTL = WDTPW + WDTHOLD;    // STOP WATCHDOG TIMER
    PM5CTL0 &= ~LOCKLPM5;
    __bis_SR_register(GIE);     // Global interrupt enable

    TimerInit();
    ButtonInit();
    AppInit();

    while(1)
    {
        ButtonProcess();
        AppProcess();   
    }
} 
