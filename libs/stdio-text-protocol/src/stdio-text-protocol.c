#include "stdio-text-protocol/stdio-text-protocol.h"

#include <stdio.h>
#include "pico/stdlib.h"

// буфер строки: 63 символа + нулевой символ
static char line[STDIO_TEXT_PROTOCOL_LINE_SIZE];
static uint32_t line_length;
static bool line_truncated;

// разобранная команда, живёт до следующего вызова
static command_t command;

void stdio_text_protocol_init(void)
{
    line_length = 0;
    line_truncated = false;
}

// Делит строку на слова на месте: пробелы заменяются нулевыми символами,
// в name и argv записываются указатели на начала слов.
// Если слов больше, чем помещается в argv, помечает команду truncated.
static void split_line(void)
{
    command.argc = 0;
    command.truncated = line_truncated;

    uint32_t i = 0;

    // пропускаем ведущие пробелы
    while (i < line_length && line[i] == ' ')
    {
        i++;
    }

    // первое слово — имя команды
    command.name = &line[i];

    while (i < line_length)
    {
        // слово закончилось — ставим нулевой символ
        while (i < line_length && line[i] != ' ')
        {
            i++;
        }

        if (i < line_length)
        {
            line[i] = '\0';
            i++;
        }

        // пропускаем пробелы между словами
        while (i < line_length && line[i] == ' ')
        {
            i++;
        }

        if (i >= line_length)
        {
            break;
        }

        // очередной аргумент
        if (command.argc < STDIO_TEXT_PROTOCOL_MAX_ARGS)
        {
            command.argv[command.argc] = &line[i];
            command.argc++;
        }
        else
        {
            // аргументов больше, чем помещается в argv
            command.truncated = true;
            break;
        }
    }
}

const command_t *stdio_text_protocol_handle(void)
{
    // читаем символ без ожидания; нет символа — возвращаем NULL
    int symbol = getchar_timeout_us(0);

    if (symbol == PICO_ERROR_TIMEOUT)
    {
        return NULL;
    }

    // конец строки
    if (symbol == '\r' || symbol == '\n')
    {
        putchar('\n');

        line[line_length] = '\0';

        // пустую строку пропускаем
        if (line_length == 0 && !line_truncated)
        {
            return NULL;
        }

        // делим строку на слова и возвращаем команду
        split_line();

        // готовим буфер к следующей строке
        line_length = 0;
        line_truncated = false;

        return &command;
    }

    // Backspace (0x08 или 0x7f)
    if (symbol == 0x08 || symbol == 0x7f)
    {
        if (line_length > 0)
        {
            line_length--;
            // стираем символ на экране: шаг назад, пробел, шаг назад
            printf("\b \b");
        }

        return NULL;
    }

    // печатный символ
    if (symbol >= 32 && symbol < 127)
    {
        if (line_length + 1 < STDIO_TEXT_PROTOCOL_LINE_SIZE)
        {
            line[line_length] = (char)symbol;
            line_length++;
            putchar(symbol);
        }
        else
        {
            // буфер полон — помечаем строку как переполненную
            line_truncated = true;
        }
    }

    // управляющие байты отбрасываются

    return NULL;
}