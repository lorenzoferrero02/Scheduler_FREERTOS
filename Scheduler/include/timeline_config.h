#ifndef TIMELINE_CONFIG_H
#define TIMELINE_CONFIG_H

#include "FreeRTOS.h"
#include "task.h"
#include "timers.h"
#include "semphr.h"


#define mainPOLICY_KILL 0
#define mainPOLICY_SKIP 1
#define mainPOLICY_CATCH_UP 2
#define xMaxBlockTime pdMS_TO_TICKS(100)

void vPeriodicTask(void *pvParameters);
void vMonitorTask();

typedef struct
{
    const char *task_name;
    void *const arg;
    const StackType_t stack;
    uint32_t priority;
    TickType_t period_ms;
    TickType_t deadline_ms; 
    TickType_t execution_time;
    TaskHandle_t handle;
    TimerHandle_t timer;
    uint8_t is_running;
    uint32_t jobs_overrunned;
    uint32_t jobs_recovered;
    SemaphoreHandle_t mutex;
    void (*job)(void);
} TimelineTaskConfig_t;

typedef struct
{
    int policy;
    int trace_enabled;   
    TimelineTaskConfig_t *tasks; 
    size_t num_tasks;        
} TimelineConfig_t;

#endif 