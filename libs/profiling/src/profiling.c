#include "profiling/profiling.h"

#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

#include "systime/systime.h"

typedef struct
{
    const char *name;
    uint32_t    count;
    uint32_t    sum_us;
    uint32_t    max_us;
    uint64_t    started_us;
    bool        running;
    bool        used;
} profiling_stopwatch_t;

static profiling_stopwatch_t stopwatches[PROFILING_STOPWATCH_COUNT];

static bool profiling_id_valid(uint32_t id)
{
    return id < PROFILING_STOPWATCH_COUNT;
}

void profiling_stopwatch_init(uint32_t id, const char *name)
{
    if (!profiling_id_valid(id))
    {
        return;
    }

    stopwatches[id].name = name;
    stopwatches[id].count = 0;
    stopwatches[id].sum_us = 0;
    stopwatches[id].max_us = 0;
    stopwatches[id].started_us = 0;
    stopwatches[id].running = false;
    stopwatches[id].used = true;
}

#if PROFILING_ENABLED

void profiling_start(uint32_t id)
{
    if (!profiling_id_valid(id) || !stopwatches[id].used)
    {
        return;
    }

    stopwatches[id].started_us = systime_us();
    stopwatches[id].running = true;
}

void profiling_stop(uint32_t id)
{
    if (!profiling_id_valid(id) || !stopwatches[id].used)
    {
        return;
    }

    if (!stopwatches[id].running)
    {
        return;
    }

    uint64_t now_us = systime_us();
    uint32_t elapsed_us = (uint32_t)(now_us - stopwatches[id].started_us);

    stopwatches[id].sum_us += elapsed_us;
    stopwatches[id].count++;

    if (elapsed_us > stopwatches[id].max_us)
    {
        stopwatches[id].max_us = elapsed_us;
    }

    stopwatches[id].running = false;
}

#endif // PROFILING_ENABLED

bool profiling_get(uint32_t id, profiling_result_t *result)
{
    if (!profiling_id_valid(id) || !stopwatches[id].used || result == NULL)
    {
        return false;
    }

    result->name = stopwatches[id].name;
    result->count = stopwatches[id].count;
    result->max_us = stopwatches[id].max_us;

    if (stopwatches[id].count == 0)
    {
        result->mean_us = 0.0;
    }
    else
    {
        result->mean_us =
            (double)stopwatches[id].sum_us / (double)stopwatches[id].count;
    }

    return true;
}

void profiling_reset(void)
{
    for (uint32_t i = 0; i < PROFILING_STOPWATCH_COUNT; i++)
    {
        stopwatches[i].count = 0;
        stopwatches[i].sum_us = 0;
        stopwatches[i].max_us = 0;
        stopwatches[i].running = false;
    }
}