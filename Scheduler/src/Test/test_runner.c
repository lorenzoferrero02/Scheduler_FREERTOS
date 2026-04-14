#include "../../include/test_runner.h"
#include "../../include/scheduler.h"
#include <string.h>

StressMetrics_t metrics = {0};
EventGroupHandle_t xTestBarrier = NULL;

void record_start() { metrics.total_starts++; }
void record_complete() { metrics.total_completes++; }
void record_miss() { metrics.total_deadline_misses++; }
void record_overrun() { metrics.total_overruns++; }
void record_complete_overrunned() { metrics.total_completes_overrunned++; }

const char *get_policy_name(int policy)
{
    switch (policy)
    {
    case mainPOLICY_CATCH_UP:
        return "CATCH_UP";
    case mainPOLICY_SKIP:
        return "SKIP";
    case mainPOLICY_KILL:
        return "KILL";
    default:
        return "UNKNOWN";
    }
}

void vConfigureSchedulerTest(TimelineConfig_t *cfg)
{
    for (size_t i = 0; i < cfg->num_tasks; i++)
    {
        cfg->tasks[i].handle = NULL;
        cfg->tasks[i].timer = NULL;
        cfg->tasks[i].mutex = NULL;

        cfg->tasks[i].mutex = xSemaphoreCreateMutex();

        if (cfg->tasks[i].mutex == NULL)
        {
            ERR_ERR(cfg->tasks[i].task_name, "xSemaphoreCreateMutex returned NULL, task skipped");
            continue;
        }

        BaseType_t xResult = xTaskCreate(
                                vPeriodicTask,
                                cfg->tasks[i].task_name,
                                cfg->tasks[i].stack,
                                &cfg->tasks[i],
                                cfg->tasks[i].priority,
                                &cfg->tasks[i].handle);
        
        if(xResult != pdPASS){
            ERR_ERR(cfg->tasks[i].task_name, "xTaskCreate returned pdFAIL, task skipped");
            cfg->tasks[i].handle = NULL;
            vSemaphoreDelete(cfg->tasks[i].mutex);
            cfg->tasks[i].mutex = NULL;
        }
        

        if (cfg->tasks[i].deadline_ms == 0)
            cfg->tasks[i].deadline_ms = cfg->tasks[i].period_ms;

        if (cfgG.policy == mainPOLICY_SKIP)
        {
            cfg->tasks[i].timer = xTimerCreate(cfg->tasks[i].task_name, pdMS_TO_TICKS(cfg->tasks[i].period_ms), pdTRUE, (void *)&cfg->tasks[i], vTimerCallback_Skip);
        }
        else if (cfgG.policy == mainPOLICY_KILL)
        {
            cfg->tasks[i].timer = xTimerCreate(cfg->tasks[i].task_name, pdMS_TO_TICKS(cfg->tasks[i].period_ms), pdTRUE, (void *)&cfg->tasks[i], vTimerCallback_Kill);
        }
        else if (cfgG.policy == mainPOLICY_CATCH_UP)
        {
            cfg->tasks[i].timer = xTimerCreate(cfg->tasks[i].task_name, pdMS_TO_TICKS(cfg->tasks[i].period_ms), pdTRUE, (void *)&cfg->tasks[i], vTimerCallback_CatchUp);
            cfg->tasks[i].jobs_overrunned = 0;
            cfg->tasks[i].jobs_recovered = 0;
        }

        if (cfg->tasks[i].timer == NULL)
        {
            ERR_ERR(cfg->tasks[i].task_name,"xTimerCreate returned NULL, task skipped");
            vTaskDelete(cfg->tasks[i].handle);
            cfg->tasks[i].handle = NULL;
            vSemaphoreDelete(cfg->tasks[i].mutex);
            cfg->tasks[i].mutex = NULL;
            continue;
        }

        cfg->tasks[i].is_running = 1;
    }
}

void startTimers(TimelineTaskConfig_t *tasks, size_t num_tasks)
{
    for (size_t i = 0; i < num_tasks; i++){
        if (xTimerStart(tasks[i].timer, 0) != pdPASS)
        {
            ERR_ERR(tasks[i].task_name,"xTimerStart ha restituito pdFAIL, task saltata");
            xTimerDelete(tasks[i].timer, 0);
            tasks[i].timer = NULL;
            vTaskDelete(tasks[i].handle);
            tasks[i].handle = NULL;
            vSemaphoreDelete(tasks[i].mutex);
            tasks[i].mutex = NULL;
            continue;
        }
    }
}

void vCleanupCurrentTest(TimelineConfig_t *cfg)
{
    if (cfg == NULL || cfg->tasks == NULL)
        return;
    prvTracePrintf("[CLEANUP] Termination tasks and timers...\n");
    for (size_t i = 0; i < cfg->num_tasks; i++)
    {
        if (cfg->tasks[i].timer != NULL)
        {
            xTimerStop(cfg->tasks[i].timer, portMAX_DELAY);
            xTimerDelete(cfg->tasks[i].timer, portMAX_DELAY);
            cfg->tasks[i].timer = NULL;
        }
        if (cfg->tasks[i].handle != NULL)
        {
            vTaskDelete(cfg->tasks[i].handle);
            cfg->tasks[i].handle = NULL;
        }
        if (cfg->tasks[i].mutex != NULL)
        {
            vSemaphoreDelete(cfg->tasks[i].mutex);
            cfg->tasks[i].mutex = NULL;
        }
        cfg->tasks[i].is_running = 0;
    }
    memset(&metrics, 0, sizeof(StressMetrics_t));
    xEventGroupClearBits(xTestBarrier, EVENT_BARRIER_START_BIT);
    vTaskDelay(pdMS_TO_TICKS(100));
}

void setupTest(int policy, TimelineTaskConfig_t *tasks, size_t num_tasks, int trace_enabled)
{
    cfgG.policy = policy;
    cfgG.tasks = tasks;
    cfgG.num_tasks = num_tasks;
    cfgG.trace_enabled = trace_enabled;
    vConfigureSchedulerTest(&cfgG);
    startTimers(tasks, num_tasks);
    xEventGroupSetBits(xTestBarrier, EVENT_BARRIER_START_BIT);
}