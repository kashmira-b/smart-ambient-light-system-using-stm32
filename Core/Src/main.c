/**
  ******************************************************************************
  * @file    main.c
  * @brief   Main program body integrated for simulation.
  ******************************************************************************
  */

#include "main.h"
#include <time.h>

/* Global variables and handles */
MovingAverageFilter lux_filter;
uint8_t i2c_rx_buffer[2];
bool data_acquisition_requested = false;

/* Simulated Clock/Tick Functions (Shimming for a Host Environment Demo) */
uint32_t HAL_GetTick(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint32_t)(ts.tv_sec * 1000 + ts.tv_nsec / 1000000);
}

void HAL_Delay(uint32_t Delay) {
    const struct timespec ts = {
        .tv_sec = Delay / 1000,
        .tv_nsec = (Delay % 1000) * 1000000
    };
    nanosleep(&ts, NULL);
}

void HAL_PWR_EnterSLEEPMode(uint32_t Regulator, uint32_t SLEEPEntry) {
    LOG_INFO("System entering SLEEP mode...");
    // Simulate staying in sleep for 1 second
    HAL_Delay(1000);
    LOG_INFO("System Woke Up from Sleep.");
}

/* Application Logic */
void System_Init(void) {
    Log_Init(huart2);
    Filter_Init(&lux_filter);
    LOG_INFO("Automatic Backlight Control System Ready.");
}

/**
  * @brief  I2C Data Completion Callback (HAL Style)
  */
void HAL_I2C_MemRxCpltCallback(I2C_HandleTypeDef *hi2c) {
    // 1. Convert raw data to lux
    uint16_t raw_lux = (i2c_rx_buffer[0] << 8) | i2c_rx_buffer[1];
    float lux = (float)raw_lux;

    // 2. Apply filtering
    float filtered_lux = Filter_Update(&lux_filter, lux);
    LOG_INFO("Filter Update: Raw=%.1f, Filtered=%.1f", lux, filtered_lux);

    // 3. Map to brightness and update backlight
    float duty = Brightness_CalculateDutyCycle(filtered_lux);
    Brightness_SetDisplayBacklight(duty);

    data_acquisition_requested = false;
}

int main(void) {
    /* Initialize simulated system */
    System_Init();

    /* Main Loop */
    while (1) {
        // Step 1: Start data acquisition
        if (!data_acquisition_requested) {
            HAL_StatusTypeDef status = HAL_I2C_Mem_Read_IT(hi2c1, SENSOR_I2C_ADDR, SENSOR_REG_LUX, 1, i2c_rx_buffer, 2);
            if (status == HAL_OK) {
                data_acquisition_requested = true;
            } else {
                LOG_ERROR("Failed to initiate I2C read!");
            }
        }

        // Step 2: Process hardware simulations 
        // In a real STM32, this would be handled by peripheral interrupts.
        SensorSim_Process();

        // Step 3: Power Management
        // If acquisition is done (callback reset the flag), go to sleep
        if (!data_acquisition_requested) {
            HAL_PWR_EnterSLEEPMode(PWR_MAINREGULATOR_ON, PWR_SLEEPENTRY_WFI);
        }

        // Small delay to prevent CPU saturation in this host simulation context
        HAL_Delay(10); 
    }

    return 0;
}

void Error_Handler(void) {
    LOG_ERROR("System Error Handler Called.");
    while(1);
}
