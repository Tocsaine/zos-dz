#ifndef ELF_H
#define ELF_H

#include <stdint.h>

#define EI_MAG0    0
#define EI_MAG1    1
#define EI_MAG2    2
#define EI_MAG3    3
#define EI_CLASS   4
#define EI_DATA    5
#define EI_NIDENT  16

#define ELFMAG0    0x7f
#define ELFMAG1    'E'
#define ELFMAG2    'L'
#define ELFMAG3    'F'
#define ELFCLASS64 2
#define ELFDATA2LSB 1

#define ET_EXEC    2
#define EM_X86_64  62
#define EV_CURRENT 1

#define PT_LOAD    1

#pragma pack(push, 1)

typedef struct {
    unsigned char e_ident[EI_NIDENT];
    uint16_t      e_type;
    uint16_t      e_machine;
    uint32_t      e_version;
    uint64_t      e_entry;
    uint64_t      e_phoff;
    uint64_t      e_shoff;
    uint32_t      e_flags;
    uint16_t      e_ehsize;
    uint16_t      e_phentsize;
    uint16_t      e_phnum;
    uint16_t      e_shentsize;
    uint16_t      e_shnum;
    uint16_t      e_shstrndx;
} Elf64_Ehdr;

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

static inline int is_elf64(const unsigned char *e_ident)
{
    return e_ident[EI_MAG0] == ELFMAG0 &&
           e_ident[EI_MAG1] == ELFMAG1 &&
           e_ident[EI_MAG2] == ELFMAG2 &&
           e_ident[EI_MAG3] == ELFMAG3 &&
           e_ident[EI_CLASS] == ELFCLASS64 &&
           e_ident[EI_DATA] == ELFDATA2LSB;
}

#endif 
