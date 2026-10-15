#include "stm32f4xx_hal.h"
#include "stm32f4xx_hal_def.h"
#include <icm42688.h>

extern SPI_HandleTypeDef hspi1;

// ICM42688 register write function, sends 2 bytes: first byte is the register
// address with MSB=0 for write, second byte is the value to write reg: register
// address to write to value: value to write to the register
void ICM_WriteReg(uint8_t reg, uint8_t value) {
  uint8_t data[2];
  data[0] = reg & 0x7F; // MSB=0 for write operation
  data[1] = value;

  ICM_CS_LOW();
  HAL_SPI_Transmit(&hspi1, data, 2, ICM_SPI_TIMEOUT);
  ICM_CS_HIGH();
}

// ICM42688 register read function, sends 1 byte for register address with MSB=1
// for read, then reads 1 byte of data reg: register address to read from
// returns: uint8_t value read from the register
uint8_t ICM_ReadReg(uint8_t reg) {
  uint8_t txData = reg | 0x80; // MSB=1 for read operation
  uint8_t rxData = 0;

  ICM_CS_LOW();
  HAL_StatusTypeDef transmitErr =
      HAL_SPI_Transmit(&hspi1, &txData, 1, ICM_SPI_TIMEOUT);
  if (transmitErr == HAL_ERROR) {
    return HAL_ERROR;
  }
  HAL_SPI_Receive(&hspi1, &rxData, 1, ICM_SPI_TIMEOUT);
  ICM_CS_HIGH();

  return rxData;
}

// ICM42688 initialization, soft reset, sanity check, gyro and accel
// configuration returns: HAL_OK or HAL_ERROR if any error occurs
HAL_StatusTypeDef ICM_Init() {
  // reset routine
  ICM_WriteReg(ICM_DEVICE_CONFIG, ICM_SOFT_RESET_CONFIG_CMD);
  HAL_Delay(2);

  // sanity check
  volatile uint8_t whoami = ICM_ReadReg(ICM_WHO_AM_I);
  if (whoami != ICM_WHOAMI_VAL || whoami == HAL_ERROR) {
    return HAL_ERROR;
  }

  // gyro configuration
  ICM_WriteReg(ICM_GYRO_CONFIG0, ICM_GYRO_CONFI_CMD);

  // accel configuration
  ICM_WriteReg(ICM_GYRO_CONFIG0, ICM_ACCEL_CONFIG_CMD);

  // gyro and accel startup on low noise mode
  ICM_WriteReg(ICM_PWR_MGMT0, ICM_GYRO_ACCEL_POWER_ON_CMD);

  // gyro warmup delay
  HAL_Delay(45);

  return HAL_OK;
}