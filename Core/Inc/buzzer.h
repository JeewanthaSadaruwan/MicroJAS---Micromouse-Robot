#ifndef BUZZER_H
#define BUZZER_H

#include "stm32f4xx_hal.h"

/* Buzzer Function Prototypes */

// Basic Buzzer Functions

void buzzer_on(int dutycycle);                                      // Turn buzzer on
void buzzer_off(void);                                     // Turn buzzer off

#endif