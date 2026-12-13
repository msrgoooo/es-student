#include "api.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#include "pico/stdlib.h"
#include "device.h"
#include "profiling.h"
#include "led-task.h"
#include "button-task.h"
#include "pi-task.h"

#define PI_START_DEFAULT_TERMS 1000000

typedef void (*api_command_callback_t)(const command_t *command);

typedef struct
{
    const char *name;
    const char *help;
    api_command_callback_t callback;
} api_command_t;

// ---------------------------------------------------------------- info

static void cmd_info(const command_t *command)
{
    (void)command;

    device_info_t info;
    device_get_info(&info);

    // паспорт по приложению Б: первые две строки — имя проекта и версия прошивки
    printf("%s\n", PROJECT_NAME);
    printf("%s v%s\n", FIRMWARE_NAME, FIRMWARE_VERSION);

    printf("repo: %s\n", DEVICE_REPO);
    printf("board: %s\n", info.board);
    printf("serial: %s\n", info.serial);
    printf("chip: manufacturer 0x%03x, part 0x%04x, revision %u\n",
           (unsigned)info.manufacturer,
           (unsigned)info.part,
           (unsigned)info.revision);
    printf("pico-sdk: %s\n", info.sdk_version);
}

static void cmd_uptime(const command_t *command)
{
    (void)command;
    printf("uptime: %llu ms\n", time_us_64() / 1000);
}

static bool parse_u32(const char *text, uint32_t *value)
{
    char *end = NULL;

    if (text == NULL || *text == '\0' || *text == '-' || *text == '+' || *text == ' ')
    {
        return false;
    }

    unsigned long parsed = strtoul(text, &end, 10);

    if (end == text || *end != '\0')
    {
        return false;
    }

    if (parsed > UINT32_MAX)
    {
        return false;
    }

    *value = (uint32_t)parsed;
    return true;
}

// ---------------------------------------------------------------- profiling

static const char *profiling_stopwatch_names[] = {
    "loop", "command", "led", "button", "pi",
};

static const uint32_t profiling_names_count =
    sizeof(profiling_stopwatch_names) / sizeof(profiling_stopwatch_names[0]);

static void cmd_profiling(const command_t *command)
{
    (void)command;

    for (uint32_t i = 0; i < profiling_names_count; i++)
    {
        profiling_result_t result;

        if (!profiling_get(i, &result))
        {
            continue;
        }

        // формат приложения Б:
        // loop       count 1111613    mean 9.96 us  max 745 us
        printf("%-9s  count %-10lu  mean %.2f us  max %lu us\n",
               result.name,
               (unsigned long)result.count,
               result.mean_us,
               (unsigned long)result.max_us);
    }
}

static void cmd_profiling_reset(const command_t *command)
{
    (void)command;
    profiling_reset();
    printf("profiling reset\n");
}

// ---------------------------------------------------------------- led

static const char *led_state_name(led_state_t state)
{
    switch (state)
    {
    case LED_STATE_OFF:   return "off";
    case LED_STATE_ON:    return "on";
    case LED_STATE_BLINK: return "blink";
    }

    return "unknown";
}

// общий ответ всех четырёх команд светодиода
static void led_print_status(void)
{
    printf("led: %s, period %lu ms\n",
           led_state_name(led_task_get_state()),
           (unsigned long)led_task_get_period_ms());
}

static void cmd_led_enable(const command_t *command)
{
    (void)command;
    led_task_set_state(LED_STATE_ON);
    led_print_status();
}

static void cmd_led_disable(const command_t *command)
{
    (void)command;
    led_task_set_state(LED_STATE_OFF);
    led_print_status();
}

static void cmd_led_blink(const command_t *command)
{
    (void)command;
    led_task_set_state(LED_STATE_BLINK);
    led_print_status();
}

