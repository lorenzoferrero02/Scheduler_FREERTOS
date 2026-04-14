#ifndef TEST_RUNNER_H
#define TEST_RUNNER_H

#include "FreeRTOS.h"
#include "event_groups.h"
#include "test.h"
#include "trace_module.h"
#include "uart.h"
#include "error_handler.h"

extern StressMetrics_t metrics;
extern EventGroupHandle_t xTestBarrier;

void record_start(void);
void record_complete(void);
void record_miss(void);
void record_overrun(void);
void record_complete_overrunned(void);


void setupTest(int policy, TimelineTaskConfig_t *tasks, size_t num_tasks, int trace_enabled);
void vCleanupCurrentTest(TimelineConfig_t *cfg);
void vConfigureSchedulerTest(TimelineConfig_t *cfg);
void startTimers(TimelineTaskConfig_t *tasks, size_t num_tasks);
const char *get_policy_name(int policy);

#endif