/**
  ******************************************************************************
  * @file    stm32l4xx_hal.h
  * @brief   Mock HAL header for simulation purposes.
  ******************************************************************************
  */

#ifndef __STM32L4XX_HAL_H
#define __STM32L4XX_HAL_H

#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>

/* Exported types ------------------------------------------------------------*/
typedef enum {
  HAL_OK       = 0x00U,
  HAL_ERROR    = 0x01U,
  HAL_BUSY     = 0x02U,
  HAL_TIMEOUT  = 0x03U
} HAL_StatusTypeDef;

typedef struct {
    uint32_t Instance;
} I2C_HandleTypeDef;

typedef struct {
    uint32_t Instance;
} UART_HandleTypeDef;

/* Mock Peripheral Instances */
#define hi2c1 (&(I2C_HandleTypeDef){1})
#define huart2 (&(UART_HandleTypeDef){2})

/* Exported functions --------------------------------------------------------*/
void HAL_Delay(uint32_t Delay);
uint32_t HAL_GetTick(void);

/* Mock Power Management */
void HAL_PWR_EnterSLEEPMode(uint32_t Regulator, uint32_t SLEEPEntry);
#define PWR_MAINREGULATOR_ON 0
#define PWR_SLEEPENTRY_WFI   0

/* Mock I2C functions */
HAL_StatusTypeDef HAL_I2C_Mem_Read_IT(I2C_HandleTypeDef *hi2c, uint16_t DevAddress, uint16_t MemAddress, uint16_t MemAddSize, uint8_t *pData, uint16_t Size);
void HAL_I2C_MemRxCpltCallback(I2C_HandleTypeDef *hi2c);

#endif /* __STM32L4XX_HAL_H */
