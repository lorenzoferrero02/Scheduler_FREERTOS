#ifndef SCHEDULER_H
#define SCHEDULER_H

#include "../include/timeline_config.h"

void vPeriodicTask(void *pvParameters);

void vConfigureScheduler();

void vBusyWait(int execution_time_ms);
void vDeadlineMiss(TickType_t tick, TickType_t deadline, TickType_t release, TimelineTaskConfig_t *cfg);
void vStartTask(TickType_t tick, const char *task_name);

void vTimerCallback_Skip(TimerHandle_t xTimer);
void vTimerCallback_Kill(TimerHandle_t xTimer);
void vTimerCallback_CatchUp(TimerHandle_t xTimer);

#define TASK_CONFIG(name, stack_size, prio, period, deadline, job_fn) \
{ \
    .task_name = name, \
    .arg = NULL, \
    .stack = stack_size, \
    .priority = prio, \
    .period_ms = period, \
    .deadline_ms = deadline, \
    .execution_time = 0, \
    .handle = NULL, \
    .timer = NULL, \
    .is_running = 0, \
    .jobs_overrunned = 0, \
    .jobs_recovered = 0, \
    .mutex = NULL, \
    .job = job_fn \
}

#endif