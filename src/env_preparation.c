/*
 * Функция 3: Подготовка окружения — таблицы страниц, GDT/IDT, карта памяти,
 * параметры командной строки, initramfs, при необходимости ACPI и т.д.
 */
#include "bootloader.h"
#include <stddef.h>
#include <string.h>

#define MEMORY_MAP_REGIONS_MAX 4
#define RAM_TYPE_AVAILABLE 1

static memory_region_t s_regions[MEMORY_MAP_REGIONS_MAX];
static memory_map_t s_mem_map;

int boot_prepare_environment(boot_params_t *params)
{
    if (!params)
        return -1;

    memset(s_regions, 0, sizeof(s_regions));
    s_mem_map.regions = s_regions;
    s_mem_map.count = 0;

    /* Заглушка карты памяти: одна область «доступная RAM» (в прототипе — условно 128 МБ с нуля) */
    s_regions[0].base = (void *)0;
    s_regions[0].size = 128 * 1024 * 1024;
    s_regions[0].type = RAM_TYPE_AVAILABLE;
    s_mem_map.count = 1;

    params->mem_map = &s_mem_map;
    /* params->cmdline уже задан в main */
    params->initrd_base = NULL;
    params->initrd_size = 0;
    if (params->kernel_base && params->kernel_size == 0)
        params->kernel_size = 0; /* при необходимости можно передать размер из шага 2 */

    return 0;
}
