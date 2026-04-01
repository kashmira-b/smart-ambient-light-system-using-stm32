/**
  ******************************************************************************
  * @file    main.h
  * @brief   Main application header.
  ******************************************************************************
  */

#ifndef __MAIN_H
#define __MAIN_H

#include "stm32l4xx_hal.h"
#include "uart_log.h"
#include "filter.h"
#include "brightness.h"
#include "sensor_sim.h"

/* Exported void Error_Handler(void) */
void Error_Handler(void);

#endif /* __MAIN_H */
