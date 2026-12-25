// motor_control.h

#ifndef INC_MOTOR_CONTROL_H_
#define INC_MOTOR_CONTROL_H_

#include "stm32g4xx_hal.h"

typedef struct {
  TIM_HandleTypeDef *htim_motor;
  uint32_t htim_motor_ch;
  GPIO_TypeDef *cwin_pin_port;
  uint16_t cwin_pin_number;
  GPIO_TypeDef *ccwin_pin_port;
  uint16_t ccwin_pin_number;
} motor_t;

void motor_init(const motor_t *motor);
void motor_set_speed(const motor_t *motor, float duty_percent);
void motor_set_speed_zero(const motor_t *motor);
void motor_brake(const motor_t *motor);
void motor_coast(const motor_t *motor);

#endif // INC_MOTOR_CONTROL_H_
