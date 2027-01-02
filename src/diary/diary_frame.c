/*
 * Author: Masahiro Yamamoto
 */

#include "diary/diary_frame.h"
#include "memory_map.h"
#include "diary/gnote.h"
#include "sys/anime.h"
#include "sys/gfx_data.h"
#include "sys/sys.h"

void diary_frame_set_uv(Vtx *vtx, int x, int y, int width, int height)
{
    int s;
    short shift = 6;

    if (vtx == NULL) {
        return;
    }
    if (width > 256) {
        width = 256;
    }
    if (height > 120) {
        height = 120;
    }

    s = ((unsigned int)(g_frame_bufs[g_sys->cur_frame_buf] + (x + y * SCREEN_WIDTH)) & 7) << 5;
    vtx[0].v.tc[1] = height << shift;
    vtx[0].v.tc[0] = s;
    vtx[1].v.tc[0] = s;
    vtx[1].v.tc[1] = 0;
    vtx[2].v.tc[0] = s + (4 << shift);
    vtx[2].v.tc[1] = 2 << shift;
    vtx[3].v.tc[1] = (height - 2) << shift;
    vtx[3].v.tc[0] = s + (4 << shift);
    vtx[4].v.tc[0] = s;
    vtx[4].v.tc[1] = 0;
    vtx[5].v.tc[0] = (width << shift) + s;
    vtx[5].v.tc[1] = 0;
    vtx[6].v.tc[0] = ((width - 2) << shift) + s;
    vtx[6].v.tc[1] = 4 << shift;
    vtx[7].v.tc[0] = s + (2 << shift);
    vtx[7].v.tc[1] = 4 << shift;
    vtx[8].v.tc[1] = (height - 2) << shift;
    vtx[8].v.tc[0] = s;
    vtx[9].v.tc[0] = s;
    vtx[9].v.tc[1] = 2 << shift;
    vtx[10].v.tc[0] = s + (4 << shift);
    vtx[10].v.tc[1] = 0;
    vtx[11].v.tc[0] = s + (4 << shift);
    vtx[11].v.tc[1] = height << shift;
    vtx[12].v.tc[0] = (width << shift) + s;
    vtx[12].v.tc[1] = 4 << shift;
    vtx[13].v.tc[0] = s;
    vtx[13].v.tc[1] = 4 << shift;
    vtx[14].v.tc[1] = 8 << shift;
    vtx[14].v.tc[0] = s + (2 << shift);
    vtx[15].v.tc[1] = 8 << shift;
    vtx[15].v.tc[0] = ((width - 2) << shift) + s;
    ANIME_WRITEBACK(vtx, &vtx[15].v.tc[1]);
}

