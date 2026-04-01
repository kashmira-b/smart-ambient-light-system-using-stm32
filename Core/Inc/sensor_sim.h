/**
  ******************************************************************************
  * @file    sensor_sim.h
  * @brief   Simulation of an I2C ambient light sensor.
  ******************************************************************************
  */

#ifndef __SENSOR_SIM_H
#define __SENSOR_SIM_H

#include "stm32l4xx_hal.h"

/* Sensor Constants */
#define SENSOR_I2C_ADDR 0x4A
#define SENSOR_REG_LUX  0x00

/**
  * @brief Handles simulation state and calls HAL callbacks.
  *        This should be called in the main loop or a timer.
  */
void SensorSim_Process(void);

/**
  * @brief Generates new synthetic lux data based on time.
  */
float SensorSim_GetCurrentLux(void);

#endif /* __SENSOR_SIM_H */
