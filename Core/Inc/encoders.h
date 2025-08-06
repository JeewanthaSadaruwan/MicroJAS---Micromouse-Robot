#ifndef ENCODERS_H
#define ENCODERS_H

#include "stm32f4xx_hal.h"

// Function prototypes
void encoders_init(void);
int32_t encoder_get_left_count(void);
int32_t encoder_get_right_count(void);
void encoder_reset_counts(void);

// ADD THIS EXTERN DECLARATION ⬇️
extern volatile uint32_t interrupt_counter;

#endif /* ENCODERS_H */