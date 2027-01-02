/*
 * Author: Noriyuki Gonda (possible)
 */

#include "sys/gbg.h"
#include "memory_map.h"
#include "sys/sys.h"
#include "sys/wave_uty.h"

// clang-format off

// <<<<< data >>>>>
Gfx g_gbg_init_dl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH),
    gsDPSetTexturePersp(G_TP_NONE),
    gsDPSetTextureDetail(G_TD_CLAMP),
    gsDPSetTextureLOD(G_TL_TILE),
    gsDPSetTextureFilter(G_TF_BILERP),
    gsDPSetTextureConvert(G_TC_FILT),
    gsDPSetCombineMode(G_CC_DECALRGBA, G_CC_DECALRGBA),
    gsDPSetAlphaCompare(G_AC_NONE),
    gsDPSetRenderMode(G_RM_OPA_SURF, G_RM_OPA_SURF2),
    gsDPSetTextureLUT(G_TT_RGBA16),
    gsSPEndDisplayList(),
};

int g_gbg_panorama_x0 = 0;

int g_gbg_panorama_y0 = 0;

int g_gbg_panorama_x1 = SCREEN_WIDTH;

int g_gbg_panorama_y1 = SCREEN_HEIGHT;

// clang-format on

void gbg_init_render_state(void)
{
    static int debug_y1 = SCREEN_HEIGHT;

    if (g_sys->controller[1].btn_pressed & U_JPAD) {
        debug_y1--;
    }
    if (g_sys->controller[1].btn_pressed & D_JPAD) {
        debug_y1++;
    }

    g_gbg_panorama_y1 = debug_y1;
    gDPSetColorImage(g_glistp++, G_IM_FMT_RGBA, G_IM_SIZ_16b, SCREEN_WIDTH,
                     OS_K0_TO_PHYSICAL(g_frame_bufs[g_sys->cur_frame_buf]));
    gSPDisplayList(g_glistp++, g_gbg_init_dl);
}

int gbg_set_panorama_rect(int x0, int y0, int x1, int y1)
{
    if (x0 < 0) {
        return 0;
    }
    if (x1 > SCREEN_WIDTH) {
        return 0;
    }
    if (y0 < 0) {
        return 0;
    }
    if (y1 > SCREEN_HEIGHT) {
        return 0;
    }
    if (x1 < x0) {
        return 0;
    }
    if (y1 < y0) {
        return 0;
    }

    g_gbg_panorama_x0 = x0;
    g_gbg_panorama_y0 = y0;
    g_gbg_panorama_x1 = x1;
    g_gbg_panorama_y1 = y1;

    return 1;
}

void gbgDraw(ObjGbg *background)
{
    if (!(background->flags & GBG_RAW_DATA)) {
        gSPSegment(g_glistp++, FILE_SEGMENT_FIRST, wave_uty_get_addr(background->file_id));
        background->tex_data = (unsigned char *)FILE_SEGMENT_ADDR;
    }

    if (background->tex_data == (unsigned char *)-1) {
        PRINTF(("gbgDraw: undecoded wave %d\n", background->file_id));
        *(volatile int *)-1 = 0;
    }

    background->bits_per_pixel = 8;

    if (background->flags & GBG_4B) {
        background->bits_per_pixel = 4;
    } else if (!(background->flags & GBG_8B)) {
        background->bits_per_pixel = 16;
    }

    if (!(background->flags & GBG_RAW_DATA)) {
        background->pal_data =
            background->tex_data
            + background->tex_width * background->tex_height * background->bits_per_pixel / 8;
    }

    if (background->flags & GBG_PANORAMA) {
        gbg_draw_panorama(background->tex_data, background->pal_data, background->u, background->v);
    } else if (background->flags & GBG_CLIP) {
        gbg_draw_clipped(background);
    } else {
        gbg_draw_wrapped(background);
    }
}

void gbg_draw_panorama(unsigned char *tex_data, unsigned char *pal_data, float u, float v)
{
    float frac = u - (int)u;
    float tex_u;
    float tex_v;
    int x;
    int y;
    int width;
    int height;

    if (u < 0.0f) {
        u += (-(int)u / 1280 + 1) * 640.0f * 2;
        u = u + frac;
    }

    if (1280.0f <= u) {
        u = (int)u % 1280;
        u = u + frac;
    }

    if (240.0f < v) {
        v = 240.0f;
    } else if (v < 0.0f) {
        v = 0.0f;
    }

    gDPLoadTLUT_pal256(g_glistp++, pal_data);

    tex_v = v / 2;
    for (y = g_gbg_panorama_y0; y < g_gbg_panorama_y1; y += 20, tex_v += 10.0f) {
        if (g_gbg_panorama_y1 - 24 < y) {
            height = (g_gbg_panorama_y1 - y + 1) / 2;
        } else {
            height = 12;
        }

        for (x = g_gbg_panorama_x0, tex_u = u / 2; x < g_gbg_panorama_x1; x += 326) {
            if (g_gbg_panorama_x1 - 328 < x) {
                width = (g_gbg_panorama_x1 - x + 1) / 2;
            } else {
                width = 164;
            }

            gbg_draw_panorama_tile(tex_data, tex_u, tex_v, width, height, x, y);
            tex_u += width - 1;
        }
    }
}

