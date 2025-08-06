# include "motors.h"
# include "main.h"
# include "encoders.h"
# include "BT_Com.h"

extern TIM_HandleTypeDef htim4;  // Declare external timer handle

// Target variables for distance control
static volatile int32_t target_left_count = 0;
static volatile int32_t target_right_count = 0;
static volatile uint8_t target_reached = 0;

// Motor Control - Move Forward
void motor_run(int speed){
//   Left Motor Control

  HAL_GPIO_WritePin(AIN1_GPIO_Port, AIN1_Pin, 1); // Forward direction
  HAL_GPIO_WritePin(AIN2_GPIO_Port, AIN2_Pin, 0); // Forward direction
  // Start PWM for motor control

  TIM4->CCR3 = speed; // Set duty cycle
  HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_3); // Start PWM on TIM4 Channel 3


  // Right Motor Control - Forward  

  HAL_GPIO_WritePin(BIN1_GPIO_Port, BIN1_Pin, 0); // Forward direction
  HAL_GPIO_WritePin(BIN2_GPIO_Port, BIN2_Pin, 1); // Forward direction
  // Start PWM for motor control


  TIM4->CCR4 = speed; // Set duty cycle
  HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_4); // Start PWM on TIM4 Channel 4
}

// Motor Control - Stop
void motor_stop(void)
{
    HAL_TIM_PWM_Stop(&htim4, TIM_CHANNEL_3);
    HAL_TIM_PWM_Stop(&htim4, TIM_CHANNEL_4);
    
    HAL_GPIO_WritePin(AIN1_GPIO_Port, AIN1_Pin, 0);
    HAL_GPIO_WritePin(AIN2_GPIO_Port, AIN2_Pin, 0);
    HAL_GPIO_WritePin(BIN1_GPIO_Port, BIN1_Pin, 0);
    HAL_GPIO_WritePin(BIN2_GPIO_Port, BIN2_Pin, 0);
}

// NEW: Convert distance to encoder counts
int32_t distance_to_counts(float distance_cm) {
    return (int32_t)(distance_cm / CM_PER_PULSE);
}

// NEW: Run robot for specific distance
void motor_run_distance(float distance_cm, int speed) {
    // Reset encoders
    encoder_reset_counts();
    
    // Calculate target encoder counts
    int32_t target_counts = distance_to_counts(distance_cm);
    target_left_count = target_counts;
    target_right_count = target_counts;
    target_reached = 0;
    
    // Start motors
    motor_run(speed);
    
    BT_printf("Moving %.1f cm (target: %ld counts)\r\n", distance_cm, target_counts);
}

// NEW: Check if target distance reached
uint8_t motor_is_target_reached(void) {
    int32_t left_count = encoder_get_right_count();
    int32_t right_count = encoder_get_right_count();
    
    // Check if both wheels reached target
    if (left_count >= target_left_count && right_count >= target_right_count) {
        if (!target_reached) {
            motor_stop();
            target_reached = 1;
            BT_printf("Target reached! L:%ld R:%ld\r\n", left_count, right_count);
        }
        return 1;
    }
    return 0;
}

// NEW: Test function for distance calibration
void test_distance_calibration(void) {
    BT_printf("=== DISTANCE CALIBRATION TEST ===\r\n");
    BT_printf("PPR: %d, Wheel diameter: %.1f cm\r\n", 
              ENCODER_PULSES_PER_REVOLUTION, WHEEL_DIAMETER_CM);
    BT_printf("Calculated cm per pulse: %.4f\r\n", CM_PER_PULSE);
    
    // Test moving 10 cm
    BT_printf("Moving 10 cm forward...\r\n");
    motor_run_distance(10.0, 40);
    
    // Wait for completion
    while (!motor_is_target_reached()) {
        int32_t left = encoder_get_left_count();
        int32_t right = encoder_get_right_count();
        BT_printf("Progress: L:%ld R:%ld\r\n", left, right);
        HAL_Delay(200);
    }
    
    BT_printf("Test complete! Measure actual distance moved.\r\n");
}




