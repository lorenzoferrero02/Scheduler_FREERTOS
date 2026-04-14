#ifndef MAIN_TEST_H
#define MAIN_TEST_H

#include <stddef.h>
#include "test_runner.h"
#include "test_report.h"
#include "test_suites.h"

void vStressTest(TimelineTaskConfig_t *tasks, size_t num_tasks, int trace_enabled);
void vGapTest(TimelineTaskConfig_t *tasks, size_t num_tasks, int trace_enabled);
void vBaseTest(TimelineTaskConfig_t *tasks, size_t num_tasks, int trace_enabled);
void vPoliciesTest(int policy, TimelineTaskConfig_t *tasks, size_t num_tasks, int trace_enabled);
void vCriticalWCETTest(TimelineTaskConfig_t *tasks, size_t num_tasks, int trace_enabled);
void vSparseTest(TimelineTaskConfig_t *tasks, size_t num_tasks, int trace_enabled);

void main_test();

#endif