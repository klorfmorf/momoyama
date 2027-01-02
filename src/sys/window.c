/*
 * Author: Noriyuki Gonda (possible)
 */

#include "sys/window.h"
#include "sys/amem.h"
#include "sys/math.h"
#include "sys/sys.h"
#include "sys/window_effect.h"

// clang-format off

// <<<<< data >>>>>
#if !defined(JAPAN_0) && !defined(JAPAN_1)
unsigned char g_window_char_widths[96] = {
    0x08, 0x02, 0x06, 0x07, 0x02, 0x07, 0x02, 0x03, 0x06, 0x05, 0x06, 0x06, 0x03, 0x06, 0x02, 0x07,
    0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x04, 0x02, 0x06, 0x06, 0x08, 0x06,
    0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07,
    0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x06, 0x02, 0x05, 0x07, 0x02,
    0x02, 0x06, 0x06, 0x06, 0x06, 0x06, 0x05, 0x06, 0x06, 0x04, 0x05, 0x06, 0x04, 0x08, 0x06, 0x06,
    0x06, 0x06, 0x06, 0x06, 0x05, 0x06, 0x06, 0x08, 0x06, 0x06, 0x06, 0x02, 0x02, 0x02, 0x02, 0x02,
};
#endif

unsigned char g_window_large_tex[] = {
#include "tex/main/I4_window_large.inc.c"
};

unsigned char g_window_small_tex[] = {
#include "tex/main/I4_window_small.inc.c"
};

unsigned char g_window_medium_tex[] = {
#include "tex/main/I4_window_medium.inc.c"
};

unsigned int g_window_pal_0[8] = {
    0x20810843, 0x72014101, 0x044F0181, 0x0513040D, 0x03CD03CB, 0x038B0349, 0x03070000, 0x00000000,
};

unsigned int g_window_pal_1[8] = {
    0x18810843, 0x00007241, 0x4941044F, 0x01810513, 0x040D03CD, 0x03CB038B, 0x03490307, 0x00000000,
};

unsigned int g_window_pal_2[8] = {
    0x20810843, 0x72014101, 0x02AD008F, 0x0331026B, 0x022901E7, 0x01A501A3, 0x01A30000, 0x00000000,
};

unsigned int g_window_pal_3[8] = {
    0x20810843, 0x72014101, 0x88132089, 0x98158015, 0x78137013, 0x68116011, 0x58110000, 0x00000000,
};

WindowStyle g_window_styles[12] = {
    { g_window_large_tex, g_window_pal_0, 256, 8, 9, 192, 192, 192, 170 },
    { g_window_large_tex, g_window_pal_0, 256, 8, 9, 192, 192, 192, 170 },
    { g_window_medium_tex, g_window_pal_1, 256, 8, 7, 192, 192, 192, 170 },
    { g_window_medium_tex, g_window_pal_1, 256, 8, 7, 192, 192, 192, 170 },
    { g_window_small_tex, g_window_pal_1, 256, 8, 5, 192, 192, 192, 170 },
    { g_window_small_tex, g_window_pal_1, 256, 8, 5, 192, 192, 192, 170 },
    { g_window_large_tex, g_window_pal_2, 256, 8, 9, 192, 192, 192, 170 },
    { g_window_large_tex, g_window_pal_2, 256, 8, 9, 192, 192, 192, 170 },
    { g_window_large_tex, g_window_pal_3, 256, 8, 9, 192, 192, 192, 170 },
    { g_window_large_tex, g_window_pal_3, 256, 8, 9, 192, 192, 192, 170 },
    { g_window_large_tex, g_window_pal_0, 256, 8, 9, 192, 192, 192, 0 },
    { g_window_large_tex, g_window_pal_0, 256, 8, 9, 192, 192, 192, 0 },
};

unsigned char g_window_font[] = {
#include "tex/main/I4_font.inc.c"
};

#if defined(JAPAN_0) || defined(JAPAN_1)
Vtx g_window_char_vtx[4] = {
    { { { -6, -6, 0 }, 0, { -32, 720 }, { 0xFF, 0x10, 0x10, 0xFF } } },
    { { { -6, 6, 0 }, 0, { -32, -48 }, { 0x00, 0xFF, 0xFF, 0xFF } } },
    { { { 6, 6, 0 }, 0, { 736, -48 }, { 0x10, 0x10, 0xFF, 0xFF } } },
    { { { 6, -6, 0 }, 0, { 736, 720 }, { 0x10, 0xFF, 0x10, 0xFF } } },
};

