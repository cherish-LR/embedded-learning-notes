#include "overcurrent.h"

#include <inttypes.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    uint32_t ms;
    int32_t ma;
    bool valid;
    bool expected;
} Sample;

#define COUNT(items) (sizeof(items) / sizeof((items)[0]))

static bool check_case(const char *name, const Sample samples[], size_t count)
{
    OvercurrentTimer timer = {0};
    for (size_t i = 0; i < count; ++i) {
        const Sample s = samples[i];
        const bool actual = overcurrent_update(&timer, s.ms, s.ma, s.valid);
        if (actual != s.expected) {
            fprintf(stderr, "FAIL %s at %" PRIu32 " ms: expected %d, got %d\n",
                    name, s.ms, (int)s.expected, (int)actual);
            return false;
        }
    }
    printf("PASS %s (%zu samples)\n", name, count);
    return true;
}

int main(void)
{
    const Sample before_delay[] = {{20, 1100, true, false}, {119, 1100, true, false}};
    const Sample at_delay[] = {{20, 1100, true, false}, {120, 1100, true, true}};
    const Sample after_recovery[] = {
        {0, 1100, true, false}, {60, 1000, true, false}, {70, 1100, true, false},
        {169, 1100, true, false}, {170, 1100, true, true},
    };
    const Sample after_invalid[] = {
        {200, 1100, true, false}, {300, 1100, false, false}, {320, 1100, true, false},
        {419, 1100, true, false}, {420, 1100, true, true},
    };

    const bool before_ok = check_case("99 ms stays off", before_delay, COUNT(before_delay));
    const bool boundary_ok = check_case("100 ms triggers", at_delay, COUNT(at_delay));
    const bool recovery_ok = check_case("restart after recovery", after_recovery,
                                        COUNT(after_recovery));
    const bool invalid_ok = check_case("restart after invalid sample", after_invalid,
                                       COUNT(after_invalid));
    if (!before_ok || !boundary_ok || !recovery_ok || !invalid_ok) {
        return EXIT_FAILURE;
    }

    printf("PASS all 4 cases (%zu samples)\n",
           COUNT(before_delay) + COUNT(at_delay) + COUNT(after_recovery) + COUNT(after_invalid));
    return EXIT_SUCCESS;
}
