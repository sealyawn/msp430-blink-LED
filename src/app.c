#include <msp430.h>
#include "../include/app.h"
#include "../include/timer.h"
#include "../include/button.h"

#define BLINK_FAST_TIME     500
#define BLINK_SLOW_TIME     1000

volatile ModeState mode = MODE_OFF;

// Blink control
unsigned long lastBlinkTime = 0;
BtnSpeedState btn2Speed;

void AppInit(void)
{
    P1DIR |= BIT0;
    P4DIR |= BIT0;
}

void AppProcess(void)
{
    EventType e = GetEvent();

    // EVENT HANDLING (state transition layer)

    if(e != EVENT_NONE)
    {

        switch(e)
        {
            case EVENT_SINGLE_PRESS:
                // handle single press
                switch(mode)
                {
                    case MODE_OFF:
                        P1OUT &= ~BIT0;
                        P4OUT &= ~BIT0;
                        mode = MODE_SLOW_BLINK;
                        break;
                    case MODE_SLOW_BLINK:
                        P1OUT &= ~BIT0;
                        P4OUT &= ~BIT0;
                        mode = MODE_FAST_BLINK;
                        break;
                    case MODE_FAST_BLINK:
                        P1OUT &= ~BIT0;
                        P4OUT |= BIT0;
                        mode = MODE_PATTERN;
                        break;
                    case MODE_PATTERN:
                        P1OUT &= ~BIT0;
                        P4OUT &= ~BIT0;
                        mode = MODE_OFF;
                        break;
                    case MODE_DISABLE:
                        P1OUT ^= BIT0;
                        break;
                }
                break;

            case EVENT_DOUBLE_PRESS:
                // handle double press
                switch(mode)
                {
                    case MODE_OFF:
                        P1OUT &= ~BIT0;
                        P4OUT |= BIT0;
                        mode = MODE_PATTERN;
                        break;
                    case MODE_SLOW_BLINK:
                        P1OUT &= ~BIT0;
                        P4OUT &= ~BIT0;
                        mode = MODE_OFF;
                        break;
                    case MODE_FAST_BLINK:
                        P1OUT &= ~BIT0;
                        P4OUT &= ~BIT0;
                        mode = MODE_SLOW_BLINK;
                        break;
                    case MODE_PATTERN:
                        P1OUT &= ~BIT0;
                        P4OUT &= ~BIT0;
                        mode = MODE_FAST_BLINK;
                        break;
                    case MODE_DISABLE:
                        P1OUT ^= BIT0;
                        break;
                }
                break;

            case EVENT_LONG_PRESS:
                // handle long press
                if(mode == MODE_DISABLE)
                {
                    P1OUT &= ~BIT0;
                    P4OUT &= ~BIT0;
                    mode = MODE_OFF;
                }
                else
                {
                    mode = MODE_DISABLE;
                }
                break;

            default:
                break;
                
        }
    }

    ClearEvent();

    // OUTPUT LOGIC LAYER

    switch(mode)
    {

        case MODE_OFF:
            break;

        case MODE_SLOW_BLINK:
            if(currentTime - lastBlinkTime > BLINK_SLOW_TIME)
                {
                    P1OUT ^= BIT0;
                    P4OUT ^= BIT0;
                    lastBlinkTime = currentTime;
                }
            break;

        case MODE_FAST_BLINK:
            if(currentTime - lastBlinkTime > BLINK_FAST_TIME)
                {
                    P1OUT ^= BIT0;
                    P4OUT ^= BIT0;
                    lastBlinkTime = currentTime;
                }
            break;

        case MODE_PATTERN:
            if(currentTime - lastBlinkTime > BLINK_SLOW_TIME)
                {
                    P1OUT ^= BIT0;
                    P4OUT ^= BIT0;
                    lastBlinkTime = currentTime;
                }
            break;

        case MODE_DISABLE:

            btn2Speed = GetBlinkSpeed();
            
            switch(btn2Speed)
            {
                case BLINK_FAST:
                    if(currentTime - lastBlinkTime > BLINK_FAST_TIME)
                    {
                        P4OUT ^= BIT0;
                        lastBlinkTime = currentTime;
                    }
                    break;

                case BLINK_SLOW:
                    if(currentTime - lastBlinkTime > BLINK_SLOW_TIME)
                    {
                        P4OUT ^= BIT0;
                        lastBlinkTime = currentTime;
                    }
                    break;
            }
            break;

    }

}