Vtx g_window_half_char_vtx[4] = {
    { { { -3, -6, 0 }, 0, { -32, 720 }, { 0xFF, 0x10, 0x10, 0xFF } } },
    { { { -3, 6, 0 }, 0, { -32, -48 }, { 0x00, 0xFF, 0xFF, 0xFF } } },
    { { { 3, 6, 0 }, 0, { 352, -48 }, { 0x10, 0x10, 0xFF, 0xFF } } },
    { { { 3, -6, 0 }, 0, { 352, 720 }, { 0x10, 0xFF, 0x10, 0xFF } } },
};

unsigned int g_window_font_pal_white[16] = {
    0x0000FFFF, 0x84210001, 0x0000FFFF, 0x84210001, 0x0000FFFF, 0x84210001, 0x0000FFFF, 0x84210001,
    0x00000000, 0x00000000, 0xFFFFFFFF, 0xFFFFFFFF, 0x84218421, 0x84218421, 0x00000000, 0x00000000,
};

unsigned int g_window_font_pal_yellow[16] = {
    0x0000FFC1, 0xFA010001, 0x0000FFC1, 0xFA010001, 0x0000FFC1, 0xFA010001, 0x0000FFC1, 0xFA010001,
    0x00000000, 0x00000000, 0xFFC1FFC1, 0xFFC1FFC1, 0xFA01FA01, 0xFA01FA01, 0x00000000, 0x00000000,
};

unsigned int g_window_font_pal_red[16] = {
    0x0000FA11, 0xC0010001, 0x0000FA11, 0xC0010001, 0x0000FA11, 0xC0010001, 0x0000FA11, 0xC0010001,
    0x00000000, 0x00000000, 0xFA11FA11, 0xFA11FA11, 0xC001C001, 0xC001C001, 0x00000000, 0x00000000,
};

unsigned int g_window_font_pal_blue[16] = {
    0x0000633F, 0x003F0001, 0x0000633F, 0x003F0001, 0x0000633F, 0x003F0001, 0x0000633F, 0x003F0001,
    0x00000000, 0x00000000, 0x633F633F, 0x633F633F, 0x003F003F, 0x003F003F, 0x00000000, 0x00000000,
};

unsigned int g_window_font_pal_green[16] = {
    0x000007C1, 0x06010001, 0x000007C1, 0x06010001, 0x000007C1, 0x06010001, 0x000007C1, 0x06010001,
    0x00000000, 0x00000000, 0x07C107C1, 0x07C107C1, 0x06010601, 0x06010601, 0x00000000, 0x00000000,
};
#else
Vtx g_window_char_vtx[4] = {
    { { { -4, -4, 0 }, 0, { -32, 464 }, { 0xFF, 0x10, 0x10, 0xFF } } },
    { { { -4, 4, 0 }, 0, { -32, -48 }, { 0x00, 0xFF, 0xFF, 0xFF } } },
    { { { 4, 4, 0 }, 0, { 480, -48 }, { 0x10, 0x10, 0xFF, 0xFF } } },
    { { { 4, -4, 0 }, 0, { 480, 464 }, { 0x10, 0xFF, 0x10, 0xFF } } },
};

Vtx g_window_half_char_vtx[4] = {
    { { { -4, -4, 0 }, 0, { -32, 464 }, { 0xFF, 0x10, 0x10, 0xFF } } },
    { { { -4, 4, 0 }, 0, { -32, -48 }, { 0x00, 0xFF, 0xFF, 0xFF } } },
    { { { 4, 4, 0 }, 0, { 480, -48 }, { 0x10, 0x10, 0xFF, 0xFF } } },
    { { { 4, -4, 0 }, 0, { 480, 464 }, { 0x10, 0xFF, 0x10, 0xFF } } },
};

unsigned int g_window_font_pal_white[16] = {
    0x00005295, 0xA529FFFF, 0x00005295, 0xA529FFFF, 0x00005295, 0xA529FFFF, 0x00005295, 0xA529FFFF,
    0x00000000, 0x00000000, 0x52955295, 0x52955295, 0xA529A529, 0xA529A529, 0xFFFFFFFF, 0xFFFFFFFF,
};

unsigned int g_window_font_pal_yellow[16] = {
    0x0000F901, 0xFB01FFC1, 0x0000F901, 0xFB01FFC1, 0x0000F901, 0xFB01FFC1, 0x0000F901, 0xFB01FFC1,
    0x00000000, 0x00000000, 0xF901F901, 0xF901F901, 0xFB01FB01, 0xFB01FB01, 0xFFC1FFC1, 0xFFC1FFC1,
};

