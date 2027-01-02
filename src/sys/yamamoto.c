/*
 * Author: Masahiro Yamamoto
 */

#include "sys/yamamoto.h"
#include "math_types.h"
#include "enemy_tlb/staff_roll.h"
#include "sys/amem.h"
#include "sys/anime.h"
#include "sys/obj_alloc.h"
#include "sys/pal.h"
#include "sys/rom_wave.h"
#include "sys/solid_atari.h"
#include "sys/sprite.h"
#include "sys/sys.h"
#include "sys/tsk.h"
#include "sys/wave_uty.h"
#include "sys/window.h"
#include "waves/enums.h"

// clang-format off

// <<<<< data >>>>>

AnimeCamera g_yamamoto_link2D_cam = {
    { 0.0f, 0.0f, 100.0f },
    { 0.0f, 0.0f, 0.0f },
    0,
    2560,
    20.0f,
    2000.0f,
    { 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f },
    32, 32, 0, 0,
    &g_anime_default_viewport,
    3,
    0, 0, SCREEN_WIDTH, SCREEN_HEIGHT,
    -160.0f, -120.0f, 160.0f, 120.0f
};

AnimeLight g_yamamoto_link2D_light = { { 100, 100, 100 }, { 0xFF, 0xFF, 0xFF } };

AnimeAmbient g_yamamoto_link2D_ambient = { { 0x80, 0x80, 0x80 }, 0 };

#if !defined(JAPAN_0) && !defined(JAPAN_1)
unsigned int g_yamamoto_unused_data[4] = { 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF };
#endif

Gfx g_yamamoto_fill_dl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsDPSetColorDither(G_CD_DISABLE),
    gsDPSetTextureConvert(G_TC_FILT),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_CULL_BACK | G_SHADING_SMOOTH),
    gsDPSetRenderMode(G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2),
    gsDPSetCombineMode(G_CC_PRIMITIVE, G_CC_PRIMITIVE),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetBlendColor(0x00, 0x00, 0x00, 0x01),
    gsDPPipeSync(),
    gsSPEndDisplayList(),
};

#if defined(JAPAN_0) || defined(JAPAN_1)
unsigned int g_yamamoto_font_pal_black[16] = {
    0x00000001, 0x318D0001, 0x00000001, 0x318D0001, 0x00000001, 0x318D0001, 0x00000001, 0x318D0001,
    0x00000000, 0x00000000, 0x00010001, 0x00010001, 0x318D318D, 0x318D318D, 0x00000000, 0x00000000,
};

unsigned int g_yamamoto_font_pal_gray[16] = {
    0x0000318D, 0x18C70001, 0x0000318D, 0x18C70001, 0x0000318D, 0x18C70001, 0x0000318D, 0x18C70001,
    0x00000000, 0x00000000, 0x318D318D, 0x318D318D, 0x18C718C7, 0x18C718C7, 0x00000000, 0x00000000,
};
#else
unsigned int g_yamamoto_font_pal_black[16] = {
    0x0000318D, 0x18C70001, 0x0000318D, 0x18C70001, 0x0000318D, 0x18C70001, 0x0000318D, 0x18C70001,
    0x00000000, 0x00000000, 0x318D318D, 0x318D318D, 0x18C718C7, 0x18C718C7, 0x00010001, 0x00010001,
};

unsigned int g_yamamoto_font_pal_gray[16] = {
    0x000018C7, 0x318D4A53, 0x000018C7, 0x318D4A53, 0x000018C7, 0x318D4A53, 0x000018C7, 0x318D4A53,
    0x00000000, 0x00000000, 0x18C718C7, 0x18C718C7, 0x318D318D, 0x318D318D, 0x4A534A53, 0x4A534A53,
};
#endif

Gfx g_yamamoto_text_dl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetTexturePersp(G_TP_NONE),
    gsDPSetColorDither(G_CD_DISABLE),
    gsDPSetTextureConvert(G_TC_FILT),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH),
    gsDPSetRenderMode(G_RM_XLU_SURF, G_RM_XLU_SURF2),
    gsDPSetPrimColor(0, 0, 0x00, 0x00, 0x00, 0x80),
    gsDPSetCombineMode(G_CC_DECALRGBA, G_CC_DECALRGBA),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetBlendColor(0x00, 0x00, 0x00, 0x01),
    gsDPSetTextureFilter(G_TF_BILERP),
    gsDPSetTextureLUT(G_TT_RGBA16),
    gsSPEndDisplayList(),
};

