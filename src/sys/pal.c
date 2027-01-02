/*
 * Author: unknown (came from International Superstar Soccer 64)
 */

#include "sys/pal.h"
#include "sys/sys.h"

unsigned short *g_pal_bank_1[16];
unsigned short *g_pal_bank_2[16];
unsigned short *g_pal_bank_3[16];
unsigned short *g_pal_bank_4[16];
unsigned short *g_pal_bank_5[16];
unsigned short *g_pal_bank_6[16];
unsigned short *g_pal_bank_7[16];
unsigned short *g_pal_bank_8[16];

// clang-format off

// <<<<< data >>>>>
unsigned short g_pal_red_colors[] = {
#include "tex/main/pal_red_colors.inc.c"
};

Gfx g_pal_red_green_colors_align[] = { gsSPEndDisplayList() };

unsigned short g_pal_red_green_colors[] = {
#include "tex/main/pal_red_green_colors.inc.c"
};

unsigned short g_pal_blue_colors[] = {
#include "tex/main/pal_blue_colors.inc.c"
};

unsigned short *g_pal_bank_0[16] = {
    g_pal_red_colors,
    g_pal_red_colors,
    g_pal_red_green_colors,
    g_pal_red_colors,
    g_pal_blue_colors,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
};

unsigned short **g_pal_banks[12] = {
    g_pal_bank_0,
    g_pal_bank_1,
    g_pal_bank_2,
    g_pal_bank_3,
    g_pal_bank_4,
    g_pal_bank_5,
    g_pal_bank_6,
    g_pal_bank_7,
    g_pal_bank_8,
    NULL,
    NULL,
    NULL,
};

// <<<<< bss >>>>>
unsigned short *g_pal_bank_1[16];
unsigned short *g_pal_bank_2[16];
unsigned short *g_pal_bank_3[16];
unsigned short *g_pal_bank_4[16];
unsigned short *g_pal_bank_5[16];
unsigned short *g_pal_bank_6[16];
unsigned short *g_pal_bank_7[16];
unsigned short *g_pal_bank_8[16];

// clang-format on

int pal_copy(unsigned short *src, unsigned short *dst, unsigned short n)
{
    short i;

    if (n > 256) {
        PRINTF((" basp, ldp, size = %x, %x, %x\n", src, dst, n));
        return 0;
    }

    for (i = 0; i < n; i++) {
        *dst++ = *src++;
    }

    return 1;
}

int autoLoadPalW(ObjSprite *sprite, unsigned short *data)
{
    short i;
    unsigned short *palette;
    ObjSpriteTex *tex;

    palette = g_sys_real.tlut_buf;
    tex = sprite->textures;

    if (sprite->attr & SPRITE_ATTR_PAL) {
        autoDelPalW(sprite);
    }

    switch (tex->fmt & SPRITE_FMT_SIZE_MASK) {
        case SPRITE_FMT_4B:
            for (i = 0; i < 15; i++, palette += 16) {
                if (g_sys_real.pal_slot_refs[i] == 0 || data == g_sys_real.pal_slot_srcs[i]) {
                    if (data != g_sys_real.pal_slot_srcs[i]) {
                        pal_copy(data, palette, 16);
                    }

                    g_sys_real.pal_slot_refs[i]++;
                    g_sys_real.pal_slot_srcs[i] = data;
                    sprite->pal_slot = i;
                    sprite->palette = data;
                    sprite->attr |= SPRITE_ATTR_PAL;

                    return 1;
                }
            }

            g_sys_real.pal_slot_refs[15]++;
            g_sys_real.pal_slot_srcs[15] = data;
            sprite->pal_slot = 15;
            sprite->palette = data;
            return 1;

        case SPRITE_FMT_8B:
            PRINTF(("pal: autoLoadPalW 256 set.\n"));
            sprite->pal_slot = 0;
            sprite->palette = data;
            sprite->attr |= SPRITE_ATTR_PAL;
            return 1;
    }

    PRINTF(("pal: autoLoadPalW erorr!!\n"));
    return 0;
}

void pal_reload_sprite(ObjSprite *sprite)
{
    autoLoadPalW(sprite, sprite->palette);
}

