#include "../include/scheduler.h"
#include "../include/trace_module.h"
#include "../include/uart.h"
#include "../include/test.h"
#include "../include/test_runner.h"
#include "semphr.h"
#include "error_handler.h"
#include <stdlib.h>

extern TimelineConfig_t cfgG;


void vTimerCallback_Skip(TimerHandle_t xTimer)
{
    TimelineTaskConfig_t *cfg = (TimelineTaskConfig_t *)pvTimerGetTimerID(xTimer);

    if (xSemaphoreTake(cfg->mutex, 0) == pdTRUE)
    {
        if (cfg->is_running)
        {
            if(TEST_MODE)
                record_overrun();
            if(cfgG.trace_enabled)
                Trace_LogOverrun(xTaskGetTickCount(), cfg->task_name, "SKIP", 0);
        }
        else
        {
            if(cfgG.trace_enabled)
                Trace_LogRelease(xTaskGetTickCount(), cfg->task_name);
        }
        xSemaphoreGive(cfg->mutex);
    }
}

void vTimerCallback_Kill(TimerHandle_t xTimer)
{
    TimelineTaskConfig_t *cfg = (TimelineTaskConfig_t *)pvTimerGetTimerID(xTimer);

    if (xSemaphoreTake(cfg->mutex, 0) == pdTRUE)
    {
        if (cfg->is_running)
        {
            if(TEST_MODE)
                record_overrun();
            if(cfgG.trace_enabled)
                Trace_LogOverrun(xTaskGetTickCount(), cfg->task_name, "KILL", 0);

            vTaskDelete(cfg->handle);

            BaseType_t xResult = xTaskCreate(
                                vPeriodicTask,
                                cfg->task_name,
                                cfg->stack,
                                cfg,
                                cfg->priority,
                                &cfg->handle);
        
            if(xResult != pdPASS){
                ERR_ERR(cfg->task_name, "xTaskCreate returned pdFAIL, task skipped");
                cfg->handle = NULL;
                vSemaphoreDelete(cfg->mutex);
                cfg->mutex = NULL;
            }
        }
        xSemaphoreGive(cfg->mutex);
    }
    if(cfgG.trace_enabled)
        Trace_LogRelease(xTaskGetTickCount(), cfg->task_name);
}

void vTimerCallback_CatchUp(TimerHandle_t xTimer)
{
    TimelineTaskConfig_t *cfg = (TimelineTaskConfig_t *)pvTimerGetTimerID(xTimer);

    if (xSemaphoreTake(cfg->mutex, 0) == pdTRUE)
    {
        if (cfg->is_running == 1)
        {
            if(TEST_MODE)
                record_overrun();
            
            cfg->jobs_overrunned++;
            if(cfgG.trace_enabled)
                Trace_LogOverrun(xTaskGetTickCount(), cfg->task_name, "CATCH_UP", cfg->jobs_recovered+1);
        }
        xSemaphoreGive(cfg->mutex);
    }
    if(cfgG.trace_enabled)
        Trace_LogRelease(xTaskGetTickCount(), cfg->task_name);
}