void *g_yamamoto_font_pal = (void *) g_window_font_pal_white;

#if defined(JAPAN_0) || defined(JAPAN_1)
int g_yamamoto_font_width = 12;
#else
int g_yamamoto_font_width = 8;
#endif

int g_yamamoto_font_height = 12;

int g_yamamoto_font_space_x = 2;

int g_yamamoto_font_space_y = 2;

Gfx g_yamamoto_empty_dl[] = {
    gsSPEndDisplayList(),
};

// <<<<< bss >>>>>
short        g_yamamoto_dispname_id;
ObjSpriteTex g_yamamoto_tex_table[40];
SpriteList   g_yamamoto_sprite_lists[16];

// clang-format on

void yamamoto_nop(int a, int b) {}

void yamamoto_print_sp_screens(int a)
{
    int i;

    for (i = 0; i < 16; i++) {
        PRINTF((" --> handle=%d  address=%08X max=%d \n", i, g_yamamoto_sprite_lists[i].parts,
                g_yamamoto_sprite_lists[i].max));
        PRINTF((" --> (head) %08X %d %08X %08X \n", g_yamamoto_sprite_lists[i].parts,
                g_yamamoto_sprite_lists[i].count, g_yamamoto_sprite_lists[i].in_use,
                g_yamamoto_sprite_lists[i].unk_06));
    }
}

void init_sp_screen(void)
{
    unsigned int i;
    int *p;

    g_sys->sprite_tex_table = g_yamamoto_tex_table;
    pal_free_all();
    p = (int *)g_yamamoto_tex_table;

    for (i = 0; i < 160; i++) {
        *p++ = 0;
    }

    p = (int *)g_yamamoto_sprite_lists;
    i = 0;
    while (i < 48) {
        *p++ = 0;
        i++;
    }
}

int yamamoto_alloc_tex(unsigned short width, unsigned short height, unsigned char fmt,
                       unsigned char palette, void *data, unsigned short wave)
{
    unsigned int i;
    ObjSpriteTex *entry;

    for (i = 0; i < 40 && g_yamamoto_tex_table[i].data != 0; i++) {
    }
    PRINTF(("w=%03d h=%03d %04X %04X %08X %d\n", width, height, fmt, palette, data, wave));

    if (i == 40) {
        return -1;
    }

    entry = &g_yamamoto_tex_table[i];
    entry->width = width;
    entry->height = height;
    entry->fmt = fmt;
    entry->palette = palette;
    entry->data = data;
    entry->wave = wave;

    return i;
}

void yamamoto_free_tex(int index)
{
    ObjSpriteTex *e;

    if (index != -1) {
        e = &g_yamamoto_tex_table[index];
        e->width = 0;
        e->height = 0;
        e->fmt = 0;
        e->palette = 0;
        e->data = 0;
        e->wave = 0;
    }
}

void yamamoto_free_all_tex(void)
{
    int i;

    for (i = 0; i < 40; i++) {
        yamamoto_free_tex(i);
    }
}

void yamamoto_clear_sp_screen(int list)
{
    g_yamamoto_sprite_lists[list].count = 0;
}

void yamamoto_free_sp_screen(int list)
{
    if (list != -1) {
        if (g_yamamoto_sprite_lists[list].parts != NULL) {
            amem_free(g_sys->memory_blocks, g_yamamoto_sprite_lists[list].parts);
        }

        g_yamamoto_sprite_lists[list].parts = NULL;
        g_yamamoto_sprite_lists[list].in_use = 0;
    }
}

