#include "../../include/main_test.h"

void vStressTest(TimelineTaskConfig_t *tasks, size_t num_tasks, int trace_enabled)
{
    setupTest(mainPOLICY_SKIP, tasks, num_tasks, trace_enabled);

    prvTracePrintf("\n[MONITOR] Stress Test started...\n");
    if(cfgG.trace_enabled)
        Trace_LogReleaseAll(tasks, num_tasks);

    vTaskDelay(pdMS_TO_TICKS(TEST_DURATION_MS));
    metrics.test_finished = 1;
    vStressTestPrintReport();
}

void vGapTest(TimelineTaskConfig_t *tasks, size_t num_tasks, int trace_enabled)
{
    setupTest(mainPOLICY_SKIP, tasks, num_tasks, trace_enabled);

    prvTracePrintf("\n[MONITOR] Gap Test started...\n");
    if(cfgG.trace_enabled)
        Trace_LogReleaseAll(tasks, num_tasks);

    vTaskDelay(pdMS_TO_TICKS(TEST_DURATION_MS));
    metrics.test_finished = 1;
    vGapTestPrintReport();
}

void vBaseTest(TimelineTaskConfig_t *tasks, size_t num_tasks, int trace_enabled)
{
    setupTest(mainPOLICY_SKIP, tasks, num_tasks, trace_enabled);

    prvTracePrintf("\n[MONITOR] Base Test started...\n");
    if(cfgG.trace_enabled)
        Trace_LogReleaseAll(tasks, num_tasks);

    vTaskDelay(pdMS_TO_TICKS(TEST_DURATION_MS));
    metrics.test_finished = 1;
    vBaseTestPrintReport();
}

void vPoliciesTest(int policy, TimelineTaskConfig_t *tasks, size_t num_tasks, int trace_enabled)
{
    setupTest(policy, tasks, num_tasks, trace_enabled);

    prvTracePrintf("\n[MONITOR] Policies Test started...\n");
    if(cfgG.trace_enabled)
        Trace_LogReleaseAll(tasks, num_tasks);

    vTaskDelay(pdMS_TO_TICKS(TEST_DURATION_MS));
    metrics.test_finished = 1;
    vPoliciesTestPrintReport(cfgG.policy);
}

void vCriticalWCETTest(TimelineTaskConfig_t *tasks, size_t num_tasks, int trace_enabled)
{
    setupTest(mainPOLICY_SKIP, tasks, num_tasks, trace_enabled);

    prvTracePrintf("\n[MONITOR] Critical-WCET Test started...\n");
    if(cfgG.trace_enabled)
        Trace_LogReleaseAll(tasks, num_tasks);

    vTaskDelay(pdMS_TO_TICKS(TEST_DURATION_MS));
    metrics.test_finished = 1;
    vCriticalWCETTestPrintReport();
}

void vSparseTest(TimelineTaskConfig_t *tasks, size_t num_tasks, int trace_enabled)
{
    setupTest(mainPOLICY_SKIP, tasks, num_tasks, trace_enabled);

    prvTracePrintf("\n[MONITOR] Sparse Test started...\n");
    if(cfgG.trace_enabled)
        Trace_LogReleaseAll(tasks, num_tasks);

    vTaskDelay(pdMS_TO_TICKS(TEST_DURATION_MS));
    metrics.test_finished = 1;
    vSparseTestPrintReport();
}

void vMonitorTask()
{
    int trace_enabled = 1;

    // STRESS TEST
    vStressTest(xStressTasks, 7, trace_enabled);
    vCleanupCurrentTest(&cfgG);
    vTaskDelay(pdMS_TO_TICKS(1000));

    // GAP TEST 
    vGapTest(xGapTasks, 2, trace_enabled);
    vCleanupCurrentTest(&cfgG);
    vTaskDelay(pdMS_TO_TICKS(1000));

    // BASIC TEST 
    vBaseTest(xNormalTasks, 5, trace_enabled);
    vCleanupCurrentTest(&cfgG);
    vTaskDelay(pdMS_TO_TICKS(1000));

    // POLICIES TEST
    vPoliciesTest(mainPOLICY_SKIP, xSkipTasks, 3, trace_enabled);
    vCleanupCurrentTest(&cfgG);
    vTaskDelay(pdMS_TO_TICKS(1000));

    vPoliciesTest(mainPOLICY_CATCH_UP, xCatch_upTasks, 4, trace_enabled);
    vCleanupCurrentTest(&cfgG);
    vTaskDelay(pdMS_TO_TICKS(1000));

    vPoliciesTest(mainPOLICY_KILL, xKillTasks, 2, trace_enabled);
    vCleanupCurrentTest(&cfgG);
    vTaskDelay(pdMS_TO_TICKS(1000));

    // CRITICAL WCET TEST
    vCriticalWCETTest(xCriticalTasks, 5, trace_enabled);
    vCleanupCurrentTest(&cfgG);
    vTaskDelay(pdMS_TO_TICKS(1000));

    // SPARSE TEST 
    vSparseTest(xSparseTasks, 2, trace_enabled);
    vCleanupCurrentTest(&cfgG);
    vTaskDelay(pdMS_TO_TICKS(1000));
    

    vTaskEndScheduler();
    for (;;)
        ;
}

void main_test(void)
{
    UART_init();
    if (xTestBarrier == NULL)
        xTestBarrier = xEventGroupCreate();
    xEventGroupClearBits(xTestBarrier, EVENT_BARRIER_START_BIT);
    prvTracePrintf("--- TEST SUITE ---\n");
    xTaskCreate(vMonitorTask, "Monitor", 512, NULL, configMAX_PRIORITIES - 1, NULL);
    vTaskStartScheduler();
}