void gbg_draw_panorama_tile(unsigned char *tex_data, float u, float v, int width, int height, int x,
                            int y)
{
    int uls;
    int ult;

    uls = u;
    ult = v;

    if (width + u - 2 - 1 > 640.0f) {
        gDPLoadTextureTile(g_glistp++, tex_data, G_IM_FMT_CI, G_IM_SIZ_8b, 640, 0, uls, ult, 640,
                           ult + height - 1, 0, G_TX_CLAMP, G_TX_CLAMP, 0, 0, 0, 0);
        gSPTextureRectangle(g_glistp++, x << 2, y << 2, (x + (640 - uls) * 2 - 1) << 2,
                            (y + height * 2 - 1) << 2, G_TX_RENDERTILE, (int)(u * 32),
                            (int)(v * 32), 0x200, 0x200);
        gDPLoadTextureTile(g_glistp++, tex_data, G_IM_FMT_CI, G_IM_SIZ_8b, 640, 0, 0, ult,
                           uls + width - 641, ult + height - 1, 0, G_TX_WRAP, G_TX_CLAMP, 0, 0, 0,
                           0);
        gSPTextureRectangle(g_glistp++, (x + (640 - uls) * 2 - 2) << 2, y << 2,
                            (x + width * 2 - 1) << 2, (y + height * 2 - 1) << 2, G_TX_RENDERTILE,
                            (int)(u * 32) - (uls << 5), (int)(v * 32), 0x200, 0x200);
    } else {
        gDPLoadTextureTile(g_glistp++, tex_data, G_IM_FMT_CI, G_IM_SIZ_8b, 640, 0, uls, ult,
                           uls + width - 1, ult + height - 1, 0, G_TX_CLAMP, G_TX_CLAMP, 0, 0, 0,
                           0);
        gSPTextureRectangle(g_glistp++, x << 2, y << 2, (x + width * 2 - 1) << 2,
                            (y + height * 2 - 1) << 2, G_TX_RENDERTILE, (int)(u * 32),
                            (int)(v * 32), 0x200, 0x200);
    }
}

void gbg_draw_clipped(ObjGbg *background)
{
    int x = background->x;
    int top = background->y;
    int u = background->u;
    int v = background->v;
    int next;
    int rows = 2048.0f / background->w;
    int y;

    gbg_set_render_state(background);

    for (y = top; y < (int)background->h + top; y += rows) {
        next = y + rows;
        if ((int)background->h + top < next) {
            rows = (int)background->h + top - y;
            next = y + rows;
        }

        gbg_draw_clipped_strip(x, y, u, v, (int)background->w, rows, background);
        v += rows;
    }
}

void gbg_draw_clipped_strip(int x, int y, int u, int v, int width, int height, ObjGbg *background)
{
    int diff;
    int n;

    if (u < 0) {
        n = -u / background->tex_width + 1;
        u += n * background->tex_width;
    }

    u %= background->tex_width;

    if (v < 0) {
        n = -v / background->tex_height + 1;
        v += n * background->tex_height;
    }

    v %= background->tex_height;

    if (x < background->min_x) {
        diff = background->min_x - x;
        x = background->min_x;
        u += diff;
        width -= diff;
    }

    if (x < background->max_x) {
        if (!(x + width < background->max_x)) {
            width = background->max_x - x;
        }

        if (y < background->min_y) {
            diff = background->min_y - y;
            y = background->min_y;
            v += diff;
            height -= diff;
        }

        if (y < background->max_y) {
            if (!(y + height < background->max_y)) {
                height = background->max_y - y;
            }

            gbg_draw_tile(x, y, u, v, width, height, background);
        }
    }
}

