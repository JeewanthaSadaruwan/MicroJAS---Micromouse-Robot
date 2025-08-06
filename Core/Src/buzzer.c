#include "buzzer.h"
#include "main.h"

extern TIM_HandleTypeDef htim3;  // ← ADD "extern" here - just declare, don't define

// Initialize the buzzer

//input the duty cycle as attribute
void buzzer_on(int dutycycle) {
    // Set the PWM duty cycle to turn on the buzzer
    TIM3->CCR1 = dutycycle;  // Adjust this value for desired volume
    HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1); // Start PWM on TIM3 Channel 1
}

void buzzer_off(void) {
    // Stop the PWM signal to turn off the buzzer
    HAL_TIM_PWM_Stop(&htim3, TIM_CHANNEL_1);
}

