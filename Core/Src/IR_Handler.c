#include "IR_Handler.h"
#include "BT_Com.h"

// External timer handle
extern TIM_HandleTypeDef htim8;

// Initialize IR sensors
void IR_Init(void) {
    // Start PWM channels for emitters
    HAL_TIM_PWM_Start(&IR_TIMER, IR_L_EMITTER_CHANNEL);
    HAL_TIM_PWM_Start(&IR_TIMER, IR_R_EMITTER_CHANNEL);
    HAL_TIM_PWM_Start(&IR_TIMER, IR_DIAGONAL_EMITTER_CHANNEL);
    
    // Initialize all emitters OFF
    IR_AllOff();
    
    BT_printf("IR sensors initialized\r\n");
}

// Turn on specific emitter with intensity (0-100%)
void IR_Emitter_On(IR_Emitter_t emitter, uint8_t intensity) {
    // Limit intensity to 0-100%
    if (intensity > 100) intensity = 100;
    
    // Calculate PWM value (0-1000 based on intensity)
    uint32_t pwm_value = (intensity * IR_PWM_MAX_VALUE) / 100;
    
    switch(emitter) {
        case IR_EMITTER_LEFT:
            __HAL_TIM_SET_COMPARE(&IR_TIMER, IR_L_EMITTER_CHANNEL, pwm_value);
            break;
            
        case IR_EMITTER_RIGHT:
            __HAL_TIM_SET_COMPARE(&IR_TIMER, IR_R_EMITTER_CHANNEL, pwm_value);
            break;
            
        case IR_EMITTER_DIAGONAL:
            __HAL_TIM_SET_COMPARE(&IR_TIMER, IR_DIAGONAL_EMITTER_CHANNEL, pwm_value);
            break;
            
        case IR_EMITTER_ALL:
            __HAL_TIM_SET_COMPARE(&IR_TIMER, IR_L_EMITTER_CHANNEL, pwm_value);
            __HAL_TIM_SET_COMPARE(&IR_TIMER, IR_R_EMITTER_CHANNEL, pwm_value);
            __HAL_TIM_SET_COMPARE(&IR_TIMER, IR_DIAGONAL_EMITTER_CHANNEL, pwm_value);
            break;
    }
}

// Turn off specific emitter
void IR_Emitter_Off(IR_Emitter_t emitter) {
    IR_Emitter_On(emitter, 0);  // Set intensity to 0%
}

// Set emitter intensity
void IR_Emitter_SetIntensity(IR_Emitter_t emitter, uint8_t intensity) {
    IR_Emitter_On(emitter, intensity);
}

// Read specific receiver
uint8_t IR_Receiver_Read(IR_Receiver_t receiver) {
    switch(receiver) {
        case IR_RECEIVER_LEFT:
            return HAL_GPIO_ReadPin(L_Receiver_GPIO_Port, L_Receiver_Pin);
            
        case IR_RECEIVER_LEFT_FRONT:
            return HAL_GPIO_ReadPin(LF_Receiver_GPIO_Port, LF_Receiver_Pin);
            
        case IR_RECEIVER_RIGHT:
            return HAL_GPIO_ReadPin(R_Receiver_GPIO_Port, R_Receiver_Pin);
            
        case IR_RECEIVER_RIGHT_FRONT:
            return HAL_GPIO_ReadPin(RF_Receiver_GPIO_Port, RF_Receiver_Pin);
            
        default:
            return 0;
    }
}

// Read all receivers
IR_Reading_t IR_Receiver_ReadAll(void) {
    IR_Reading_t reading;
    
    reading.left = HAL_GPIO_ReadPin(L_Receiver_GPIO_Port, L_Receiver_Pin);
    reading.left_front = HAL_GPIO_ReadPin(LF_Receiver_GPIO_Port, LF_Receiver_Pin);
    reading.right = HAL_GPIO_ReadPin(R_Receiver_GPIO_Port, R_Receiver_Pin);
    reading.right_front = HAL_GPIO_ReadPin(RF_Receiver_GPIO_Port, RF_Receiver_Pin);
    
    return reading;
}

// Read receivers with specific emitter ON
IR_Reading_t IR_ReadWithEmitter(IR_Emitter_t emitter, uint8_t intensity) {
    IR_Reading_t reading;
    
    // Turn on specified emitter
    if (emitter == IR_EMITTER_ALL) {
        IR_AllOn(intensity);
    } else {
        IR_AllOff();  // Turn off all first
        IR_Emitter_On(emitter, intensity);
    }
    
    // Small delay for IR to stabilize
    HAL_Delay(10);
    
    // Read all receivers
    reading = IR_Receiver_ReadAll();
    
    return reading;
}

// Turn on all emitters
void IR_AllOn(uint8_t intensity) {
    IR_Emitter_On(IR_EMITTER_ALL, intensity);
}

// Turn off all emitters
void IR_AllOff(void) {
    IR_Emitter_Off(IR_EMITTER_ALL);
}

// Print IR sensor status
void IR_PrintStatus(void) {
    IR_Reading_t reading = IR_Receiver_ReadAll();
    
    BT_printf("=== IR SENSOR STATUS ===\r\n");
    BT_printf("Left: %d, Left Front: %d\r\n", reading.left, reading.left_front);
    BT_printf("Right: %d, Right Front: %d\r\n", reading.right, reading.right_front);
    BT_printf("========================\r\n");
}