unsigned int g_window_font_pal_red[16] = {
    0x00008001, 0xE109FA11, 0x00008001, 0xE109FA11, 0x00008001, 0xE109FA11, 0x00008001, 0xE109FA11,
    0x00000000, 0x00000000, 0x80018001, 0x80018001, 0xE109E109, 0xE109E109, 0xFA11FA11, 0xFA11FA11,
};

unsigned int g_window_font_pal_blue[16] = {
    0x0000003F, 0x31BF633F, 0x0000003F, 0x31BF633F, 0x0000003F, 0x31BF633F, 0x0000003F, 0x31BF633F,
    0x00000000, 0x00000000, 0x003F003F, 0x003F003F, 0x31BF31BF, 0x31BF31BF, 0x633F633F, 0x633F633F,
};

unsigned int g_window_font_pal_green[24] = {
    0x00000401, 0x070107C1, 0x00000401, 0x070107C1, 0x00000401, 0x070107C1, 0x00000401, 0x070107C1,
    0x00000000, 0x00000000, 0x04010401, 0x04010401, 0x07010701, 0x07010701, 0x07C107C1, 0x07C107C1,
    0xF80107C1, 0x003FFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
};
#endif

Gfx g_window_init_dl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_COPY),
    gsDPSetRenderMode(G_RM_OPA_SURF, G_RM_OPA_SURF2),
    gsSPClearGeometryMode(G_ZBUFFER | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD),
    gsSPSetGeometryMode(G_SHADE | G_SHADING_SMOOTH),
    gsDPSetScissor(G_SC_NON_INTERLACE, 0, 0, 320, 240),
    gsDPSetCombineMode(G_CC_DECALRGB, G_CC_DECALRGB),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetColorDither(G_CD_DISABLE),
    gsDPSetPrimColor(0, 0, 178, 178, 178, 255),
    gsDPSetTextureFilter(G_TF_POINT),
    gsDPSetTextureLOD(G_TL_TILE),
    gsDPSetTextureDetail(G_TD_CLAMP),
    gsDPSetTextureLUT(G_TT_RGBA16),
    gsDPSetTexturePersp(G_TP_NONE),
    gsDPSetTextureConvert(G_TC_FILT),
    gsSPTexture(0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON),
    gsSPEndDisplayList(),
};

unsigned int g_window_unused[6] = {
    0x32323200, 0x32323200, 0xDCDCDC00, 0xDCDCDC00, 0x46460000, 0x00000000,
};

Gfx g_window_frame_dl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetRenderMode(G_RM_XLU_SURF, G_RM_XLU_SURF2),
    gsSPClearGeometryMode(G_ZBUFFER | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD),
    gsSPSetGeometryMode(G_SHADE | G_SHADING_SMOOTH),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetBlendColor(0x00, 0x00, 0x00, 0x01),
    gsDPSetCombineMode(G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM),
    gsDPSetTexturePersp(G_TP_NONE),
    gsDPSetTextureLUT(G_TT_RGBA16),
    gsDPSetTextureFilter(G_TF_BILERP),
    gsSPEndDisplayList(),
};

#if defined(JAPAN_0) || defined(JAPAN_1)
Gfx g_window_text_dl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetRenderMode(G_RM_XLU_SURF, G_RM_XLU_SURF2),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH),
    gsSPSetGeometryMode(G_SHADE | G_CULL_BACK),
    gsDPSetPrimColor(0, 0, 178, 178, 178, 255),
    gsDPSetCombineMode(G_CC_DECALRGBA, G_CC_DECALRGBA),
    gsDPSetBlendColor(0x00, 0x00, 0x00, 0x01),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetTextureFilter(G_TF_BILERP),
    gsDPSetTextureLUT(G_TT_RGBA16),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsDPLoadTLUT_pal256(g_window_font_pal_white),
    gsSPEndDisplayList(),
};
#else
Gfx g_window_text_dl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetColorDither(G_CD_DISABLE),
    gsDPSetRenderMode(G_RM_OPA_SURF, G_RM_OPA_SURF2),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH),
    gsDPSetCombineMode(G_CC_DECALRGBA, G_CC_DECALRGBA),
    gsDPSetBlendColor(0x00, 0x00, 0x00, 0x01),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetTextureFilter(G_TF_POINT),
    gsDPSetTextureLUT(G_TT_RGBA16),
    gsDPSetTexturePersp(G_TP_NONE),
    gsDPLoadTLUT_pal256(g_window_font_pal_white),
    gsSPEndDisplayList(),
};

