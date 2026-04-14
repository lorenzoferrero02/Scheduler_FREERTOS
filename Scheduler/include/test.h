#ifndef TEST_H
#define TEST_H

#include <stdint.h>
#include "timeline_config.h"

#define TEST_DURATION_MS 2000
#define EVENT_BARRIER_START_BIT (1 << 0)
#ifndef TEST_MODE
#define TEST_MODE 0
#endif


typedef enum
{
    TEST_PASS = 0,
    TEST_FAIL = 1
} TestResult_t;

typedef struct
{
    uint32_t total_starts;
    uint32_t total_completes;
    uint32_t total_deadline_misses;
    uint32_t total_overruns;
    uint8_t test_finished;
    uint32_t total_completes_overrunned;
} StressMetrics_t;

extern TimelineConfig_t cfgG;

#endif