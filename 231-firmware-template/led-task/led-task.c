#include "led-task.h"

#include <stdbool.h>
#include <stdint.h>

#include "hardware/gpio.h"
#include "systime/systime.h"

#define LED_TASK_DEFAULT_PERIOD_MS 1000

#ifndef LED_PIN
#define LED_PIN 25
#endif

static led_state_t led_state = LED_STATE_BLINK;
static uint32_t period_ms = LED_TASK_DEFAULT_PERIOD_MS;
static uint64_t last_toggle_us = 0;

static void led_hw_init(void)
{
    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);
    gpio_put(LED_PIN, 0);
}

static void led_hw_on(void)  { gpio_put(LED_PIN, 1); }
static void led_hw_off(void) { gpio_put(LED_PIN, 0); }
static void led_hw_toggle(void)
{
    gpio_put(LED_PIN, !gpio_get(LED_PIN));
}

void led_task_init(void)
{
    led_hw_init();

    led_state = LED_STATE_BLINK;
    period_ms = LED_TASK_DEFAULT_PERIOD_MS;
    last_toggle_us = systime_us();

    led_hw_toggle();
}

void led_task_set_state(led_state_t state)
{
    led_state = state;

    switch (led_state)
    {
    case LED_STATE_OFF:
        led_hw_off();
        break;

    case LED_STATE_ON:
        led_hw_on();
        break;

    case LED_STATE_BLINK:
        led_hw_toggle();
        last_toggle_us = systime_us();
        break;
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

void led_task_next_state(void)
{
    switch (led_state)
    {
    case LED_STATE_OFF:   led_task_set_state(LED_STATE_ON);    break;
    case LED_STATE_ON:    led_task_set_state(LED_STATE_BLINK); break;
    case LED_STATE_BLINK: led_task_set_state(LED_STATE_OFF);   break;
    }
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
            led_hw_toggle();
        }
        break;
    }
}