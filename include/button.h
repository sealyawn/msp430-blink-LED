#ifndef BUTTON_H
#define BUTTON_H

#include <stdint.h>

// FSM for Button Driver
typedef enum {
    BUTTON_IDLE,
    BUTTON_PRESSED,
    BUTTON_WAIT_DOUBLE,
    BUTTON_WAIT_RELEASE
} BtnDriverState;

// FSM for Button Events
typedef enum {
    EVENT_NONE,
    EVENT_SINGLE_PRESS,
    EVENT_DOUBLE_PRESS,
    EVENT_LONG_PRESS
} EventType;

// FSM for Blink Speeds
typedef enum {
    BLINK_SLOW,
    BLINK_FAST
} BtnSpeedState;

void ButtonInit(void);
void ButtonProcess(void);

EventType GetEvent(void);
BtnSpeedState GetBlinkSpeed(void);
void ClearEvent(void);

#endif
