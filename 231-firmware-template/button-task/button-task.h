#pragma once

#include <stdbool.h>
#include <stdint.h>

// Возвращает true, если кнопка нажата (в состоянии «нажата» или «отпускание?»)
bool button_task_is_pressed(void);

// Счётчик подтверждённых нажатий
uint32_t button_task_get_press_count(void);

// Инициализация: вывод на вход с подтяжкой к питанию
void button_task_init(void);

// Обработчик машины: вызывается в суперцикле
void button_task_handle(void);