/*
 * Author: Makoto Yamaguchi (possible)
 */

#include "sys/obj.h"
#include "sys/anime.h"
#include "sys/gbg.h"
#include "sys/gfx_data.h"
#include "sys/rom_wave.h"
#include "sys/sys.h"
#include "sys/wave_uty.h"

// clang-format off

// <<<<< data >>>>>
Gfx *g_obj_sprite_mode_dls[8] = {
    g_gfx_data_sprite_copy_dl,
    g_gfx_data_sprite_decal_dl,
    g_gfx_data_sprite_prim_dl,
    g_gfx_data_sprite_fill_dl,
    g_gfx_data_sprite_decal_aa_dl,
    g_gfx_data_sprite_decal_bilerp_dl,
    g_gfx_data_sprite_prim_bilerp_dl,
    g_gfx_data_sprite_prim_aa_bilerp_dl,
};

short g_obj_sprite_ranges[1][2] = {
    { 0, SPRITE_MAX },
};

ObjSolid g_obj_solid_default = {
    { NULL, 0x82, 0x05, 0x0000 },
    0.0f, 0.0f, 0.0f,
    0, 0, 0,
    0.1f, 0.1f, 0.1f,
    0.0f,
    0,
    0,
    { { 0, 0 } },
    0,
    1,
    { 0.1f, 0.1f },
    0.0f,
    NULL,
    NULL,
    0,
    0,
    { 0 },
};

unsigned int g_obj_unused = 0;

// <<<<< rodata >>>>>
const unsigned int g_obj_tex_tluts[] = {
    0x00000000,
    0x00008000,
    0x0000C000,
    0x0000C000,
    0x00008000
};

const unsigned int g_obj_tex_formats[] = {
    0x00000000,
    0x00000002,
    0x00000003,
    0x00000004,
    0x00000001
};

// <<<<< bss >>>>>
void (*g_obj_tex_data)(void);
unsigned int   g_obj_tex_addr;
unsigned short g_obj_pal_slot;
unsigned int   g_obj_pal_addr;
unsigned short g_obj_sprite_mode;
unsigned short g_obj_tlut_state;
unsigned short g_obj_texel_offset;

// clang-format on

void obj_reset_sprite_state(void)
{
    g_obj_tex_data = obj_reset_sprite_state;
    g_obj_pal_slot = g_obj_sprite_mode = g_obj_tlut_state = 0xFFFF;
    g_obj_texel_offset = 0;
    gSPDisplayList(g_glistp++, g_gfx_data_sprite_init_dl);
    obj_set_sprite_mode(g_sys_real.sprite_override_flags, g_sys_real.sprite_color_r,
                        g_sys_real.sprite_color_g, g_sys_real.sprite_color_b,
                        g_sys_real.sprite_color_a);
}

void obj_init_render_state(void)
{
    gSPDisplayList(g_glistp++, g_gfx_data_sprite_init_dl);
}

void obj_draw_layer(ObjLayer *layer)
{
    Obj *obj;
    short i;

    if (g_sys_real.stop_processing_draw_lists != 1) {
        for (i = 0; i < layer->size; i++) {
            obj = layer->objects[i];
            if (obj->kind & OBJ_HIDDEN) {
                continue;
            }

            switch (obj->kind) {
                case OBJ_KIND_2D:
                    obj_reset_sprite_state();
                    obj_draw_sprite((ObjSprite *)obj);
                    break;

                case OBJ_KIND_SOLID:
                    anime_draw((ObjSolid *)obj);
                    g_obj_tex_data = obj_reset_sprite_state;
                    g_obj_pal_slot = 0xFFFF;
                    break;

                case OBJ_KIND_MOJI:
                    break;

                case OBJ_KIND_BG:
                    g_obj_tex_data = obj_reset_sprite_state;
                    g_obj_pal_slot = 0xFFFF;
                    g_obj_tlut_state = 0xFFFF;
                    break;

                case OBJ_KIND_GBG:
                    gbg_init_render_state();
                    gbgDraw((ObjGbg *)obj);
                    g_obj_tex_data = obj_reset_sprite_state;
                    g_obj_pal_slot = g_obj_tlut_state = 0xFFFF;
                    break;
            }
        }
    }
}

