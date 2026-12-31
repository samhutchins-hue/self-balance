#ifndef INC_MPU_6050_H_
#define INC_MPU_6050_H_

#include "stm32g4xx_hal.h"

typedef enum {
  MPU_OK = 0,
  MPU_ERR_BUS,
  MPU_ERR_ID,
  MPU_ERR_CONFIG,
} mpu6050_status_t;

typedef struct {
  float accel_g[3];
  float gyro_dps[3];
  float temp_c;
} mpu6050_sample_t;

typedef struct {
  I2C_HandleTypeDef *hi2c;
} mpu6050_t;

mpu6050_status_t mpu6050_init(mpu6050_t *dev, I2C_HandleTypeDef *hi2c);
mpu6050_status_t mpu6050_read(mpu6050_t *dev, mpu6050_sample_t *out);

#endif // INC_MPU_6050_H_