static void cmd_led_period(const command_t *command)
{
    if (command->argc != 1)
    {
        printf("error: usage led_period <period_ms>\n");
        return;
    }

    uint32_t period_ms = 0;

    if (!parse_u32(command->argv[0], &period_ms))
    {
        printf("error: usage led_period <period_ms>\n");
        return;
    }

    if (period_ms == 0)
    {
        printf("error: led_period must be greater than zero\n");
        return;
    }

    led_task_set_period_ms(period_ms);
    led_print_status();
}

// ---------------------------------------------------------------- button

static void cmd_button(const command_t *command)
{
    (void)command;
    printf("button: %s, presses %lu\n",
           button_task_is_pressed() ? "pressed" : "released",
           (unsigned long)button_task_get_press_count());
}

// ---------------------------------------------------------------- pi

static void cmd_pi_start(const command_t *command)
{
    uint32_t terms = PI_START_DEFAULT_TERMS;

    if (command->argc > 1)
    {
        printf("error: usage pi_start [terms]\n");
        return;
    }

    if (command->argc == 1)
    {
        if (!parse_u32(command->argv[0], &terms))
        {
            printf("error: usage pi_start [terms]\n");
            return;
        }
    }

    if (terms == 0)
    {
        printf("error: pi_start terms must be greater than zero\n");
        return;
    }

    if (!pi_task_start(terms))
    {
        printf("error: pi is busy\n");
        return;
    }

    printf("pi: started, %lu terms\n", (unsigned long)terms);
}

static void cmd_pi(const command_t *command)
{
    (void)command;

    switch (pi_task_get_state())
    {
    case PI_STATE_NOT_STARTED:
        printf("pi: not started\n");
        break;

    case PI_STATE_RUNNING:
        printf("pi: running\n");
        break;

    case PI_STATE_DONE:
    {
        double pi = 0.0;
        uint32_t spent_ms = 0;

        if (pi_task_get_result(&pi, &spent_ms))
        {
            printf("pi: %.9f in %lu ms\n",
                   pi, (unsigned long)spent_ms);
        }
        break;
    }
    }
}

// ---------------------------------------------------------------- таблица

static const api_command_t api_commands[] = {
    { "info",            "device passport",                          cmd_info },
    { "uptime",          "time since reset",                         cmd_uptime },
    { "profiling",       "print all stopwatches",                    cmd_profiling },
    { "profiling_reset", "reset all stopwatches",                    cmd_profiling_reset },
    { "led_enable",      "turn led on",                              cmd_led_enable },
    { "led_disable",     "turn led off",                             cmd_led_disable },
    { "led_blink",       "blink led",                                cmd_led_blink },
    { "led_period",      "set blink period: led_period <period_ms>", cmd_led_period },
    { "button",          "button state and press count",             cmd_button },
    { "pi_start",        "start pi calculation: pi_start [terms]",   cmd_pi_start },
    { "pi",              "pi result or calculation state",           cmd_pi },
};

static const uint32_t api_command_count =
    sizeof(api_commands) / sizeof(api_commands[0]);

static void api_print_help(void)
{
    printf("%-16s %s\n", "help", "list of commands");

    for (uint32_t i = 0; i < api_command_count; i++)
    {
        printf("%-16s %s\n", api_commands[i].name, api_commands[i].help);
    }
}

// ---------------------------------------------------------------- api_handle

void api_handle(const command_t *command)
{
    if (command == NULL)
    {
        return;
    }

    if (command->truncated)
    {
        printf("error: command longer than 63 characters or 4 arguments\n");
        return;
    }

    if (strcmp(command->name, "help") == 0)
    {
        api_print_help();
        return;
    }

    for (uint32_t i = 0; i < api_command_count; i++)
    {
        if (strcmp(command->name, api_commands[i].name) == 0)
        {
            if (api_commands[i].callback != NULL)
            {
                api_commands[i].callback(command);
            }

            return;
        }
    }

    printf("error: unknown command '%s', try help\n", command->name);
}