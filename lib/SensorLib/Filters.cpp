#include "Filters.h"
#include <string.h>

void Filter_Init(FilterBuffer &buf) {
    memset(buf.data, 0, sizeof(buf.data));
    buf.index = 0;
    buf.filled = false;
}

void Filter_AddSample(FilterBuffer &buf, float value) {
    buf.data[buf.index++] = value;
    if (buf.index >= FILTER_BUFFER_SIZE) {
        buf.index = 0;
        buf.filled = true;
    }
}

static float medianFilter(float arr[], int n) {
    float temp[n];
    memcpy(temp, arr, n * sizeof(float));
    for (int i = 0; i < n - 1; i++)
        for (int j = i + 1; j < n; j++)
            if (temp[j] < temp[i]) {
                float t = temp[i];
                temp[i] = temp[j];
                temp[j] = t;
            }
    float sum = 0;
    for (int i = 1; i < n - 1; i++) sum += temp[i];
    return sum / (n - 2);
}

float Filter_SaltAndPepper(const FilterBuffer &buf) {
    int n = buf.filled ? FILTER_BUFFER_SIZE : buf.index;
    if (n < 3) return 0;
    return medianFilter((float*)buf.data, n);
}

float Filter_Weighted(const FilterBuffer &buf) {
    int n = buf.filled ? FILTER_BUFFER_SIZE : buf.index;
    if (n == 0) return 0;

    const int weights[] = {1, 2, 3, 2, 1};
    float sum = 0;
    int wsum = 0;
    for (int i = 0; i < n; i++) {
        sum += buf.data[i] * weights[i];
        wsum += weights[i];
    }
    return sum / wsum;
}