Gfx *diary_frame_grab_edge(Gfx *gfx, int row, int x, int y, int width, int height)
{
    int lrs = width - 1;
    int lrt;

    if (y + height - 1 >= SCREEN_HEIGHT) {
        lrt = SCREEN_HEIGHT - 1 - y;
    } else {
        lrt = height - 1;
    }

    gDPLoadTextureTile(gfx++,
                       ((unsigned int)g_frame_bufs[g_sys->cur_frame_buf]
                        + (x + y * SCREEN_WIDTH) * sizeof(unsigned short))
                           & ~7,
                       G_IM_FMT_RGBA, G_IM_SIZ_16b, SCREEN_WIDTH, SCREEN_HEIGHT, 0, 0, lrs, lrt, 0,
                       G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
    gSPTextureRectangle(gfx++, 0, (height * row) << 2, lrs << 2, (height * row + height - 1) << 2,
                        G_TX_RENDERTILE, 0, 0, 4 << 10, 1 << 10);
    return gfx;
}

Gfx *diary_frame_draw(Gfx *gfx, Vtx *vtx, int x, int y, int width, int height,
                      unsigned short *buffer)
{
    int right;
    int bottom;
    unsigned int image;
    unsigned short *texture;

    if (vtx == NULL) {
        gSPEndDisplayList(gfx);
        return gfx;
    }

    gSPDisplayList(gfx++, g_gnote_copy_mode_dl);
    image = OS_K0_TO_PHYSICAL(buffer);
    gDPSetColorImage(gfx++, G_IM_FMT_RGBA, g_sys->frame_buf_bits_per_pixel, 8, image);
    gfx = diary_frame_grab_edge(gfx, 0, x, y, 8, 120);
    right = x + width - 4;
    gfx = diary_frame_grab_edge(gfx, 1, right, y, 8, 120);
    gDPSetColorImage(gfx++, G_IM_FMT_RGBA, g_sys->frame_buf_bits_per_pixel, 256, image);
    gfx = diary_frame_grab_edge(gfx, 2, x, y, 256, 8);
    bottom = y + height - 8;
    gfx = diary_frame_grab_edge(gfx, 3, x, bottom, 256, 8);
    gSPDisplayList(gfx++, g_gfx_data_lit_opa_dl);
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gDPSetColorImage(gfx++, G_IM_FMT_RGBA, g_sys->frame_buf_bits_per_pixel, SCREEN_WIDTH,
                     OS_K0_TO_PHYSICAL(g_frame_bufs[g_sys->cur_frame_buf]));
    gSPClearGeometryMode(gfx++, G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR);
    gSPSetGeometryMode(gfx++, G_LIGHTING | G_CULL_BACK);
    gSPTexture(gfx++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
    gDPSetTextureLOD(gfx++, G_TL_TILE);
    gDPSetTextureDetail(gfx++, G_TD_CLAMP);
    gDPSetTextureLUT(gfx++, G_TT_NONE);
    gDPSetTextureFilter(gfx++, G_TF_BILERP);
    gDPSetCombineLERP(gfx++, PRIMITIVE, 0, SHADE, TEXEL0, 0, 0, 0, TEXEL0, PRIMITIVE, 0, SHADE,
                      TEXEL0, 0, 0, 0, TEXEL0);
    gDPSetPrimColor(gfx++, 0, 0, 16, 16, 16, 255);
    gDPPipeSync(gfx++);

    texture = buffer + 960;
    gDPLoadTextureBlock(gfx++, texture, G_IM_FMT_RGBA, G_IM_SIZ_16b, 8, 120, 0, G_TX_CLAMP,
                        G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
    gSPVertex(gfx++, &vtx[8], 4, 0);
    gSP2Triangles(gfx++, 2, 1, 0, 0, 3, 2, 0, 0);
    gDPPipeSync(gfx++);

    texture = buffer + 4096;
    gDPLoadTextureBlock(gfx++, texture, G_IM_FMT_RGBA, G_IM_SIZ_16b, 256, 8, 0, G_TX_CLAMP,
                        G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
    gSPVertex(gfx++, &vtx[4], 4, 0);
    gSP2Triangles(gfx++, 2, 1, 0, 0, 3, 2, 0, 0);
    gDPSetCombineMode(gfx++, G_CC_MODULATEIDECALA, G_CC_MODULATEIDECALA);
    gDPPipeSync(gfx++);

    texture = buffer;
    gDPLoadTextureBlock(gfx++, texture, G_IM_FMT_RGBA, G_IM_SIZ_16b, 8, 120, 0, G_TX_CLAMP,
                        G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
    gSPVertex(gfx++, &vtx[0], 4, 0);
    gSP2Triangles(gfx++, 2, 1, 0, 0, 3, 2, 0, 0);
    gDPPipeSync(gfx++);

    texture = buffer + 6144;
    gDPLoadTextureBlock(gfx++, texture, G_IM_FMT_RGBA, G_IM_SIZ_16b, 256, 8, 0, G_TX_CLAMP,
                        G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
    gSPVertex(gfx++, &vtx[12], 4, 0);
    gSP2Triangles(gfx++, 2, 1, 0, 0, 3, 2, 0, 0);
    gSPEndDisplayList(gfx);

    return gfx;
}
