/*
 * Author: Makoto Yamaguchi
 */

#include "sys/wave_uty.h"
#include "memory_map.h"
#include "sys/amem.h"
#include "sys/main.h"
#include "sys/pic.h"
#include "sys/rom_file.h"
#include "sys/sys.h"
#include "files/enums.h"

// clang-format off

#define TEXTURE(name) extern unsigned char name[];
#include "tex/textures.h"

#define TEXTURE_BUFFER(buffer, texture) extern unsigned char buffer[];
#include "gfx/textures.h"

// <<<<< data >>>>>
unsigned short g_wave_uty_tex_files[] = {
#define PIC_TEXTURES(name, id) TEX_START_##name, id,
#include "tex/textures.h"
    0x0000, 0x0000,
};

unsigned int g_wave_uty_tex_offsets[] = {
#define TEXTURE(name) (unsigned int)name,
#include "tex/textures.h"
    0x00000000,
};

unsigned int g_wave_uty_no_textures = 0;

// Textures of each file, stored as pairs of a TextureId and its buffer and terminated by 0
#define WAVE_TEXTURES(name) unsigned int g_wave_uty_##name##_textures[] = {
#define TEXTURE_BUFFER(buffer, texture) TEX_##texture, (unsigned int)buffer,
#define WAVE_TEXTURES_END(name) 0x00000000, };
#include "gfx/textures.h"

void *g_wave_uty_textures[LOAD_FILE_MAX - 1] = {
#define TEX_WAVE(name, id) g_wave_uty_##name##_textures,
#define TEX_BSS_WAVE(name, id) g_wave_uty_##name##_textures,
#define ANY_FILE(name, id) &g_wave_uty_no_textures,
#include "files.h"
};

// <<<<< bss >>>>>
LoadedFile           WaveMem[WAVE_DECODE_MAX];

// clang-format on

void wave_uty_init(void)
{
    int i;

    // clang-format off
    for (i = 0; i < WAVE_DECODE_MAX; i++) { WaveMem[i].data = WaveMem[i].file_id = 0; }
    // clang-format on

    WaveMem[0].data = (int)&g_wave_uty_buf;
    WaveMem[0].file_id = 0;
}

void wave_uty_clear_from(unsigned short i)
{
    // clang-format off
    if (i < WAVE_DECODE_MAX) { WaveMem[i++].file_id = 0; }
    // clang-format on

    while (i++ < WAVE_DECODE_MAX) {
        WaveMem[i].data = WaveMem[i].file_id = 0;
    }
}

void wave_uty_clear_file(unsigned short file_id)
{
    int found;
    int i;

    for (i = 0; i < WAVE_DECODE_MAX && file_id != WaveMem[i].file_id; i++) {
    }

    // clang-format off
    if (i < WAVE_DECODE_MAX) { WaveMem[i].file_id = 0; }
    // clang-format on

    for (; i++ < WAVE_DECODE_MAX;) {
        WaveMem[i].data = WaveMem[i].file_id = 0;
        i++;
    }
}

int wave_uty_load_list(unsigned short *file_ids)
{
    int end;

    PRINTF(("* ------------ %p --------------- * \n", file_ids));

    while (*file_ids != 0) {
        end = wave_uty_load(*file_ids++);
    }

    return end;
}

int wave_uty_load(unsigned short file_id)
{
    int end;
    int address;
    LoadedFile *file;

    file = WaveMem;

    while (file->file_id != 0) {
        if (file_id == file->file_id) {
            file++;
            return file->data;
        }

        file++;

        if (file >= &WaveMem[WAVE_DECODE_MAX]) {
            PRINTF(("wave_uty.c in WaveMem[WAVE_DECODE_MAX] over!\n"));
            return 0;
        }
    }

    address = file->data;
    file->file_id = file_id;

    if (rom_file_get_tlb_flag(file->file_id) != 0) {
        PRINTF(("DEBUG TLB *"));
        address = (address + 0xFFF) & ~0xFFF;
        file->data = address | LOADED_FILE_TLB;
    }

    PRINTF(("DEBUG WAVE READ NO [%08x]%08x\n", file->file_id, address));
    end = rom_file_load(file->file_id, (void *)address);
    end = (end + 0x3F) & ~0x3F;

    wave_uty_load_textures(file->file_id, address);
    PRINTF(("DEBUG2 WAVE READ END %08x\n", end));

    PRINTF(("[%x] SegDecode_buffer over error!!", file_id));

    file++;
    file->file_id = 0;
    file->data = end;

    return end;
}

