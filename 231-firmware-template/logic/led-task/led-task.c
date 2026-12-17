#include "led-task/led-task.h"

#include <stdbool.h>
#include <stdint.h>

#include "platform/platform.h"
#include "systime/systime.h"

#define LED_TASK_DEFAULT_PERIOD_MS 1000

static led_state_t led_state = LED_STATE_BLINK;
static uint32_t period_ms = LED_TASK_DEFAULT_PERIOD_MS;
static uint64_t last_toggle_us = 0;
static bool led_on = false;

void led_task_init(void)
{
    led_state = LED_STATE_BLINK;
    period_ms = LED_TASK_DEFAULT_PERIOD_MS;
    last_toggle_us = systime_us();

    led_on = true;
    platform_led_set(led_on);
}

void led_task_set_state(led_state_t state)
{
    led_state = state;

    switch (led_state)
    {
    case LED_STATE_OFF:
        led_on = false;
        platform_led_set(led_on);
        break;

    case LED_STATE_ON:
        led_on = true;
        platform_led_set(led_on);
        break;

    case LED_STATE_BLINK:
        led_on = !led_on;
        platform_led_set(led_on);
        last_toggle_us = systime_us();
        break;
    }
}

void led_task_next_state(void)
{
    switch (led_state)
    {
    case LED_STATE_OFF:   led_task_set_state(LED_STATE_ON);    break;
    case LED_STATE_ON:    led_task_set_state(LED_STATE_BLINK); break;
    case LED_STATE_BLINK: led_task_set_state(LED_STATE_OFF);   break;
    }
}

void led_task_set_period_ms(uint32_t new_period_ms)
{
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
        break;

    case LED_STATE_BLINK:
        if (systime_period_elapsed(&last_toggle_us, (uint64_t)period_ms * 1000 / 2))
        {
            led_on = !led_on;
            platform_led_set(led_on);
        }
        break;
    }
}