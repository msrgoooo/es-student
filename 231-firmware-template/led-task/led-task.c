#include "led-task.h"

#include <stdbool.h>
#include <stdint.h>

#include "pico/stdlib.h"
#include "hardware/gpio.h"

#define LED_TASK_DEFAULT_PERIOD_MS 1000

// встроенный светодиод Pico; для другой платы задайте свой пин
#ifndef LED_PIN
#define LED_PIN 25
#endif

// состояние задачи, закрыто от других файлов
static led_state_t led_state = LED_STATE_BLINK;
static uint32_t period_ms = LED_TASK_DEFAULT_PERIOD_MS;
static uint64_t last_toggle_us = 0;

// ---------------------------------------------------------------- GPIO

static void led_hw_init(void)
{
    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);
    gpio_put(LED_PIN, 0);
}

static void led_hw_on(void)
{
    gpio_put(LED_PIN, 1);
}

static void led_hw_off(void)
{
    gpio_put(LED_PIN, 0);
}

static void led_hw_toggle(void)
{
    gpio_put(LED_PIN, !gpio_get(LED_PIN));
}

// ---------------------------------------------------------------- период

// Проверяет, прошёл ли период с прошлого срабатывания.
// Следующее срабатывание отсчитывается от прошлого: *last_us += period_us.
// Если отстали больше чем на период, пропущенные срабатывания не догоняются,
// отсчёт начинается заново (Ф3.4).
static bool period_elapsed(uint64_t *last_us, uint64_t period_us)
{
    uint64_t now_us = time_us_64();

    if (now_us - *last_us < period_us)
    {
        return false;
    }

    *last_us += period_us;

    // отстали больше чем на период — пропущенные не догоняем
    if (now_us - *last_us >= period_us)
    {
        *last_us = now_us;
    }

    return true;
}

// ---------------------------------------------------------------- API задачи

void led_task_init(void)
{
    led_hw_init();

    led_state = LED_STATE_BLINK;
    period_ms = LED_TASK_DEFAULT_PERIOD_MS;
    last_toggle_us = time_us_64();

    // первое переключение сразу — состояние «мигает»
    led_hw_toggle();
}

void led_task_set_state(led_state_t state)
{
    led_state = state;

    // действие при входе в состояние
    switch (led_state)
    {
    case LED_STATE_OFF:
        led_hw_off();
        break;

    case LED_STATE_ON:
        led_hw_on();
        break;

    case LED_STATE_BLINK:
        // первое переключение сразу
        led_hw_toggle();
        last_toggle_us = time_us_64();
        break;
    }
}

void led_task_set_period_ms(uint32_t new_period_ms)
{
    // нулевой период не имеет смысла — отказываем
    if (new_period_ms == 0)
    {
        return;
    }

    period_ms = new_period_ms;
}

uint32_t led_task_get_period_ms(void)
{
    return period_ms;
}

led_state_t led_task_get_state(void)
{
    return led_state;
}

void led_task_handle(void)
{
    switch (led_state)
    {
    case LED_STATE_OFF:
    case LED_STATE_ON:
        // светодиод установлен при входе — ничего не делаем
        break;

    case LED_STATE_BLINK:
        // каждые полпериода переключаем светодиод
        if (period_elapsed(&last_toggle_us, (uint64_t)period_ms * 1000 / 2))
        {
            led_hw_toggle();
        }
        break;
    }
}

void led_task_next_state(void)
{
    switch (led_state)
    {
    case LED_STATE_OFF:
        led_task_set_state(LED_STATE_ON);
        break;

    case LED_STATE_ON:
        led_task_set_state(LED_STATE_BLINK);
        break;

    case LED_STATE_BLINK:
        led_task_set_state(LED_STATE_OFF);
        break;
    }
}