#include <stdio.h>
#include "pico/stdlib.h"
#include "log.h"
#include "profiling.h"
#include "stdio-text-protocol.h"
#include "api.h"
#include "led-task.h"

int main(void)
{
    // стандартный ввод-вывод
    stdio_init_all();

    // задача светодиода: настройка вывода, состояние «мигает», период 1000 мс
    led_task_init();

    // начальное показание часов для профилирования
    profiling_init();

    // готовим протокол до входа в суперцикл
    stdio_text_protocol_init();

    while (1)
    {
        // учитываем прошлую итерацию
        profiling_iteration();

        // задача светодиода
        led_task_handle();

        // принятая строка становится командой, команда — действием прибора
        const command_t *command = stdio_text_protocol_handle();
        if (command != NULL)
        {
            LOG_DBG("got %s\n", command->name);
            api_handle(command);
        }
    }
}