#include <stdio.h>
#include "pico/stdlib.h"
#include "log.h"
#include "profiling.h"
#include "stdio-text-protocol.h"
#include "api.h"
#include "led-task.h"
#include "button-task.h"
#include "pi-task.h"

int main(void)
{
    stdio_init_all();
    led_task_init();
    button_task_init();
    profiling_init();
    stdio_text_protocol_init();

    while (1)
    {
        profiling_iteration();
        button_task_handle();
        led_task_handle();
        pi_task_handle();

        const command_t *command = stdio_text_protocol_handle();
        if (command != NULL)
        {
            LOG_DBG("got %s\n", command->name);
            api_handle(command);
        }
    }
}