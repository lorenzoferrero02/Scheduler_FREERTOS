#include "../include/error_handler.h"
#include "../include/uart.h"    
#include "FreeRTOS.h"
#include "task.h"

static const char *prvLevelStr(ErrLevel_t level)
{
    switch (level)
    {
        case ERR_WARNING: return "WARNING";
        case ERR_ERROR:   return "ERROR";
        case ERR_FATAL:   return "FATAL";
        default:          return "UNKNOWN";
    }
}

void vErrorHandler(ErrLevel_t level, const char *task_name, const char *msg)
{
    prvTracePrintf("[%lu] [%s] task: %s | %s\n",
                   (unsigned long)xTaskGetTickCount(),
                   prvLevelStr(level),
                   task_name != NULL ? task_name : "-",
                   msg       != NULL ? msg       : "");

    if (level == ERR_FATAL)
    {
        taskDISABLE_INTERRUPTS();
        for (;;) {}
    }
}