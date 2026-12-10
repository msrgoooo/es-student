#include <stdio.h>
#include <string.h>
#include "pico/stdlib.h"
#include "led.h"
#include "log.h"
#include "device.h"
#include "memory.h"
#include "command.h"
#include "clock.h"

#define LINE_SIZE 32

// прикидка: за член ряда 4 операции с double, 175 + 110 + 190 + 110 = 585 тактов;
// 1 000 000 членов по 585 тактов при 125 МГц — около 4,7 с
const uint CALC_PI_TERMS = 1000000;

const uint BLINK_HALF_PERIOD_MS = 500;
uint64_t last_toggle_us = 0;

char line[LINE_SIZE];
uint line_length = 0;

typedef void (*command_handler_t)(void);

volatile double pi_result;

double calc_pi(uint terms)
{
    // сумма ряда и знак очередного члена, оба double
    double sum = 0.0;
    double sign = 1.0;

    // для k от 0 до terms: прибавить к сумме sign / (2k + 1) и сменить знак
    for (uint k = 0; k < terms; k++) {
        sum += sign / (2.0 * k + 1.0);
        sign = -sign;
    }

    // вернуть сумму, умноженную на 4
    return 4.0 * sum;
}

struct command_t
{
    const char *name;
    command_handler_t handler;
};

static void cmd_info(void)
{
    device_info();
}

static void cmd_version(void)
{
    log_version();
}

static void cmd_ping(void)
{
    printf("pong\n");
}

static void cmd_mem_info(void)
{
    mem_info();
}

static void cmd_fw_info(void)
{
    fw_info();
}

static void cmd_dev_info(void)
{
    dev_info();
}

static void cmd_boot_info(void)
{
    boot_info();
}

static void cmd_clk_info(void)
{
    clk_info();
}

static void cmd_uptime(void)
{
    uptime();
}

void cmd_calc_pi(void)
{
    uint64_t start_us = time_us_64();
    pi_result = calc_pi(CALC_PI_TERMS);
    uint64_t spent_us = time_us_64() - start_us;

    printf("pi: %.8f\n", pi_result);
    printf("time: %llu ms\n", spent_us / 1000);
}

const struct command_t commands[] = {
    { "info",    cmd_info    },
    { "version", cmd_version },
    { "ping",    cmd_ping    },
    { "mem_info", cmd_mem_info},
    { "fw_info", cmd_fw_info},
    { "dev_info", cmd_dev_info},
    { "boot_info", cmd_boot_info},
    { "clk_info", cmd_clk_info},
    { "uptime", cmd_uptime},
    { "calc_pi", cmd_calc_pi},
};  

//#define COMMAND_COUNT (sizeof(commands) / sizeof(commands[0]))
const uint command_count = sizeof(commands) / sizeof(commands[0]);



void handle_command(const char *command)
{
    for (uint i = 0; i < command_count; i++)
    {
        if (strcmp(command, commands[i].name) == 0)
        {
            if (commands[i].handler != NULL)
            {
                commands[i].handler();
            }

            return;
        }
    }

    LOG_ERR("unknown command: %s\n", command);
}

void read_line(void)
{
    int symbol = getchar_timeout_us(0);

    if (symbol == PICO_ERROR_TIMEOUT)
    {
        return;
    }

    if (symbol == '\r' || symbol == '\n')
    {
        putchar('\n');
        line[line_length] = '\0';

        if (line_length > 0)
        {
            LOG_DBG("got %s\n", line);
            handle_command(line);
        }

        line_length = 0;
        return;
    }

    if (line_length + 1 < LINE_SIZE)
    {
        line[line_length] = (char)symbol;
        line_length = line_length + 1;
        putchar(symbol);
    }
}

void blink(void)
{
    uint64_t now_us = time_us_64();

    if (now_us - last_toggle_us >= BLINK_HALF_PERIOD_MS * 1000)
    {
        last_toggle_us = now_us;
        led_toggle();
    }
}



int main()
{
    stdio_init_all();

    led_init();

    //gpio_init(BUTTON_PIN);
    //gpio_set_dir(BUTTON_PIN, GPIO_IN);
    //gpio_pull_up(BUTTON_PIN);

    bool previous = true;

    while (1)
    {
        blink();

        read_line();
    }

/*
    while (1)
    {
        bool current = get_button_debounce(BUTTON_PIN);

        if (previous == true && current == false)
        {
            led_toggle();
            LOG_INF("led %s\n", led_is_on() ? "on" : "off");
        }

        previous = current;

        read_line();
    }
        */
        
}