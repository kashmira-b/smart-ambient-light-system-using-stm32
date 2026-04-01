/**
  ******************************************************************************
  * @file    filter.h
  * @brief   Moving average filter for sensor data smoothing.
  ******************************************************************************
  */

#ifndef __FILTER_H
#define __FILTER_H

#include <stdint.h>
#include <stddef.h>

#define FILTER_BUFFER_SIZE 10

typedef struct {
    float buffer[FILTER_BUFFER_SIZE];
    uint32_t head;
    uint32_t count;
    float sum;
} MovingAverageFilter;

/**
  * @brief Initializes the filter.
  */
void Filter_Init(MovingAverageFilter *f);

/**
  * @brief Adds a new sample and returns the filtered value.
  */
float Filter_Update(MovingAverageFilter *f, float new_sample);

/**
  * @brief Resets the filter buffer.
  */
void Filter_Reset(MovingAverageFilter *f);

#endif /* __FILTER_H */
