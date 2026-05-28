#include <msp430.h>
#include "../include/button.h"
#include "../include/timer.h"

#define DEBOUNCE_TIME       50
#define LONG_PRESS_TIME     1000
#define DOUBLE_CLICK_TIME   400

volatile BtnDriverState bt1State = BUTTON_IDLE;
volatile EventType currentEvent = EVENT_NONE;
volatile BtnSpeedState state4_0 = BLINK_SLOW;

// Button events
volatile unsigned char btn1Pressed = 0;
volatile unsigned char btn1Released = 0;
volatile unsigned char btn2Event = 0;

// Last processed times (debounce at app layer)
unsigned long btn1DebounceTime = 0;
unsigned long btn1PressStartTime = 0;
unsigned long btn1ReleaseTime = 0;
unsigned long btn2LastProcessed = 0;

#pragma vector=PORT1_VECTOR
__interrupt void Port_1(void)       // AVOID COMPLEX LOGIC IN ISR; JUST SET FLAG AND CLEAR IFG
{
    if((P1IN & BIT2) == 0)     // is button pressed?
    {
        btn1Pressed = 1;    // Set button pressed flag
        P1IES &= ~BIT2;     // Next interrupt is on release
    }
    else
    {
        btn1Released = 1;   // Set button released flag
        P1IES |= BIT2;      // Next interrupt is on press
    }
    P1IFG &= ~BIT2;     // Clear interrupt flag   
}

#pragma vector=PORT2_VECTOR
__interrupt void Port_2(void)
{
    btn2Event = 1;      // Set button pressed flag
    P2IFG &= ~BIT6;     // Clear interrupt flag   
}

void ButtonInit(void)
{
    // LED setup
    P1DIR |= BIT0;      // set 1.0 as output
    P4DIR |= BIT0;      // set 4.0 as output
  
    // Button setup
    P1DIR &= ~ BIT2;    // set 1.2 as input
    P1REN |= BIT2;      // enable resistor
    P1OUT |= BIT2;      // configure as pull-up resistor

    P2DIR &= ~BIT6;     // set 2.6 as input
    P2REN |= BIT6;
    P2OUT |= BIT6;

    // Interrupt Setup
    P1IES |= BIT2;      // High-to-low edge
    P1IE |= BIT2;       // Enable interrupt
    P1IFG &= ~BIT2;     // Clear pending flag

    P2IES |= BIT6;
    P2IE |= BIT6;
    P2IFG &= ~BIT6;
}

void ButtonProcess(void)
{
    // ---------------------------
    // BUTTON 1 (Button Driver)
    // ---------------------------
    switch(bt1State)
    {
        case BUTTON_IDLE:
            if(btn1Pressed)
            {
                btn1Pressed = 0;
                if(currentTime - btn1DebounceTime > DEBOUNCE_TIME)
                {
                    btn1PressStartTime = currentTime;
                    btn1DebounceTime = currentTime;
                    bt1State = BUTTON_PRESSED;
                }
            }
            break;
        
        case BUTTON_PRESSED:
            if(btn1Released)
            {
                btn1Released = 0;
                if(currentTime - btn1DebounceTime > DEBOUNCE_TIME)
                {
                    btn1ReleaseTime = currentTime;
                    btn1DebounceTime = currentTime;
                    bt1State = BUTTON_WAIT_DOUBLE;
                }
            }
            else if(currentTime - btn1PressStartTime > LONG_PRESS_TIME)
            {
                currentEvent = EVENT_LONG_PRESS;
                bt1State = BUTTON_WAIT_RELEASE;
            }
            break;

        case BUTTON_WAIT_DOUBLE:
            if(btn1Pressed)
            {
                btn1Pressed = 0;
                if(currentTime - btn1DebounceTime > DEBOUNCE_TIME)
                {
                    btn1PressStartTime = currentTime;
                    btn1DebounceTime = currentTime;
                    currentEvent = EVENT_DOUBLE_PRESS;
                    bt1State = BUTTON_WAIT_RELEASE;
                }
            }
            else if (currentTime - btn1ReleaseTime > DOUBLE_CLICK_TIME)
            {
                currentEvent = EVENT_SINGLE_PRESS;
                bt1State = BUTTON_IDLE;
            }
            break;

        case BUTTON_WAIT_RELEASE:
            if(btn1Released)
            {
                btn1Released = 0;
                if(currentTime - btn1DebounceTime > DEBOUNCE_TIME)
                {
                    btn1ReleaseTime = currentTime;
                    btn1DebounceTime = currentTime;
                    bt1State = BUTTON_IDLE;
                }
            }
            break;

    }

    // ---------------------------
    // BUTTON 2 (change blink rate)
    // ---------------------------

    switch(state4_0)
    {
        case BLINK_FAST:
            if(btn2Event)
            {
                btn2Event = 0;
                if(currentTime - btn2LastProcessed > DEBOUNCE_TIME)
                {
                    btn2LastProcessed = currentTime;
                    state4_0 = BLINK_SLOW;
                }
            }
            break;
        
        case BLINK_SLOW:
            if(btn2Event)
            {
                btn2Event = 0;
                if(currentTime - btn2LastProcessed > DEBOUNCE_TIME)
                {
                    btn2LastProcessed = currentTime;
                    state4_0 = BLINK_FAST;
                }
            }
            break;
    }

}

EventType GetEvent(void)
{
    return currentEvent;
}

BtnSpeedState GetBlinkSpeed(void)
{
    return state4_0;
}

void ClearEvent(void)
{
    currentEvent = EVENT_NONE;
}
