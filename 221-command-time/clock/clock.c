#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/clocks.h"
#include "clock.h"
#include "log.h"

// 62 500 кГц = 1500 МГц (ГУН PLL) / 6 / 4, ровно вдвое ниже рабочих 125 МГц
const uint32_t CLK_SYS_LOW_KHZ = 62500;

// clk_peri после смены частоты остаётся 48 МГц: <функция SDK, файл>
// настраивает его от <источник>, а не от clk_sys, поэтому смена clk_sys его не трогает
// (заполните по исходникам SDK, см. ниже)

static void row(const char *name, uint32_t set_khz, uint32_t measured_khz)
{
    printf("%-8s %9u %12u\n", name, (unsigned)set_khz, (unsigned)measured_khz);
}

void clk_info(void)
{
    // шапка таблицы: сигнал, настроенная частота, измеренная частота
    printf("%-8s %9s %12s\n", "signal", "set_khz", "measured_khz");

    // clk_ref, clk_sys, clk_peri, clk_usb, clk_adc — clock_get_hz() в кГц и frequency_count_khz()
    row("clk_ref",  clock_get_hz(clk_ref)  / 1000, frequency_count_khz(CLOCKS_FC0_SRC_VALUE_CLK_REF));
    row("clk_sys",  clock_get_hz(clk_sys)  / 1000, frequency_count_khz(CLOCKS_FC0_SRC_VALUE_CLK_SYS));
    row("clk_peri", clock_get_hz(clk_peri) / 1000, frequency_count_khz(CLOCKS_FC0_SRC_VALUE_CLK_PERI));
    row("clk_usb",  clock_get_hz(clk_usb)  / 1000, frequency_count_khz(CLOCKS_FC0_SRC_VALUE_CLK_USB));
    row("clk_adc",  clock_get_hz(clk_adc)  / 1000, frequency_count_khz(CLOCKS_FC0_SRC_VALUE_CLK_ADC));

    // rosc — прочерк вместо настроенной частоты и измеренная частота
    printf("%-8s %9s %12u\n", "rosc", "-", (unsigned)frequency_count_khz(CLOCKS_FC0_SRC_VALUE_ROSC_CLKSRC));
}

void uptime(void)
{
    printf("uptime: %llu ms\n", time_us_64() / 1000);
}

static void clk_sys_set(uint32_t khz)
{
    if (set_sys_clock_khz(khz, false))
    {
        LOG_INF("clk_sys %u kHz\n", (unsigned)khz);
    }
    else
    {
        LOG_ERR("clk_sys %u kHz is not set\n", (unsigned)khz);
    }
}

void clk_sys_low(void)
{
    clk_sys_set(CLK_SYS_LOW_KHZ);
}

void clk_sys_default(void)
{
    clk_sys_set(SYS_CLK_KHZ);
}