int yamamoto_create_sp_screen(Task *owner, unsigned int max, int priority)
{
    unsigned int list;
    ObjSprite *sprite;

    for (list = 0; list < 16 && g_yamamoto_sprite_lists[list].in_use != 0; list++) {
    }

    if (list == 16) {
        return -1;
    }
    if (g_yamamoto_sprite_lists[list].parts != NULL) {
        return -1;
    }

    g_yamamoto_sprite_lists[list].parts =
        amem_alloc(g_sys->memory_blocks, max * sizeof(ObjSpritePart));
    if (g_yamamoto_sprite_lists[list].parts == NULL) {
        return -1;
    }

    if (obj_alloc_back(owner, OBJ_KIND_2D, 1) == NULL) {
        yamamoto_free_sp_screen(list);
        tsk_kill(owner);
        return -1;
    }

    g_yamamoto_sprite_lists[list].in_use = 1;
    g_yamamoto_sprite_lists[list].max = max;
    yamamoto_clear_sp_screen(list);
    sprite = (ObjSprite *)owner->obj_tail;
    sprite_set_parts(sprite, g_yamamoto_sprite_lists[list].parts);

    sprite->header.kind = OBJ_KIND_2D;
    sprite->flags.scaled = 0;
    sprite->flags.mode = 1;
    sprite->scale_x = 1.0f;
    sprite->scale_y = 1.0f;
    sprite->header.pri = priority;
    sprite->flags.tex_width_shift = 0;
    sprite->pal_slot = 0;
    sprite->x = 0;
    sprite->y = 0;
    sprite->flags.tex_height_shift = 0;

    return list;
}

void yamamoto_finish_sp_screen(int index)
{
    int i;
    unsigned short id;
    ObjSpritePart *rect;
    unsigned int *p;

    if (g_yamamoto_sprite_lists[index].in_use != 0) {
        if (g_yamamoto_sprite_lists[index].max < g_yamamoto_sprite_lists[index].count) {
            g_yamamoto_sprite_lists[index].count = g_yamamoto_sprite_lists[index].max;
        }

        id = 0xFFF;

        for (i = 0; i < g_yamamoto_sprite_lists[index].count; i++) {
            rect = &g_yamamoto_sprite_lists[index].parts[i];
            if (rect->flags == id & 0x0FFF) {
                rect->flags &= ~(SPRITE_PART_TEX | 0x0FFF);
            } else {
                id = rect->flags & 0x0FFF;
            }

            rect->flags &= ~SPRITE_PART_END;
        }

        if (i == 0) {
            for (i = 0, p = (unsigned int *)g_yamamoto_sprite_lists[index].parts;
                 i < (int)(sizeof(ObjSpritePart) / sizeof(unsigned int)); i++) {
                *p++ = 0;
            }

            g_yamamoto_sprite_lists[index].parts->flags = SPRITE_PART_END;
        } else {
            g_yamamoto_sprite_lists[index].parts[i - 1].flags |= SPRITE_PART_END;
        }
    }
}

void yamamoto_finish_all_sp_screens(void)
{
    int i;

    for (i = 0; i < 16; i++) {
        yamamoto_finish_sp_screen(i);
    }
}

int write_sprite(int list, int x, int y, int w, int h, int tex, int s, int t)
{
    ObjSpritePart *part;
    int index = g_yamamoto_sprite_lists[list].count;

    if (index >= g_yamamoto_sprite_lists[list].max) {
        PRINTF(("Warning: in write_sprite\n"));
        return -1;
    }

    part = &g_yamamoto_sprite_lists[list].parts[index];
    part->flags = SPRITE_PART_TEX + tex;
    part->width = w;
    part->height = h;
    part->x = x;
    part->y = y;
    part->s = s << 5;
    part->t = t << 5;

    g_yamamoto_sprite_lists[list].count++;
    return index;
}

int yamamoto_rewrite_sprite(int list, int index, int x, int y, int w, int h, int tex, int s, int t)
{
    SpriteList *sl = &g_yamamoto_sprite_lists[list];
    ObjSpritePart *part;

    if (index >= sl->max) {
        PRINTF(("Warning: in write_sprite\n"));
        return -1;
    }

    part = &sl->parts[index];
    part->flags = SPRITE_PART_TEX + tex;
    part->width = w;
    part->height = h;
    part->x = x;
    part->y = y;
    part->s = s << 5;
    part->t = t << 5;

    return index;
}

int yamamoto_hide_sprite(int list, int index)
{
    SpriteList *sl = &g_yamamoto_sprite_lists[list];

    if (index >= sl->max) {
        PRINTF(("Warning: in write_sprite\n"));
        return -1;
    }

    sl->parts[index].flags |= SPRITE_PART_SKIP;
    return index;
}

int yamamoto_show_sprite(int list, int index)
{
    SpriteList *sl = &g_yamamoto_sprite_lists[list];

    if (index >= sl->max) {
        PRINTF(("Warning: in write_sprite\n"));
        return -1;
    }

    sl->parts[index].flags &= ~SPRITE_PART_SKIP;
    return index;
}

