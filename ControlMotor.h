#ifndef CONTROL_MOTOR_H
#define CONTROL_MOTOR_H

#include "main.h"
#include <stdint.h>

// Tự động chọn HAL đúng theo chip
#if defined(STM32F1xx)
    #include "stm32f1xx_hal.h"
    #include "stm32f1xx_hal_tim.h"
#elif defined(STM32F4xx)
    #include "stm32f4xx_hal.h"
    #include "stm32f4xx_hal_tim.h"
#elif defined(STM32H7xx)
    #include "stm32h7xx_hal.h"
    #include "stm32h7xx_hal_tim.h"
#endif

// Forward declaration
typedef struct Motor Motor;

// Declare function prototypes (khai báo trước)
void Motor_Start(Motor *self);
void Motor_Stop(Motor *self);
void Motor_SetSpeed(Motor *self, uint8_t speed);
void Motor_Forward(Motor *self);
void Motor_Backward(Motor *self);

struct Motor {
    // Function pointers
    void (*Start)(Motor *self);
    void (*Stop)(Motor *self);
    void (*SetSpeed)(Motor *self, uint8_t speed);
    void (*Forward)(Motor *self);
    void (*Backward)(Motor *self);

    // Hardware config
    GPIO_TypeDef *IN1_Port;
    uint16_t IN1_Pin;
    GPIO_TypeDef *IN2_Port;
    uint16_t IN2_Pin;
    TIM_HandleTypeDef *htim_pwm;
    uint32_t Channel;
};

#endif /* CONTROL_MOTOR_H */
