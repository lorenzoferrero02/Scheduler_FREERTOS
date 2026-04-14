#include "../include/scheduler.h"

void vJobA();
void vJobB();
void vJobC();

TimelineTaskConfig_t tasks[] = {
    TASK_CONFIG("A", 512, 2, 100, 100, vJobA),
    TASK_CONFIG("B", 512, 0, 200, 200, vJobB),
    TASK_CONFIG("C", 512, 1, 500, 500, vJobC),
};

TimelineConfig_t cfgG = {
    .policy = mainPOLICY_KILL,
    .trace_enabled = 1,
    .tasks = tasks,
    .num_tasks = sizeof(tasks) / sizeof(tasks[0])
};


/* 
    Here you can insert your Periodic Tasks.
    To work in CATCH_UP policy correctly the functions need to not have steps.
*/

void vJobA() {
    uint32_t execution_time = 150;
    volatile uint32_t iterations = execution_time * 270000;

    while (iterations > 0)
    {
        iterations--;
        __asm volatile("nop");
    }
}

void vJobB() {
    uint32_t execution_time = 30;
    volatile uint32_t iterations = execution_time * 270000;

    while (iterations > 0)
    {
        iterations--;
        __asm volatile("nop");
    }
}

void vJobC() {
    uint32_t execution_time = 50;
    volatile uint32_t iterations = execution_time * 270000;

    while (iterations > 0)
    {
        iterations--;
        __asm volatile("nop");
    }
}