void wave_uty_redecode(unsigned short index)
{
    LoadedFile *file;
    int address;

    file = &WaveMem[index];
    address = file->data & ~LOADED_FILE_TLB;
    PRINTF(("REDECODE %d,%08x \n", file->file_id, address));
    rom_file_load(file->file_id, (void *)address);
    wave_uty_load_textures(file->file_id, address);
}

int wave_uty_load_step(unsigned short *file_ids)
{
    return wave_uty_load_step_by(file_ids, 4);
}

int wave_uty_load_step_by(unsigned short *ids, unsigned char steps)
{
    static LoadedFile *step_file = WaveMem;
    static unsigned short *step_list = 0;
    static unsigned char *step_buf = 0;
    static short step_saved_disable = 0;
    static unsigned int step_end;
    static unsigned int step_addr;
    static unsigned int step_result;
    static unsigned short *step_next;
    static unsigned short step_file_id;
    static FileTex *step_resource;
    static unsigned int step_offset;
    int i;

    if (step_list != ids) {
        g_sys_real.file_load_state = 0;
        step_saved_disable = g_sys_real.disable_graphics_tasks;
    }

    switch (g_sys_real.file_load_state) {
        case 0:
            step_list = ids;
            step_file_id = *ids;
            PRINTF(("DEBUG WAVE SUB IN [%d]\n", step_file_id));
            PRINTF(("DEBUG STAGE NO [%d] ============************\n", g_sys->stage_no));

            // clang-format off
            step_next = ids + 1; if (step_file_id == 0) {
                break;
            }
            // clang-format on
            g_sys_real.file_load_state++;
            step_file = WaveMem;

        case 1:
            while (step_file->file_id) {
                if (step_file_id == step_file->file_id) {
                    step_file++;
                    step_result = step_file->data;
                    g_sys_real.file_load_state = 3;
                    return 0;
                }

                step_file++;
                if (step_file >= &WaveMem[WAVE_DECODE_MAX]) {
                    PRINTF(("wave_uty.c in WaveMem[WAVE_DECODE_MAX] over!\n"));
                    return -1;
                }
            }

            step_file->file_id = step_file_id;
            step_addr = step_file->data;

            if (rom_file_get_tlb_flag(step_file->file_id)) {
                PRINTF(("DEBUG TLB *"));
                step_addr = (step_addr + 0xFFF) & ~0xFFF;
                step_file->data = step_addr | LOADED_FILE_TLB;
            }

            PRINTF(("DEBUG WAVE READ NO [%08x]%08x\n", step_file->file_id, step_addr));
            step_end = rom_file_load(step_file->file_id, (void *)step_addr) + 0x3F;
            step_end &= ~0x3F;
            step_result = step_end;
            step_resource = (FileTex *)g_wave_uty_textures[step_file->file_id - 1];

            i = 0;
            while (step_file->file_id >= g_rom_file_segments[i]) {
                i += 2;

                if (g_rom_file_segments[i] == 0) {
                    PRINTF(("[%x] Wave No over setting error!!", step_file->file_id));
                    return -1;
                }
            }

            step_offset = step_addr - (g_rom_file_segments[i + 1] << 24);
            PRINTF(("DEBUG2 WAVE READ END %08x\n", step_end));

            PRINTF(("[%x] SegDecode_buffer over error!!", step_file->file_id));
            g_sys_real.file_load_state++;
            break;

        case 2:
            while (steps--) {
                if (step_resource->file_id != 0) {
                    if (wave_uty_get_file_size(step_resource->file_id, NULL) <= 0x2000) {
                        if (step_buf == NULL || step_buf < g_amem_heap) {
                            step_buf = amem_alloc(g_sys->memory_blocks, 0x2000);
                        }

                        wave_uty_load_tex(
                            step_resource->file_id, step_buf,
                            (unsigned char *)(step_resource->dest_addr + step_offset));
                        step_resource++;
                        continue;
                    }

                    if (step_buf != NULL && step_buf >= g_amem_heap) {
                        amem_free(g_sys->memory_blocks, step_buf);
                    }

                    g_sys->disable_graphics_tasks = 1;
                    step_buf = (unsigned char *)g_frame_bufs[g_sys->cur_frame_buf];
                    steps = 0;
                    wave_uty_load_tex(step_resource->file_id, step_buf,
                                      (unsigned char *)(step_resource->dest_addr + step_offset));
                    g_sys->disable_graphics_tasks = step_saved_disable;
                    step_resource++;
                } else {
                    if (step_buf != NULL && step_buf >= g_amem_heap) {
                        amem_free(g_sys->memory_blocks, step_buf);
                        step_buf = NULL;
                    }

                    g_sys_real.file_load_state++;
                    step_file++;
                    step_file->file_id = 0;
                    step_file->data = step_end;
                    PRINTF_DEAD(("DEBUG WAVE SUB OUT [%d]\n", step_file_id));
                    break;
                }
            }
            break;

        case 3:
            g_sys_real.file_load_state = 0;
            step_file_id = *step_next++;
            if (step_file_id == 0) {
                break;
            }

            g_sys_real.file_load_state++;
            break;
    }

    return g_sys_real.file_load_state ? 0 : step_result;
}

