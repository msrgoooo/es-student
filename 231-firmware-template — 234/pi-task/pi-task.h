#pragma once

#include <stdbool.h>
#include <stdint.h>

// Состояния задачи расчёта π
typedef enum {
    PI_STATE_NOT_STARTED,  // «не запускался»
    PI_STATE_RUNNING,      // «считает»
    PI_STATE_DONE,         // «готово»
} pi_state_t;

// Запускает расчёт на terms членов ряда.
// Возвращает false, если расчёт уже идёт (или terms == 0).
bool pi_task_start(uint32_t terms);

// Обработчик задачи: считает не больше PI_TERMS_PER_CALL членов за вызов.
void pi_task_handle(void);

// Текущее состояние задачи.
pi_state_t pi_task_get_state(void);

// Результат: значение π и время расчёта в миллисекундах.
// Имеет смысл только в состоянии PI_STATE_DONE.
bool pi_task_get_result(double *pi, uint32_t *spent_ms);