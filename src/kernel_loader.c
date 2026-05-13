/*
 * Функция 1: Чтение образа ядра (ELF) с диска, флешки или сети в оперативную память.
 * Реализация — по заданию TASK_01 (tasks/TASK_01_read_kernel_image.md).
 */
#include "bootloader.h"
#include <stddef.h>

int boot_read_kernel_image(const char *source, void **out_buffer, size_t *out_size)
{
    /* Заглушка: реализовать по TASK_01 (чтение ELF из файла в RAM). */
    (void)source;
    if (out_buffer)
        *out_buffer = NULL;
    if (out_size)
        *out_size = 0;
    return -1;
}