int wave_uty_get_addr(unsigned int file_id)
{
    LoadedFile *entry = (LoadedFile *)&WaveMem;

    if (file_id == 0) {
        return 0;
    }

    while (entry->file_id != 0) {
        if (entry->file_id == file_id) {
            return entry->data;
        }

        entry++;
    }

    return -1;
}

int wave_uty_set_solid_segments(ObjSolid *solid)
{
    int result = 0;
    int i;

    for (i = 0; i < FILE_SEGMENT_COUNT; i++) {
        if (solid->SegWave[i].file_id == 0) {
            continue;
        }

        if (i + FILE_SEGMENT_FIRST == rom_file_get_segment(solid->SegWave[i].file_id)) {
            solid->SegWave[i].data =
                wave_uty_get_addr(solid->SegWave[i].file_id) & ~LOADED_FILE_TLB;
        } else {
            PRINTF(("Error sld=%p, sld->SegWave[%d] に Wave No 0x%x を代入しています。\n", solid, i,
                    solid->SegWave[i].file_id));
            PRINTF(("Wave No 0x%x は SEGMENT_NO 0x%x です。\n", solid->SegWave[i].file_id,
                    rom_file_get_segment(solid->SegWave[i].file_id)));

            PRINTF(("sld->SegWave[%d] には SEGMENT_NO 0x%x の Wave No をいれて下さい。\n", i,
                    i + FILE_SEGMENT_FIRST));
            result = -1;
        }
    }

    return result;
}

int wave_uty_load_textures(unsigned int id, unsigned int addr)
{
    int i;
    unsigned char *buf;
    FileTex *res;
    unsigned int offset;
    short saved;

    i = 0;
    buf = NULL;
    saved = g_sys_real.disable_graphics_tasks;
    res = (FileTex *)g_wave_uty_textures[id - 1];

    while (id >= g_rom_file_segments[i]) {
        i += 2;

        if (g_rom_file_segments[i] == 0) {
            PRINTF(("[%x] Wave No over setting error!!", id));
            return 0;
        }
    }

    offset = addr - (g_rom_file_segments[i + 1] << 24);

    while (res->file_id != 0) {
        if (wave_uty_get_file_size(res->file_id, NULL) <= 0x2000) {
            if (buf == NULL || buf < g_amem_heap) {
                buf = amem_alloc(g_sys->memory_blocks, 0x2000);
            }

            wave_uty_load_tex(res->file_id, buf, (unsigned char *)(res->dest_addr + offset));
            res++;
            continue;
        }

        if (buf != NULL && buf >= g_amem_heap) {
            amem_free(g_sys->memory_blocks, buf);
        }

        g_sys->disable_graphics_tasks = 1;
        buf = (unsigned char *)g_frame_bufs[g_sys->cur_frame_buf];
        wave_uty_load_tex(res->file_id, buf, (unsigned char *)(res->dest_addr + offset));
        g_sys->disable_graphics_tasks = saved;
        res++;
    }

    if (buf != NULL && buf >= g_amem_heap) {
        amem_free(g_sys->memory_blocks, buf);
    }

    return 1;
}

