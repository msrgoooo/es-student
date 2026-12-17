#pragma once

#include <stdint.h>

// Константы прошивки — пока остаются здесь
#define PROJECT_NAME      "231-firmware-template"
#define FIRMWARE_NAME     "es-led-module"
#define FIRMWARE_VERSION  "1.1.0"

#define DEVICE_REPO  "https://github.com/msrgoooo/es-student"

#ifndef DEVICE_BOARD
#define DEVICE_BOARD "unknown"
#endif

// Сведения о плате: заполняется device_get_info()
typedef struct
{
    const char *board;          // тип платы
    char        serial[17];     // 16 hex-цифр + '\0'
    uint32_t    manufacturer;   // производитель кристалла
    uint32_t    part;           // изделие
    uint32_t    revision;       // ревизия кристалла
    const char *sdk_version;    // версия Pico SDK
} device_info_t;

// Заполняет структуру по указателю. Ничего не печатает.
void device_get_info(device_info_t *info);