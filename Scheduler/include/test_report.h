#ifndef TEST_REPORT_H
#define TEST_REPORT_H

#include "test.h"

void vStressTestPrintReport(void);
void vGapTestPrintReport(void);
void vBaseTestPrintReport(void);
void vPoliciesTestPrintReport(int policy);
void vCriticalWCETTestPrintReport(void);
void vSparseTestPrintReport(void);

#endif