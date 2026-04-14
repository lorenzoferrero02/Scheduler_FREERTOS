#ifndef TRACE_MODULE_H
#define TRACE_MODULE_H

#include "FreeRTOS.h"
#include "task.h"
#include "timeline_config.h"
#include <stdarg.h> // Used to pass variable arguments to the trace function

void prvTracePrintf(const char *format, ...);
void Trace_LogStart(TickType_t tick, const char *task_name);
void Trace_LogRelease(TickType_t tick, const char *task_name);
void Trace_LogOverrun(TickType_t tick, const char *task_name, const char *policy_action, uint32_t extra_info);
void Trace_LogReleaseAll(TimelineTaskConfig_t * tasks, size_t num_tasks);

#endif 