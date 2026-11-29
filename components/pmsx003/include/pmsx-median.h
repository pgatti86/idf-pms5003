#ifndef PMSX_DATA_INCLUDE_PMSX_MEDIAN_H_
#define PMSX_DATA_INCLUDE_PMSX_MEDIAN_H_

/*
 * Median of the frames read for one measurement. Plain C with no ESP-IDF dependency, so it can be tested on a computer.
 */

#include <stdint.h>
#include "pmsx-data.h"

/** The most frames read for one measurement */
#define PMSX_MAX_SAMPLES 15

/**
 * Median of count values (1..PMSX_MAX_SAMPLES; more are ignored). The input is not changed. With an even count it is
 * the mean of the two middle values, rounded half up. Returns 0 when count is not positive.
 */
static inline uint16_t pmsx_median_u16(const uint16_t *values, int count) {
    uint16_t sorted[PMSX_MAX_SAMPLES];

    if (count <= 0) {
        return 0;
    }
    if (count > PMSX_MAX_SAMPLES) {
        count = PMSX_MAX_SAMPLES;
    }

    // insertion sort: at most 15 values
    for (int i = 0; i < count; i++) {
        uint16_t value = values[i];
        int j = i;
        while (j > 0 && sorted[j - 1] > value) {
            sorted[j] = sorted[j - 1];
            j--;
        }
        sorted[j] = value;
    }

    if (count % 2 == 1) {
        return sorted[count / 2];
    }
    return (uint16_t) (((uint32_t) sorted[count / 2 - 1] + sorted[count / 2] + 1) / 2);
}

/**
 * Field by field median of count frames (at least 1): a frame far from the others is left out. sensor_id is the one
 * of the first frame.
 */
static inline pm_data_t pmsx_median_pm_data(const pm_data_t *frames, int count) {
    uint16_t values[PMSX_MAX_SAMPLES];
    pm_data_t median = frames[0];

    if (count > PMSX_MAX_SAMPLES) {
        count = PMSX_MAX_SAMPLES;
    }

#define PMSX_MEDIAN_OF(field)                       \
    for (int i = 0; i < count; i++) {               \
        values[i] = frames[i].field;                \
    }                                               \
    median.field = pmsx_median_u16(values, count);

    PMSX_MEDIAN_OF(pm1_0)
    PMSX_MEDIAN_OF(pm2_5)
    PMSX_MEDIAN_OF(pm10)
    PMSX_MEDIAN_OF(particles_03um)
    PMSX_MEDIAN_OF(particles_05um)
    PMSX_MEDIAN_OF(particles_10um)
    PMSX_MEDIAN_OF(particles_25um)
    PMSX_MEDIAN_OF(particles_50um)
    PMSX_MEDIAN_OF(particles_100um)

#undef PMSX_MEDIAN_OF

    return median;
}

#endif
