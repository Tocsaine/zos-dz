# Прототип загрузчика ядра — сборка и запуск в Docker
FROM gcc:12-bookworm

WORKDIR /app

# Исходники и заголовки
COPY include/ include/
COPY src/ src/
COPY tools/ tools/
COPY Makefile .

# Сборка и создание тестового kernel.elf
RUN make all && make gen_kernel_elf

# По умолчанию запуск прототипа с kernel.elf
CMD ["./bootloader_prototype", "kernel.elf"]
