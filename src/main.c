/*
 * Точка входа прототипа загрузчика ядра.
 * Последовательно вызывает функции 1–5; сами реализации — в отдельных модулях.
 */
#include "bootloader.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KERNEL_PATH_DEFAULT "kernel.elf"
#define CMDLINE_DEFAULT "console=tty0"

int main(int argc, char **argv)
{
    const char *kernel_path = (argc > 1) ? argv[1] : KERNEL_PATH_DEFAULT;
    void *elf_buffer = NULL;
    size_t elf_size = 0;
    void *kernel_base = NULL;
    void *entry_point = NULL;
    boot_params_t params;
    int ret;

    memset(&params, 0, sizeof(params));
    params.cmdline = CMDLINE_DEFAULT;

    printf("[Bootloader] Starting boot sequence...\n");

    /* 1. Чтение образа ядра (ELF) с диска/флешки/сети в RAM */
    ret = boot_read_kernel_image(kernel_path, &elf_buffer, &elf_size);
    if (ret != 0) {
        fprintf(stderr, "[Bootloader] boot_read_kernel_image failed: %d\n", ret);
        return 1;
    }
    printf("[Bootloader] Kernel image loaded, size=%zu\n", elf_size);

    /* 2. Размещение в памяти: сегменты (text, data, BSS) по ELF */
    ret = boot_place_kernel_in_memory(elf_buffer, elf_size, &kernel_base, &entry_point);
    if (ret != 0) {
        fprintf(stderr, "[Bootloader] boot_place_kernel_in_memory failed: %d\n", ret);
        free(elf_buffer);
        return 1;
    }
    printf("[Bootloader] Kernel placed at %p, entry=%p\n", kernel_base, entry_point);

    free(elf_buffer);
    elf_buffer = NULL;

    params.entry_point = entry_point;
    params.kernel_base = kernel_base;

    /* 3. Подготовка окружения: GDT/IDT, таблицы страниц, карта памяти, cmdline, initrd */
    ret = boot_prepare_environment(&params);
    if (ret != 0) {
        fprintf(stderr, "[Bootloader] boot_prepare_environment failed: %d\n", ret);
        free(elf_buffer);
        return 1;
    }
    printf("[Bootloader] Environment prepared\n");

    /* 4. Переход в защищённый/длинный режим (64-bit) */
    ret = boot_switch_to_long_mode();
    if (ret != 0) {
        fprintf(stderr, "[Bootloader] boot_switch_to_long_mode failed: %d\n", ret);
        free(elf_buffer);
        return 1;
    }
    printf("[Bootloader] Switched to long mode (simulated)\n");

    /* 5. Передача управления ядру: jmp/call на entry_point */
    printf("[Bootloader] Jumping to kernel at %p\n", entry_point);
    boot_jump_to_kernel(entry_point, &params);

    /* Сюда не должны попасть при реальном jmp */
    return 0;
}