void obj_draw_sprite(ObjSprite *sprite)
{
    ObjSpritePart *part = sprite->parts;
    ObjMoji *moji;
    int clip_x0;
    int clip_y0;
    int x;
    int y;
    unsigned short scaled;
    unsigned short filter;
    int scale_x;
    int scale_y;
    int dir_x;
    int dir_y;
    int tex_w;
    int tex_h;
    int s;
    int t;
    int clip_x0_in;
    int clip_y0_in;
    int clip_x1;
    int clip_y1;
    int clip_x1_in;
    int clip_y1_in;
    int left;
    int top;
    int right;
    int bottom;
    int step;
    int pad;

    if (part == NULL) {
        return;
    }

    clip_x0 = 0;

    if (sprite->attr & SPRITE_ATTR_CLIP) {
        moji = &g_sys_real.mojis[(sprite->attr & SPRITE_ATTR_CLIP_LAYER) >> 4];
        clip_x0 = moji->clip_x0 * 4;
        clip_y0 = moji->clip_y0 * 4;
        clip_x0_in = clip_x0 + 4;
        clip_y0_in = clip_y0 + 4;
        clip_x1 = moji->clip_x1 * 4;
        clip_y1 = moji->clip_y1 * 4;
        clip_x1_in = clip_x1 - 4;
        clip_y1_in = clip_y1 - 4;
    } else {
        clip_y0 = 0;
        clip_x0_in = 4;
        clip_y0_in = 4;
        clip_x1 = (SCREEN_WIDTH - 1) * 4;
        clip_y1 = (SCREEN_HEIGHT - 1) * 4;
        clip_x1_in = (SCREEN_WIDTH - 2) * 4;
        clip_y1_in = (SCREEN_HEIGHT - 2) * 4;
    }

    moji = &g_sys_real.mojis[sprite->attr & SPRITE_ATTR_SCROLL_LAYER];

    if (sprite->attr & SPRITE_ATTR_SCROLL_X) {
        x = sprite->x - moji->scroll_x;
    } else {
        x = sprite->x;
    }

    if (sprite->attr & SPRITE_ATTR_SCROLL_Y) {
        y = sprite->y - moji->scroll_y;
    } else {
        y = sprite->y;
    }

    step = 0x400;

    if (g_sys_real.sprite_override_flags.override_mode == 1) {
        if (g_sys_real.sprite_override_flags.mode == 0) {
            scaled = 0;
            step = 0x1000;
            filter = 1;
        } else {
            scaled = sprite->flags.scaled;
            filter = 0;

            if (g_sys_real.sprite_override_flags.modulate_color == 1) {
                gDPSetPrimColor(g_glistp++, 0, 0, (sprite->r * g_sys_real.sprite_color_r) >> 8,
                                (sprite->g * g_sys_real.sprite_color_g) >> 8,
                                (sprite->b * g_sys_real.sprite_color_b) >> 8,
                                (sprite->a * g_sys_real.sprite_color_a) >> 8);
            }
        }
    } else {
        filter = obj_set_sprite_mode(sprite->flags, sprite->r, sprite->g, sprite->b, sprite->a);
        if (filter == 1) {
            step = 0x1000;
            scaled = 0;
        } else {
            scaled = sprite->flags.scaled;
        }
    }

    if (scaled == 0) {
        scale_x = step;
        scale_y = 0x400;
    } else {
        if (sprite->scale_x <= 1e-6) {
            return;
        }
        if (sprite->scale_y <= 1e-6) {
            return;
        }

        scale_x = 1024.0f / sprite->scale_x;
        scale_y = 1024.0f / sprite->scale_y;
    }

    dir_x = sprite->flags.flip_x ? -1 : 1;
    dir_y = sprite->flags.flip_y ? -1 : 1;

    for (;; part++) {
        if ((part->flags & SPRITE_PART_TEX) == SPRITE_PART_TEX) {
            obj_load_sprite_tex(sprite, &sprite->textures[part->flags & SPRITE_PART_TEX_MASK]);
            tex_w = (1 << sprite->flags.tex_width_shift) << 5;
            tex_h = (1 << sprite->flags.tex_height_shift) << 5;
        }

        if (part->flags & SPRITE_PART_SKIP) {
            if (part->flags & SPRITE_PART_END) {
                return;
            }
            continue;
        }

        if (sprite->flags.flip_x) {
            s = (part->s - tex_w + (part->width << 5)) * dir_x + tex_w - g_obj_texel_offset;
        } else {
            s = part->s - g_obj_texel_offset;
        }

        if (!clip_y0_in) {
        }

        if (sprite->flags.flip_y) {
            t = (part->t - tex_h + (part->height << 5)) * dir_y + tex_h - g_obj_texel_offset;
        } else {
            t = part->t - g_obj_texel_offset;
        }

        if (scaled == 0) {
            if (sprite->flags.flip_x) {
                left = ((part->x + part->width) * dir_x + x) * 4;
                right = (x - filter + part->x * dir_x) * 4;
            } else {
                left = (part->x * dir_x + x) * 4;
                right = left + (part->width - filter) * dir_x * 4;
            }

            if (sprite->flags.flip_y) {
                top = ((part->y + part->height) * dir_y + y) * 4;
                bottom = (y - filter + part->y * dir_y) * 4;
            } else {
                top = (part->y * dir_y + y) * 4;
                bottom = top + (part->height - filter) * dir_y * 4;
            }

            if (left < clip_x0) {
                if (right < clip_x0_in) {
                    if (sprite->attr & SPRITE_ATTR_KILL_OFF_X) {
                        sprite->header.kind = OBJ_KIND_NONE;
                    }

                    goto next;
                }

                s += (clip_x0 - left) << 3;
                left = clip_x0;
            }

            if (top < clip_y0) {
                if (bottom < clip_y0_in) {
                    if (sprite->attr & SPRITE_ATTR_KILL_OFF_Y) {
                        sprite->header.kind = OBJ_KIND_NONE;
                    }

                    goto next;
                }

                t += (clip_y0 - top) << 3;
                top = clip_y0;
            }
        } else {
            if (sprite->flags.flip_x) {
                right = (x + (float)(((dir_x * part->x) << 10) / scale_x)) * 4.0f;
                left = (x + (float)(((dir_x * (part->x + part->width)) << 10) / scale_x)) * 4.0f;
            } else {
                left = (x + (float)(((dir_x * part->x) << 10) / scale_x)) * 4.0f;
                right = (x + (float)(((dir_x * (part->x + part->width)) << 10) / scale_x)) * 4.0f;
            }

            if (sprite->flags.flip_y) {
                bottom = (y + (float)(((dir_y * part->y) << 10) / scale_y)) * 4.0f;
                top = (y + (float)(((dir_y * (part->y + part->height)) << 10) / scale_y)) * 4.0f;
            } else {
                top = (y + (float)(((dir_y * part->y) << 10) / scale_y)) * 4.0f;
                bottom = (y + (float)(((dir_y * (part->y + part->height)) << 10) / scale_y)) * 4.0f;
            }

            if (left < clip_x0) {
                if (right < clip_x0_in) {
                    if (sprite->attr & SPRITE_ATTR_KILL_OFF_X) {
                        sprite->header.kind = OBJ_KIND_NONE;
                    }

                    goto next;
                }

                s += ((clip_x0 - left) * scale_x) >> 7;
                left = clip_x0;
            }

            if (top < clip_y0) {
                if (bottom < clip_y0_in) {
                    if (sprite->attr & SPRITE_ATTR_KILL_OFF_Y) {
                        sprite->header.kind = OBJ_KIND_NONE;
                    }

                    goto next;
                }

                t += ((clip_y0 - top) * scale_y) >> 7;
                top = clip_y0;
            }
        }

        if (right > clip_x1) {
            if (left > clip_x1_in) {
                if (sprite->attr & SPRITE_ATTR_KILL_OFF_X) {
                    sprite->header.kind = OBJ_KIND_NONE;
                }

                goto next;
            }

            right = clip_x1;
        }

        if (bottom > clip_y1) {
            if (top > clip_y1_in) {
                if (sprite->attr & SPRITE_ATTR_KILL_OFF_Y) {
                    sprite->header.kind = OBJ_KIND_NONE;
                }

                goto next;
            }

            bottom = clip_y1;
        }

        gSPTextureRectangle(g_glistp++, left, top, right, bottom, G_TX_RENDERTILE, s, t, scale_x,
                            scale_y);
        gDPPipeSync(g_glistp++);

    next:
        if (part->flags >= SPRITE_PART_END) {
            return;
        }
    }
}

