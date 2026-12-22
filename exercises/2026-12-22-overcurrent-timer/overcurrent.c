#include <stdbool.h>
#include <stdint.h>

#define OVERCURRENT_LIMIT_MA INT32_C(1000)
#define OVERCURRENT_DELAY_MS UINT32_C(100)

typedef struct {
    bool timing;
    uint32_t start_ms;
} OvercurrentTimer;

bool overcurrent_update(OvercurrentTimer *timer,
                        uint32_t now_ms,
                        int32_t current_ma,
                        bool sample_valid)
{
    if(!sample_valid)
    {
        timer->timing=false;
        return false;
    }
    if(current_ma<=OVERCURRENT_LIMIT_MA)
    {
        timer->timing = false;
        return false;

    }
    if (!timer->timing) {
    timer->start_ms=now_ms;
    timer->timing=true;
    return false;
    }
    uint32_t elapsed_ms=now_ms-timer->start_ms;
    if(elapsed_ms>=OVERCURRENT_DELAY_MS)
    return true;
    else return false;

}
