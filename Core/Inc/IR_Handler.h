#ifndef IR_HANDLER_H
#define IR_HANDLER_H

#include "stm32f4xx_hal.h"
#include "main.h"

/* IR Emitter Definitions */
typedef enum {
    IR_EMITTER_LEFT = 0,
    IR_EMITTER_RIGHT,
    IR_EMITTER_DIAGONAL,
    IR_EMITTER_ALL
} IR_Emitter_t;

/* IR Receiver Definitions */
typedef enum {
    IR_RECEIVER_LEFT = 0,
    IR_RECEIVER_LEFT_FRONT,
    IR_RECEIVER_RIGHT,
    IR_RECEIVER_RIGHT_FRONT,
    IR_RECEIVER_ALL
} IR_Receiver_t;

/* IR Sensor Reading Structure */
typedef struct {
    uint8_t left;
    uint8_t left_front;
    uint8_t right;
    uint8_t right_front;
} IR_Reading_t;

/* Function Prototypes */

// Initialization
void IR_Init(void);

// Emitter Control (PWM)
void IR_Emitter_On(IR_Emitter_t emitter, uint8_t intensity);  // intensity: 0-100%
void IR_Emitter_Off(IR_Emitter_t emitter);
void IR_Emitter_SetIntensity(IR_Emitter_t emitter, uint8_t intensity);

// Receiver Reading
uint8_t IR_Receiver_Read(IR_Receiver_t receiver);
IR_Reading_t IR_Receiver_ReadAll(void);

// Combined Functions
IR_Reading_t IR_ReadWithEmitter(IR_Emitter_t emitter, uint8_t intensity);
void IR_PrintStatus(void);

// Utility Functions
void IR_AllOn(uint8_t intensity);
void IR_AllOff(void);

/* Timer Channel Definitions for PWM */
#define IR_TIMER                    htim8
#define IR_L_EMITTER_CHANNEL        TIM_CHANNEL_2   // PC7 - TIM8_CH2
#define IR_R_EMITTER_CHANNEL        TIM_CHANNEL_3   // PC8 - TIM8_CH3  
#define IR_DIAGONAL_EMITTER_CHANNEL TIM_CHANNEL_4   // PC9 - TIM8_CH4

/* PWM Intensity Definitions */
#define IR_PWM_MAX_VALUE            1000    // Maximum PWM value
#define IR_DEFAULT_INTENSITY        50      // Default 50% intensity

extern TIM_HandleTypeDef htim8;

#endif /* IR_HANDLER_H */