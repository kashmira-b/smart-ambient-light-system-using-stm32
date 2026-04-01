/**
  ******************************************************************************
  * @file    brightness.c
  * @brief   Implementation of lux-to-brightness mapping.
  ******************************************************************************
  */

#include "brightness.h"
#include "uart_log.h"

// Constants for mapping
#define LUX_MIN 0.0f
#define LUX_MAX 1000.0f
#define DUTY_MIN 10.0f   // Minimum visible backlight
#define DUTY_MAX 100.0f

float Brightness_CalculateDutyCycle(float lux) {
    float duty;

    // Inverse relationship: more ambient light = higher backlight (usually)
    // Actually, for power saving, some systems do the opposite. 
    // Here we'll follow standard laptop/phone behavior: more light = higher brightness.
    
    if (lux <= LUX_MIN) {
        duty = DUTY_MIN;
    } else if (lux >= LUX_MAX) {
        duty = DUTY_MAX;
    } else {
        // Linear interpolation: y = y0 + (x - x0) * (y1 - y0) / (x1 - x0)
        duty = DUTY_MIN + (lux - LUX_MIN) * (DUTY_MAX - DUTY_MIN) / (LUX_MAX - LUX_MIN);
    }

    return duty;
}

void Brightness_SetDisplayBacklight(float duty_cycle) {
    if (duty_cycle < 0.0f) duty_cycle = 0.0f;
    if (duty_cycle > 100.0f) duty_cycle = 100.0f;

    // Simulate hardware PWM update
    LOG_INFO("Backlight PWM updated to %.1f%%", duty_cycle);
}
