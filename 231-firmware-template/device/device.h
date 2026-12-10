#pragma once

#include <stdint.h>

#define PROJECT_NAME      "231-firmware-template"
#define FIRMWARE_NAME     "es-led-module"
#define FIRMWARE_VERSION  "1.1.0"

#define DEVICE_REPO  "https://github.com/msrgoooo/es-student"

#ifndef DEVICE_BOARD
#define DEVICE_BOARD "unknown"
#endif

struct info_t
{
    uint32_t version;
    uint8_t  revision;
    char     name[13];
};

extern struct info_t device_card;

void device_info(void);
void fw_info(void);
void dev_info(void);
void boot_info(void);