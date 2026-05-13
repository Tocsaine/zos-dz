/*
 * Генератор минимального ELF64-файла для проверки цепочки загрузчика.
 * Создаёт kernel.elf в текущем каталоге.
 */
#include <stdio.h>
#include <stdint.h>
#include <string.h>

/* ELF64 header (см. ELF specification) */
#define EI_MAG0 0
#define EI_MAG1 1
#define EI_MAG2 2
#define EI_MAG3 3
#define EI_CLASS 4
#define EI_DATA 5
#define ELFCLASS64 2
#define ELFDATA2LSB 1
#define ET_EXEC 2
#define EM_X86_64 62
#define EV_CURRENT 1
#define EI_NIDENT 16

#pragma pack(push, 1)
typedef struct {
    unsigned char e_ident[EI_NIDENT];
    uint16_t e_type;
    uint16_t e_machine;
    uint32_t e_version;
    uint64_t e_entry;
    uint64_t e_phoff;
    uint64_t e_shoff;
    uint32_t e_flags;
    uint16_t e_ehsize;
    uint16_t e_phentsize;
    uint16_t e_phnum;
    uint16_t e_shentsize;
    uint16_t e_shnum;
    uint16_t e_shstrndx;
} Elf64_Ehdr;

#define PT_LOAD 1
#define PF_R 4
#define PF_X 1

typedef struct {
    uint32_t p_type;
    uint32_t p_flags;
    uint64_t p_offset;
    uint64_t p_vaddr;
    uint64_t p_paddr;
    uint64_t p_filesz;
    uint64_t p_memsz;
    uint64_t p_align;
} Elf64_Phdr;
#pragma pack(pop)

int main(void)
{
    Elf64_Ehdr ehdr;
    Elf64_Phdr phdr;
    FILE *f;
    unsigned char payload[64]; /* минимальный «код» */

    memset(&ehdr, 0, sizeof(ehdr));
    ehdr.e_ident[EI_MAG0] = 0x7f;
    ehdr.e_ident[EI_MAG1] = 'E';
    ehdr.e_ident[EI_MAG2] = 'L';
    ehdr.e_ident[EI_MAG3] = 'F';
    ehdr.e_ident[EI_CLASS] = ELFCLASS64;
    ehdr.e_ident[EI_DATA] = ELFDATA2LSB;
    ehdr.e_type = ET_EXEC;
    ehdr.e_machine = EM_X86_64;
    ehdr.e_version = EV_CURRENT;
    ehdr.e_entry = 0x400000;  /* виртуальный адрес входа */
    ehdr.e_phoff = sizeof(Elf64_Ehdr);
    ehdr.e_ehsize = sizeof(Elf64_Ehdr);
    ehdr.e_phentsize = sizeof(Elf64_Phdr);
    ehdr.e_phnum = 1;

    memset(&phdr, 0, sizeof(phdr));
    phdr.p_type = PT_LOAD;
    phdr.p_flags = PF_R | PF_X;
    phdr.p_offset = sizeof(Elf64_Ehdr) + sizeof(Elf64_Phdr);
    phdr.p_vaddr = 0x400000;
    phdr.p_paddr = 0x400000;
    phdr.p_filesz = sizeof(payload);
    phdr.p_memsz = sizeof(payload);
    phdr.p_align = 0x1000;

    memset(payload, 0x90, sizeof(payload)); /* NOPs */

    f = fopen("kernel.elf", "wb");
    if (!f) {
        fprintf(stderr, "Cannot create kernel.elf\n");
        return 1;
    }
    fwrite(&ehdr, 1, sizeof(ehdr), f);
    fwrite(&phdr, 1, sizeof(phdr), f);
    fwrite(payload, 1, sizeof(payload), f);
    fclose(f);
    printf("Written kernel.elf (%zu bytes)\n", sizeof(ehdr) + sizeof(phdr) + sizeof(payload));
    return 0;
}