unsigned char g_window_unused_tex[96] = {
    1, 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 2, 2, 2, 2,
    3, 3, 3, 3, 3, 3, 3, 3, 4, 4, 4, 4, 4, 4, 4, 4,
    1, 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 2, 2, 2, 2,
    3, 3, 3, 3, 3, 3, 3, 3, 4, 4, 4, 4, 4, 4, 4, 4,
    1, 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 2, 2, 2, 2,
    3, 3, 3, 3, 3, 3, 3, 3, 4, 4, 4, 4, 4, 4, 4, 4,
};

Gfx g_window_unused_dl[] = {
    gsDPPipeSync(),
    gsDPSetTextureImage(G_IM_FMT_CI, G_IM_SIZ_8b, 4, g_window_unused_tex),
    gsDPSetTile(G_IM_FMT_CI, G_IM_SIZ_8b, 1, 64, 7, 0, G_TX_WRAP, 0, 0, G_TX_WRAP, 0, 0),
    gsDPLoadSync(),
    gsDPLoadTile(7, 0, 0, 14, 44),
    gsDPPipeSync(),
    gsDPSetTile(G_IM_FMT_CI, G_IM_SIZ_4b, 1, 64, 1, 10, G_TX_WRAP, 0, 0, G_TX_WRAP, 0, 0),
    gsDPSetTileSize(1, 0, 0, 28, 44),
    gsDPSetRenderMode(G_RM_XLU_SURF, G_RM_XLU_SURF2),
    gsDPSetPrimColor(0, 0, 178, 178, 178, 64),
    gsDPSetCombineLERP(0, 0, 0, TEXEL0, 0, 0, 0, PRIMITIVE, 0, 0, 0, TEXEL0, 0, 0, 0, PRIMITIVE),
};
#endif

// <<<<< bss >>>>>
#if !defined(JAPAN_0) && !defined(JAPAN_1)
int          g_window_unused_2[2];
#endif
Window      *g_window_windows[3];
WindowStyle *g_window_style_table;

// clang-format on

void window_init(void)
{
    int i;

    for (i = 0; i < 3; i++) {
        g_window_windows[i] = 0;
    }
}

void window_set_styles(WindowStyle *styles)
{
    g_window_style_table = styles;
}

void window_draw_all(void)
{
    int i;

    for (i = 0; i < 3; i++) {
        window_draw(i);
    }
}