Gfx *yamamoto_begin_fill(Gfx *gfx)
{
    gSPDisplayList(gfx++, g_yamamoto_fill_dl);
    gSPEndDisplayList(gfx);
    return gfx;
}

Gfx *yamamoto_fill_rect(Gfx *gdl, int x, int y, int w, int h, int r, int g, int b, int a)
{
    gDPSetPrimColor(gdl++, 0, 0, r, g, b, a);
    gDPFillRectangle(gdl++, x, y, x + w, y + h);
    gSPEndDisplayList(gdl);
    return gdl;
}

void yamamoto_set_font_size(unsigned int width, unsigned int height, unsigned int space_x,
                            unsigned int space_y)
{
    g_yamamoto_font_width = width;
    g_yamamoto_font_height = height;
    g_yamamoto_font_space_x = space_x;
    g_yamamoto_font_space_y = space_y;
}

Gfx *yamamoto_set_font_pal(Gfx *gdl, int idx)
{
    switch (idx) {
        case 0:
        default:
            g_yamamoto_font_pal = g_window_font_pal_white;
            break;
        case 1:
            g_yamamoto_font_pal = g_yamamoto_font_pal_black;
            break;
        case 2:
            g_yamamoto_font_pal = g_yamamoto_font_pal_gray;
            break;
        case 3:
            g_yamamoto_font_pal = g_window_font_pal_red;
            break;
        case 4:
            g_yamamoto_font_pal = g_window_font_pal_blue;
            break;
#if !defined(JAPAN_0) && !defined(JAPAN_1)
        case 5:
            g_yamamoto_font_pal = g_window_font_pal_green;
            break;
        case 6:
            g_yamamoto_font_pal = g_window_font_pal_yellow;
            break;
#endif
    }

    gDPPipeSync(gdl++);
    gDPLoadTLUT_pal16(gdl++, 0, g_yamamoto_font_pal);
    gDPLoadTLUT_pal16(gdl++, 1, (unsigned char *)g_yamamoto_font_pal + 0x20);
    gSPEndDisplayList(gdl);

    return gdl;
}

Gfx *yamamoto_begin_text(Gfx *gdl)
{
    gSPDisplayList(gdl++, g_yamamoto_text_dl);
    gDPLoadTLUT_pal16(gdl++, 0, g_yamamoto_font_pal);
    gDPLoadTLUT_pal16(gdl++, 1, (unsigned char *)g_yamamoto_font_pal + 0x20);
    gSPEndDisplayList(gdl);

    return gdl;
}

#if defined(JAPAN_0) || defined(JAPAN_1)
Gfx *yamamoto_draw_char(Gfx *gfx, int x, int y, int code)
{
    int width = g_yamamoto_font_width, height = g_yamamoto_font_height;

    gDPPipeSync(gfx++);
    gDPLoadTextureBlock_4b(gfx++, g_window_font + (code >> 1) * 128, G_IM_FMT_CI, 16, 16, code & 1,
                           G_TX_MIRROR, G_TX_MIRROR, 4, 4, G_TX_NOLOD, G_TX_NOLOD);
    gSPTextureRectangle(gfx++, x << 2, y << 2, (x + width) << 2, (y + height) << 2, G_TX_RENDERTILE,
                        0, 16 << 5, 0x4000 / width, 0x4000 / height);
    gSPEndDisplayList(gfx);

    return gfx;
}
#else
Gfx *yamamoto_draw_char(Gfx *gfx, int x, int y, unsigned char code)
{
    int width = g_yamamoto_font_width, height = g_yamamoto_font_height;

    code -= ' ';
    gDPPipeSync(gfx++);
    gDPLoadTextureTile_4b(gfx++, g_window_font + (code >> 1) * 48, G_IM_FMT_CI, 8, 12, 0, 0, 7, 11,
                          code & 1, G_TX_MIRROR, G_TX_MIRROR, 4, 4, G_TX_NOLOD, G_TX_NOLOD);
    gSPTextureRectangle(gfx++, x << 2, y << 2, (x + width) << 2, (y + height) << 2, G_TX_RENDERTILE,
                        0, 0, 0x2000 / width, 0x3000 / height);
    gSPEndDisplayList(gfx);

    return gfx;
}
#endif

