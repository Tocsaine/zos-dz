/*
 * Функция 2: Размещение в памяти — выделение областей RAM и копирование
 * сегментов ядра (text, data, BSS) согласно заголовкам ELF.
 * Реализация — по заданию TASK_02 (tasks/TASK_02_memory_placement.md).
 */
#include "bootloader.h"
#include "elf.h"
#include <stddef.h>
#include <string.h>
#include <stdint.h>
#include <stdlib.h>

int boot_place_kernel_in_memory(void *elf_buffer, size_t elf_size,
                                void **kernel_base, void **entry_point)
{
    unsigned char *buffer;
    Elf64_Ehdr *ehdr;
    Elf64_Phdr *phdr;
    uint16_t i;
    void *min_base = (void *)-1;
    void *max_end = (void *)0;
    size_t total_size;
    void *kernel_mem;
    uint64_t load_bias;

    /* Проверка входных параметров */
    if (!elf_buffer || elf_size < sizeof(Elf64_Ehdr) || !kernel_base || !entry_point) {
        return -1;
    }

    /* Инициализируем выходные параметры */
    *kernel_base = NULL;
    *entry_point = NULL;

    buffer = (unsigned char *)elf_buffer;

    /* Получаем указатель на ELF заголовок */
    ehdr = (Elf64_Ehdr *)buffer;

    /* 1. Проверка сигнатуры ELF */
    if (!is_elf64(ehdr->e_ident)) {
        return -1;
    }

    /* 2. Проверка порядка байт */
    if (ehdr->e_ident[EI_DATA] != ELFDATA2LSB) {
        return -1;
    }

    /* 3. Проверяем, что это исполняемый файл */
    if (ehdr->e_type != ET_EXEC) {
        return -1;
    }

    /* 4. Проверяем архитектуру */
    if (ehdr->e_machine != EM_X86_64) {
        return -1;
    }

    /* 5. Проверяем корректность program headers */
    if (ehdr->e_phoff == 0 || ehdr->e_phnum == 0) {
        return -1;
    }

    if (ehdr->e_phentsize != sizeof(Elf64_Phdr)) {
        return -1;
    }

    /* 6. Проверяем, что таблица program headers помещается в buffer */
    if (ehdr->e_phoff + (size_t)ehdr->e_phnum * sizeof(Elf64_Phdr) > elf_size) {
        return -1;
    }

    /* Получаем указатель на таблицу program headers */
    phdr = (Elf64_Phdr *)(buffer + ehdr->e_phoff);

    /* 7. Первый проход: находим минимальный и максимальный адреса */
    for (i = 0; i < ehdr->e_phnum; i++) {
        if (phdr[i].p_type != PT_LOAD) {
            continue;
        }

        if ((void *)phdr[i].p_vaddr < min_base) {
            min_base = (void *)phdr[i].p_vaddr;
        }
        if ((void *)(phdr[i].p_vaddr + phdr[i].p_memsz) > max_end) {
            max_end = (void *)(phdr[i].p_vaddr + phdr[i].p_memsz);
        }
    }

    /* 8. Проверяем, что нашли хотя бы один PT_LOAD сегмент */
    if (min_base == (void *)-1) {
        return -1;
    }

    /* 9. Вычисляем общий размер и смещение (bias) */
    total_size = (size_t)((unsigned char *)max_end - (unsigned char *)min_base);
    load_bias = (uint64_t)min_base;

    /* 10. Выделяем память под ядро */
    kernel_mem = malloc(total_size);
    if (!kernel_mem) {
        return -1;
    }

    /* Обнуляем всю выделенную область */
    memset(kernel_mem, 0, total_size);

    /* 11. Второй проход: копируем сегменты */
    for (i = 0; i < ehdr->e_phnum; i++) {
        unsigned char *src;
        unsigned char *dst;
        size_t filesz, memsz;

        if (phdr[i].p_type != PT_LOAD) {
            continue;
        }

        /* Проверяем корректность смещений */
        if (phdr[i].p_offset + phdr[i].p_filesz > elf_size) {
            free(kernel_mem);
            return -1;
        }

        /* Копируем со смещением относительно load_bias */
        src = buffer + phdr[i].p_offset;
        dst = (unsigned char *)kernel_mem + (phdr[i].p_vaddr - load_bias);
        filesz = phdr[i].p_filesz;
        memsz = phdr[i].p_memsz;

        /* Копируем содержимое файла */
        if (filesz > 0) {
            memcpy(dst, src, filesz);
        }

        /* BSS уже обнулен при memset выше, но если нужно явно: */
        if (memsz > filesz) {
            memset(dst + filesz, 0, memsz - filesz);
        }
    }

    /* 12. Возвращаем результаты */
    *kernel_base = kernel_mem;
    *entry_point = (void *)((uint64_t)ehdr->e_entry - load_bias + (uint64_t)kernel_mem);

    return 0;
}
