#include "../../include/test_report.h"
#include "../../include/trace_module.h"
#include "../../include/test_runner.h"

void vStressTestPrintReport()
{
    prvTracePrintf("\n==============================================\n");
    prvTracePrintf("      FINAL REPORT: STRESS TEST       \n");
    prvTracePrintf("==============================================\n");
    prvTracePrintf("Task Started:            %lu\n", metrics.total_starts);
    prvTracePrintf("Task Completed:       %lu\n", metrics.total_completes);
    prvTracePrintf("Deadline Misses:        %lu\n", metrics.total_deadline_misses);
    prvTracePrintf("Overruns Detected:     %lu\n", metrics.total_overruns);
    prvTracePrintf("----------------------------------------------\n");

    uint8_t test_passed = 0;

    test_passed = (metrics.total_completes > 0 &&
                   metrics.total_completes >= (metrics.total_starts*90)/100 &&
                   metrics.total_deadline_misses == 0);

    if (test_passed)
    {
        UART_printf("RESULT: PASS ✓\n");
    }
    else
    {
        UART_printf("RESULT: FAIL ✗\n");
    }
    prvTracePrintf("==============================================\n");
}

void vGapTestPrintReport()
{

    prvTracePrintf("\n==============================================\n");
    prvTracePrintf("      FINAL REPORT: GAP TEST       \n");
    prvTracePrintf("==============================================\n");
    prvTracePrintf("Task Started:          %lu\n", metrics.total_starts);
    prvTracePrintf("Task Completed:        %lu\n", metrics.total_completes);
    prvTracePrintf("Deadline Misses:       %lu\n", metrics.total_deadline_misses);
    prvTracePrintf("Overruns Detected:     %lu\n", metrics.total_overruns);
    prvTracePrintf("----------------------------------------------\n");

    uint8_t test_passed = 0;

    
    test_passed = (metrics.total_deadline_misses == 0 && metrics.total_completes == metrics.total_starts);
    

    if (test_passed)
    {
        prvTracePrintf("RESULT: PASS ✓\n");
    }
    else
    {
        prvTracePrintf("RESULT: FAIL ✗\n");
    }

    prvTracePrintf("==============================================\n");
}

void vBaseTestPrintReport()
{
    prvTracePrintf("\n==============================================\n");
    prvTracePrintf("      FINAL REPORT: BASE TEST      \n");
    prvTracePrintf("==============================================\n");
    prvTracePrintf("Task Started:            %lu\n", metrics.total_starts);
    prvTracePrintf("Task Completed:       %lu\n", metrics.total_completes);
    prvTracePrintf("Deadline Misses:        %lu\n", metrics.total_deadline_misses);
    prvTracePrintf("Overruns Detected:     %lu\n", metrics.total_overruns);
    prvTracePrintf("----------------------------------------------\n");

    uint8_t test_passed = 0;

    test_passed = (metrics.total_completes >= (metrics.total_starts * 98 / 100) &&
                   metrics.total_deadline_misses == 0);
        

    if (test_passed)
    {
        UART_printf("RESULT: PASS ✓\n");
    }
    else
    {
        UART_printf("RESULT: FAIL ✗\n");
    }
    prvTracePrintf("==============================================\n");
}

void vPoliciesTestPrintReport(int policy)
{

    prvTracePrintf("\n==============================================\n");
    prvTracePrintf("      FINAL REPORT: POLICIES TEST (%s)       \n", get_policy_name(policy));
    prvTracePrintf("==============================================\n");
    prvTracePrintf("Task Started:          %lu\n", metrics.total_starts);
    prvTracePrintf("Task Completed:        %lu\n", metrics.total_completes);
    if (policy == mainPOLICY_CATCH_UP)
        prvTracePrintf("Overruns Task Completed:     %lu\n", metrics.total_completes_overrunned);
    prvTracePrintf("Deadline Misses:       %lu\n", metrics.total_deadline_misses);
    prvTracePrintf("Overruns Detected:     %lu\n", metrics.total_overruns);
    prvTracePrintf("----------------------------------------------\n");
    prvTracePrintf("FORMULA \n");
    uint8_t test_passed = 0;

    switch (cfgG.policy)
    {
    case mainPOLICY_CATCH_UP:
        test_passed = (metrics.total_completes + metrics.total_completes_overrunned) == metrics.total_starts;
        prvTracePrintf("Tasks Started -> Tasks completed + Overrunes Tasks Completed \n");
        break;

    case mainPOLICY_SKIP:
        test_passed = metrics.total_starts == metrics.total_completes + metrics.total_deadline_misses;
        prvTracePrintf("Tasks Started -> Tasks completed + Deadline Misses \n");
        break;

    case mainPOLICY_KILL:
        test_passed = (metrics.total_completes > 0 &&
                       metrics.total_overruns > 0 && metrics.total_starts > metrics.total_overruns);
        prvTracePrintf("Tasks Started > Overruns \n");
        break;

    default:
        UART_printf("ERROR -> No policy selected \n");
        test_passed = 0;
        break;
    }

    prvTracePrintf("----------------------------------------------\n");

    if (test_passed)
    {
        prvTracePrintf("RESULT: PASS ✓\n");
    }
    else
    {
        prvTracePrintf("RESULT: FAIL ✗\n");
    }

    prvTracePrintf("==============================================\n");
}

void vCriticalWCETTestPrintReport()
{
    prvTracePrintf("\n==============================================\n");
    prvTracePrintf("      FINAL REPORT: WCET CRITICAL TEST       \n");
    prvTracePrintf("==============================================\n");
    prvTracePrintf("Task Started:            %lu\n", metrics.total_starts);
    prvTracePrintf("Task Completed:       %lu\n", metrics.total_completes);
    prvTracePrintf("Deadline Misses:        %lu\n", metrics.total_deadline_misses);
    prvTracePrintf("Overruns Detected:     %lu\n", metrics.total_overruns);
    prvTracePrintf("----------------------------------------------\n");

    uint8_t test_passed = 0;

    
    test_passed = (metrics.total_completes > 0 &&
                    metrics.total_completes >= (metrics.total_starts * 95 / 100) &&
                    metrics.total_deadline_misses == 0);
        

    if (test_passed)
    {
        UART_printf("RESULT: PASS ✓\n");
    }
    else
    {
        UART_printf("RESULT: FAIL ✗\n");
    }
    prvTracePrintf("==============================================\n");
}

void vSparseTestPrintReport()
{
    prvTracePrintf("\n==============================================\n");
    prvTracePrintf("      FINAL REPORT: SPARSE TEST       \n");
    prvTracePrintf("==============================================\n");
    prvTracePrintf("Task Started:            %lu\n", metrics.total_starts);
    prvTracePrintf("Task Completed:       %lu\n", metrics.total_completes);
    prvTracePrintf("Deadline Misses:        %lu\n", metrics.total_deadline_misses);
    prvTracePrintf("Overruns Detected:     %lu\n", metrics.total_overruns);
    prvTracePrintf("----------------------------------------------\n");

    uint8_t test_passed = 0;

    test_passed = (metrics.total_completes > 0 &&
                    metrics.total_completes >= (metrics.total_starts * 98 / 100) &&
                    metrics.total_deadline_misses == 0);


    if (test_passed)
    {
        UART_printf("RESULT: PASS ✓\n");
    }
    else
    {
        UART_printf("RESULT: FAIL ✗\n");
    }
    prvTracePrintf("==============================================\n");
}