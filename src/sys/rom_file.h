#ifndef SYS_ROM_FILE_H
#define SYS_ROM_FILE_H

#include "common.h"
#include "files/enums.h"

#define LOAD_FILE_MAX       FILE_END
#define LOAD_VRAM_START(id) g_rom_file_vram_table[(unsigned int)(((id) - 1) * 2) + 0]
#define LOAD_VRAM_END(id)   g_rom_file_vram_table[(unsigned int)(((id) - 1) * 2) + 1]
#define LOAD_ROM_START(id)  (g_rom_file_rom_table.offsets[(id) - 1] & LOAD_ROM_MASK)
#define LOAD_ROM_END(id)    (g_rom_file_rom_table.offsets[(id) - 1 + 1] & LOAD_ROM_MASK)
#define LOAD_ROM_COMPRESSED 0x80000000
#define LOAD_ROM_MASK       0x7FFFFFFF

typedef struct LoadRomTable {
    /* 0x0000 */ char name[16];
    /* 0x0010 */ unsigned int offsets[LOAD_FILE_MAX];
} LoadRomTable;  // size = 0x1490

int rom_file_load(unsigned int id, void *addr);
int rom_file_get_start(unsigned short id);
int rom_file_get_end(unsigned short id);
int rom_file_get_vram_size(unsigned int id);
int rom_file_get_tlb_flag(unsigned int id);
unsigned char rom_file_get_segment(unsigned int id);
int rom_file_map_tlb(unsigned int id, int addr);
void rom_file_unmap_all(void);

extern unsigned short g_rom_file_segments[];

#endif  // SYS_ROM_FILE_H
