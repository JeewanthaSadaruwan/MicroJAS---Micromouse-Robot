#include "DIP.h"
#include "main.h"
#include "BT_Com.h"

// Read individual DIP switch (1-4)
uint8_t dip_read_switch(uint8_t switch_num) {
    switch(switch_num) {
        case 1: return HAL_GPIO_ReadPin(DIP_1_GPIO_Port, DIP_1_Pin);
        case 2: return HAL_GPIO_ReadPin(DIP_2_GPIO_Port, DIP_2_Pin);
        case 3: return HAL_GPIO_ReadPin(DIP_3_GPIO_Port, DIP_3_Pin);
        case 4: return HAL_GPIO_ReadPin(DIP_4_GPIO_Port, DIP_4_Pin);
        default: return 0;
    }
}

// Print DIP switch status
void dip_print_status(void) {
    uint8_t dip1 = dip_read_switch(1);
    uint8_t dip2 = dip_read_switch(2);
    uint8_t dip3 = dip_read_switch(3);
    uint8_t dip4 = dip_read_switch(4);
    
    BT_printf("DIP Switches - DIP1:%d DIP2:%d DIP3:%d DIP4:%d\r\n", 
              dip1, dip2, dip3, dip4);
}

// NEW FUNCTION: Get DIP switches as 4-bit binary value
uint8_t dip_get_value(void) {
    uint8_t dip1 = HAL_GPIO_ReadPin(DIP_1_GPIO_Port, DIP_1_Pin);
    uint8_t dip2 = HAL_GPIO_ReadPin(DIP_2_GPIO_Port, DIP_2_Pin);
    uint8_t dip3 = HAL_GPIO_ReadPin(DIP_3_GPIO_Port, DIP_3_Pin);
    uint8_t dip4 = HAL_GPIO_ReadPin(DIP_4_GPIO_Port, DIP_4_Pin);
    
    // Create 4-bit value (DIP4 DIP3 DIP2 DIP1)
    // DIP4 is MSB (bit 3), DIP1 is LSB (bit 0)
    uint8_t dip_value = (dip1 << 3) | (dip2 << 2) | (dip3 << 1) | dip4;

    return dip_value;
}

