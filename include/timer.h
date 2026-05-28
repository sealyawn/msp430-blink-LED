#ifndef TIMER_H
#define TIMER_H

#include <stdint.h>

extern volatile uint32_t currentTime;

void TimerInit(void);

#endif