#if defined(JAPAN_0) || defined(JAPAN_1)
Gfx *yamamoto_draw_text(Gfx *gfx, int x, int y, unsigned short *text)
{
    int pos_x = x;
    int pos_y = y;

    for (; *text != 0; text++) {
        switch (*text) {
            default:
                gfx = yamamoto_draw_char(gfx, pos_x, pos_y, *text);
                /* fallthrough */
            case 3:
                pos_x += g_yamamoto_font_width + g_yamamoto_font_space_x;
                break;
            case 2:
                pos_x += (g_yamamoto_font_width + g_yamamoto_font_space_x) / 2;
                break;
            case 1:
                pos_x = x;
                pos_y += g_yamamoto_font_height + g_yamamoto_font_space_y;
                break;
        }
    }

    return gfx;
}
#else
Gfx *yamamoto_draw_text(Gfx *gfx, int x, int y, unsigned char *text)
{
    int pos_x = x;
    int pos_y = y + 1;

    for (; *text != 0; text++) {
        switch (*text) {
            default:
                gfx = yamamoto_draw_char(gfx, pos_x, pos_y, *text);
                pos_x += (g_yamamoto_font_width * g_window_char_widths[*text - ' '])
                           / g_window_char_widths[0]
                       + g_yamamoto_font_space_x;
                break;

            case ' ':
                pos_x +=
                    (g_yamamoto_font_width * 4) / g_window_char_widths[0] + g_yamamoto_font_space_x;
                break;

            case 1:
                pos_x = x;
                pos_y += g_yamamoto_font_height + g_yamamoto_font_space_y;
                break;

            case 2:
                gfx = yamamoto_set_font_pal(gfx, text[1]);
                text++;
                break;

            case 3:
                yamamoto_set_font_size(g_yamamoto_font_width, g_yamamoto_font_height, text[1],
                                       g_yamamoto_font_space_y);
                text++;
                break;

            case 4:
                yamamoto_set_font_size(text[1], g_yamamoto_font_height, g_yamamoto_font_space_x,
                                       g_yamamoto_font_space_y);
                text++;
                break;

            case 5:
                pos_x = x;
                pos_y += (g_yamamoto_font_height + g_yamamoto_font_space_y) / 2;
                break;
        }
    }

    return gfx;
}
#endif

Gfx *yamamoto_draw_number(Gfx *gfx, int x, int y, int value, int place)
{
    int digit;
    unsigned char started = 0;
    unsigned char code;

#if !defined(JAPAN_0) && !defined(JAPAN_1)
    y++;
#endif

    if (place == 2) {
        started = 1;
        place = 10;
    }

    while (place > 0) {
        digit = value / place;
        value %= place;

        switch (digit) {
            default:
            case 0:
                if (!started && place != 1) {
                    goto next;
                }

#if defined(JAPAN_0) || defined(JAPAN_1)
                code = 0xB0;
#else
                code = '0';
#endif

                started = 1;
                break;

            case 1:
#if defined(JAPAN_0) || defined(JAPAN_1)
                code = 0xB0 + 1;
#else
                code = '1';
#endif

                started = 1;
                break;

            case 2:
#if defined(JAPAN_0) || defined(JAPAN_1)
                code = 0xB0 + 2;
#else
                code = '2';
#endif

                started = 1;
                break;

            case 3:
#if defined(JAPAN_0) || defined(JAPAN_1)
                code = 0xB0 + 3;
#else
                code = '3';
#endif

                started = 1;
                break;

            case 4:
#if defined(JAPAN_0) || defined(JAPAN_1)
                code = 0xB0 + 4;
#else
                code = '4';
#endif

                started = 1;
                break;

            case 5:
#if defined(JAPAN_0) || defined(JAPAN_1)
                code = 0xB0 + 5;
#else
                code = '5';
#endif

                started = 1;
                break;

            case 6:
#if defined(JAPAN_0) || defined(JAPAN_1)
                code = 0xB0 + 6;
#else
                code = '6';
#endif

                started = 1;
                break;

            case 7:
#if defined(JAPAN_0) || defined(JAPAN_1)
                code = 0xB0 + 7;
#else
                code = '7';
#endif

                started = 1;
                break;

            case 8:
#if defined(JAPAN_0) || defined(JAPAN_1)
                code = 0xB0 + 8;
#else
                code = '8';
#endif

                started = 1;
                break;

            case 9:
#if defined(JAPAN_0) || defined(JAPAN_1)
                code = 0xB0 + 9;
#else
                code = '9';
#endif

                started = 1;
                break;
        }

        gfx = yamamoto_draw_char(gfx, x, y, code);

    next:
#if defined(JAPAN_0) || defined(JAPAN_1)
        x += g_yamamoto_font_width + g_yamamoto_font_space_x;
#else
        x += g_yamamoto_font_width * g_window_char_widths[0] / g_window_char_widths[0]
           + g_yamamoto_font_space_x;
#endif
        place /= 10;
    }

    return gfx;
}

