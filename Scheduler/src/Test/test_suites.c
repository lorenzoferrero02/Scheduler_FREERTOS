#include "../../include/test_suites.h"

TimelineTaskConfig_t xStressTasks[] = {
    {.task_name = "S1", .arg = NULL, .stack = 512, .priority = 4, .period_ms = 40,   .deadline_ms = 40,   .execution_time = 10},
    {.task_name = "S2", .arg = NULL, .stack = 512, .priority = 3, .period_ms = 80,   .deadline_ms = 80,   .execution_time = 15},
    {.task_name = "S3", .arg = NULL, .stack = 512, .priority = 2, .period_ms = 100,  .deadline_ms = 100,  .execution_time = 20},
    {.task_name = "S4", .arg = NULL, .stack = 512, .priority = 1, .period_ms = 200,  .deadline_ms = 300,  .execution_time = 25},
    {.task_name = "S5", .arg = NULL, .stack = 512, .priority = 0, .period_ms = 400,  .deadline_ms = 500,  .execution_time = 40},
    {.task_name = "S6", .arg = NULL, .stack = 512, .priority = 2, .period_ms = 500,  .deadline_ms = 500,  .execution_time = 50},
    {.task_name = "S7", .arg = NULL, .stack = 512, .priority = 1, .period_ms = 2000, .deadline_ms = 2000, .execution_time = 130},
};

TimelineTaskConfig_t xGapTasks[] = {
    {.task_name = "G1", .arg = NULL, .stack = 512, .priority = 2, .period_ms = 100, .deadline_ms = 100, .execution_time = 50},
    {.task_name = "G2", .arg = NULL, .stack = 512, .priority = 2, .period_ms = 100, .deadline_ms = 100, .execution_time = 50},
};

TimelineTaskConfig_t xKillTasks[] = {
    {.task_name = "K1", .arg = NULL, .stack = 512, .priority = 2, .period_ms = 100, .deadline_ms = 100, .execution_time = 110},
    {.task_name = "K2", .arg = NULL, .stack = 512, .priority = 1, .period_ms = 100, .deadline_ms = 300, .execution_time = 50},
};

TimelineTaskConfig_t xNormalTasks[] = {
    {.task_name = "N1", .arg = NULL, .stack = 512, .priority = 4, .period_ms = 100,  .deadline_ms = 100,  .execution_time = 15},
    {.task_name = "N2", .arg = NULL, .stack = 512, .priority = 3, .period_ms = 200,  .deadline_ms = 200,  .execution_time = 10},
    {.task_name = "N3", .arg = NULL, .stack = 512, .priority = 2, .period_ms = 400,  .deadline_ms = 400,  .execution_time = 10},
    {.task_name = "N4", .arg = NULL, .stack = 512, .priority = 1, .period_ms = 600,  .deadline_ms = 600,  .execution_time = 15},
    {.task_name = "N5", .arg = NULL, .stack = 512, .priority = 0, .period_ms = 1000, .deadline_ms = 1000, .execution_time = 25},
};

TimelineTaskConfig_t xSkipTasks[] = {
    {.task_name = "S1", .arg = NULL, .stack = 512, .priority = 2, .period_ms = 100,  .deadline_ms = 100,  .execution_time = 150},
    {.task_name = "S2", .arg = NULL, .stack = 512, .priority = 1, .period_ms = 500,  .deadline_ms = 500,  .execution_time = 50},
    {.task_name = "S3", .arg = NULL, .stack = 512, .priority = 0, .period_ms = 1000, .deadline_ms = 1000, .execution_time = 50},
};

TimelineTaskConfig_t xCatch_upTasks[] = {
    {.task_name = "C1", .arg = NULL, .stack = 512, .priority = 4, .period_ms = 200,  .deadline_ms = 200,  .execution_time = 50},
    {.task_name = "C2", .arg = NULL, .stack = 512, .priority = 3, .period_ms = 300,  .deadline_ms = 500,  .execution_time = 200},
    {.task_name = "C3", .arg = NULL, .stack = 512, .priority = 2, .period_ms = 500, .deadline_ms = 1000, .execution_time = 200},
    {.task_name = "C4", .arg = NULL, .stack = 512, .priority = 1, .period_ms = 1000, .deadline_ms = 2000, .execution_time = 40},
};

TimelineTaskConfig_t xCriticalTasks[] = {
    {.task_name = "A", .arg = NULL, .stack = 512, .priority = 5, .period_ms = 200,  .deadline_ms = 200,  .execution_time = 150},
    {.task_name = "B", .arg = NULL, .stack = 512, .priority = 4, .period_ms = 400,  .deadline_ms = 400,  .execution_time = 40},
    {.task_name = "C", .arg = NULL, .stack = 512, .priority = 3, .period_ms = 500,  .deadline_ms = 500,  .execution_time = 25},
    {.task_name = "D", .arg = NULL, .stack = 512, .priority = 2, .period_ms = 1000, .deadline_ms = 1000, .execution_time = 30},
    {.task_name = "E", .arg = NULL, .stack = 512, .priority = 1, .period_ms = 2000, .deadline_ms = 2000, .execution_time = 40},
};

TimelineTaskConfig_t xSparseTasks[] = {
    {.task_name = "A", .arg = NULL, .stack = 512, .priority = 1, .period_ms = 100,  .deadline_ms = 100,  .execution_time = 30},
    {.task_name = "B", .arg = NULL, .stack = 512, .priority = 2, .period_ms = 1200, .deadline_ms = 1200, .execution_time = 70},
};