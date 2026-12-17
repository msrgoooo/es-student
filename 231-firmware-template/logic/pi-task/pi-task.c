#include "pi-task/pi-task.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "systime/systime.h"

#define PI_TERMS_PER_CALL 100

static pi_state_t pi_state = PI_STATE_NOT_STARTED;
static uint32_t pi_k = 0;
static uint32_t pi_terms = 0;
static double   pi_sum = 0.0;
static double   pi_sign = 1.0;
static uint64_t pi_start_us = 0;
static uint64_t pi_spent_us = 0;

bool pi_task_start(uint32_t terms)
{
    if (pi_state == PI_STATE_RUNNING || terms == 0)
    {
        return false;
    }

    pi_k = 0;
    pi_terms = terms;
    pi_sum = 0.0;
    pi_sign = 1.0;
    pi_spent_us = 0;
    pi_start_us = systime_us();
    pi_state = PI_STATE_RUNNING;

    return true;
}

void pi_task_handle(void)
{
    if (pi_state != PI_STATE_RUNNING)
    {
        return;
    }

    uint32_t chunk_end = pi_k + PI_TERMS_PER_CALL;

    if (chunk_end < pi_k)
    {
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
        pi_spent_us = systime_us() - pi_start_us;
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