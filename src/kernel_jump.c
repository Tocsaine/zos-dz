/*
 * Функция 5: Передача управления ядру — установка указателя на точку входа
 * (обычно _start) и переход по этому адресу (jmp/call). После этого загрузчик не выполняется.
 */
#include "bootloader.h"
#include <stdio.h>
#include <stdlib.h>

/*
 * В реальном загрузчике здесь был бы ассемблерный переход на entry_point
 * с передачей boot_params (например, в RDI по соглашению x86-64).
 * В пользовательском прототипе под ОС мы не можем выполнить произвольный код
 * как ядро, поэтому симулируем «переход»: выводим сообщение и завершаем.
 */
__attribute__((noreturn)) void boot_jump_to_kernel(void *entry_point, boot_params_t *params)
{
    (void)params;
    printf("[Bootloader] Simulated jump to kernel entry_point=%p\n", entry_point);
    printf("[Bootloader] In a real bootloader, control would not return here.\n");
    exit(0);
}
