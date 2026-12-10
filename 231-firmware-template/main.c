#include <stdio.h>
#include "pico/stdlib.h"
#include "led.h"
#include "log.h"
#include "profiling.h"
#include "stdio-text-protocol.h"
#include "api.h"

#define BLINK_HALF_PERIOD_MS 500

static uint64_t last_toggle_us = 0;

static void blink(void)
{
    uint64_t now_us = time_us_64();

    if (now_us - last_toggle_us >= BLINK_HALF_PERIOD_MS * 1000)
    {
        last_toggle_us = now_us;
        led_toggle();
    }
}

int main(void)
{
    // инициализируем стандартный ввод-вывод и светодиод
    stdio_init_all();
    led_init();

    // запоминаем начальное показание часов для профилирования
    profiling_init();

    // готовим протокол до входа в суперцикл
    stdio_text_protocol_init();

    while (1)
    {
        // учитываем прошлую итерацию
        profiling_iteration();

        // мигаем светодиодом
        blink();

        // принятая строка становится командой, команда — действием прибора
        const command_t *command = stdio_text_protocol_handle();
        if (command != NULL)
        {
            LOG_DBG("got %s\n", command->name);
            api_handle(command);
        }
    }
}