#include "mpu-6050.h"
#include <string.h>

/* datasheet states 20-100 ms for startup */
#define MPU6050_MAX_RETRIES 15
#define MPU6050_RETRY_DELAY_MS 10
#define MPU6050_I2C_TIMEOUT_MS 10
#define MPU6050_INIT_DELAY_MS 50
#define MPU6050_WHO_AM_I_VALUE 0x68
#define MPU6050_REG_WHO_AM_I 0x75
#define PWR_MGMT_1 0x6B
#define PWR_MGMT_1_CFG 0x01
#define MPU6050_SENSOR_BEGIN_RG 0x3B
#define MPU6050_I2C_ADDR (0x68 << 1U)

#define MPU6050_TEMP_DIV 340.0f
#define MPU6050_TEMP_ADD 36.53f
#define MPU6050_ACCEL_DIV 16384.0f
#define MPU6050_GYRO_DIV 131.0f

static HAL_StatusTypeDef mpu6050_read_registers(mpu6050_t *dev, uint8_t reg,
                                                uint8_t length, uint8_t *data);
static HAL_StatusTypeDef mpu6050_write_register(mpu6050_t *dev, uint8_t reg,
                                                uint8_t *data);
static HAL_StatusTypeDef mpu6050_read_register(mpu6050_t *dev, uint8_t reg,
                                               uint8_t *data);

static inline int16_t combine_bytes_be(uint8_t msb, uint8_t lsb) {
  return (int16_t)(((uint16_t)msb << 8U) | (uint16_t)lsb);
}

mpu6050_status_t mpu6050_init(mpu6050_t *dev, I2C_HandleTypeDef *hi2c) {
  memset(dev, 0, sizeof(*dev));
  dev->hi2c = hi2c;

  HAL_StatusTypeDef status = HAL_ERROR;
  uint8_t id = 0;

  for (uint8_t attempt = 0; attempt < MPU6050_MAX_RETRIES; ++attempt) {
    status = mpu6050_read_register(dev, MPU6050_REG_WHO_AM_I, &id);
    if (status == HAL_OK) {
      break;
    }
    HAL_Delay(MPU6050_RETRY_DELAY_MS);
  }

  if (status != HAL_OK) {
    return MPU_ERR_BUS;
  }

  if (id != MPU6050_WHO_AM_I_VALUE) {
    return MPU_ERR_ID;
  }

  uint8_t cfg = PWR_MGMT_1_CFG;

  if (mpu6050_write_register(dev, PWR_MGMT_1, &cfg) != HAL_OK) {
    return MPU_ERR_BUS;
  }

  uint8_t read_cfg = 0x0;
  if (mpu6050_read_register(dev, PWR_MGMT_1, &read_cfg) != HAL_OK) {
    return MPU_ERR_BUS;
  }
  if (read_cfg != PWR_MGMT_1_CFG) {
    return MPU_ERR_CONFIG;
  }

  HAL_Delay(MPU6050_INIT_DELAY_MS);
  return MPU_OK;
}

mpu6050_status_t mpu6050_read(mpu6050_t *dev, mpu6050_sample_t *out) {

  uint8_t buf[14];

  if (mpu6050_read_registers(dev, MPU6050_SENSOR_BEGIN_RG, sizeof(buf), buf) !=
      HAL_OK) {
    return MPU_ERR_BUS;
  }

  // raw accel_g
  int16_t raw_x_accel = combine_bytes_be(buf[0], buf[1]);
  int16_t raw_y_accel = combine_bytes_be(buf[2], buf[3]);
  int16_t raw_z_accel = combine_bytes_be(buf[4], buf[5]);
  // raw temp_c
  int16_t raw_temp = combine_bytes_be(buf[6], buf[7]);
  // raw gyro_dps
  int16_t raw_x_gyro = combine_bytes_be(buf[8], buf[9]);
  int16_t raw_y_gyro = combine_bytes_be(buf[10], buf[11]);
  int16_t raw_z_gyro = combine_bytes_be(buf[12], buf[13]);

  // TODO: convert raw sensor values to floats
  // TODO: set sensor values of out struct
  out->accel_g[0] = (float)raw_x_accel / MPU6050_ACCEL_DIV;
  out->accel_g[1] = (float)raw_y_accel / MPU6050_ACCEL_DIV;
  out->accel_g[2] = (float)raw_z_accel / MPU6050_ACCEL_DIV;

  out->gyro_dps[0] = (float)raw_x_gyro / MPU6050_GYRO_DIV;
  out->gyro_dps[1] = (float)raw_y_gyro / MPU6050_GYRO_DIV;
  out->gyro_dps[2] = (float)raw_z_gyro / MPU6050_GYRO_DIV;

  out->temp_c = (float)raw_temp / MPU6050_TEMP_DIV + MPU6050_TEMP_ADD;

  return MPU_OK;
}

static HAL_StatusTypeDef mpu6050_read_registers(mpu6050_t *dev, uint8_t reg,
                                                uint8_t length, uint8_t *data) {

  return HAL_I2C_Mem_Read(dev->hi2c, MPU6050_I2C_ADDR, reg,
                          I2C_MEMADD_SIZE_8BIT, data, length,
                          MPU6050_I2C_TIMEOUT_MS);
}

static HAL_StatusTypeDef mpu6050_read_register(mpu6050_t *dev, uint8_t reg,
                                               uint8_t *data) {

  return HAL_I2C_Mem_Read(dev->hi2c, MPU6050_I2C_ADDR, reg,
                          I2C_MEMADD_SIZE_8BIT, data, 1,
                          MPU6050_I2C_TIMEOUT_MS);
}

static HAL_StatusTypeDef mpu6050_write_register(mpu6050_t *dev, uint8_t reg,
                                                uint8_t *data) {
  return HAL_I2C_Mem_Write(dev->hi2c, MPU6050_I2C_ADDR, reg,
                           I2C_MEMADD_SIZE_8BIT, data, 1,
                           MPU6050_I2C_TIMEOUT_MS);
}
