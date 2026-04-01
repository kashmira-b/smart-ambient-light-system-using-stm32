/**
  ******************************************************************************
  * @file    brightness.h
  * @brief   Logic for mapping lux values to backlight intensity.
  ******************************************************************************
  */

#ifndef __BRIGHTNESS_H
#define __BRIGHTNESS_H

#include <stdint.h>

/**
  * @brief Maps ambient lux to a backlight duty cycle (0-100%).
  * @param lux Ambient light level in lux.
  * @return Duty cycle percentage (0.0f - 100.0f).
  */
float Brightness_CalculateDutyCycle(float lux);

/**
  * @brief Sets the hardware PWM duty cycle (Simulated).
  * @param duty_cycle Percentage from 0 to 100.
  */
void Brightness_SetDisplayBacklight(float duty_cycle);

#endif /* __BRIGHTNESS_H */
