

void Motor_Init(Motor* motor, TIM_HandleTypeDef* htim, uint32_t channel)
{
    motor->htim = htim;
    motor->channel = channel;
    HAL_TIM_PWM_Start(htim, channel);
    motor->Speed = 0;
    motor->Forward = Motor_Forward;
    motor->Backward = Motor_Backward;
}

void Motor_Run(Motor* motor, GPIO_TypeDef* IN1_Port, uint16_t IN1_Pin, GPIO_TypeDef* IN2_Port, uint16_t IN2_Pin)
{
    motor->IN1_Port = IN1_Port;
    motor->IN1_Pin = IN1_Pin;
    motor->IN2_Port = IN2_Port;
    motor->IN2_Pin = IN2_Pin;
    HAL_GPIO_WritePin(IN1_Port, IN1_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(IN2_Port, IN2_Pin, GPIO_PIN_RESET);
}



void DiThang()
{
  //Hai động cơ bên trái
    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, 512);
   Motor_Run(&motor1L, GPIOD, GPIO_PIN_9, GPIOD, GPIO_PIN_10);

  __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_2, 512);
    Motor_Run(&motor2L, GPIOD, GPIO_PIN_11, GPIOD, GPIO_PIN_12);

    //Hai động cơ bên phải
  __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_3, 512);
    Motor_Run(&motor1R, GPIOD, GPIO_PIN_13, GPIOD, GPIO_PIN_14);

    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_4, 512);
    Motor_Run(&motor2R, GPIOD, GPIO_PIN_15, GPIOC, GPIO_PIN_6);

}

void QuayTrai()
{
    //Hai động cơ bên trái
    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, 64);
    Motor_Run(&motor1L, GPIOD, GPIO_PIN_9, GPIOD, GPIO_PIN_10);

    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_2, 64);
    Motor_Run(&motor2L, GPIOD, GPIO_PIN_11, GPIOD, GPIO_PIN_12);


    //Hai động cơ bên phải
    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_3, 512);
    Motor_Run(&motor1R, GPIOD, GPIO_PIN_13, GPIOD, GPIO_PIN_14);

    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_4, 512);
    Motor_Run(&motor2R, GPIOD, GPIO_PIN_15, GPIOC, GPIO_PIN_6);


}

void QuayPhai()
{
    //Hai động cơ bên trái
    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, 512);
    Motor_Run(&motor1L, GPIOD, GPIO_PIN_9, GPIOD, GPIO_PIN_10);

    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_2, 512);
    Motor_Run(&motor2L, GPIOD, GPIO_PIN_11, GPIOD, GPIO_PIN_12);


    //Hai động cơ bên phải
    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_3, 64);
    Motor_Run(&motor1R, GPIOD, GPIO_PIN_13, GPIOD, GPIO_PIN_14);

    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_4, 64);
    Motor_Run(&motor2R, GPIOD, GPIO_PIN_15, GPIOC, GPIO_PIN_6);


}
 void Dung()
{
    //Hai động cơ bên trái
    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, 0);
    Motor_Run(&motor1L, GPIOD, GPIO_PIN_9, GPIOD, GPIO_PIN_10);

    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_2, 0);
    Motor_Run(&motor2L, GPIOD, GPIO_PIN_11, GPIOD, GPIO_PIN_12);

    //Hai động cơ bên phải
    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_3, 0);
    Motor_Run(&motor1R, GPIOD, GPIO_PIN_13, GPIOD, GPIO_PIN_14);

    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_4, 0);
    Motor_Run(&motor2R, GPIOD, GPIO_PIN_15, GPIOC, GPIO_PIN_6);
}