void pal_load_sprite_from(ObjSprite *src, ObjSprite *dst)
{
    autoLoadPalW(dst, src->palette);
}

int autoCpItiPalW(ObjSprite *src, ObjSprite *dst)
{
    ObjSpriteTex *tex;

    tex = src->textures;

    if (src->attr & SPRITE_ATTR_PAL) {
        if (dst->attr & SPRITE_ATTR_PAL) {
            autoDelPalW(dst);
        }

        switch (tex->fmt & SPRITE_FMT_SIZE_MASK) {
            case SPRITE_FMT_4B:
                dst->pal_slot = src->pal_slot;
                g_sys_real.pal_slot_refs[src->pal_slot]++;
                dst->palette = g_sys_real.pal_slot_srcs[dst->pal_slot] = src->palette;
                dst->attr |= SPRITE_ATTR_PAL;
                return 1;

            case SPRITE_FMT_8B:
                dst->pal_slot = src->pal_slot;
                dst->palette = src->palette;
                dst->attr |= SPRITE_ATTR_PAL;
                return 1;
        }
    }

    PRINTF(("pal: autoCpItiPalW erorr!!\n"));
    return 0;
}

int autoDelPalW(ObjSprite *sprite)
{
    ObjSpriteTex *tex;
    unsigned char idx;

    tex = sprite->textures;

    if (sprite->attr & SPRITE_ATTR_PAL) {
        switch (tex->fmt & SPRITE_FMT_SIZE_MASK) {
            case SPRITE_FMT_4B:
                if (sprite->pal_slot >= 16) {
                    idx = tex->palette;
                } else {
                    idx = sprite->pal_slot;
                }

                if (g_sys_real.pal_slot_refs[idx] > 0) {
                    g_sys_real.pal_slot_refs[idx] -= 1;
                }

                sprite->pal_slot = SPRITE_PAL_NONE;
                sprite->attr &= ~SPRITE_ATTR_PAL;
                return 1;

            case SPRITE_FMT_8B:
                sprite->pal_slot = SPRITE_PAL_NONE;
                sprite->attr &= ~SPRITE_ATTR_PAL;
                return 1;
        }
    }

    PRINTF(("pal: autoDelPalW erorr!!\n"));
    return 0;
}

void pal_set_all(unsigned short *src)
{
    unsigned short *base;
    short i;

    base = src;

    for (i = 0; i < 16; i++, src += 16) {
        g_sys_real.pal_slot_srcs[i] = src;
    }

    pal_copy(base, g_sys_real.tlut_buf, 0x100);
}

void pal_set_slot(unsigned short *src, unsigned short idx)
{
    g_sys_real.pal_slot_srcs[idx] = src;
    pal_copy(src, &g_sys_real.tlut_buf[idx * 16], 16);
}

void pal_replace_all(unsigned short *src)
{
    pal_free_all();
    pal_set_all(src);
}

void pal_replace_slot(unsigned short *src, unsigned short idx)
{
    pal_free_slot(idx);
    pal_set_slot(src, idx);
}

void pal_free_all(void)
{
    short i;

    for (i = 0; i < 16; i++) {
        pal_free_slot(i);
    }
}

void pal_free_slot(unsigned short idx)
{
    g_sys_real.pal_slot_refs[idx] = 0;
    g_sys_real.pal_slot_srcs[idx] = 0;
}

void tblPalDefBG(unsigned char bank, unsigned char entry, unsigned char slot, unsigned char range)
{
    unsigned char i;
    unsigned char first;
    unsigned char last;
    unsigned char table;
    unsigned char offset;

    PRINTF(("tblPalDefBG(%x,%x,%x,%x);\n", bank, entry, slot, range));
    first = range & 0xF;
    last = (range & 0xF0) >> 4;

    switch (entry) {
        case PAL_ENTRY_CLEAR:
            for (i = first; i <= last; i++) {
                (&g_sys_real.tlut_buf[slot * 16])[i] = 0;
            }
            break;

        case PAL_ENTRY_KEEP:
            break;

        default:
            table = (entry & 0xF0) >> 4;
            offset = (entry & 0xF) * 16;
            PRINTF(("(%x, %x);\n", table, offset));

            for (i = first; i <= last; i++) {
                pal_copy(g_pal_banks[bank][table] + offset + i,
                         &(&g_sys_real.tlut_buf[slot * 16])[i], 1);
            }
            break;
    }
}