unsigned short obj_set_sprite_mode(ObjSpriteFlags flags, unsigned char r, unsigned char g,
                                   unsigned char b, unsigned char a)
{
    if (flags.mode != g_obj_sprite_mode) {
        g_obj_sprite_mode = flags.mode;
        gSPDisplayList(g_glistp++, g_obj_sprite_mode_dls[g_obj_sprite_mode]);

        if (g_obj_sprite_mode >= 5) {
            g_obj_texel_offset = 0x10;
        } else {
            g_obj_texel_offset = 0;
        }
    }

    if (flags.mode != 0) {
        gDPSetPrimColor(g_glistp++, 0, 0, r, g, b, a);

        if (flags.dither_alpha == 0) {
            gDPSetAlphaCompare(g_glistp++, G_AC_THRESHOLD);
        } else {
            gDPSetAlphaCompare(g_glistp++, G_AC_DITHER);
        }

        return 0;
    }

    return 1;
}

void obj_load_sprite_tex(ObjSprite *sprite, ObjSpriteTex *tex)
{
    int fmt;
    int format_idx;
    int slot;
    int segment;
    unsigned int base;

    if (sprite->pal_slot >= 16) {
        slot = tex->palette;
    } else {
        slot = sprite->pal_slot;
    }

    if (g_obj_tex_data == tex->data && slot == g_obj_pal_slot) {
        return;
    }

    g_obj_tex_data = tex->data;
    g_obj_pal_slot = slot;
    g_obj_tex_addr = (unsigned int)g_obj_tex_data;
    g_obj_pal_addr = (unsigned int)sprite->palette;

    if (tex->wave != 0) {
        segment = rom_wave_get_segment(tex->wave);
        base = wave_uty_get_addr(tex->wave);
        g_obj_tex_addr = (unsigned int)tex->data + base - (segment << 24);
        gSPSegment(g_glistp++, segment, OS_K0_TO_PHYSICAL(base));

        if (sprite->palette != NULL) {
            g_obj_pal_addr = (unsigned int)sprite->palette + base - (segment << 24);
        }
    }

    format_idx = tex->fmt & SPRITE_FMT_TYPE_MASK;
    fmt = g_obj_tex_formats[format_idx];
    gDPSetTextureLUT(g_glistp++, g_obj_tex_tluts[format_idx]);

    switch (tex->fmt & SPRITE_FMT_SIZE_MASK) {
        case SPRITE_FMT_4B:
            if (g_obj_tlut_state != 0) {
                g_obj_tlut_state = 0;
                gDPLoadTLUT_pal256(g_glistp++, g_sys_real.tlut_buf);
            }

            if (slot == 15) {
                gDPLoadTLUT_pal16(g_glistp++, 15, g_obj_pal_addr);
                g_obj_pal_slot = 0;
            }

            gDPLoadTextureBlock_4b(g_glistp++, g_obj_tex_addr, fmt, tex->width, tex->height, slot,
                                   sprite->flags.wrap_s, sprite->flags.wrap_t,
                                   sprite->flags.tex_width_shift, sprite->flags.tex_height_shift,
                                   G_TX_NOLOD, G_TX_NOLOD);
            break;

        case SPRITE_FMT_8B:
        default:
            gDPLoadTLUT_pal256(g_glistp++, g_obj_pal_addr);
            gDPLoadTextureBlock(g_glistp++, g_obj_tex_addr, fmt, G_IM_SIZ_8b, tex->width,
                                tex->height, 0, sprite->flags.wrap_s, sprite->flags.wrap_t,
                                sprite->flags.tex_width_shift, sprite->flags.tex_height_shift,
                                G_TX_NOLOD, G_TX_NOLOD);
            g_obj_pal_slot = g_obj_tlut_state = 0xFFFF;
            break;

        case SPRITE_FMT_16B:
            gDPLoadTextureBlock(g_glistp++, g_obj_tex_addr, fmt, G_IM_SIZ_16b, tex->width,
                                tex->height, 0, sprite->flags.wrap_s, sprite->flags.wrap_t,
                                sprite->flags.tex_width_shift, sprite->flags.tex_height_shift,
                                G_TX_NOLOD, G_TX_NOLOD);
            break;
    }
}

