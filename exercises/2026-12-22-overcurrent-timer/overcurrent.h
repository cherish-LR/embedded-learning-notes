#ifndef OVERCURRENT_H
#define OVERCURRENT_H

#include <stdbool.h>
#include <stdint.h>

typedef struct {
    bool timing;
    uint32_t start_ms;
} OvercurrentTimer;

bool overcurrent_update(OvercurrentTimer *timer,
                        uint32_t now_ms,
                        int32_t current_ma,
                        bool sample_valid);

#endif
