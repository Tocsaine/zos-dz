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

int boot_place_kernel_in_memory(void *elf_buffer, size_t elf_size,
                                void **kernel_base, void **entry_point)
{
    unsigned char *buffer;
    Elf64_Ehdr *ehdr;
    Elf64_Phdr *phdr;
    uint16_t i;
    void *min_base = (void *)-1;
    void *max_end = (void *)0;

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
        return -1;  /* Неверная сигнатура или не ELF64 */
    }

    /* 2. Проверка порядка байт (little-endian для x86-64) */
    if (ehdr->e_ident[EI_DATA] != ELFDATA2LSB) {
        return -1;  /* Ожидаем little-endian */
    }

    /* 3. Проверяем, что это исполняемый файл */
    if (ehdr->e_type != ET_EXEC) {
        return -1;  /* Только исполняемые файлы */
    }

    /* 4. Проверяем архитектуру */
    if (ehdr->e_machine != EM_X86_64) {
        return -1;  /* Только x86-64 */
    }

    /* 5. Проверяем корректность program headers */
    if (ehdr->e_phoff == 0 || ehdr->e_phnum == 0) {
        return -1;  /* Нет program headers */
    }

    if (ehdr->e_phentsize != sizeof(Elf64_Phdr)) {
        return -1;  /* Неверный размер program header */
    }

    /* 6. Проверяем, что таблица program headers помещается в buffer */
    if (ehdr->e_phoff + (size_t)ehdr->e_phnum * sizeof(Elf64_Phdr) > elf_size) {
        return -1;
    }

    /* Получаем указатель на таблицу program headers */
    phdr = (Elf64_Phdr *)(buffer + ehdr->e_phoff);

    /* 7. Обрабатываем каждый PT_LOAD сегмент */
    for (i = 0; i < ehdr->e_phnum; i++) {
        unsigned char *src;
        unsigned char *dst;
        size_t filesz, memsz;
        uint64_t vaddr, paddr, align;

        /* Пропускаем не PT_LOAD сегменты */
        if (phdr[i].p_type != PT_LOAD) {
            continue;
        }

        vaddr = phdr[i].p_vaddr;
        paddr = phdr[i].p_paddr;
        filesz = phdr[i].p_filesz;
        memsz = phdr[i].p_memsz;
        align = phdr[i].p_align;

        /* 8. Проверяем корректность смещений и размеров */
        if (phdr[i].p_offset + filesz > elf_size) {
            return -1;  /* Смещение выходит за пределы файла */
        }

        /* 9. Проверяем выравнивание (опционально, но рекомендуется) */
        if (align > 0 && (vaddr % align) != 0) {
            /* В реальном загрузчике здесь нужно выравнивать адрес */
            /* Для прототипа просто предупреждаем (можно вернуть ошибку) */
        }

        /* 10. Копируем данные из файла в память по виртуальному адресу */
        src = buffer + phdr[i].p_offset;
        dst = (unsigned char *)vaddr;

        /* Копируем содержимое файла (text и data сегменты) */
        if (filesz > 0) {
            memcpy(dst, src, filesz);
        }

        /* 11. Обнуляем BSS (разница между memsz и filesz) */
        if (memsz > filesz) {
            memset(dst + filesz, 0, memsz - filesz);
        }

        /* 12. Обновляем минимальный и максимальный адреса */
        if ((void *)vaddr < min_base) {
            min_base = (void *)vaddr;
        }
        if ((void *)(vaddr + memsz) > max_end) {
            max_end = (void *)(vaddr + memsz);
        }
    }

    /* 13. Проверяем, что нашли хотя бы один PT_LOAD сегмент */
    if (min_base == (void *)-1) {
        return -1;  /* Нет загружаемых сегментов */
    }

    /* 14. Возвращаем результаты */
    *kernel_base = min_base;
    *entry_point = (void *)ehdr->e_entry;

    return 0;
}