void obj_init_all(void)
{
    obj_init_sprites();
    obj_init_solids();
    obj_init_mojis();
    obj_init_gbgs();
    obj_enable_sort();
}

void obj_init_sprites(void)
{
    ObjSprite *sprite = g_sys_real.sprites;
    int i;

    for (i = 0; i < SPRITE_MAX; i++) {
        obj_init_sprite(sprite);
        sprite++;
        sprite[-1].unk_3c = 0;
    }

    obj_reset_sprite_color();
}

void obj_reset_sprite_color(void)
{
    g_sys_real.sprite_color_a = 0xFF;
    *(unsigned int *)&g_sys_real.sprite_override_flags = 0;
    g_sys_real.sprite_color_b = g_sys_real.sprite_color_a;
    g_sys_real.sprite_color_g = g_sys_real.sprite_color_b;
    g_sys_real.sprite_color_r = g_sys_real.sprite_color_g;
}

void obj_init_sprite_range(int start, int end)
{
    ObjSprite *sprite = &g_sys_real.sprites[start];
    int i;

    for (i = start; i < end; i++) {
        obj_init_sprite(sprite);
        sprite++;
    }
}

void obj_init_sprite(ObjSprite *sprite)
{
    *(unsigned int *)&sprite->flags = 0;
    sprite->header.kind = OBJ_KIND_2D | OBJ_HIDDEN;
    sprite->flags.wrap_s = 1;
    sprite->flags.wrap_t = 1;
    *(int *)&sprite->x = 0;
    sprite->flags.tex_width_shift = 9;
    *(int *)&sprite->y = 0;
    sprite->pal_slot = SPRITE_PAL_NONE;
    sprite->flags.tex_height_shift = 9;
    sprite->attr = 0;
    sprite->header.pri = 0;
    sprite->header.s_pri = 0;
    sprite->parts = NULL;
    sprite->textures = NULL;
    sprite->r = 0xFF;
    sprite->g = 0xFF;
    sprite->b = 0xFF;
    sprite->a = 0xFF;
    sprite->scale_x = 1.0f;
    sprite->scale_y = 1.0f;
}

