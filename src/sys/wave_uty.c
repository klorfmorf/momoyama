/*
 * Author: Makoto Yamaguchi
 */

#include "sys/wave_uty.h"
#include "memory_map.h"
#include "sys/amem.h"
#include "sys/main.h"
#include "sys/pic.h"
#include "sys/rom_wave.h"
#include "sys/sys.h"
#include "waves/enums.h"

// clang-format off

#define TEXTURE(name) extern unsigned char name[];
#include "tex/textures.h"

#define TEXTURE_BUFFER(buffer, texture) extern unsigned char buffer[];
#include "gfx/textures.h"

// <<<<< data >>>>>
unsigned short g_wave_uty_tex_waves[] = {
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

// Textures of each wave, stored as pairs of a TextureId and its buffer and terminated by 0
#define WAVE_TEXTURES(name) unsigned int g_wave_uty_##name##_textures[] = {
#define TEXTURE_BUFFER(buffer, texture) TEX_##texture, (unsigned int)buffer,
#define WAVE_TEXTURES_END(name) 0x00000000, };
#include "gfx/textures.h"

void *g_wave_uty_textures[LOAD_WAVE_MAX - 1] = {
#define TEX_MODEL(name, id) g_wave_uty_##name##_textures,
#define TEX_BSS_MODEL(name, id) g_wave_uty_##name##_textures,
#define ANY_WAVE(name, id) &g_wave_uty_no_textures,
#include "waves.h"
};

// <<<<< bss >>>>>
Wave WaveMem[WAVE_DECODE_MAX];

// clang-format on

void wave_uty_init(void)
{
    int i;

    // clang-format off
    for (i = 0; i < WAVE_DECODE_MAX; i++) { WaveMem[i].data = WaveMem[i].wave_no = 0; }
    // clang-format on

    WaveMem[0].data = (int)&g_wave_uty_buf;
    WaveMem[0].wave_no = 0;
}

void wave_uty_clear_from(unsigned short i)
{
    // clang-format off
    if (i < WAVE_DECODE_MAX) { WaveMem[i++].wave_no = 0; }
    // clang-format on

    while (i++ < WAVE_DECODE_MAX) {
        WaveMem[i].data = WaveMem[i].wave_no = 0;
    }
}

void wave_uty_clear(unsigned short wave_no)
{
    int found;
    int i;

    for (i = 0; i < WAVE_DECODE_MAX && wave_no != WaveMem[i].wave_no; i++) {
    }

    // clang-format off
    if (i < WAVE_DECODE_MAX) { WaveMem[i].wave_no = 0; }
    // clang-format on

    for (; i++ < WAVE_DECODE_MAX;) {
        WaveMem[i].data = WaveMem[i].wave_no = 0;
        i++;
    }
}

int wave_uty_load_list(unsigned short *wave_nos)
{
    int end;

    PRINTF(("* ------------ %p --------------- * \n", wave_nos));

    while (*wave_nos != 0) {
        end = wave_uty_load(*wave_nos++);
    }

    return end;
}

int wave_uty_load(unsigned short wave_no)
{
    int end;
    int address;
    Wave *wave;

    wave = WaveMem;

    while (wave->wave_no != 0) {
        if (wave_no == wave->wave_no) {
            wave++;
            return wave->data;
        }

        wave++;

        if (wave >= &WaveMem[WAVE_DECODE_MAX]) {
            PRINTF(("wave_uty.c in WaveMem[WAVE_DECODE_MAX] over!\n"));
            return 0;
        }
    }

    address = wave->data;
    wave->wave_no = wave_no;

    if (rom_wave_get_tlb_flag(wave->wave_no) != 0) {
        PRINTF(("DEBUG TLB *"));
        address = (address + 0xFFF) & ~0xFFF;
        wave->data = address | LOADED_WAVE_TLB;
    }

    PRINTF(("DEBUG WAVE READ NO [%08x]%08x\n", wave->wave_no, address));
    end = rom_wave_load(wave->wave_no, (void *)address);
    end = (end + 0x3F) & ~0x3F;

    wave_uty_load_textures(wave->wave_no, address);
    PRINTF(("DEBUG2 WAVE READ END %08x\n", end));

    PRINTF(("[%x] SegDecode_buffer over error!!", wave_no));

    wave++;
    wave->wave_no = 0;
    wave->data = end;

    return end;
}

void wave_uty_redecode(unsigned short index)
{
    Wave *wave;
    int address;

    wave = &WaveMem[index];
    address = wave->data & ~LOADED_WAVE_TLB;
    PRINTF(("REDECODE %d,%08x \n", wave->wave_no, address));
    rom_wave_load(wave->wave_no, (void *)address);
    wave_uty_load_textures(wave->wave_no, address);
}

int wave_uty_load_step(unsigned short *wave_nos)
{
    return wave_uty_load_step_by(wave_nos, 4);
}

int wave_uty_load_step_by(unsigned short *ids, unsigned char steps)
{
    static Wave *step_wave = WaveMem;
    static unsigned short *step_list = 0;
    static unsigned char *step_buf = 0;
    static short step_saved_disable = 0;
    static unsigned int step_end;
    static unsigned int step_addr;
    static unsigned int step_result;
    static unsigned short *step_next;
    static unsigned short step_wave_no;
    static WaveTex *step_resource;
    static unsigned int step_offset;
    int i;

    if (step_list != ids) {
        g_sys_real.wave_load_state = 0;
        step_saved_disable = g_sys_real.disable_graphics_tasks;
    }

    switch (g_sys_real.wave_load_state) {
        case 0:
            step_list = ids;
            step_wave_no = *ids;
            PRINTF(("DEBUG WAVE SUB IN [%d]\n", step_wave_no));
            PRINTF(("DEBUG STAGE NO [%d] ============************\n", g_sys->stage_no));

            // clang-format off
            step_next = ids + 1; if (step_wave_no == 0) {
                break;
            }
            // clang-format on
            g_sys_real.wave_load_state++;
            step_wave = WaveMem;

        case 1:
            while (step_wave->wave_no) {
                if (step_wave_no == step_wave->wave_no) {
                    step_wave++;
                    step_result = step_wave->data;
                    g_sys_real.wave_load_state = 3;
                    return 0;
                }

                step_wave++;
                if (step_wave >= &WaveMem[WAVE_DECODE_MAX]) {
                    PRINTF(("wave_uty.c in WaveMem[WAVE_DECODE_MAX] over!\n"));
                    return -1;
                }
            }

            step_wave->wave_no = step_wave_no;
            step_addr = step_wave->data;

            if (rom_wave_get_tlb_flag(step_wave->wave_no)) {
                PRINTF(("DEBUG TLB *"));
                step_addr = (step_addr + 0xFFF) & ~0xFFF;
                step_wave->data = step_addr | LOADED_WAVE_TLB;
            }

            PRINTF(("DEBUG WAVE READ NO [%08x]%08x\n", step_wave->wave_no, step_addr));
            step_end = rom_wave_load(step_wave->wave_no, (void *)step_addr) + 0x3F;
            step_end &= ~0x3F;
            step_result = step_end;
            step_resource = (WaveTex *)g_wave_uty_textures[step_wave->wave_no - 1];

            i = 0;
            while (step_wave->wave_no >= g_rom_wave_segments[i]) {
                i += 2;

                if (g_rom_wave_segments[i] == 0) {
                    PRINTF(("[%x] Wave No over setting error!!", step_wave->wave_no));
                    return -1;
                }
            }

            step_offset = step_addr - (g_rom_wave_segments[i + 1] << 24);
            PRINTF(("DEBUG2 WAVE READ END %08x\n", step_end));

            PRINTF(("[%x] SegDecode_buffer over error!!", step_wave->wave_no));
            g_sys_real.wave_load_state++;
            break;

        case 2:
            while (steps--) {
                if (step_resource->wave_no != 0) {
                    if (wave_uty_get_size(step_resource->wave_no, NULL) <= 0x2000) {
                        if (step_buf == NULL || step_buf < g_amem_heap) {
                            step_buf = amem_alloc(g_sys->memory_blocks, 0x2000);
                        }

                        wave_uty_load_tex(
                            step_resource->wave_no, step_buf,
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
                    wave_uty_load_tex(step_resource->wave_no, step_buf,
                                      (unsigned char *)(step_resource->dest_addr + step_offset));
                    g_sys->disable_graphics_tasks = step_saved_disable;
                    step_resource++;
                } else {
                    if (step_buf != NULL && step_buf >= g_amem_heap) {
                        amem_free(g_sys->memory_blocks, step_buf);
                        step_buf = NULL;
                    }

                    g_sys_real.wave_load_state++;
                    step_wave++;
                    step_wave->wave_no = 0;
                    step_wave->data = step_end;
                    PRINTF_DEAD(("DEBUG WAVE SUB OUT [%d]\n", step_wave_no));
                    break;
                }
            }
            break;

        case 3:
            g_sys_real.wave_load_state = 0;
            step_wave_no = *step_next++;
            if (step_wave_no == 0) {
                break;
            }

            g_sys_real.wave_load_state++;
            break;
    }

    return g_sys_real.wave_load_state ? 0 : step_result;
}

int wave_uty_get_addr(unsigned int wave_no)
{
    Wave *entry = (Wave *)&WaveMem;

    if (wave_no == 0) {
        return 0;
    }

    while (entry->wave_no != 0) {
        if (entry->wave_no == wave_no) {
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

    for (i = 0; i < WAVE_SEGMENT_COUNT; i++) {
        if (solid->SegWave[i].wave_no == 0) {
            continue;
        }

        if (i + WAVE_SEGMENT_FIRST == rom_wave_get_segment(solid->SegWave[i].wave_no)) {
            solid->SegWave[i].data =
                wave_uty_get_addr(solid->SegWave[i].wave_no) & ~LOADED_WAVE_TLB;
        } else {
            PRINTF(("Error sld=%p, sld->SegWave[%d] に Wave No 0x%x を代入しています。\n", solid, i,
                    solid->SegWave[i].wave_no));
            PRINTF(("Wave No 0x%x は SEGMENT_NO 0x%x です。\n", solid->SegWave[i].wave_no,
                    rom_wave_get_segment(solid->SegWave[i].wave_no)));

            PRINTF(("sld->SegWave[%d] には SEGMENT_NO 0x%x の Wave No をいれて下さい。\n", i,
                    i + WAVE_SEGMENT_FIRST));
            result = -1;
        }
    }

    return result;
}

int wave_uty_load_textures(unsigned int id, unsigned int addr)
{
    int i;
    unsigned char *buf;
    WaveTex *res;
    unsigned int offset;
    short saved;

    i = 0;
    buf = NULL;
    saved = g_sys_real.disable_graphics_tasks;
    res = (WaveTex *)g_wave_uty_textures[id - 1];

    while (id >= g_rom_wave_segments[i]) {
        i += 2;

        if (g_rom_wave_segments[i] == 0) {
            PRINTF(("[%x] Wave No over setting error!!", id));
            return 0;
        }
    }

    offset = addr - (g_rom_wave_segments[i + 1] << 24);

    while (res->wave_no != 0) {
        if (wave_uty_get_size(res->wave_no, NULL) <= 0x2000) {
            if (buf == NULL || buf < g_amem_heap) {
                buf = amem_alloc(g_sys->memory_blocks, 0x2000);
            }

            wave_uty_load_tex(res->wave_no, buf, (unsigned char *)(res->dest_addr + offset));
            res++;
            continue;
        }

        if (buf != NULL && buf >= g_amem_heap) {
            amem_free(g_sys->memory_blocks, buf);
        }

        g_sys->disable_graphics_tasks = 1;
        buf = (unsigned char *)g_frame_bufs[g_sys->cur_frame_buf];
        wave_uty_load_tex(res->wave_no, buf, (unsigned char *)(res->dest_addr + offset));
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
    end = wave_uty_read(id, src);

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

unsigned char *wave_uty_read(unsigned int id, unsigned char *data)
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
        size = wave_uty_get_size(id, &rom);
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

    return (unsigned char *)rom_wave_load(id, data);
}

unsigned int wave_uty_get_size(unsigned int id, int *rom)
{
    unsigned int start;
    unsigned int size;
    unsigned int wave_start;
    int i;
    unsigned int *item;
    unsigned int wave_end;

    if (id >= TEX_END) {
        PRINTF(("can't Read romUnpress NO [%04x] over _ENDPTXSegmentRomNo\n", id));
        if (rom != NULL) {
            *rom = 0;
        }
        return 0;
    }

    if (id >= 0x8000) {
        for (i = 0; g_wave_uty_tex_waves[i] != 0 && id >= g_wave_uty_tex_waves[i]; i += 2) {
        }
        i -= 2;
        wave_start = rom_wave_get_start(g_wave_uty_tex_waves[i + 1]);
        wave_end = rom_wave_get_end(g_wave_uty_tex_waves[i + 1]);
        item = &g_wave_uty_tex_offsets[id - 0x8000];
        start = (item[0] & 0xFFFFFF) + wave_start;

        if (item[1] != 0
            && (g_wave_uty_tex_waves[i + 2] == 0 || id + 1 < g_wave_uty_tex_waves[i + 2])) {
            size = item[1] - item[0];
        } else {
            size = wave_end - start;
        }

        if (rom != NULL) {
            *rom = start;
        }

        return size;
    }

    if (rom != NULL) {
        *rom = rom_wave_get_start(id);
    }

    wave_end = rom_wave_get_end(id);
    return wave_end - rom_wave_get_start(id);
}

void wave_uty_map_task(Task *task)
{
    int data = task->wave.data;

    rom_wave_map_tlb(task->wave.wave_no, data);
}

int GetAddress(int address, unsigned int wave_no)
{
    int data;

    if (address > 0) {
        data = wave_uty_get_addr(wave_no);

        if (data == -1) {
            PRINTF(("GetAddress: undecoded wave %d", wave_no));
            *(int *)-1 = 0;
        }

        data = data & ~LOADED_WAVE_TLB;

        return (address - (rom_wave_get_segment(wave_no) << 24)) + data;
    }

    return address;
}
