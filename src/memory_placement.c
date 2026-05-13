/*
 * Функция 2: Размещение в памяти — выделение областей RAM и копирование
 * сегментов ядра (text, data, BSS) согласно заголовкам ELF.
 * Реализация — по заданию TASK_02 (tasks/TASK_02_memory_placement.md).
 */
#include "bootloader.h"
#include <stddef.h>

int boot_place_kernel_in_memory(void *elf_buffer, size_t elf_size,
                                void **kernel_base, void **entry_point)
{
    /* Заглушка: реализовать по TASK_02 (разбор ELF, копирование сегментов, BSS). */
    (void)elf_buffer;
    (void)elf_size;
    if (kernel_base)
        *kernel_base = NULL;
    if (entry_point)
        *entry_point = NULL;
    return -1;
}
