/**
  ******************************************************************************
  * @file    sensor_sim.c
  * @brief   Implementation of the I2C sensor simulation.
  ******************************************************************************
  */

#include "sensor_sim.h"
#include "uart_log.h"
#include <math.h>
#include <string.h>

/* Internal State */
static struct {
    uint8_t *rx_buffer;
    uint16_t rx_size;
    bool is_busy;
    I2C_HandleTypeDef *hi2c;
    uint32_t transfer_start_tick;
} sim_state = {0};

/* Mock HAL_I2C_Mem_Read_IT */
HAL_StatusTypeDef HAL_I2C_Mem_Read_IT(I2C_HandleTypeDef *hi2c, uint16_t DevAddress, uint16_t MemAddress, uint16_t MemAddSize, uint8_t *pData, uint16_t Size) {
    if (sim_state.is_busy) {
        return HAL_BUSY;
    }

    if (DevAddress != SENSOR_I2C_ADDR) {
        LOG_WARN("I2C: Invalid device address 0x%02X", DevAddress);
        return HAL_ERROR;
    }

    // Start simulated transfer
    sim_state.hi2c = hi2c;
    sim_state.rx_buffer = pData;
    sim_state.rx_size = Size;
    sim_state.is_busy = true;
    sim_state.transfer_start_tick = HAL_GetTick();

    LOG_INFO("I2C: Started IT read from reg 0x%02X", MemAddress);
    return HAL_OK;
}

float SensorSim_GetCurrentLux(void) {
    // Generate a changing lux value: Sine wave between 50 and 950 lux
    uint32_t tick = HAL_GetTick();
    float time_sec = tick / 1000.0f;
    float lux = 500.0f + 450.0f * sinf(time_sec * 0.5f); // 20 sec period
    return lux;
}

void SensorSim_Process(void) {
    if (!sim_state.is_busy) return;

    // Simulate transfer time (e.g., 50ms)
    if (HAL_GetTick() - sim_state.transfer_start_tick >= 50) {
        float lux = SensorSim_GetCurrentLux();
        uint16_t lux_raw = (uint16_t)lux; // Simple representation

        // Copy "raw" data to buffer
        if (sim_state.rx_size >= 2) {
            sim_state.rx_buffer[0] = (uint8_t)(lux_raw >> 8);
            sim_state.rx_buffer[1] = (uint8_t)(lux_raw & 0xFF);
        }

        sim_state.is_busy = false;
        LOG_INFO("I2C: Data ready, triggering callback (Lux: %.1f)", lux);
        
        // Trigger HAL callback
        HAL_I2C_MemRxCpltCallback(sim_state.hi2c);
    }
}
