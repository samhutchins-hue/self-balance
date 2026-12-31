#include "mpu-6050.h"
#include <string.h>

#define EXPECTED_VAL 0x68
#define WHO_AM_I 0x75
#define PWR_MGMT_1 0x6B
#define PWR_MGMT_1_CFG 0x01
#define MPU6050_SENSOR_BEGIN_RG 0x3B

static HAL_StatusTypeDef mpu6050_read_registers(mpu6050_t *dev, uint8_t reg,
                                                uint8_t length, uint8_t *data);
static HAL_StatusTypeDef mpu6050_write_register(mpu6050_t *dev, uint8_t reg,
                                                uint8_t *data);
mpu_status_t mpu6050_init(mpu6050_t *dev, I2C_HandleTypeDef *hi2c) {

  dev->hi2c = hi2c;

  // TODO change to float and convert raw sensor readings for user and store in
  // struct
  memset(dev->acc_mpu, 0, sizeof(dev->acc_mpu));
  memset(dev->gyro_mpu, 0, sizeof(dev->gyro_mpu));
  memset(dev->temp_mpu, 0, sizeof(dev->temp_mpu));

  HAL_StatusTypeDef status;
  const uint8_t max_retries = 5;

  for (uint8_t attempt = 0; attempt < max_retries; ++attempt) {
    uint8_t who_am_i_reg = 0;
    status =
        HAL_I2C_Mem_Read(dev->hi2c, MPU6050_I2C_ADDR, WHO_AM_I,
                         I2C_MEMADD_SIZE_8BIT, &who_am_i_reg, 1, HAL_MAX_DELAY);
  }

  uint8_t pwr_mgmt_1_cfg = PWR_MGMT_1_CFG;

  status = HAL_I2C_Mem_Write(dev->hi2c, MPU6050_I2C_ADDR, PWR_MGMT_1,
                             I2C_MEMADD_SIZE_8BIT, &pwr_mgmt_1_cfg, 1,
                             HAL_MAX_DELAY);

  return MPU_OK;
}

HAL_StatusTypeDef mpu6050_read(mpu6050_t *dev) {
  HAL_StatusTypeDef status =
      mpu6050_read_registers(dev, MPU6050_SENSOR_BEGIN_RG, 14, dev->acc_mpu);

  int16_t raw_x_accel = ((uint16_t)dev->acc_mpu[0] << 8) | dev->acc_mpu[1];
  int16_t raw_y_accel = ((uint16_t)dev->acc_mpu[2] << 8) | dev->acc_mpu[3];
  int16_t raw_z_accel = ((uint16_t)dev->acc_mpu[4] << 8) | dev->acc_mpu[5];

  return status;
};

static HAL_StatusTypeDef mpu6050_read_registers(mpu6050_t *dev, uint8_t reg,
                                                uint8_t length, uint8_t *data) {

  return HAL_I2C_Mem_Read(dev->hi2c, MPU6050_I2C_ADDR, reg,
                          I2C_MEMADD_SIZE_8BIT, data, length, HAL_MAX_DELAY);
}
static HAL_StatusTypeDef mpu6050_write_register(mpu6050_t *dev, uint8_t reg,
                                                uint8_t *data) {
  return HAL_I2C_Mem_Write(dev->hi2c, MPU6050_I2C_ADDR, reg,
                           I2C_MEMADD_SIZE_8BIT, data, 1, HAL_MAX_DELAY);
};