// Defined here to match the order of .rodata
char *g_wave_uty_pic_type_names[3] = {
    "RGBA",
    "CI",
    "IA",
};

unsigned char *wave_uty_load_tex(unsigned int id, unsigned char *src, unsigned char *dst)
{
    unsigned char *end;
    Pic pic;
    unsigned char *buf;
    int i;

    buf = dst;
    end = wave_uty_read_file(id, src);

    if (src[0] == 'P' && src[1] == 'I' && src[2] == 'C') {
        pic_open(src, &pic);
        PRINTF(("\tDEBUG TEXTURE\t[%x]%x, ", id, src));
        PRINTF(("%s%d, %dx%d\n", g_wave_uty_pic_type_names[pic.type], pic.bits, pic.width,
                pic.height));
        picDecode(src, dst, &pic);
        dst += pic.size;
    } else {
        PRINTF(("NON PIC\n"));

        for (i = 0; i < (unsigned int)(end - src); i++) {
            *dst++ = src[i];
        }
    }

    osWritebackDCache(buf, dst - buf);
    return dst;
}

unsigned char *wave_uty_read_file(unsigned int id, unsigned char *data)
{
    int rom;
    unsigned int size;
    unsigned char busy;
    unsigned char *end;
    unsigned short i;

    if (id >= TEX_END) {
        PRINTF(("can't Read romUnpress NO [%04x] over _ENDPTXSegmentRomNo\n", id));
        return data;
    }

    if (id >= 0x8000) {
        size = wave_uty_get_file_size(id, &rom);
        end = data + size;

        if (size != 0) {
            PRINTF(("DEBUG ROMCOPY %04x[%p,%p,%p]\n", id, rom, data, end));
            busy = g_rom_busy;
            g_rom_busy = 1;
            main_read_rom(rom, data, size);
            g_rom_busy = busy;

            if (id == TEX_C4_shop32_01_Htex) {
                for (i = 0; i < size; i++) {
                    if (i % 16 == 0) {
                        PRINTF(("\nDEBUG [%03x] ", i));
                    }

                    PRINTF(("%02x ", data[i]));
                }

                PRINTF(("\n\n"));
            }
        }

        return end;
    }

    return (unsigned char *)rom_file_load(id, data);
}

unsigned int wave_uty_get_file_size(unsigned int id, int *rom)
{
    unsigned int start;
    unsigned int size;
    unsigned int file_start;
    int i;
    unsigned int *item;
    unsigned int file_end;

    if (id >= TEX_END) {
        PRINTF(("can't Read romUnpress NO [%04x] over _ENDPTXSegmentRomNo\n", id));
        if (rom != NULL) {
            *rom = 0;
        }
        return 0;
    }

    if (id >= 0x8000) {
        for (i = 0; g_wave_uty_tex_files[i] != 0 && id >= g_wave_uty_tex_files[i]; i += 2) {
        }
        i -= 2;
        file_start = rom_file_get_start(g_wave_uty_tex_files[i + 1]);
        file_end = rom_file_get_end(g_wave_uty_tex_files[i + 1]);
        item = &g_wave_uty_tex_offsets[id - 0x8000];
        start = (item[0] & 0xFFFFFF) + file_start;

        if (item[1] != 0
            && (g_wave_uty_tex_files[i + 2] == 0 || id + 1 < g_wave_uty_tex_files[i + 2])) {
            size = item[1] - item[0];
        } else {
            size = file_end - start;
        }

        if (rom != NULL) {
            *rom = start;
        }

        return size;
    }

    if (rom != NULL) {
        *rom = rom_file_get_start(id);
    }

    file_end = rom_file_get_end(id);
    return file_end - rom_file_get_start(id);
}

void wave_uty_map_task_file(Task *task)
{
    int data = task->file.data;

    rom_file_map_tlb(task->file.file_id, data);
}

int GetAddress(int address, unsigned int file_id)
{
    int data;

    if (address > 0) {
        data = wave_uty_get_addr(file_id);

        if (data == -1) {
            PRINTF(("GetAddress: undecoded wave %d", file_id));
            *(int *)-1 = 0;
        }

        data = data & ~LOADED_FILE_TLB;

        return (address - (rom_file_get_segment(file_id) << 24)) + data;
    }

    return address;
}