int link2D_update(Task *task)
{
    Link2DWork *L = LINK2D_WORK(task);
    Link2DWork *parent = L->parent;
    Obj *obj;

    if (parent != NULL) {
        L->x = parent->x + L->offset_x;
        L->y = parent->y + L->offset_y;
    } else {
        L->x = L->offset_x;
        L->y = L->offset_y;
    }

    for (obj = task->obj_head; obj != NULL; obj = obj->next) {
        switch (obj->kind) {
            case 1:
                ((ObjSprite *)obj)->x = L->x;
                ((ObjSprite *)obj)->y = L->y;
                break;

            case 2:
                ((ObjSolid *)obj)->tx =
                    (float)(L->x + LINK2D_SOLID_WORK(obj)->x) * 5 / 8 + -100.0f + 0.3;
                ((ObjSolid *)obj)->ty =
                    65.0f - (float)(L->y + LINK2D_SOLID_WORK(obj)->y) * 5 / 8 + 9.7;
                ((ObjSolid *)obj)->tz = -200.0f;
                break;
        }
    }
}

AnimeCamera *link2D_create_camera(Task *task, int count, int priority)
{
    ObjSolid *model;

    switch (count) {
        default:
            model = (ObjSolid *)obj_alloc_back(task, OBJ_KIND_SOLID, 1);
            if (model == NULL) {
                PRINTF(("Error: in link2D_create_camera\n"));
                return NULL;
            }

            model->header.kind = OBJ_KIND_SOLID;
            model->AModel = (unsigned int)&g_yamamoto_link2D_light + ANIME_KIND_LIGHT;
            model->header.pri = priority;

        case 1:
            model = (ObjSolid *)obj_alloc_back(task, OBJ_KIND_SOLID, 1);
            if (model == NULL) {
                PRINTF(("Error: in link2D_create_camera\n"));
                return NULL;
            }

            model->header.kind = OBJ_KIND_SOLID;
            model->AModel = (unsigned int)&g_yamamoto_link2D_ambient + ANIME_KIND_AMBIENT;
            model->header.pri = priority;

        case 0:
            model = (ObjSolid *)obj_alloc_back(task, OBJ_KIND_SOLID, 1);
            if (model == NULL) {
                PRINTF(("Error: in link2D_create_camera\n"));
                return NULL;
            }

            model->header.kind = OBJ_KIND_SOLID;
            model->AModel = (unsigned int)&g_yamamoto_link2D_cam + ANIME_KIND_CAMERA;
            model->sx = model->sy = model->sz = 1.0f;
            model->header.pri = priority;
            break;
    }

    return &g_yamamoto_link2D_cam;
}

void link2D_move(Task *task, int dx, int dy)
{
    Link2DWork *L = LINK2D_WORK(task);

    if (task != NULL) {
        // clang-format off
        L->offset_x = L->offset_x + dx; L->offset_y = L->offset_y + dy;
        // clang-format on
    }
}

void link2D_set_solid_pos(ObjSolid *obj, int x, int y)
{
    Link2DSolidWork *L = LINK2D_SOLID_WORK(obj);

    if (obj != NULL) {
        L->x = x;
        L->y = y;
    }
}

void link2D_set_pos(Task *task, int x, int y)
{
    Link2DWork *L = LINK2D_WORK(task);

    if (task != NULL) {
        L->offset_x = x;
        L->offset_y = y;
    }
}

void link2D_set_parent(Task *task, Task *parent)
{
    Link2DWork *L = LINK2D_WORK(task);

    if (task != NULL) {
        if (parent == NULL) {
            L->parent = NULL;
        } else {
            L->parent = LINK2D_WORK(parent);
        }
    }
}