void pal_set_slot_entry(unsigned char bank, unsigned char entry, unsigned char slot)
{
    unsigned char i;

    switch (entry) {
        case PAL_ENTRY_CLEAR:
            g_sys_real.pal_slot_srcs[slot] = NULL;

            for (i = 0; i < 16; i++) {
                (&g_sys_real.tlut_buf[slot * 16])[i] = 0;
            }
            break;

        case PAL_ENTRY_KEEP:
            break;

        default:
            pal_set_slot(&g_pal_banks[bank][(unsigned char)((entry & 0xF0) >> 4)]
                                     [(unsigned char)((entry & 0xF) * 16)],
                         slot);
            break;
    }
}

void pal_set_slot_entries(unsigned char *tbl)
{
    unsigned char i;

    for (i = 0; i < 16; i++) {
        pal_set_slot_entry(tbl[0], tbl[i + 1], i);
    }
}

void pal_load_sprite_entry(ObjSprite *sprite, unsigned char bank, unsigned char entry)
{
    unsigned char i;

    switch (entry) {
        case PAL_ENTRY_CLEAR:
            for (i = 0; i < 16; i++) {
                sprite->palette[i] = 0;
            }
            break;

        case PAL_ENTRY_KEEP:
            break;

        default:
            autoLoadPalW(sprite, &g_pal_banks[bank][(unsigned char)((entry & 0xF0) >> 4)]
                                             [(unsigned char)((entry & 0xF) * 16)]);
            break;
    }
}

void pal_set_sprite_entry(ObjSprite *sprite, unsigned char bank, unsigned char entry)
{
    sprite->pal_slot = 0;
    sprite->palette = &g_pal_banks[bank][(unsigned char)((entry & 0xF0) >> 4)]
                                  [(unsigned char)((entry & 0xF) * 16)];
    sprite->attr |= SPRITE_ATTR_PAL;
}

void pal_copy_to_moji(unsigned char idx, unsigned short *src, unsigned short n)
{
    pal_copy(src, g_sys_real.mojis[idx].palette, n);
    g_sys_real.mojis[idx].pal_src = src;
}

void pal_set_moji_colors(unsigned char moji, unsigned char bank, unsigned char entry,
                         unsigned char row, unsigned char range)
{
    unsigned char i;
    unsigned char first;
    unsigned char last;

    first = range & 0xF;
    last = (range & 0xF0) >> 4;

    switch (entry) {
        case PAL_ENTRY_CLEAR:
            for (i = first; i <= last; i++) {
                (&g_sys_real.mojis[moji].palette[row * 16])[i] = 0;
            }
            break;

        case PAL_ENTRY_KEEP:
            break;

        default:
            g_sys_real.mojis[moji].pal_src =
                &g_pal_banks[bank][(unsigned char)((entry & 0xF0) >> 4)]
                            [(unsigned char)((entry & 0xF) * 16)];

            for (i = first; i <= last; i++) {
                pal_copy(&g_sys_real.mojis[moji].pal_src[i],
                         &(&g_sys_real.mojis[moji].palette[row * 16])[i], 1);
            }
            break;
    }
}

void pal_set_moji_row(unsigned char moji, unsigned char bank, unsigned char entry,
                      unsigned char row)
{
    pal_set_moji_colors(moji, bank, entry, row, 0xF0);
}

void pal_set_moji_rows(unsigned char moji, unsigned char *tbl)
{
    unsigned char i;

    for (i = 0; i < 16; i++) {
        pal_set_moji_row(moji, tbl[0], tbl[i + 1], i);
    }
}

void pal_set_moji_rows_from(unsigned char moji, unsigned char bank, unsigned char entry)
{
    unsigned char i;

    for (i = 0; i < 16; i++) {
        pal_set_moji_row(moji, bank, entry + i, i);
    }
}
