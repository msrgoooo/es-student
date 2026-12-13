#include "device.h"

#include <stdio.h>
#include <string.h>
#include <stddef.h>

#include "pico/unique_id.h"
#include "pico/version.h"
#include "hardware/regs/addressmap.h"
#include "hardware/regs/sysinfo.h"

// Паспорт прибора в памяти (объявлен extern в device.h)
struct info_t device_card = {
    .version  = 1,
    .revision = 1,
    .name     = "es-led-module",
};

void device_info(void)
{
    char board_id[PICO_UNIQUE_BOARD_ID_SIZE_BYTES * 2 + 1];
    pico_get_unique_board_id_string(board_id, sizeof(board_id));

    volatile uint32_t *chip_id =
        (uint32_t *)(SYSINFO_BASE + SYSINFO_CHIP_ID_OFFSET);
    uint32_t id = *chip_id;

    uint32_t manufacturer =
        (id & SYSINFO_CHIP_ID_MANUFACTURER_BITS) >> SYSINFO_CHIP_ID_MANUFACTURER_LSB;
    uint32_t part =
        (id & SYSINFO_CHIP_ID_PART_BITS) >> SYSINFO_CHIP_ID_PART_LSB;
    uint32_t revision =
        (id & SYSINFO_CHIP_ID_REVISION_BITS) >> SYSINFO_CHIP_ID_REVISION_LSB;

    // паспорт по приложению Б начинается с имени и версии
    printf("%s\n", PROJECT_NAME);
    printf("%s v%s\n", FIRMWARE_NAME, FIRMWARE_VERSION);

    printf("project: %s\n", PROJECT_NAME);
    printf("repo: %s\n", DEVICE_REPO);
    printf("board: %s\n", DEVICE_BOARD);
    printf("serial: %s\n", board_id);
    printf("chip: manufacturer 0x%03x, part 0x%04x, revision %u\n",
           manufacturer, part, revision);
    printf("pico-sdk: %s\n", PICO_SDK_VERSION_STRING);
}

void fw_info(void)
{
    printf("firmware: %s\n", FIRMWARE_NAME);
    printf("version: %s\n", FIRMWARE_VERSION);
}

void dev_info(void)
{
    printf("name: %s\n", device_card.name);
    printf("version: %lu\n", (unsigned long)device_card.version);
    printf("revision: %u\n", (unsigned)device_card.revision);
}

void boot_info(void)
{
    printf("boot: stage2 + firmware\n");
    printf("board: %s\n", DEVICE_BOARD);
}