void link2D_destroy_tasks(Task *task, unsigned short level)
{
    Link2DWork *L = LINK2D_WORK(task);

    if (task != NULL) {
        if (task->next != NULL && level < task->next->level) {
            link2D_destroy_tasks(task->next, level);
        }
        if (L->destroy != NULL) {
            L->destroy(task);
        }

        tsk_kill_with_children(task);
    }
}

Task *link2D_destroy(Task *task)
{
    if (task == NULL) {
        return NULL;
    }

    link2D_destroy_tasks(task, task->level);
    return NULL;
}

void link2D_wait_release(Task *task, Obj *obj)
{
    Link2DWork *L = LINK2D_WORK(task);

    if ((g_sys->controller[0].btn_held_down & (A_BUTTON | B_BUTTON | START_BUTTON)) == 0) {
        tsk_chg(L->exec);
        L->exec = NULL;
    }
}

void link2D_exec_after_release(Task *task, TaskFunc next)
{
    Link2DWork *L = LINK2D_WORK(task);

    if (task != NULL) {
        L->exec = next;
        tsk_chg(link2D_wait_release);
    }
}

int link3D_update(Task *task)
{
    float x;
    float y;
    float z;
    Link3DWork *L = LINK3D_WORK(task);
    Obj *obj;
    Link3DWork *parent = L->parent;
    ObjSolid *model;

    if (parent != NULL) {
        L->rx = (parent->rx + L->offset_rx) & ANGLE_MASK;
        L->ry = (parent->ry + L->offset_ry) & ANGLE_MASK;
        L->rz = (parent->rz + L->offset_rz) & ANGLE_MASK;

        x = L->offset_x;
        y = L->offset_y;
        z = L->offset_z;
        solid_atari_rotate(parent->rx, parent->ry, parent->rz, &x, &y, &z);

        L->x = parent->x + x;
        L->y = parent->y + y;
        L->z = parent->z + z;
    } else {
        L->x = L->offset_x;
        L->y = L->offset_y;
        L->z = L->offset_z;
        L->rx = L->offset_rx;
        L->ry = L->offset_ry;
        L->rz = L->offset_rz;
    }

    for (obj = task->obj_head; obj != NULL; obj = obj->next) {
        switch (obj->kind) {
            case OBJ_KIND_2D:
                break;

            case OBJ_KIND_SOLID:
                model = (ObjSolid *)obj;
                model->tx = L->x;
                model->ty = L->y;
                model->tz = L->z;

                if (model->rx != ANGLE_BILLBOARD) {
                    model->rx = L->rx;
                }
                if (model->ry != ANGLE_BILLBOARD) {
                    model->ry = L->ry;
                }
                if (model->rz != ANGLE_BILLBOARD) {
                    model->rz = L->rz;
                }
                break;
        }
    }
}

void link3D_set_pos(Task *task, float x, float y, float z)
{
    Link3DWork *L = LINK3D_WORK(task);

    if (task != NULL) {
        L->offset_x = x;
        L->offset_y = y;
        L->offset_z = z;
    }
}

void link3D_set_rotation(Task *task, unsigned short rx, unsigned short ry, unsigned short rz)
{
    Link3DWork *L = LINK3D_WORK(task);

    if (task != NULL) {
        L->offset_rx = rx;
        L->offset_ry = ry;
        L->offset_rz = rz;
    }
}

void link3D_set_parent(Task *task, Task *parent)
{
    Link3DWork *L = LINK3D_WORK(task);

    if (task != NULL) {
        if (parent == NULL) {
            L->parent = NULL;
        } else {
            L->parent = LINK3D_WORK(parent);
        }
    }
}

void connect_magicfix(void)
{
    PRINTF(("connect_magicfix: in \n"));
    wave_uty_load(WAVE_STAFF_ROLL_TLB);
    rom_wave_map_tlb(WAVE_STAFF_ROLL_TLB, wave_uty_get_addr(WAVE_STAFF_ROLL_TLB));
    (*magic_create)(g_tsk_list.head);
    PRINTF(("connect_magicfix: out \n"));
}

ObjSolid *yamamoto_alloc_solid_front(void *task, int priority)
{
    ObjSolid *solid = obj_alloc_front(task, OBJ_KIND_SOLID, 1);

    if (solid == NULL) {
        return NULL;
    }

    solid->header.kind = OBJ_KIND_SOLID;
    solid->AModel = ANIME_MODEL(g_yamamoto_empty_dl);
    solid->header.pri = priority;
    solid->cull = 0;

    return solid;
}

