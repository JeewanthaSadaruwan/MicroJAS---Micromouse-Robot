#ifndef DIP_H
#define DIP_H

#include "stm32f4xx_hal.h"

/* DIP Switch Position Definitions */
#define DIP_ON          0   // DIP switch ON position (pulled to GND)
#define DIP_OFF         1   // DIP switch OFF position (pulled HIGH)

/* DIP Mode Definitions */
#define DIP_MODE_1000   8   // Binary 1000 = Decimal 8

/* Function Prototypes */
uint8_t dip_read_switch(uint8_t switch_num);   // Read individual switch (1-4)
void dip_print_status(void);                   // Print DIP switch status
uint8_t dip_get_value(void);                   // Get 4-bit DIP value
// uint8_t dip_is_mode(uint8_t target_mode);      // Check if DIP matches target mode

#endif /* DIP_H */