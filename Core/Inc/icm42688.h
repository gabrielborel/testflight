#ifndef INC_ICM42688_H_
#define INC_ICM42688_H_

#include "main.h"
#include "stm32f4xx_hal_def.h"

#define ICM_PWR_MGMT0 0x4E     // power management register
#define ICM_WHO_AM_I 0x75      // who Am I read-only register
#define ICM_WHOAMI_VAL 0x47    // expected value for Who Am I register
#define ICM_DEVICE_CONFIG 0x11 // device configuration register
#define ICM_GYRO_CONFIG0 0x4F  // gyroscope configuration register
#define ICM_ACCEL_CONFIG0 0x50 // accelerometer configuration register

#define ICM_SOFT_RESET_CONFIG_CMD 0x01 // soft reset command
#define ICM_GYRO_CONFI_CMD                                                     \
  0x06 // gyroscope configuration command, configures the Full Scale Range at
       // +=2000dps and Output Data Rate at 1kHz
#define ICM_ACCEL_CONFIG_CMD                                                   \
  0x06 // accelerometer configuration command, configures the Full Scale Range
       // at +=16g and Output Data Rate at 1kHz
#define ICM_GYRO_ACCEL_POWER_ON_CMD                                            \
  0x0F // starts both gyro and accel on Low Noise mode

#define ICM_CS_LOW()                                                           \
  HAL_GPIO_WritePin(IMU_CS_GPIO_Port, IMU_CS_Pin, GPIO_PIN_RESET)
#define ICM_CS_HIGH()                                                          \
  HAL_GPIO_WritePin(IMU_CS_GPIO_Port, IMU_CS_Pin, GPIO_PIN_SET)

#define ICM_SPI_TIMEOUT 5 // timeout for SPI communication in milliseconds

void ICM_WriteReg(uint8_t reg, uint8_t value);
uint8_t ICM_ReadReg(uint8_t reg);
HAL_StatusTypeDef ICM_Init();

#endif /* INC_ICM42688_H_ */