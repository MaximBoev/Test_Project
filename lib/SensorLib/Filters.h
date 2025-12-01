#pragma once
#include <Arduino.h>

#define FILTER_BUFFER_SIZE 5

struct FilterBuffer {
    float data[FILTER_BUFFER_SIZE];
    int index;
    bool filled;
};

void Filter_Init(FilterBuffer &buf);
void Filter_AddSample(FilterBuffer &buf, float value);
float Filter_SaltAndPepper(const FilterBuffer &buf);
float Filter_Weighted(const FilterBuffer &buf);
