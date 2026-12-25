#include "motor_control.h"
#include "math.h"

void motor_init(const motor_t *motor) {
  motor_brake(motor);
  // TODO: potentially decouple timer start from motor
  HAL_TIM_PWM_Start(motor->htim_motor, motor->htim_motor_ch);
}

void motor_set_speed(const motor_t *motor, float duty_percent) {
  if (duty_percent > 100.0) {

    duty_percent = 100.0;
  }

  if (duty_percent < -100.0) {

    duty_percent = -100.0;
  }

  // (50) / (999 + 1) = 0.05 = 5% duty
  // f_PWM = f_timer / (PSC+1) * (ARR+1)
  // duty_cycle = 100 * (CCR / (ARR+1))
  // CCR = duty_cycle * (ARR+1) / 100
  float ARR = motor->htim_motor->Instance->ARR;
  float CCR = fabsf(duty_percent) * (ARR + 1) / 100;

  if (duty_percent > 0) {

    __HAL_TIM_SET_COMPARE(motor->htim_motor, motor->htim_motor_ch, CCR);

    // IN1 H
    HAL_GPIO_WritePin(motor->cwin_pin_port, motor->cwin_pin_number,
                      GPIO_PIN_SET);
    // IN2 L
    HAL_GPIO_WritePin(motor->ccwin_pin_port, motor->ccwin_pin_number,
                      GPIO_PIN_RESET);
  } else {
    __HAL_TIM_SET_COMPARE(motor->htim_motor, motor->htim_motor_ch, CCR);

    // IN1 L
    HAL_GPIO_WritePin(motor->cwin_pin_port, motor->cwin_pin_number,
                      GPIO_PIN_RESET);
    // IN2 H
    HAL_GPIO_WritePin(motor->ccwin_pin_port, motor->ccwin_pin_number,
                      GPIO_PIN_SET);
  }
}

void motor_set_speed_zero(const motor_t *motor) {
  __HAL_TIM_SET_COMPARE(motor->htim_motor, motor->htim_motor_ch, 0);
}

void motor_brake(const motor_t *motor) {
  // IN1 H
  HAL_GPIO_WritePin(motor->cwin_pin_port, motor->cwin_pin_number, GPIO_PIN_SET);
  // IN2 H
  HAL_GPIO_WritePin(motor->ccwin_pin_port, motor->ccwin_pin_number,
                    GPIO_PIN_SET);
  // PWM H/L
}
void motor_coast(const motor_t *motor) {
  // IN1 L
  HAL_GPIO_WritePin(motor->cwin_pin_port, motor->cwin_pin_number,
                    GPIO_PIN_RESET);
  // IN2 L
  HAL_GPIO_WritePin(motor->ccwin_pin_port, motor->ccwin_pin_number,
                    GPIO_PIN_RESET);
  // PWM H
  uint16_t ARR = motor->htim_motor->Instance->ARR;
  uint16_t CCR = 100 * (ARR + 1) / 100;
  __HAL_TIM_SET_COMPARE(motor->htim_motor, motor->htim_motor_ch, CCR);
}
