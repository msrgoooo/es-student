#pragma once

#include <stdbool.h>
#include <stdint.h>

// Время с момента сброса, микросекунды.
uint64_t systime_us(void);

// Время с момента сброса, миллисекунды.
uint64_t systime_ms(void);

// Проверяет, прошёл ли период с прошлого срабатывания.
// Следующее срабатывание отсчитывается от прошлого: *last_us += period_us.
// Если отстали больше чем на период, пропущенные срабатывания не догоняются,
// отсчёт начинается заново (Ф3.4).
bool systime_period_elapsed(uint64_t *last_us, uint64_t period_us);