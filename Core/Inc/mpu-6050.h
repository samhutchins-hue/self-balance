#ifndef INC_MPU_6050_H_
#define INC_MPU_6050_H_

#include "stm32g4xx_hal.h"

typedef enum {
  MPU_OK = 0,
  MPU_ERR_BUS,
  MPU_ERR_ID,
} mpu_status_t;

#define MPU6050_I2C_ADDR (0x68 << 1U)
// TODO: change uint8_t to float aka handle conversion of raw values for user
typedef struct {
  I2C_HandleTypeDef *hi2c;
  uint8_t acc_mpu[6];
  uint8_t temp_mpu[2];
  uint8_t gyro_mpu[6];
  float acc_data[3];
  float temp_data;
  float gyro_data[3];
} mpu6050_t;

mpu_status_t mpu6050_init(mpu6050_t *dev, I2C_HandleTypeDef *hi2c);
HAL_StatusTypeDef mpu6050_read(mpu6050_t *dev);

#endif // INC_MPU_6050_H_