ObjSolid *yamamoto_alloc_solid_back(void *task, int priority)
{
    ObjSolid *solid = obj_alloc_back(task, OBJ_KIND_SOLID, 1);

    if (solid == NULL) {
        return NULL;
    }

    solid->header.kind = OBJ_KIND_SOLID;
    solid->AModel = ANIME_MODEL(g_yamamoto_empty_dl);
    solid->header.pri = priority;
    solid->cull = 0;

    return solid;
}

void dbprint(void)
{
    Task *task;
    Obj *obj;
    ObjSolid *solid;
    unsigned int kind;

    PRINTF(("\n -- dbprint solid --\n"));

    for (task = g_tsk_list.head; task != NULL; task = task->next) {
        for (obj = task->obj_head; obj != NULL; obj = obj->next) {
            if (obj->kind & OBJ_HIDDEN) {
                continue;
            }

            if (obj->kind == OBJ_KIND_SOLID) {
                solid = (ObjSolid *)obj;
                if (solid->hidden != 1) {
                    PRINTF(("%d:%8X->%08X", task->level, task, obj));
                    kind = solid->AModel & ANIME_KIND_MASK;
                    if (kind == ANIME_KIND_DEMO) {
                        PRINTF(("[Demo   ]"));
                    }
                    if (kind == ANIME_KIND_ANIME) {
                        PRINTF(("[Anime  ]"));
                    }
                    if (kind == ANIME_KIND_CAMERA) {
                        PRINTF(("[Camera ]"));
                    }
                    if (kind == ANIME_KIND_LIGHT) {
                        PRINTF(("[Light  ]"));
                    }

                    if (kind == ANIME_KIND_MODEL) {
                        PRINTF(("[Ambient]"));
                    }
                    if (kind == ANIME_KIND_AMBIENT) {
                        PRINTF(("[Model  ]"));
                    }
                    if (kind == ANIME_KIND_JCHAR) {
                        PRINTF(("[Jchar  ]"));
                    }
                    if (kind == ANIME_KIND_JMODEL) {
                        PRINTF(("[Jmodel ]"));
                    }

                    PRINTF(("pri[%02d]", obj->s_pri));

                    if ((unsigned int)solid->init_glist & ANIME_GLIST_LOOKAT) {
                        PRINTF(("[L]"));
                    } else {
                        PRINTF(("[l]"));
                    }

                    PRINTF(("a[%08X]i[%08X]w[%d]", solid->init_glist, solid->AModel,
                            task->wave.wave_no));
                    PRINTF(("\n"));
                }
            } else {
                PRINTF(("%d:%8X->%08X", task->level, task, obj));

                switch (obj->kind) {
                    default:
                        PRINTF(("[Unknown Type]"));
                        break;
                    case OBJ_KIND_2D:
                        PRINTF(("[CLS_2D ]"));
                        break;
                    case OBJ_KIND_MOJI:
                        PRINTF(("[CLS_MOJI]"));
                        break;
                    case OBJ_KIND_BG:
                        PRINTF(("[CLS_BG ]"));
                        break;
                    case OBJ_KIND_GBG:
                        PRINTF(("[CLS_GBG]"));
                        break;
                }

                PRINTF(("pri[%02d]", obj->s_pri));
                PRINTF(("\n"));
            }
        }
    }
}

void yamamoto_print_solid(ObjSolid *obj)
{
    PRINTF(("next[%08X] kind[%02X] pri[%d] s_pri[%d]\n", obj->header.next, obj->header.kind,
            obj->header.pri, obj->header.s_pri));
    PRINTF(("tx[%4.4f] ty[%4.4f] tz[%4.4f]\n", obj->tx, obj->ty, obj->tz));
    PRINTF(("rx[%04X] ry[%04X] rz[%04X]\n", obj->rx, obj->ry, obj->rz));
    PRINTF(("sx[%4.4f] sy[%4.4f] sz[%4.4f]\n", obj->sx, obj->sy, obj->sz));
    PRINTF(
        ("time[%4.4f] AModel[%08X] init_glist[%08X]\n", obj->time, obj->AModel, obj->init_glist));
}
