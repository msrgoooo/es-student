#include "pi-task.h"

#include <stdbool.h>
#include <stdint.h>

#include "pico/stdlib.h"

// Цена члена ряда: ~585 тактов при 125 МГц → ~4,7 мкс.
// 0,5 мс / 4,7 мкс ≈ 106 членов. Берём 100 с запасом.
#define PI_TERMS_PER_CALL 100

// переменные расчёта, закрыты от других файлов
static pi_state_t pi_state = PI_STATE_NOT_STARTED;

static uint32_t pi_k = 0;           // номер текущего члена
static uint32_t pi_terms = 0;       // всего членов
static double   pi_sum = 0.0;
static double   pi_sign = 1.0;

static uint64_t pi_start_us = 0;
static uint64_t pi_spent_us = 0;

bool pi_task_start(uint32_t terms)
{
    // повторный запуск во время расчёта отклоняется
    if (pi_state == PI_STATE_RUNNING)
    {
        return false;
    }

    if (terms == 0)
    {
        return false;
    }

    pi_k = 0;
    pi_terms = terms;
    pi_sum = 0.0;
    pi_sign = 1.0;
    pi_spent_us = 0;

    pi_start_us = time_us_64();
    pi_state = PI_STATE_RUNNING;

    return true;
}

void pi_task_handle(void)
{
    if (pi_state != PI_STATE_RUNNING)
    {
        return;
    }

    // конец порции: pi_k + PI_TERMS_PER_CALL.
    // Возле 4 294 967 295 сумма переполняется и становится маленькой —
    // тогда концом порции будет последний член.
    uint32_t chunk_end = pi_k + PI_TERMS_PER_CALL;

    if (chunk_end < pi_k)
    {
        // переполнение
        chunk_end = pi_terms;
    }

    if (chunk_end > pi_terms)
    {
        chunk_end = pi_terms;
    }

    for (uint32_t k = pi_k; k < chunk_end; k++)
    {
        pi_sum += pi_sign / (2.0 * k + 1.0);
        pi_sign = -pi_sign;
    }

    pi_k = chunk_end;

    if (pi_k >= pi_terms)
    {
        pi_spent_us = time_us_64() - pi_start_us;
        pi_state = PI_STATE_DONE;
    }
}

pi_state_t pi_task_get_state(void)
{
    return pi_state;
}

bool pi_task_get_result(double *pi, uint32_t *spent_ms)
{
    if (pi_state != PI_STATE_DONE)
    {
        return false;
    }

    if (pi != NULL)
    {
        *pi = 4.0 * pi_sum;
    }

    if (spent_ms != NULL)
    {
        *spent_ms = (uint32_t)(pi_spent_us / 1000);
    }

    return true;
}