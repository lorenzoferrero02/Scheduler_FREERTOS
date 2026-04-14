#include "../include/uart.h"
#include "../include/scheduler.h"
#include "../include/main_test.h"

int main(void)
{
    UART_init();
    if(TEST_MODE){
        main_test();
    }else{
        vConfigureScheduler();
        vTaskStartScheduler();
    }
    for (;;);
}
