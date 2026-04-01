/**
  ******************************************************************************
  * @file    filter.c
  * @brief   Implementation of the moving average filter.
  ******************************************************************************
  */

#include "filter.h"
#include <string.h>

void Filter_Init(MovingAverageFilter *f) {
    if (f == NULL) return;
    memset(f->buffer, 0, sizeof(f->buffer));
    f->head = 0;
    f->count = 0;
    f->sum = 0.0f;
}

float Filter_Update(MovingAverageFilter *f, float new_sample) {
    if (f == NULL) return 0.0f;

    // Subtract the oldest sample from sum
    if (f->count == FILTER_BUFFER_SIZE) {
        f->sum -= f->buffer[f->head];
    } else {
        f->count++;
    }

    // Add new sample to buffer and sum
    f->buffer[f->head] = new_sample;
    f->sum += new_sample;

    // Advance head
    f->head = (f->head + 1) % FILTER_BUFFER_SIZE;

    return f->sum / (float)f->count;
}

void Filter_Reset(MovingAverageFilter *f) {
    Filter_Init(f);
}
