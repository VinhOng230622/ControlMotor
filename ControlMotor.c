#include "controlmotor.h"
#include "main.h"

// ========== Implementation ==========

void Motor_Init(Motor *motor,
                GPIO_TypeDef *IN1_Port, uint16_t IN1_Pin,
                GPIO_TypeDef *IN2_Port, uint16_t IN2_Pin,
                TIM_HandleTypeDef *htim_pwm, uint32_t Channel) {
    motor->IN1_Port = IN1_Port;
    motor->IN1_Pin = IN1_Pin;
    motor->IN2_Port = IN2_Port;
    motor->IN2_Pin = IN2_Pin;
    motor->htim_pwm = htim_pwm;
    motor->Channel = Channel;

    // Gán method - BỎ TỪ KHÓA 'static' Ở ĐÂY
    motor->Start = Motor_Start;
    motor->Stop = Motor_Stop;
    motor->SetSpeed = Motor_SetSpeed;
    motor->Forward = Motor_Forward;
    motor->Backward = Motor_Backward;
}

// BỎ TỪ KHÓA 'static' Ở TẤT CẢ CÁC HÀM DƯỚI ĐÂY
void Motor_Start(Motor *self) {
    HAL_TIM_PWM_Start(self->htim_pwm, self->Channel);
}

void Motor_Stop(Motor *self) {
    HAL_TIM_PWM_Stop(self->htim_pwm, self->Channel);
    HAL_GPIO_WritePin(self->IN1_Port, self->IN1_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(self->IN2_Port, self->IN2_Pin, GPIO_PIN_RESET);
}

void Motor_SetSpeed(Motor *self, uint8_t speed) {
    if (speed > 100) speed = 100;
    uint32_t pwm = (__HAL_TIM_GET_AUTORELOAD(self->htim_pwm) + 1) * speed / 100;
    __HAL_TIM_SET_COMPARE(self->htim_pwm, self->Channel, pwm);
}

void Motor_Forward(Motor *self) {
    HAL_GPIO_WritePin(self->IN1_Port, self->IN1_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(self->IN2_Port, self->IN2_Pin, GPIO_PIN_RESET);
}

void Motor_Backward(Motor *self) {
    HAL_GPIO_WritePin(self->IN1_Port, self->IN1_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(self->IN2_Port, self->IN2_Pin, GPIO_PIN_SET);
}
