#ifndef APP_H
#define APP_H

// FSM for LED Modes
typedef enum {
    MODE_OFF,
    MODE_SLOW_BLINK,
    MODE_FAST_BLINK,
    MODE_PATTERN,
    MODE_DISABLE
} ModeState;

void AppInit(void);
void AppProcess(void);

#endif