void gbg_draw_tile(int x, int y, int u, int v, int width, int height, ObjGbg *background)
{
    int fmt;

    if (background->flags & GBG_CI) {
        fmt = G_IM_FMT_CI;
    } else if (background->flags & GBG_IA) {
        fmt = G_IM_FMT_IA;
    } else {
        fmt = G_IM_FMT_RGBA;
    }

    if (background->flags & GBG_4B) {
        gDPLoadTextureTile_4b(g_glistp++, background->tex_data, G_IM_FMT_CI, background->tex_width,
                              background->tex_height, u, v, u + width - 1, v + height - 1, 0,
                              G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK,
                              G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
    } else if (background->flags & GBG_8B) {
        gDPLoadTextureTile(g_glistp++, background->tex_data, fmt, G_IM_SIZ_8b,
                           background->tex_width, background->tex_height, u, v, u + width - 1,
                           v + height - 1, 0, G_TX_NOMIRROR | G_TX_CLAMP,
                           G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD,
                           G_TX_NOLOD);
    } else {
        gDPLoadTextureTile(g_glistp++, background->tex_data, G_IM_FMT_RGBA, G_IM_SIZ_16b,
                           background->tex_width, background->tex_height, u, v, u + width - 1,
                           v + height - 1, 0, G_TX_NOMIRROR | G_TX_CLAMP,
                           G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD,
                           G_TX_NOLOD);
    }

    gSPTextureRectangle(g_glistp++, x << 2, y << 2, (x + width) << 2, (y + height) << 2,
                        G_TX_RENDERTILE, u << 5, v << 5, 0x0400, 0x0400);
}

void gbg_draw_wrapped(ObjGbg *background)
{
    int x = background->x;
    int y = background->y;
    int u = background->u;
    int v = background->v;
    int rows = 2048 / (int)background->w;
    int row;
    int n;

    if (u < 0) {
        n = -u / background->tex_width + 1;
        u += n * background->tex_width;
    }

    u %= background->tex_width;

    if (v < 0) {
        n = -v / background->tex_height + 1;
        v += n * background->tex_height;
    }

    v %= background->tex_height;

    gbg_set_render_state(background);

    if (background->tex_height < (int)background->h + v) {
        for (row = v; row < background->tex_height; row += rows, y += rows) {
            if (background->tex_height < row + rows) {
                gbg_draw_wrapped_strip(x, y, u, row, (int)background->w,
                                       rows - (row + rows - background->tex_height), background);
                v -= row + rows - background->tex_height;
                y -= row + rows - background->tex_height;
            } else {
                gbg_draw_wrapped_strip(x, y, u, row, (int)background->w, rows, background);
            }
        }

        for (row = 0; row < (int)background->h + v - background->tex_height;
             row += rows, y += rows) {
            gbg_draw_wrapped_strip(x, y, u, row, (int)background->w, rows, background);
        }
    } else {
        for (row = v; row < (int)background->h + v; row += rows, y += rows) {
            gbg_draw_wrapped_strip(x, y, u, row, (int)background->w, rows, background);
        }
    }
}

void gbg_draw_wrapped_strip(int x, int y, int u, int v, int width, int height, ObjGbg *background)
{
    if (background->tex_width < (int)background->w + u) {
        gbg_draw_tile(x, y, u, v, background->tex_width - u, height, background);
        gbg_draw_tile(x + (background->tex_width - u), y, 0, v, width - (background->tex_width - u),
                      height, background);
    } else {
        gbg_draw_tile(x, y, u, v, (int)background->w, height, background);
    }
}

void gbg_set_render_state(ObjGbg *background)
{
    gSPDisplayList(g_glistp++, g_gbg_init_dl);

    if (background->flags & GBG_XLU) {
        gDPSetPrimColor(g_glistp++, 0, 0, 255, 255, 255, background->alpha);
        gDPSetRenderMode(g_glistp++, G_RM_XLU_SURF, G_RM_XLU_SURF2);

        if (background->flags & GBG_CUTOUT) {
            gDPSetCombineLERP(g_glistp++, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, TEXEL0,
                              TEXEL0, 0, PRIMITIVE, 0);
            gDPSetAlphaCompare(g_glistp++, G_AC_THRESHOLD);
            gDPSetBlendColor(g_glistp++, 0, 0, 0, 1);
        } else {
            gDPSetCombineLERP(g_glistp++, 0, 0, 0, TEXEL0, 0, 0, 0, PRIMITIVE, 0, 0, 0, TEXEL0, 0,
                              0, 0, PRIMITIVE);
        }
    } else if (background->flags & GBG_CUTOUT) {
        gDPSetRenderMode(g_glistp++, G_RM_TEX_EDGE, G_RM_TEX_EDGE2);
        gDPSetAlphaCompare(g_glistp++, G_AC_THRESHOLD);
        gDPSetBlendColor(g_glistp++, 0, 0, 0, 1);
    }

    gDPSetTextureFilter(g_glistp++, G_TF_POINT);

    if (background->flags & GBG_CI) {
        if (background->flags & GBG_8B) {
            gDPLoadTLUT_pal256(g_glistp++, background->pal_data);
        } else {
            gDPLoadTLUT_pal16(g_glistp++, 0, background->pal_data);
        }
    } else {
        gDPSetTextureLUT(g_glistp++, G_TT_NONE);
    }
}