ObjSprite *obj_find_free_sprite(int group)
{
    int full;
    int i;
    ObjSprite *sprite;

    full = 1;

    for (i = 0, sprite = &g_sys_real.sprites[g_obj_sprite_ranges[group][0]];
         i < g_obj_sprite_ranges[group][1]; i++, sprite++) {
        if (sprite->header.kind == OBJ_KIND_NONE) {
            full = 0;
            break;
        }
    }

    if (full == 1) {
        sprite = NULL;
    }

    return sprite;
}

void obj_init_mojis(void)
{
    ObjMoji *moji = g_sys_real.mojis;
    int i;

    for (i = 0; i < MOJI_MAX; i++) {
        obj_init_moji(moji);
        moji++;
    }
}

void obj_init_moji(ObjMoji *moji)
{
    moji->header.kind = OBJ_KIND_MOJI | OBJ_HIDDEN;
    moji->unk_31 = 0;
    moji->header.pri = 0;
    moji->header.s_pri = 0;
    moji->unk_8 = 0;
    moji->r = 0xFF;
    moji->g = 0xFF;
    moji->b = 0xFF;
    moji->a = 0xFF;
    *(int *)&moji->scroll_x = 0;
    *(int *)&moji->scroll_y = 0;
    moji->unk_14 = 0;
    moji->unk_18 = 0;
    moji->pal_src = 0;
    moji->width = SCREEN_WIDTH;
    moji->height = SCREEN_HEIGHT;
    moji->unk_20 = 1;
    moji->unk_22 = 1;
    moji->unk_30 = 2;
    moji->unk_32 = 0;
    moji->clip_x0 = 0;
    moji->clip_y0 = 0;
    moji->clip_x1 = SCREEN_WIDTH;
    moji->clip_y1 = SCREEN_HEIGHT;
    moji->unk_44 = 0;
    moji->unk_46 = 0;
    moji->unk_48 = 10;
    moji->unk_4a = 7;
}

void obj_init_gbgs(void)
{
    ObjGbg *background = g_sys_real.backgrounds;
    int i;

    for (i = 0; i < GBG_MAX; i++) {
        obj_init_gbg(background);
        background++;
    }
}

void obj_init_gbg(ObjGbg *background)
{
    background->header.kind = OBJ_KIND_GBG | OBJ_HIDDEN;
    background->header.pri = 0;
    background->header.s_pri = 0;
    background->unk_8 = 0;
    background->tex_data = 0;
    background->pal_data = 0;
    background->wave_no = 0;
    background->flags = GBG_PANORAMA | GBG_8B | GBG_CI;
    background->tex_width = SCREEN_WIDTH;
    background->tex_height = SCREEN_HEIGHT;
    background->min_x = 0;
    background->min_y = 0;
    background->max_x = SCREEN_WIDTH - 1;
    background->max_y = SCREEN_HEIGHT - 1;
    background->bits_per_pixel = 8;
    background->u = 0.0f;
    background->v = 0.0f;
    background->x = 0.0f;
    background->y = 0.0f;
    background->w = 0.0f;
    background->h = 0.0f;
}

void obj_init_solids(void)
{
    ObjSolid *solid = g_sys_real.solids;
    int i;

    for (i = 0; i < SOLID_MAX; i++) {
        obj_init_solid(solid);
        solid++;
    }
}

void obj_init_solid_range(int first, int last)
{
    ObjSolid *solid;
    int i;

    solid = &g_sys_real.solids[first];

    for (i = first; i < last + 1; i++) {
        obj_init_solid(solid);
        solid++;
    }
}

void obj_init_solid(ObjSolid *solid)
{
    Obj *next;

    next = solid->header.next;
    *solid = g_obj_solid_default;
    solid->header.next = next;
}

void obj_enable_sort(void)
{
    int i;

    for (i = 0; i < LAYER_MAX; i++) {
        g_sys->layers[i].sort_flags = 1;
    }
}
