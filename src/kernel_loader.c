/*
 * Функция 1: Чтение образа ядра (ELF) с диска, флешки или сети в оперативную память.
 * Реализация — по заданию TASK_01 (tasks/TASK_01_read_kernel_image.md).
 * Вариант 1: чтение с диска/флешки (в прототипе — из файла).
 */
#include "bootloader.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Сигнатура ELF: 0x7F 'E' 'L' 'F' */
#define ELF_MAGIC_0 0x7F
#define ELF_MAGIC_1 'E'
#define ELF_MAGIC_2 'L'
#define ELF_MAGIC_3 'F'

int boot_read_kernel_image(const char *source, void **out_buffer, size_t *out_size)
{
    FILE *f = NULL;
    long file_size;
    void *buffer = NULL;
    size_t bytes_read;
    unsigned char elf_header[4];

    /* Проверка входных параметров */
    if (!source || !out_buffer || !out_size) {
        return -1;
    }

    /* Инициализируем выходные параметры */
    *out_buffer = NULL;
    *out_size = 0;

    /* Открываем файл в бинарном режиме */
    f = fopen(source, "rb");
    if (!f) {
        return -1;
    }

    /* Определяем размер файла */
    if (fseek(f, 0, SEEK_END) != 0) {
        fclose(f);
        return -1;
    }

    file_size = ftell(f);
    if (file_size <= 0) {
        fclose(f);
        return -1;
    }

    if (fseek(f, 0, SEEK_SET) != 0) {
        fclose(f);
        return -1;
    }

    /* Проверка сигнатуры ELF (первые 4 байта) */
    bytes_read = fread(elf_header, 1, 4, f);
    if (bytes_read != 4) {
        fclose(f);
        return -1;
    }

    if (elf_header[0] != ELF_MAGIC_0 ||
        elf_header[1] != ELF_MAGIC_1 ||
        elf_header[2] != ELF_MAGIC_2 ||
        elf_header[3] != ELF_MAGIC_3) {
        /* Файл не является ELF */
        fclose(f);
        return -2;  /* Отдельный код ошибки для не-ELF файла */
    }

    /* Возвращаемся в начало файла */
    if (fseek(f, 0, SEEK_SET) != 0) {
        fclose(f);
        return -1;
    }

    /* Выделяем буфер под весь образ */
    buffer = malloc((size_t)file_size);
    if (!buffer) {
        fclose(f);
        return -1;
    }

    /* Читаем файл в буфер */
    bytes_read = fread(buffer, 1, (size_t)file_size, f);
    fclose(f);

    if (bytes_read != (size_t)file_size) {
        /* Ошибка чтения */
        free(buffer);
        return -1;
    }

    /* Успешно: записываем результаты */
    *out_buffer = buffer;
    *out_size = (size_t)file_size;

    return 0;
}
