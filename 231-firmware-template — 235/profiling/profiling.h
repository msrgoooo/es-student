#pragma once

#include <stdbool.h>
#include <stdint.h>

// Число секундомеров. Номера выбирает main.c (см. enum в main.c).
// ВАЖНО: суммы замеров хранятся в 32 битах (микросекунды).
// Сумма одного секундомера переполнится примерно через 71 минуту
// непрерывных замеров (2^32 мкс ≈ 4295 с ≈ 71,6 мин).
#define PROFILING_STOPWATCH_COUNT 8

typedef struct
{
    const char *name;      // имя, заданное при инициализации
    uint32_t    count;     // число замеров
    double      mean_us;   // среднее арифметическое, мкс
    uint32_t    max_us;    // максимум, мкс
} profiling_result_t;

void profiling_stopwatch_init(uint32_t id, const char *name);
void profiling_start(uint32_t id);
void profiling_stop(uint32_t id);
bool profiling_get(uint32_t id, profiling_result_t *result);
void profiling_reset(void);