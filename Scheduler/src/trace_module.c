#include "../include/trace_module.h"
#include "uart.h"
#include <stdio.h>

void prvTracePrintf(const char *format, ...)
{
    char buffer[80]; 
    va_list args;

    va_start(args, format); // Initilize the variable argument list

    vsnprintf(buffer, sizeof(buffer), format, args); // vsnprintf version uses variable length arguments

    va_end(args); // Clean up the variable argument list

    UART_printf(buffer);
}

void Trace_LogStart(TickType_t tick, const char *task_name)
{
    prvTracePrintf("[%lu] %s - START\n", tick, task_name);
}

void Trace_LogRelease(TickType_t tick, const char *task_name)
{
    prvTracePrintf("[%lu] %s - RELEASE\n", tick, task_name);
}

void Trace_LogOverrun(TickType_t tick, const char *task_name, const char *policy_action, uint32_t extra_info)
{
    if (extra_info > 0)
    {
        prvTracePrintf("[%lu] %s - OVERRUN + %s {%lu jobs overrunned}\n", tick, task_name, policy_action, extra_info);
    }
    else
    {
        prvTracePrintf("[%lu] %s - OVERRUN + %s\n", tick, task_name, policy_action);
    }
}

void Trace_LogReleaseAll(TimelineTaskConfig_t *tasks, size_t num_tasks)
{
    TickType_t now = xTaskGetTickCount();
    for (size_t i = 0; i < num_tasks; i++)
    {
        prvTracePrintf("[%lu] %s - RELEASE\n", now, tasks[i].task_name);
    }
}