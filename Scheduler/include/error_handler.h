#ifndef ERROR_HANDLER_H
#define ERROR_HANDLER_H

#include "FreeRTOS.h"
#include "task.h"
#include "trace_module.h"

typedef enum {
    ERR_WARNING = 0,   
    ERR_ERROR,         
    ERR_FATAL         
} ErrLevel_t;

void vErrorHandler(ErrLevel_t level, const char *task_name, const char *msg);

#define ERR_WARN(task, msg)  vErrorHandler(ERR_WARNING, (task), (msg))
#define ERR_ERR(task, msg)   vErrorHandler(ERR_ERROR,   (task), (msg))
#define ERR_FATAL(task, msg) vErrorHandler(ERR_FATAL,   (task), (msg))

#endif 