void vConfigureScheduler()
{
    TimelineConfig_t *cfg = &cfgG;
    for (size_t i = 0; i < cfg->num_tasks; i++)
    {
        cfg->tasks[i].mutex = xSemaphoreCreateMutex();

        if (cfg->tasks[i].mutex == NULL)
        {
            ERR_ERR(cfg->tasks[i].task_name, "xSemaphoreCreateMutex returned NULL, task skipped");
            continue; // Skip to the next iteration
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
        {
            cfg->tasks[i].deadline_ms = cfg->tasks[i].period_ms;
        }

        if (cfgG.policy == mainPOLICY_SKIP)
        {
            cfg->tasks[i].timer = xTimerCreate(
                cfg->tasks[i].task_name,
                pdMS_TO_TICKS(cfg->tasks[i].period_ms),
                pdTRUE,
                (void *)&cfg->tasks[i],
                vTimerCallback_Skip);
        }
        else if (cfgG.policy == mainPOLICY_KILL)
        {
            cfg->tasks[i].timer = xTimerCreate(
                cfg->tasks[i].task_name,
                pdMS_TO_TICKS(cfg->tasks[i].period_ms),
                pdTRUE,
                (void *)&cfg->tasks[i],
                vTimerCallback_Kill);
        }
        else if (cfgG.policy == mainPOLICY_CATCH_UP)
        {
            cfg->tasks[i].timer = xTimerCreate(
                cfg->tasks[i].task_name,
                pdMS_TO_TICKS(cfg->tasks[i].period_ms),
                pdTRUE,
                (void *)&cfg->tasks[i],
                vTimerCallback_CatchUp);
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

        cfg->tasks[i].is_running = 1; // even if the tasks are in ready queue are considered in running state

        if (xTimerStart(cfg->tasks[i].timer, 0) != pdPASS)
        {
            ERR_ERR(cfg->tasks[i].task_name,"xTimerStart ha restituito pdFAIL, task saltata");
            xTimerDelete(cfg->tasks[i].timer, 0);
            cfg->tasks[i].timer = NULL;
            vTaskDelete(cfg->tasks[i].handle);
            cfg->tasks[i].handle = NULL;
            vSemaphoreDelete(cfg->tasks[i].mutex);
            cfg->tasks[i].mutex = NULL;
            continue;
        }
    }
    if(cfgG.trace_enabled)
        Trace_LogReleaseAll(cfg->tasks, cfg->num_tasks);
}

void vBusyWait(int execution_time)
{
    volatile uint32_t iterations = execution_time * 270000;

    while (iterations > 0)
    {
        iterations--;
        __asm volatile("nop");
    }
}

void vDeadlineMiss(TickType_t tick, TickType_t deadline, TickType_t release, TimelineTaskConfig_t *cfg){
    if (tick > deadline + release)
    {
        if(TEST_MODE)
            record_miss();
        if(cfgG.trace_enabled)
            prvTracePrintf("[%lu] %s - Deadline MISS (D=%lu @ %lu)\n", tick, cfg->task_name, deadline, tick);
    }

    if (cfg->jobs_recovered > 0 && cfg->jobs_overrunned == 0)
    {
        for(uint32_t i = 0; i <= cfg->jobs_recovered; i++){
            if(TEST_MODE)
                record_complete_overrunned();
        }

        prvTracePrintf("[%lu] %s - COMPLETE CATCH UP {jobs: %lu}\n", tick, cfg->task_name, cfg->jobs_recovered);
        cfg->jobs_recovered = 0;
    }
    else if (cfg->jobs_overrunned == 0 && tick <= deadline + release)
    {
        if(TEST_MODE)
            record_complete();
        if(cfgG.trace_enabled)
            prvTracePrintf("[%lu] %s - COMPLETE\n", tick, cfg->task_name);
    }
}


void vStartTask(TickType_t tick, const char *task_name)
{
    if(TEST_MODE)
        record_start();
    if(cfgG.trace_enabled)
        Trace_LogStart(tick, task_name);
}

void vDeveloperFunction(TimelineTaskConfig_t *cfg)
{
    if (cfg->job != NULL)
        cfg->job();
}

void vPeriodicTask(void *pvParameters)
{
    TimelineTaskConfig_t *cfg = (TimelineTaskConfig_t *)pvParameters;
    TickType_t xPeriod = pdMS_TO_TICKS(cfg->period_ms);
    TickType_t last_wake_time;

    if (TEST_MODE && xTestBarrier != NULL)
    {
        xEventGroupWaitBits(
            xTestBarrier,
            EVENT_BARRIER_START_BIT,
            pdFALSE, 
            pdTRUE,  
            portMAX_DELAY);
    }


    if ((cfgG.policy == mainPOLICY_KILL || TEST_MODE) && xTaskGetTickCount() >= xPeriod)
        last_wake_time = xTaskGetTickCount();
    else
        last_wake_time = 0;

    for (;;)
    {
        vStartTask(xTaskGetTickCount(), cfg->task_name);

        if (xSemaphoreTake(cfg->mutex, portMAX_DELAY) == pdTRUE){
            cfg->is_running = 1;
            xSemaphoreGive(cfg->mutex);
        }

        if(TEST_MODE)
            vBusyWait(cfg->execution_time);
        else
            vDeveloperFunction(cfg);

        if (xSemaphoreTake(cfg->mutex, portMAX_DELAY) == pdTRUE){
            cfg->is_running = 0;
            xSemaphoreGive(cfg->mutex);
        }

        vDeadlineMiss(xTaskGetTickCount(), cfg->deadline_ms, last_wake_time, cfg);


        if (cfgG.policy == mainPOLICY_SKIP)
        {
            TickType_t now = xTaskGetTickCount();
            if ((now - last_wake_time) > xPeriod)
            {
                last_wake_time = now - ((now - last_wake_time) % xPeriod);
            }
        }

        if (xSemaphoreTake(cfg->mutex, portMAX_DELAY) == pdTRUE){
            if (cfgG.policy == mainPOLICY_CATCH_UP && cfg->jobs_overrunned > 0)
            {
                cfg->jobs_overrunned--;
                cfg->jobs_recovered++;
                last_wake_time += xPeriod;
                xSemaphoreGive(cfg->mutex);
            }
            else
            {
                xSemaphoreGive(cfg->mutex);
                vTaskDelayUntil(&last_wake_time, xPeriod);
            }
        }
    }
    vTaskDelete(NULL);
}
