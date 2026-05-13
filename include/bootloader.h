#ifndef BOOTLOADER_H
#define BOOTLOADER_H

#include <stdint.h>
#include <stddef.h>

/* Общие типы для загрузчика */
typedef struct {
    void *base;
    size_t size;
    uint32_t type;
} memory_region_t;

typedef struct {
    memory_region_t *regions;
    size_t count;
} memory_map_t;

typedef struct {
    void *entry_point;      /* Точка входа ядра (_start) */
    void *kernel_base;      /* Базовый адрес загруженного ядра */
    size_t kernel_size;     /* Размер образа в памяти */
    memory_map_t *mem_map;   /* Карта памяти */
    const char *cmdline;     /* Параметры командной строки */
    void *initrd_base;       /* Адрес initramfs */
    size_t initrd_size;     /* Размер initramfs */
} boot_params_t;

/* Функция 1: Чтение образа ядра (ELF) в память */
int boot_read_kernel_image(const char *source, void **out_buffer, size_t *out_size);

/* Функция 2: Размещение сегментов ядра в RAM по ELF */
int boot_place_kernel_in_memory(void *elf_buffer, size_t elf_size,
                                void **kernel_base, void **entry_point);

/* Функция 3: Подготовка окружения (GDT/IDT, таблицы страниц, параметры) */
int boot_prepare_environment(boot_params_t *params);

/* Функция 4: Переход в защищённый/длинный режим (64-bit) */
int boot_switch_to_long_mode(void);

/* Функция 5: Передача управления ядру */
__attribute__((noreturn)) void boot_jump_to_kernel(void *entry_point, boot_params_t *params);

#endif /* BOOTLOADER_H */
