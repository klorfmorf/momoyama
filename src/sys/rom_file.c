/*
 * Author: Makoto Yamaguchi (possible)
 */

#include "sys/rom_file.h"
#include "segments.h"
#include "sys/decode.h"
#include "sys/main.h"
#include "sys/sys.h"
#include "sys/wave_uty.h"

// clang-format off

// <<<<< data >>>>>
unsigned short g_rom_file_segments[] = {
#define SEGMENT_END(number) SEGMENT_END_ID(__LINE__), number,
#include "files.h"
    0, 0x00,
};

int g_rom_file_vram_table[(LOAD_FILE_MAX - 1) * 2] = {
#define ANY_FILE(name, id) FILE_RAM_START(name), FILE_RAM_END(name),
#include "files.h"
};

int g_rom_file_unused = 0;

LoadRomTable g_rom_file_rom_table = {
    "Nisitenma-Ichigo",
    {
#define ANY_FILE(name, id) FILE_ROM_START(name),
#include "files.h"
        FILE_ROM_START(ENDSIZE),
    },
};

// clang-format on

int rom_file_load(unsigned int id, void *addr)
{
    char busy;
    int rom;
    unsigned int size;
    char *p;
    int end;

    p = (char *)addr;

    if (id >= LOAD_FILE_MAX) {
        PRINTF(("can't Read romUnpress NO [%d] over _ENDSIZESegmentRomNo\n", id));
        return 0;
    }

    if (id != 0) {
        rom = LOAD_ROM_START(id);
        size = LOAD_ROM_END(id) - rom;
        end = LOAD_VRAM_END(id) - LOAD_VRAM_START(id) + (int)addr;

        busy = g_rom_busy;
        g_rom_busy = 1;

        if (size != 0) {
            if (!(g_rom_file_rom_table.offsets[id - 1] & LOAD_ROM_COMPRESSED)) {
                main_read_rom(g_rom_file_rom_table.offsets[id - 1], addr, (size + 1) & ~1);
                p = (char *)addr + ((size + 1) & ~1);
            } else {
                p = (char *)decode(rom, addr, LOAD_ROM_END(id) - rom);
            }
        }

        g_rom_busy = busy;

        while ((unsigned int)p < (unsigned int)end) {
            *p++ = 0;
        }

        osWritebackDCache(addr, end - (int)addr);

        return end;
    }

    return 0;
}

// clang-format off
int rom_file_get_start(unsigned short id) { return g_rom_file_rom_table.offsets[id - 1] & LOAD_ROM_MASK; }

int rom_file_get_end(unsigned short id) { return g_rom_file_rom_table.offsets[id] & LOAD_ROM_MASK & LOAD_ROM_MASK; }

// clang-format on

int rom_file_get_vram_size(unsigned int id)
{
    if (id != 0) {
        return LOAD_VRAM_END(id) - LOAD_VRAM_START(id);
    }

    return 0;
}

int rom_file_get_tlb_flag(unsigned int id)
{
    if (rom_file_get_segment(id) == 0x11) {
        return LOADED_FILE_TLB;
    }

    if (id != 0) {
        return LOAD_VRAM_START(id) & LOADED_FILE_TLB;
    }

    return 0;
}

unsigned char rom_file_get_segment(unsigned int id)
{
    int i = 0;

    if (id == 0) {
        return 0;
    }

    for (; g_rom_file_segments[i] != 0; i += 2) {
        if (id < g_rom_file_segments[i]) {
            return g_rom_file_segments[i + 1];
        }
    }

    return 0xFF;
}

int rom_file_map_tlb(unsigned int id, int addr)
{
    int vaddr;
    int page_count;
    int offset;
    int page_idx;

    offset = 0;
    page_idx = 0;
    addr &= 0x3FFFFFFF;

    if (rom_file_get_tlb_flag(id) != 0) {
        if (id != 0) {
            vaddr = LOAD_VRAM_START(id);
            page_count = LOAD_VRAM_END(id) - vaddr;
            page_count = (unsigned int)page_count >> 13;
        } else {
            page_count = 31;
            vaddr = 0x07000000;
        }

        while (page_idx <= page_count) {
            if ((unsigned int)(addr + offset) != g_sys->tlb_physical_addresses[page_idx]) {
                g_sys->tlb_physical_addresses[page_idx] = addr + offset;
                osMapTLB(page_idx, OS_PM_4K, (void *)(vaddr + offset),
                         g_sys->tlb_physical_addresses[page_idx],
                         g_sys->tlb_physical_addresses[page_idx] + 0x1000, -1);
            }

            offset += 0x2000;
            page_idx++;
        }
    }

    return 0;
}

void rom_file_unmap_all(void)
{
    unsigned int i = 31;

    do {
        g_sys->tlb_physical_addresses[i] = 0;
    } while (i-- >= 1);

    osUnmapTLBAll();
}