int window_draw(int id)
{
    Window *w = g_window_windows[id];
    WindowEntry *ch;
    int i;
    int bit;
    unsigned long long mask;

    if (w != NULL) {
        w->frames++;
        gSPDisplayList(g_glistp++, g_window_init_dl);
        guOrtho(&w->projection[g_sys->cur_graphics_pool], 0.0f, 320.0f, 240.0f, 0.0f, 0.0f,
                -1000.0f, 1.0f);
        gSPMatrix(g_glistp++, OS_K0_TO_PHYSICAL(&w->projection[g_sys->cur_graphics_pool]),
                  G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);

        switch (w->state) {
            case WINDOW_OPEN_START:
                window_effect_start_open(w);
                break;
            case WINDOW_OPENING:
                window_effect_update_open(w);
                break;
            case WINDOW_OPEN_END:
                window_effect_finish_open(w);
                break;
            case WINDOW_OPEN:
                window_effect_update_pulse(w);
                break;
            case WINDOW_CLOSE_START:
                window_effect_start_close(w);
                break;
            case WINDOW_CLOSING:
                window_effect_update_close(w);
                break;
            default:
                g_window_windows[id] = NULL;
                break;
        }

        if (g_window_windows[id] == NULL) {
            window_clear(id);
            return 0;
        }

        if (w->texture != 0) {
            gSPDisplayList(g_glistp++, g_window_frame_dl);
            gDPSetPrimColor(g_glistp++, 0, 0, g_window_style_table[w->style].r,
                            g_window_style_table[w->style].g, g_window_style_table[w->style].b,
                            g_window_style_table[w->style].a);
            window_draw_frame(w);
        }

        gSPDisplayList(g_glistp++, g_window_text_dl);

#if defined(JAPAN_0) || defined(JAPAN_1)
        w->char_angle += w->char_angle_step;
#endif

        if (w->flags & WINDOW_CLIP) {
            gDPSetScissor(g_glistp++, G_SC_NON_INTERLACE, w->clip_x0 + w->x, w->clip_y0 + w->y,
                          w->clip_x1 + w->x, w->clip_y1 + w->y);
        }

        for (i = 0; i < WINDOW_ENTRY_COUNT; i++) {
            if (w->entries[i].kind != 0) {
                ch = &w->entries[i];
                mask = 1;

                for (bit = 0; bit < 64; bit++) {
                    if (ch->flags & mask) {
                        switch (bit) {
                            case 0:
                                window_effect_update_entry(ch, 1.0f);
                                break;

                            case 1: {
                                int ticks = w->frames;

                                if (!(ticks & 1)) {
                                    if (ticks & 2) {
                                        ch->palette &= ~0x80;
                                    } else {
                                        ch->palette |= 0x80;
                                    }
                                }
                                break;
                            }

                            case 2: {
                                int ticks = w->frames;

                                if (ticks & 1) {
                                    if (ticks & 2) {
                                        ch->palette &= ~1;
                                    } else {
                                        ch->palette |= 1;
                                    }
                                }
                                break;
                            }

                            case 3:
#if defined(JAPAN_0) || defined(JAPAN_1)
                                ch->angle = w->char_angle;
#endif
                                break;

                            case 4:
                                ch->scale_x = w->char_scale;
                                ch->scale_y = w->char_scale;
                                break;

                            case 5:
                            case 6:
                                break;
                        }
                    }

                    mask <<= 1;
                }

                if (!(ch->palette & 0x80)) {
#if defined(JAPAN_0) || defined(JAPAN_1)
                    float mf[4][4];

                    math_mtx_transform(mf, w->x + ch->x, w->y + ch->y, ch->unk_0c,
                                       ch->angle / 360.0f * 400.0f, 0, 0, ch->scale_x, ch->scale_y,
                                       ch->unk_1c);
                    math_mtx_to_fixed(mf, &ch->mtx[g_sys->cur_graphics_pool]);
                    gSPMatrix(g_glistp++, OS_K0_TO_PHYSICAL(&ch->mtx[g_sys->cur_graphics_pool]),
                              G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_PUSH);
                    gDPLoadTextureBlock_4b(g_glistp++, ch->glyph, G_IM_FMT_CI, 16, 16, ch->palette,
                                           G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP,
                                           G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
                    gSPTexture(g_glistp++, 0xAAAA, 0xAAAA, 0, G_TX_RENDERTILE, G_ON);
                    gSPVertex(g_glistp++, g_window_char_vtx, 4, 0);
                    gSP1Quadrangle(g_glistp++, 0, 1, 2, 3, 1);
                    gDPPipeSync(g_glistp++);
                    gSPPopMatrix(g_glistp++, G_MTX_MODELVIEW);
#else
                    int hw = ch->scale_x * 8.0f / 2;
                    int hh = ch->scale_y * 12.0f / 2;

                    gDPLoadTextureTile_4b(g_glistp++, ch->glyph, G_IM_FMT_CI, 8, 12, 0, 0, 7, 11,
                                          ch->palette, G_TX_NOMIRROR | G_TX_WRAP,
                                          G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK,
                                          G_TX_NOLOD, G_TX_NOLOD);

                    gSPTextureRectangle(
                        g_glistp++, (w->x + ch->x - hw) * 4, (w->y + ch->y - hh) * 4,
                        (unsigned int)((w->x + ch->x + 8.0f * ch->scale_x - hw) * 4),
                        (unsigned int)((w->y + ch->y + 12.0f * ch->scale_y - hh) * 4),
                        G_TX_RENDERTILE, 0, 0, (unsigned int)(1024.0f / ch->scale_x),
                        (unsigned int)(1024.0f / ch->scale_y));
                    gDPPipeSync(g_glistp++);
#endif
                }
            }
        }

        osWritebackDCache(w, sizeof(Window));
    }
}

void window_open(int id, int x, int y, int from_x, int from_y, int style, int effect)
{
    int width;
    int strip_height;
    int strip_count;

    if (g_window_windows[id] == NULL) {
        width = g_window_style_table[style].width;
        strip_height = g_window_style_table[style].strip_height;
        strip_count = g_window_style_table[style].strip_count;
        window_display(id, g_window_style_table[style].texture, g_window_style_table[style].palette,
                       WINDOW_CLIP, x, y, from_x, from_y, width, strip_height, strip_count, style,
                       effect);
    }
}

int window_get_motion(int id)
{
    Window *win = g_window_windows[id];
    int state;

    if (win != NULL) {
        state = win->state;
        if (state == WINDOW_OPEN_START) {
            return 1;
        }
        if (win->state == WINDOW_OPENING) {
            return 1;
        }
        if (win->state == WINDOW_OPEN_END) {
            return 1;
        }
        if (win->state == WINDOW_CLOSE_START) {
            return 2;
        }
        if (win->state == WINDOW_CLOSING) {
            return 2;
        }
    }

    return 0;
}

void window_close(int id)
{
    Window *w = g_window_windows[id];

    if (w != NULL && w->state == WINDOW_OPEN) {
        w->state = WINDOW_CLOSE_START;
        w->flags |= WINDOW_CLIP;
    }
}

void window_new_line(int id)
{
    Window *w = g_window_windows[id];

    if (w != NULL) {
        w->cursor_x = 0;
        w->cursor_y += w->line_height;
        w->column = 0;
        w->line++;
    }
}

void window_set_char_advance(int id, int advance)
{
    Window *w = g_window_windows[id];

    if (w != NULL) {
        w->char_advance = advance;
    }
}

void window_enable_blink(int id)
{
    Window *w = g_window_windows[id];

    if (w != NULL) {
        w->char_flags |= WINDOW_CHAR_BLINK;
    }
}

void window_disable_blink(int id)
{
    Window *w = g_window_windows[id];

    if (w != NULL) {
        w->char_flags &= ~WINDOW_CHAR_BLINK;
    }
}

void window_enable_flash(int id)
{
    Window *w = g_window_windows[id];

    if (w != NULL) {
        w->char_flags |= WINDOW_CHAR_FLASH;
    }
}

void window_disable_flash(int id)
{
    Window *w = g_window_windows[id];

    if (w != NULL) {
        w->char_flags &= ~WINDOW_CHAR_FLASH;
    }
}

void window_set_pal(int id, int palette)
{
    Window *w = g_window_windows[id];

    if (w != NULL) {
        w->text_pal = palette;
    }
}

void window_set_char_angle(int id, float angle)
{
    Window *w = g_window_windows[id];

    if (w != NULL) {
#if defined(JAPAN_0) || defined(JAPAN_1)
        w->char_angle = angle;
#endif
    }
}

void window_set_spin(int id, float step)
{
    Window *w = g_window_windows[id];

    if (w != NULL) {
#if defined(JAPAN_0) || defined(JAPAN_1)
        w->char_angle_step = step;
#endif
    }
}

void window_enable_spin(int id)
{
    Window *w = g_window_windows[id];

    if (w != NULL) {
        w->char_flags |= WINDOW_CHAR_SPIN;
    }
}

void window_disable_spin(int id)
{
    Window *w = g_window_windows[id];

    if (w != NULL) {
        w->char_flags &= ~WINDOW_CHAR_SPIN;
    }
}

void window_set_char_scale(int id, float scale)
{
    Window *w = g_window_windows[id];

    if (w != NULL) {
        w->char_scale = scale;
    }
}

void window_enable_char_scale(int id)
{
    Window *w = g_window_windows[id];

    if (w != NULL) {
        w->char_flags |= WINDOW_CHAR_SCALE;
    }
}

void window_disable_char_scale(int id)
{
    Window *w = g_window_windows[id];

    if (w != NULL) {
        w->char_flags &= ~WINDOW_CHAR_SCALE;
    }
}

void window_set_scale(int id, float value)
{
    Window *w = g_window_windows[id];

    if (w != NULL) {
        w->scale = value;
    }
}

void window_display(int id, unsigned char *texture, unsigned int *palette, long long flags, int x,
                    int y, int from_x, int from_y, int width, int strip_height, int strip_count,
                    int style, int effect)
{
    Window *win = amem_alloc(g_sys->memory_blocks, sizeof(Window));

    PRINTF(("window_display: malloc: %08x (%dbytes)\n", win, sizeof(Window)));

    if (win == NULL) {
        osSyncPrintf("MOJI WINDOW MALLOC Booooooo!\n");
        return;
    }

    win->active = 1;
    win->texture = texture;
    win->palette = palette;
    win->flags = flags;
    win->char_flags = 0;
    win->id = id;
    win->text_pal = 0;
    win->state = WINDOW_OPEN_START;
    win->style = style;
    win->effect = effect;
    win->x = x;
    win->y = y;
    win->target_x = x;
    win->target_y = y;
    win->from_x = from_x;
    win->from_y = from_y;
    win->width = width;
    win->strip_height = strip_height;
    win->strip_count = strip_count;
    win->scale = 1.0f;
    win->rest_scale = 1.0f;
    win->scale_speed = 0.0f;
    win->text_left = 10;
    win->text_top = 7;
    win->unk_058 = 0;
    win->unk_05c = 0;
    win->unk_060 = 0;
    win->clip_x0 = 0;
    win->clip_y0 = 0;
    win->clip_x1 = width;
    win->clip_y1 = strip_height * strip_count;
    win->column = 0;
    win->cursor_x = 0;

#if defined(JAPAN_0) || defined(JAPAN_1)
    win->char_advance = 13;
#else
    win->char_advance = 8;
#endif

    win->line = 0;
    win->cursor_y = 0;
    win->line_height = 16;
    win->frames = 0;
    win->unk_07c = 0;

#if defined(JAPAN_0) || defined(JAPAN_1)
    win->char_angle = 0.0f;
    win->char_angle_step = 0.0f;
#endif

    win->char_scale = 1.0f;
    win->unk_08c = 0;
    win->unk_090 = 0;
    g_window_windows[id] = win;
    window_clear_text(id);
}

void window_clear_all(void)
{
    int i;

    for (i = 0; i < 3; i++) {
        window_clear(i);
    }
}

void window_clear(int id)
{
    Window *w;

    if (g_window_windows[id] != NULL) {
        w = g_window_windows[id];
        PRINTF(("window_clear: free: %08x\n", w));
        amem_free(g_sys->memory_blocks, w);
        g_window_windows[id] = NULL;
    }
}

void window_set_clip(int id, int x0, int y0, int x1, int y1)
{
    Window *w = g_window_windows[id];

    if (w != NULL) {
        w->clip_x0 = x0;
        w->clip_y0 = y0;
        w->clip_x1 = x1;
        w->clip_y1 = y1;
    }
}

void window_draw_frame(Window *w)
{
    int i;
    int x;
    int y;
    int left;
    int top;
    unsigned int step;
    float scale;
    float max_x;
    float max_y;
    float x_end;
    float strip_top;
    float strip_bottom;
    float clip_right;
    float clip_bottom;
    int right;
    int bottom;
    int s;
    int t;
    float ulx;
    float uly;
    float lrx;
    float lry;
    float pos_x;
    float pos_y;
    float line_bottom;

    x = w->x;
    y = w->y;
    scale = w->scale;
    left = w->clip_x0 + x;
    top = w->clip_y0 + y;
    right = w->clip_x1 + x;
    bottom = w->clip_y1 + y;
    x_end = w->width + x;

    if (left < 0) {
        left = 0;
    }
    if (top < 0) {
        top = 0;
    }
    if (right < 0) {
        right = 0;
    }
    if (bottom < 0) {
        bottom = 0;
    }

    max_x = 320 / scale;
    max_y = 240 / scale;

    if (max_x < left) {
        left = max_x;
    }
    if (max_y < top) {
        top = max_y;
    }
    if (max_x < right) {
        right = max_x;
    }
    if (max_y < bottom) {
        bottom = max_y;
    }

    pos_x = x;
    pos_y = y;

    for (i = 0; i < w->strip_count; i++) {
        strip_top = w->strip_height * i + y;
        line_bottom = w->strip_height * (i + 1) + y;

        if (right < x) {
            continue;
        }
        if (x_end < left) {
            continue;
        }
        if (line_bottom < top) {
            continue;
        }
        if (bottom < strip_top) {
            continue;
        }

        gDPLoadTLUT_pal16(g_glistp++, 15, w->palette);
        gDPLoadTextureBlock_4b(g_glistp++, w->texture + w->width * w->strip_height * i / 2,
                               G_IM_FMT_CI, w->width, w->strip_height, 15,
                               G_TX_WRAP | G_TX_NOMIRROR, G_TX_WRAP | G_TX_NOMIRROR, G_TX_NOMASK,
                               G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        clip_right = (right - left) * scale + left;
        clip_bottom = (bottom - top) * scale + top;
        step = 1024.0f / scale;
        s = (x < left) ? left - x : 0;
        t = (strip_top < top) ? (int)(top - strip_top) : 0;
        x_end = pos_x;
        x_end += w->width * scale;
        strip_top = pos_y;
        strip_top += w->strip_height * scale * i;
        strip_bottom = pos_y;
        strip_bottom += w->strip_height * scale * (i + 1);
        ulx = (left < x) ? pos_x : left;
        uly = (top < strip_top) ? strip_top : top;
        lrx = (x_end < clip_right) ? x_end : clip_right;
        lry = (strip_bottom < clip_bottom) ? strip_bottom : clip_bottom;
        gSPTextureRectangle(g_glistp++, (int)(ulx * 4.0f), (int)(uly * 4.0f), (int)(lrx * 4.0f),
                            (int)(lry * 4.0f), G_TX_RENDERTILE, s << 5, t << 5, step, step);
    }
}

int window_add_char(int id, int code)
{
    Window *w;
    int x;
    int i;
    int y;

    if (g_window_windows[id] != NULL) {
        w = g_window_windows[id];

        for (i = 0; i < WINDOW_ENTRY_COUNT; i++) {
            if (w->entries[i].kind == 0) {
                x = w->text_left + w->cursor_x;
                y = w->text_top + w->cursor_y;

#if defined(JAPAN_0) || defined(JAPAN_1)
                window_set_entry(id, i, g_window_font + (code / 2) * 128, w->char_flags,
#else
                window_set_entry(id, i, g_window_font + (code / 2) * 48, w->char_flags,
#endif

                                 w->text_pal + (code & 1), x, y, 1.0f);

#if defined(JAPAN_0) || defined(JAPAN_1)
                w->cursor_x += w->char_advance;
#else
                w->cursor_x += g_window_char_widths[code] + 1;
#endif

                w->column++;
                return i;
            }
        }

        return -1;
    }
}

void window_set_entry(int id, int index, unsigned char *glyph, unsigned long long flags,
                      int palette, int x, int y, float scale)
{
    Window *win = g_window_windows[id];
    WindowEntry *e = &win->entries[index];

    if (win != NULL) {
        e->kind = 1;
        e->glyph = glyph;
        e->flags = flags;
        e->palette = palette;

#if defined(JAPAN_0) || defined(JAPAN_1)
        e->x = x + 6;
#else
        e->x = x + 4;
#endif

        e->y = y + 6;
        e->unk_0c = 10;
        e->unk_0e = 0;
        e->unk_10 = 0;
        e->unk_12 = 0;
        e->scale_x = scale;
        e->scale_y = scale;
        e->unk_1c = 1.0f;

#if defined(JAPAN_0) || defined(JAPAN_1)
        e->angle_step = 0;
        e->angle = 0;
#endif

        e->unk_20 = 0;
        e->unk_22 = 0;
    }
}

void window_set_large_entry(int id, int index, unsigned char *glyph, unsigned long long flags,
                            int palette, int x, int y, float scale)
{
    Window *win = g_window_windows[id];
    WindowEntry *e = &win->entries[index];

    if (win != NULL) {
        e->kind = 2;
        e->glyph = glyph;
        e->flags = flags;
        e->palette = palette;

#if defined(JAPAN_0) || defined(JAPAN_1)
        e->x = x + 6;
#else
        e->x = x + 8;
#endif

        e->y = y + 12;
        e->unk_0c = 10;
        e->unk_0e = 0;
        e->unk_10 = 0;
        e->unk_12 = 0;
        e->scale_x = scale;
        e->scale_y = scale;
        e->unk_1c = 1.0f;

#if defined(JAPAN_0) || defined(JAPAN_1)
        e->angle_step = 0;
        e->angle = 0;
#endif

        e->unk_20 = 0;
        e->unk_22 = 0;
    }
}

void window_clear_text(int id)
{
    Window *w;
    int i;

    if (g_window_windows[id] != NULL) {
        w = g_window_windows[id];

        for (i = 0; i < WINDOW_ENTRY_COUNT; i++) {
            window_clear_entry(id, i);
            w->cursor_x = 0;
            w->cursor_y = 0;
            w->column = 0;
            w->line = 0;
        }
    }
}

void window_clear_entry(int id, int index)
{
    Window *win = g_window_windows[id];
#ifdef JAPAN_0
    WindowEntry *e = &win->entries[index];

    if (win != NULL) {
        e->kind = 0;
#else
    WindowEntry *e;

    if (win != NULL) {
        e = win->entries;
        e += index;
        e->kind = 0;
#endif
        e->glyph = NULL;
        e->flags = 0;
        e->palette = 0;
        e->x = 0;
        e->y = 0;
        e->unk_0c = 0;
        e->unk_0e = 0;
        e->unk_10 = 0;
        e->unk_12 = 0;
        e->unk_20 = 0;
        e->unk_22 = 0;
        e->scale_x = 0.0f;
        e->scale_y = 0.0f;
        e->unk_1c = 0.0f;

#if defined(JAPAN_0) || defined(JAPAN_1)
        e->angle_step = 0.0f;
        e->angle = 0.0f;
#endif
    }
}

int window_get_open_mask(void)
{
    int i;
    int ret = 0;

    for (i = 0; i < 3; i++) {
        if (g_window_windows[i] != 0) {
            ret |= 1 << i;
        }
    }

    return ret;
}
