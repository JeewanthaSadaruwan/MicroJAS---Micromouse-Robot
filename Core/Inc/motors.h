#ifndef MOTORS_H
#define MOTORS_H

#include "stm32f4xx_hal.h"

/* Motor Control Function Prototypes */
void motor_run(int speed);
void motor_stop(void);

// Distance control functions
void motor_run_distance(float distance_cm, int speed);
uint8_t motor_is_target_reached(void);
void test_distance_calibration(void);

/* Encoder Configuration - UPDATED WITH YOUR VALUES */
#define ENCODER_PULSES_PER_REVOLUTION  140      // ← Your measured value!
#define WHEEL_DIAMETER_CM              3.2      // ← Measure your wheel diameter
#define WHEEL_CIRCUMFERENCE_CM         (3.14159 * WHEEL_DIAMETER_CM)    //circumference is 10.053088
#define CM_PER_PULSE                   (WHEEL_CIRCUMFERENCE_CM / ENCODER_PULSES_PER_REVOLUTION)

/* Motor Speed Defines */
#define MOTOR_SPEED_MIN     10
#define MOTOR_SPEED_MAX     100
#define MOTOR_SPEED_DEFAULT 50

#endif /* MOTORS_H */ 