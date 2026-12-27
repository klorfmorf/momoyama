/*
 * Author: unknown
 */

#include "showtitle/showtitle_stamp.h"

static unsigned char stamp_tex[960];
static unsigned short stamp_pal[16];

// clang-format off

// <<<<< data >>>>>
static Gfx dl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_COPY),
    gsDPPipelineMode(G_PM_NPRIMITIVE),
    gsDPSetTextureLOD(G_TL_TILE),
    gsDPSetTextureDetail(G_TD_CLAMP),
    gsDPSetCombineMode(G_CC_DECALRGB, G_CC_DECALRGB),
    gsDPSetTexturePersp(G_TP_NONE),
    gsDPSetTextureLOD(G_TL_TILE),
    gsDPSetTextureFilter(G_TF_POINT),
    gsDPSetTextureConvert(G_TC_FILT),
    gsDPSetTextureLUT(G_TT_RGBA16),
    gsDPPipeSync(),
    gsDPLoadTLUT_pal16(0, stamp_pal),
    gsDPLoadTextureBlock_4b(stamp_tex, G_IM_FMT_CI, 48, 40, 0, G_TX_NOMIRROR | G_TX_WRAP,
                            G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD),
    gsDPPipeSync(),
    gsSPTextureRectangle(240 << 2, 170 << 2, 287 << 2, 209 << 2, G_TX_RENDERTILE, 0, 0, 4 << 10, 1 << 10),
    gsSPEndDisplayList(),
};

static unsigned char stamp_tex[] = {
#include "tex/showtitle_obj/I4_showtitle_stamp.inc.c"
};

#include "showtitle/showtitle_stamp_pal.inc.c"
// clang-format on

Gfx *showtitle_stamp_draw(Gfx *gfx)
{
    gSPDisplayList(gfx++, dl);
    return gfx;
}
