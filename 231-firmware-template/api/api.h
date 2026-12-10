#pragma once

#include "stdio-text-protocol.h"

// Выполняет принятую команду: проверяет truncated, обслуживает help,
// ищет имя в таблице, вызывает обработчик, отвечает на ошибки.
void api_handle(const command_t *command);