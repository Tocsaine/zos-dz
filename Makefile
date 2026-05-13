CC = gcc
CFLAGS = -Wall -Wextra -I include -std=c11
LDFLAGS =

SRC = src/main.c src/kernel_loader.c src/memory_placement.c src/env_preparation.c src/mode_switch.c src/kernel_jump.c
OBJ = $(SRC:.c=.o)
TARGET = bootloader_prototype

.PHONY: all clean run test_kernel

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(LDFLAGS) -o $@ $^

src/%.o: src/%.c
	$(CC) $(CFLAGS) -c -o $@ $<

# Минимальный ELF64 для проверки цепочки загрузки (без -I include)
gen_kernel_elf: tools/gen_kernel_elf.c
	$(CC) -Wall -Wextra -std=c11 -o $@ $<
	./gen_kernel_elf
	@echo "Created kernel.elf"

clean:
	rm -f $(OBJ) $(TARGET) gen_kernel_elf kernel.elf

run: $(TARGET)
	./$(TARGET) $(or $(KERNEL),kernel.elf)

test_kernel: gen_kernel_elf $(TARGET)
	./$(TARGET) kernel.elf
