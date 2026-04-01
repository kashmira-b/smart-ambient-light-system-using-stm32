/**
  ******************************************************************************
  * @file    uart_log.h
  * @brief   Structured logging system over UART.
  ******************************************************************************
  */

#ifndef __UART_LOG_H
#define __UART_LOG_H

#include "stm32l4xx_hal.h"

typedef enum {
    LOG_LEVEL_INFO,
    LOG_LEVEL_WARN,
    LOG_LEVEL_ERROR
} LogLevel;

/**
  * @brief Initializes the logging system.
  */
void Log_Init(UART_HandleTypeDef *huart);

/**
  * @brief Logs a message with a specific level.
  */
void Log_Message(LogLevel level, const char *format, ...);

/* Helper macros for easier logging */
#define LOG_INFO(fmt, ...) Log_Message(LOG_LEVEL_INFO, fmt, ##__VA_ARGS__)
#define LOG_WARN(fmt, ...) Log_Message(LOG_LEVEL_WARN, fmt, ##__VA_ARGS__)
#define LOG_ERROR(fmt, ...) Log_Message(LOG_LEVEL_ERROR, fmt, ##__VA_ARGS__)

#endif /* __UART_LOG_H */
