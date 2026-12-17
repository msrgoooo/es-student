#include "button-task.h"

#include <stdbool.h>
#include <stdint.h>

#include "pico/stdlib.h"
#include "hardware/gpio.h"

#include "led-task.h"

// кнопка на GPIO15 (стандартное подключение на макетной плате Pico)
#ifndef BUTTON_PIN
#define BUTTON_PIN 15
#endif

// время подавления дребезга, в микросекундах
#define BUTTON_DEBOUNCE_US 20000

typedef enum {
    BUTTON_STATE_RELEASED,   // «отпущена»
    BUTTON_STATE_PRESSING,   // «нажатие?»
    BUTTON_STATE_PRESSED,    // «нажата»
    BUTTON_STATE_RELEASING,  // «отпускание?»
} button_state_t;

static button_state_t button_state = BUTTON_STATE_RELEASED;
static uint64_t button_changed_us = 0;
static uint32_t button_press_count = 0;

// нажатая кнопка замыкает вывод на землю и даёт ноль
static bool button_level_pressed(void)
{
    return gpio_get(BUTTON_PIN) == 0;
}

void button_task_init(void)
{
    gpio_init(BUTTON_PIN);
    gpio_set_dir(BUTTON_PIN, GPIO_IN);
    gpio_pull_up(BUTTON_PIN);

    button_state = BUTTON_STATE_RELEASED;
    button_changed_us = time_us_64();
    button_press_count = 0;
}

bool button_task_is_pressed(void)
{
    return button_state == BUTTON_STATE_PRESSED ||
           button_state == BUTTON_STATE_RELEASING;
}

uint32_t button_task_get_press_count(void)
{
    return button_press_count;
}

void button_task_handle(void)
{
    // читаем уровень: нажатая кнопка замыкает вывод на землю и даёт ноль
    bool pressed = button_level_pressed();

    // читаем часы
    uint64_t now_us = time_us_64();

    switch (button_state)
    {
    case BUTTON_STATE_RELEASED:
        if (pressed)
        {
            // запомнить время, перейти в «нажатие?»
            button_changed_us = now_us;
            button_state = BUTTON_STATE_PRESSING;
        }
        break;

    case BUTTON_STATE_PRESSING:
        if (!pressed)
        {
            // вернуться в «отпущена», это был дребезг или помеха
            button_state = BUTTON_STATE_RELEASED;
        }
        else if (now_us - button_changed_us >= BUTTON_DEBOUNCE_US)
        {
            // перейти в «нажата», засчитать нажатие
            button_state = BUTTON_STATE_PRESSED;
            button_press_count++;
            led_task_next_state();
        }
        break;

    case BUTTON_STATE_PRESSED:
        if (!pressed)
        {
            // запомнить время, перейти в «отпускание?»
            button_changed_us = now_us;
            button_state = BUTTON_STATE_RELEASING;
        }
        break;

    case BUTTON_STATE_RELEASING:
        if (pressed)
        {
            // вернуться в «нажата»
            button_state = BUTTON_STATE_PRESSED;
        }
        else if (now_us - button_changed_us >= BUTTON_DEBOUNCE_US)
        {
            // перейти в «отпущена»
            button_state = BUTTON_STATE_RELEASED;
        }
        break;
    }
}