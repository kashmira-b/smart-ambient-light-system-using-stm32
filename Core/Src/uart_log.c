/**
  ******************************************************************************
  * @file    uart_log.c
  * @brief   Implementation of the structured logging system.
  ******************************************************************************
  */

#include "uart_log.h"
#include <stdarg.h>
#include <string.h>

static UART_HandleTypeDef *log_huart;

void Log_Init(UART_HandleTypeDef *huart) {
    log_huart = huart;
    LOG_INFO("Logging system initialized.");
}

void Log_Message(LogLevel level, const char *format, ...) {
    char buffer[256];
    char *level_str;
    uint32_t timestamp = HAL_GetTick();

    switch (level) {
        case LOG_LEVEL_INFO:  level_str = "INFO";  break;
        case LOG_LEVEL_WARN:  level_str = "WARN";  break;
        case LOG_LEVEL_ERROR: level_str = "ERROR"; break;
        default:              level_str = "DEBUG"; break;
    }

    // Prepare timestamp and level prefix
    int prefix_len = snprintf(buffer, sizeof(buffer), "[%8u] [%s] ", timestamp, level_str);

    // Append the actual message
    va_list args;
    va_start(args, format);
    vsnprintf(buffer + prefix_len, sizeof(buffer) - prefix_len, format, args);
    va_end(args);

    // Print to stdout
    printf("%s\n", buffer);

    // Save to file for persistence in simulation
    FILE *f = fopen("sim_log.txt", "a");
    if (f) {
        fprintf(f, "%s\n", buffer);
        fclose(f);
    }
}
