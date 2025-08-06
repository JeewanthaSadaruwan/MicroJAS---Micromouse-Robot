#include "encoders.h"
#include "main.h"

// Encoder variables
volatile int32_t encoder_left_count = 0;
volatile int32_t encoder_right_count = 0;

// Previous states for direction detection
volatile uint8_t encoder_left_last_state = 0;
volatile uint8_t encoder_right_last_state = 0;

// Add this variable
volatile uint32_t interrupt_counter = 0;

// Initialize encoders
void encoders_init(void) {
    // Reset counters
    encoder_left_count = 0;
    encoder_right_count = 0;
    
    // Read initial states          
    
    
    
// look at this for now it take both motors as same 




    encoder_left_last_state = HAL_GPIO_ReadPin(Left_Encoder_CHA_GPIO_Port, Left_Encoder_CHA_Pin);
    encoder_right_last_state = HAL_GPIO_ReadPin(Right_Encoder_CHA_GPIO_Port, Right_Encoder_CHA_Pin);
}

// Get encoder counts
int32_t encoder_get_left_count(void) {
    return encoder_left_count;
}

int32_t encoder_get_right_count(void) {
    return encoder_right_count;
}

// Reset encoder counts
void encoder_reset_counts(void) {
    encoder_left_count = 0;
    encoder_right_count = 0;
}

// GPIO EXTI Callback
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin) {
    interrupt_counter++;  // Count all interrupts
    
    // Left Encoder Channel A interrupt
    if (GPIO_Pin == Left_Encoder_CHA_Pin) {
        encoder_left_count++;  // Simple increment for testing
        // BT_printf("Left encoder triggered!\r\n");  // Debug message
    }
    
    // Right Encoder Channel A interrupt
    if (GPIO_Pin == Right_Encoder_CHA_Pin) {
        encoder_right_count++;  // Simple increment for testing
        // BT_printf("Right encoder triggered!\r\n");  // Debug message
    }
}

// In your main loop, print this:
// BT_printf("Interrupts: %lu, Left: %ld, Right: %ld\r\n",   
//           interrupt_counter, encoder_left_count, encoder_right_count);



