/*
 * Author: Masahiro Yamamoto
 */

#include "enemy_tlb/staff_roll.h"
#include "math_types.h"
#include "memory_map.h"
#include "save_flags.h"
#include "segments.h"
#include "tfade_work.h"
#include "enemy_tlb/door.h"
#include "douchu/pl_change.h"
#include "douchu/pl_init.h"
#include "douchu/pl_input.h"
#include "enemy/ene_util.h"
#include "sys/amem.h"
#include "sys/anime.h"
#include "sys/demo.h"
#include "sys/flag.h"
#include "sys/joypad.h"
#include "sys/obj.h"
#include "sys/pak.h"
#include "sys/play.h"
#include "sys/save.h"
#include "sys/sd_main.h"
#include "sys/sys.h"
#include "sys/tsk.h"
#include "sys/warp.h"
#include "sys/wave_uty.h"
#include "sys/yamamoto.h"
#include "files/enums.h"
#include "gfx/ending_photo/ending_photo.h"
#include "gfx/staff_0/staff_0.h"
#include "gfx/staff_1/staff_1.h"
#include "gfx/staff_10/staff_10.h"
#include "gfx/staff_11/staff_11.h"
#include "gfx/staff_12/staff_12.h"
#include "gfx/staff_13/staff_13.h"
#include "gfx/staff_14/staff_14.h"
#include "gfx/staff_15/staff_15.h"
#include "gfx/staff_16/staff_16.h"
#include "gfx/staff_17/staff_17.h"
#include "gfx/staff_18/staff_18.h"
#include "gfx/staff_19/staff_19.h"
#include "gfx/staff_2/staff_2.h"
#include "gfx/staff_20/staff_20.h"
#include "gfx/staff_21/staff_21.h"
#include "gfx/staff_22/staff_22.h"
#include "gfx/staff_23/staff_23.h"
#include "gfx/staff_24/staff_24.h"
#include "gfx/staff_25/staff_25.h"
#include "gfx/staff_26/staff_26.h"
#include "gfx/staff_27/staff_27.h"
#include "gfx/staff_28/staff_28.h"
#include "gfx/staff_29/staff_29.h"
#include "gfx/staff_3/staff_3.h"
#include "gfx/staff_30/staff_30.h"
#include "gfx/staff_31/staff_31.h"
#include "gfx/staff_32/staff_32.h"
#include "gfx/staff_4/staff_4.h"
#include "gfx/staff_5/staff_5.h"
#include "gfx/staff_6/staff_6.h"
#include "gfx/staff_7/staff_7.h"
#include "gfx/staff_8/staff_8.h"
#include "gfx/staff_9/staff_9.h"
#include "gfx/status_uni_tex/status_uni_tex.h"

typedef enum MagicStep {
    MAGIC_INIT_STEP = 0,
    MAGIC_NONE_STEP = 1,
    MAGIC_REC_WAIT_STEP = 2,
    MAGIC_PAUSE_STEP = 3,
    MAGIC_PICTURE_STEP = 4,
    MAGIC_FADE_STEP = 5,
    MAGIC_NEXT_SCENE_STEP = 6,
    MAGIC_CAT_COUNT_STEP = 7,
    MAGIC_START_WAIT_STEP = 8,
    MAGIC_LEAVE_STEP = 9
} MagicStep;

typedef enum KnekoState { KNEKO_COUNT = 0, KNEKO_COUNTED = 1, KNEKO_ALL_FOUND = 2 } KnekoState;

// clang-format off

// <<<<< data >>>>>
SceneEntry g_staff_roll_scenes[14] = {
    { 0, 0, 0, 0, -84, 0, 0, -75, 68, 0x200, 0x200, { 0 }, FILE_RAM_START(demo_keys_84), FILE_DEMO_KEYS_84 },
    { 3, 0, 2, 0, 345, 2, -72, 130, 186, 0x300, 0, { 0 }, FILE_RAM_START(demo_keys_345), FILE_DEMO_KEYS_345 },
    { 2, 2, 2, 0, 389, 1, -161, 0, 210, 0x200, 0, { 0 }, FILE_RAM_START(demo_keys_389), FILE_DEMO_KEYS_389 },
    { 1, 4, 2, 0, 89, 0, -12, -99, 191, 0x100, 0, { 0 }, FILE_RAM_START(demo_keys_89), FILE_DEMO_KEYS_89 },
    { 4, 6, 2, 0, -3 },
    { 3, 8, 2, 0, -4 },
    { 2, 10, 2, 0, -85, 0, 34, -99, -20, 0x100, 0, { 0 }, FILE_RAM_START(demo_keys_85), FILE_DEMO_KEYS_85 },
    { 1, 12, 2, 0, -344, 3, 0, -46, -553, 0, 0, { 0 }, FILE_RAM_START(demo_keys_344), FILE_DEMO_KEYS_344 },
    { 3, 14, 2, 0, -383, 2, -160, 98, 167, 0x100, 0, { 0 }, FILE_RAM_START(demo_keys_383), FILE_DEMO_KEYS_383 },
    { 4, 16, 2, 0, 197, 1, 24, -119, 410, 0x200, 0, { 0 }, FILE_RAM_START(demo_keys_197), FILE_DEMO_KEYS_197 },
    { 0, 18, 1, 0, -387, 3, 63, 35, -7, 0x100, 0, { 0 }, FILE_RAM_START(demo_keys_387), FILE_DEMO_KEYS_387 },
    { 5, 19, 3, 0, -483, 0, -25, -40, 13, 0, 0, { 0 }, FILE_RAM_START(demo_keys_483), FILE_DEMO_KEYS_483 },
    { 1, 22, 1, 0, -1 },
    { 0, 23, 10, 0, -2 },
};

PictureDesc g_staff_roll_pictures[33] = {
#if defined(JAPAN_0) || defined(JAPAN_1)
    { 160, 50, 134, 13, (int)g_staff_0_tex_1, 0, FILE_STAFF_0 },
    { 160, 50, 116, 34, (int)g_staff_1_tex_1, 0, FILE_STAFF_1 },
    { 30, 130, 98, 62, (int)g_staff_2_tex_1, 0, FILE_STAFF_2 },
    { 30, 130, 98, 43, (int)g_staff_3_tex_1, 0, FILE_STAFF_3 },
    { 80, 150, 138, 33, (int)g_staff_4_tex_1, 0, FILE_STAFF_4 },
    { 80, 150, 132, 35, (int)g_staff_5_tex_1, 0, FILE_STAFF_5 },
    { 80, 40, 148, 51, (int)g_staff_6_tex_1, 0, FILE_STAFF_6 },
    { 80, 30, 138, 71, (int)g_staff_7_tex_1, 0, FILE_STAFF_7 },
    { 150, 40, 146, 70, (int)g_staff_8_tex_1, 0, FILE_STAFF_8 },
    { 160, 60, 130, 40, (int)g_staff_9_tex_1, 0, FILE_STAFF_9 },
    { 30, 150, 134, 40, (int)g_staff_10_tex_1, 0, FILE_STAFF_10 },
    { 30, 150, 112, 39, (int)g_staff_11_tex_1, 0, FILE_STAFF_11 },
    { 80, 150, 124, 54, (int)g_staff_12_tex_1, 0, FILE_STAFF_12 },
    { 80, 140, 136, 71, (int)g_staff_13_tex_1, 0, FILE_STAFF_13 },
    { 150, 40, 146, 88, (int)g_staff_14_tex_1, 0, FILE_STAFF_14 },
    { 150, 40, 146, 71, (int)g_staff_15_tex_1, 0, FILE_STAFF_15 },
    { 40, 40, 234, 56, (int)g_staff_16_tex_1, 0, FILE_STAFF_16 },
    { 80, 40, 132, 54, (int)g_staff_17_tex_1, 0, FILE_STAFF_17 },
    { 150, 150, 146, 53, (int)g_staff_18_tex_1, 0, FILE_STAFF_18 },
    { 30, 40, 152, 34, (int)g_staff_19_tex_1, 0, FILE_STAFF_19 },
    { 30, 40, 100, 38, (int)g_staff_20_tex_1, 0, FILE_STAFF_20 },
    { 30, 40, 106, 89, (int)g_staff_21_tex_1, 0, FILE_STAFF_21 },
    { 50, 140, 224, 68, (int)g_staff_22_tex_1, 0, FILE_STAFF_22 },
    { 40, 50, 206, 144, (int)g_staff_23_tex_1, 0, FILE_STAFF_23 },
    { 40, 80, 260, 89, (int)g_staff_24_tex_1, 0, FILE_STAFF_24 },
    { 100, 50, 108, 145, (int)g_staff_25_tex_1, 0, FILE_STAFF_25 },
    { 50, 60, 232, 116, (int)g_staff_26_tex_1, 0, FILE_STAFF_26 },
    { 100, 100, 122, 46, (int)g_staff_27_tex_1, 0, FILE_STAFF_27 },
    { 120, 100, 78, 47, (int)g_staff_28_tex_1, 0, FILE_STAFF_28 },
    { 80, 100, 156, 48, (int)g_staff_29_tex_1, 0, FILE_STAFF_29 },
    { 90, 90, 136, 51, (int)g_staff_30_tex_1, 0, FILE_STAFF_30 },
    { 70, 100, 184, 42, (int)g_staff_31_tex_1, 0, FILE_STAFF_31 },
    { 70, 100, 196, 39, (int)g_staff_32_tex_1, 0, FILE_STAFF_32 },
#else
    { 150, 50, 137, 8, (int)g_staff_0_tex_1, 0, FILE_STAFF_0 },
    { 160, 50, 130, 27, (int)g_staff_1_tex_1, 0, FILE_STAFF_1 },
    { 30, 150, 155, 40, (int)g_staff_2_tex_1, 0, FILE_STAFF_2 },
    { 30, 150, 155, 26, (int)g_staff_3_tex_1, 0, FILE_STAFF_3 },
    { 90, 150, 130, 27, (int)g_staff_4_tex_1, 0, FILE_STAFF_4 },
    { 80, 150, 159, 27, (int)g_staff_5_tex_1, 0, FILE_STAFF_5 },
    { 80, 40, 159, 42, (int)g_staff_6_tex_1, 0, FILE_STAFF_6 },
    { 80, 30, 163, 57, (int)g_staff_7_tex_1, 0, FILE_STAFF_7 },
    { 130, 40, 170, 54, (int)g_staff_8_tex_1, 0, FILE_STAFF_8 },
    { 150, 50, 130, 27, (int)g_staff_9_tex_1, 0, FILE_STAFF_9 },
    { 30, 160, 157, 27, (int)g_staff_10_tex_1, 0, FILE_STAFF_10 },
    { 30, 160, 152, 27, (int)g_staff_11_tex_1, 0, FILE_STAFF_11 },
    { 80, 150, 152, 42, (int)g_staff_12_tex_1, 0, FILE_STAFF_12 },
    { 80, 150, 141, 56, (int)g_staff_13_tex_1, 0, FILE_STAFF_13 },
    { 150, 20, 138, 73, (int)g_staff_14_tex_1, 0, FILE_STAFF_14 },
    { 140, 30, 160, 57, (int)g_staff_15_tex_1, 0, FILE_STAFF_15 },
    { 30, 40, 264, 42, (int)g_staff_16_tex_1, 0, FILE_STAFF_16 },
    { 90, 40, 130, 42, (int)g_staff_17_tex_1, 0, FILE_STAFF_17 },
    { 130, 150, 152, 42, (int)g_staff_18_tex_1, 0, FILE_STAFF_18 },
    { 30, 40, 138, 29, (int)g_staff_19_tex_1, 0, FILE_STAFF_19 },
    { 30, 40, 151, 29, (int)g_staff_20_tex_1, 0, FILE_STAFF_20 },
    { 30, 20, 176, 74, (int)g_staff_21_tex_1, 0, FILE_STAFF_21 },
    { 16, 150, 288, 58, (int)g_staff_22_tex_1, 0, FILE_STAFF_22 },
    { 40, 50, 229, 118, (int)g_staff_23_tex_1, 0, FILE_STAFF_23 },
    { 60, 100, 171, 29, (int)g_staff_24_tex_1, 0, FILE_STAFF_24 },
    { 90, 60, 150, 118, (int)g_staff_25_tex_1, 0, FILE_STAFF_25 },
    { 16, 60, 288, 126, (int)g_staff_26_tex_1, 0, FILE_STAFF_26 },
    { 90, 90, 142, 46, (int)g_staff_27_tex_1, 0, FILE_STAFF_27 },
    { 85, 90, 156, 47, (int)g_staff_28_tex_1, 0, FILE_STAFF_28 },
    { 80, 100, 156, 48, (int)g_staff_29_tex_1, 0, FILE_STAFF_29 },
    { 90, 90, 135, 51, (int)g_staff_30_tex_1, 0, FILE_STAFF_30 },
    { 70, 100, 184, 42, (int)g_staff_31_tex_1, 0, FILE_STAFF_31 },
    { 70, 100, 196, 39, (int)g_staff_32_tex_1, 0, FILE_STAFF_32 },
#endif
};

Gfx g_staff_roll_dispname_dl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                          G_TEXTURE_GEN_LINEAR | G_LOD),
    gsDPSetTexturePersp(G_TP_NONE),
    gsDPSetTextureLOD(G_TL_TILE),
    gsDPSetTextureDetail(G_TD_CLAMP),
    gsDPSetTextureFilter(G_TF_POINT),
    gsDPSetTextureConvert(G_TC_FILT),
    gsDPSetTextureLUT(G_TT_RGBA16),
    gsSPTexture(0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetBlendColor(0, 0, 0, 1),
    gsDPSetCombineLERP(0, 0, 0, TEXEL0, TEXEL0, 0, ENVIRONMENT, 0, 0, 0, 0, TEXEL0, TEXEL0, 0, ENVIRONMENT, 0),
    gsDPSetRenderMode(G_RM_XLU_SURF, G_RM_XLU_SURF2),
    gsSPEndDisplayList(),
};

Gfx g_staff_roll_monotone_dl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                          G_TEXTURE_GEN_LINEAR | G_LOD),
    gsSPSetGeometryMode(G_CULL_BACK),
    gsDPSetTexturePersp(G_TP_NONE),
    gsSPTexture(0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON),
    gsDPSetTextureLOD(G_TL_TILE),
    gsDPSetTextureDetail(G_TD_CLAMP),
    gsDPSetTextureLUT(G_TT_NONE),
    gsDPSetTextureFilter(G_TF_BILERP),
    gsDPSetAlphaCompare(G_AC_NONE),
    gsDPSetTextureConvert(G_TC_FILT),
    gsDPSetCombineLERP(PRIMITIVE, ENVIRONMENT, TEXEL0, ENVIRONMENT, 0, 0, 0, ENVIRONMENT, PRIMITIVE,
                       ENVIRONMENT, TEXEL0, ENVIRONMENT, 0, 0, 0, ENVIRONMENT),
    gsDPSetRenderMode(G_RM_XLU_SURF, G_RM_XLU_SURF2),
    gsSPEndDisplayList(),
};

unsigned short g_staff_roll_wave_ids[] = { FILE_STATUS_UNI_TEX, 0 };

// clang-format on

unsigned short *g_staff_roll_screen_copy;
unsigned char g_staff_roll_unused_buf[3600];
int g_staff_roll_kneko_tex;

#if defined(JAPAN_0) || defined(JAPAN_1)
Gfx *dispname_draw(Gfx *gfx, PictureDesc *desc, unsigned char alpha)
{
    int col;
    int row;
    int cols;
    int rows;
    int uls;
    int ult;
    int lrs;
    int lrt;
    int right;
    int bottom;
    unsigned int image;
    unsigned int palette;

    cols = desc->width / 64 + 1;
    rows = desc->height / 64 + 1;
    image = (*GetAddress)(desc->image, desc->file_id);
    palette = (image + 7 + desc->width * desc->height / 2) & ~7;

    gSPDisplayList(gfx++, (*GetAddress)((int)g_staff_roll_dispname_dl, FILE_STAFF_ROLL_TLB));
    gDPSetEnvColor(gfx++, 0, 0, 0, alpha);

    for (row = 0; row < rows; row++) {
        for (col = 0; col < cols; col++) {
            uls = col * 64;
            ult = row * 64;
            bottom = ult + 64;
            right = uls + 64;

            lrs = right;
            lrt = bottom;
            if (desc->width < lrs) {
                lrs = desc->width;
            }
            if (desc->height < lrt) {
                lrt = desc->height;
            }

            gDPPipeSync(gfx++);
            LOAD_TILE_4B_AT_ORIGIN(gfx++, image, G_IM_FMT_CI, desc->width, desc->height, uls, ult,
                                   lrs, lrt, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK,
                                   G_TX_NOLOD, G_TX_NOLOD);
            gDPLoadTLUT_pal16(gfx++, 0, palette);
            gSPTextureRectangle(gfx++, (desc->x + uls) << 2, (desc->y + ult) << 2,
                                (desc->x + lrs) << 2, (desc->y + lrt) << 2, G_TX_RENDERTILE, 0, 0,
                                1 << 10, 1 << 10);
        }
    }

    gSPEndDisplayList(gfx);
    return gfx;
}
#else
Gfx *dispname_draw(Gfx *gfx, PictureDesc *desc, unsigned char alpha)
{
    int col;
    int row;
    int cols;
    int rows;
    int uls;
    int ult;
    int lrs;
    int lrt;
    int unused;
    unsigned int set_timg;
    int width;
    int height;
    unsigned int image;
    unsigned int palette;

    width = (desc->width + 1) & ~1;
    height = desc->height;
    cols = width / 64 + 1;
    rows = height / 64 + 1;
    image = (*GetAddress)(desc->image, desc->file_id);
    palette = (image + 7 + width * height / 2) & ~7;

    gSPDisplayList(gfx++, (*GetAddress)((int)g_staff_roll_dispname_dl, FILE_STAFF_ROLL_TLB));
    gDPSetEnvColor(gfx++, 0, 0, 0, alpha);

    set_timg = _SHIFTL(G_SETTIMG, 24, 8) | _SHIFTL(G_IM_FMT_CI, 21, 3) | _SHIFTL(G_IM_SIZ_8b, 19, 2)
             | _SHIFTL((width >> 1) - 1, 0, 12);

    for (row = 0; row < rows; row++) {
        for (col = 0; col < cols; col++) {
            uls = col * 64;
            lrs = uls + 64;
            if (desc->width < lrs) {
                lrs = desc->width;
            }

            ult = row * 64;
            lrt = ult + 64;
            if (desc->height < lrt) {
                lrt = desc->height;
            }

            gDPPipeSync(gfx++);
            LOAD_TILE_4B_AT_ORIGIN(gfx++, set_timg, image, G_IM_FMT_CI, uls, ult, lrs - 1, lrt - 1,
                                   0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD,
                                   G_TX_NOLOD);
            gDPLoadTLUT_pal16(gfx++, 0, palette);
            gSPTextureRectangle(gfx++, (desc->x + uls) << 2, (desc->y + ult) << 2,
                                (desc->x + lrs) << 2, (desc->y + lrt) << 2, G_TX_RENDERTILE, 0, 0,
                                1 << 10, 1 << 10);
        }
    }

    gSPEndDisplayList(gfx);
    return gfx;
}
#endif

void dispname_task(Task *task, ObjSolid *obj)
{
    DispnameWork *L = DISPNAME_WORK(task);
    float diff;
    Gfx *gfx;

    if (L->step > 0.001) {
        if (L->target < L->alpha) {
            diff = -(L->target - L->alpha);
        } else {
            diff = L->target - L->alpha;
        }

        if (diff < L->step) {
            L->alpha = L->target;
            L->step = 0.0f;
        } else if (L->target < L->alpha) {
            L->alpha -= L->step;
        } else {
            L->alpha += L->step;
        }
    }

    gfx = L->dl;
    obj->init_glist = (Gfx *)((unsigned int)gfx | ANIME_GLIST_COPY);
    gfx = dispname_draw(gfx, &g_staff_roll_pictures[L->index], L->alpha);
    PRINTF(("dlp=%d \r", (gfx - L->dl) * sizeof(Gfx)));
}

Task *dispname_delete(Task *task)
{
    DispnameWork *L = DISPNAME_WORK(task);

    (*wave_uty_clear_file)(g_staff_roll_pictures[L->index].file_id);

    if (L->dl != NULL) {
        (*amem_free)(g_sys->memory_blocks, L->dl);
    }

    (*tsk_kill_with_children)(task);
    return NULL;
}

void dispname_set_duration(Task *task, float duration)
{
    DispnameWork *L = DISPNAME_WORK(task);

    L->duration = duration;
}

void dispname_set_alpha(Task *task, float target)
{
    DispnameWork *L = DISPNAME_WORK(task);

    L->target = target;
    L->step = ABS_DIFF(L->target, L->alpha) / L->duration;
}

Task *dispname_create(Task *parent, int index)
{
    Task *task = (*tsk_create_last_from)(parent, dispname_task, FILE_STAFF_ROLL_TLB);
    Gfx *dl;
    Task *header;
    DispnameWork *L;

    PRINTF(("dispname_create: in \n"));

    if (task == NULL) {
        return NULL;
    }

    (*wave_uty_load)(g_staff_roll_pictures[index].file_id);
    header = task;
    header->status = 0;
    L = DISPNAME_WORK(task);
    dl = (*amem_alloc)(g_sys->memory_blocks, 2000);
    L->dl = dl;

    if (dl == NULL) {
        PRINTF(("Error: not enough memory in tinfo_create\n"));
        dispname_delete(task);
    }

    L->index = index;
    L->alpha = 0.0f;
    (*yamamoto_alloc_solid_back)(header, 11);
    PRINTF(("dispname_create: out \n"));

    return task;
}

void monotone_copy_screen(void)
{
    unsigned short *fb = g_frame_bufs[g_sys->cur_frame_buf];
    unsigned char *dst = (unsigned char *)g_staff_roll_screen_copy;
    unsigned short *tile;
    int tile_y;
    int tile_x;
    int y = 0;
    int x;

    unsigned short pixel = 0;
    unsigned short r;
    unsigned short g;
    unsigned char out;

    for (tile_y = 0; tile_y < 208; tile_y += 52) {
        for (tile_x = 0, tile = fb; tile_x < SCREEN_WIDTH; tile_x += 64, tile += 64) {
            for (y = 0; y < 52; y++) {
                for (x = 0; x != 64;) {
                    pixel = tile[(16 + tile_y + y) * SCREEN_WIDTH + 8 + x++];
                    r = (pixel >> 11) & 0x1F;
                    g = (pixel >> 6) & 0x1F;
                    pixel = (pixel >> 1) & 0x1F;
                    out = (r + g + pixel) / 3 / 2 << 4;
                    pixel = tile[(16 + tile_y + y) * SCREEN_WIDTH + 8 + x++];
                    r = (pixel >> 11) & 0x1F;
                    g = (pixel >> 6) & 0x1F;
                    pixel = (pixel >> 1) & 0x1F;
                    out |= (r + g + pixel) / 3 / 2;
                    *dst++ = out;
                }
            }
        }
    }
}

Gfx *monotone_draw(Gfx *gfx, unsigned char prim_r, unsigned char prim_g, unsigned char prim_b,
                   unsigned char env_r, unsigned char env_g, unsigned char env_b,
                   unsigned int env_a, int x, int y, float scale)
{
    int width = 64;
    int height = 52;
    int left;
    int top;
    int right;
    int bottom;
    int col;
    int row;
    unsigned short *image = g_staff_roll_screen_copy;

    gSPDisplayList(gfx++, (*GetAddress)((int)g_staff_roll_monotone_dl, FILE_STAFF_ROLL_TLB));
    gDPSetPrimColor(gfx++, 0, 0, prim_r, prim_g, prim_b, 255);
    gDPSetEnvColor(gfx++, env_r, env_g, env_b, (unsigned char)env_a);

    for (row = 0; row < 4; row++) {
        for (col = 0; col < 5; col++) {
            left = x + col * width * scale;
            right = left + width * scale + 0.9;
            top = y + row * height * scale;
            bottom = top + height * scale + 0.9;

            if (col == 4) {
                right -= 16;
            }

            gDPPipeSync(gfx++);
            gDPLoadTextureBlock_4b(gfx++, image, G_IM_FMT_I, width, height, 0, G_TX_CLAMP,
                                   G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            gSPTextureRectangle(gfx++, left << 2, top << 2, right << 2, bottom << 2,
                                G_TX_RENDERTILE, 0, 0, 1024.0f / scale, 1024.0f / scale);
            image += width * height / 4;
        }
    }

    gSPEndDisplayList(gfx);
    return gfx;
}

void monotone_task(Task *task, ObjSolid *obj)
{
    MonotoneWork *L = MONOTONE_WORK(task);
    float diff;
    Gfx *gfx;

    if (L->values[0].step > 0.001) {
        if (L->values[0].target < L->values[0].value) {
            diff = -(L->values[0].target - L->values[0].value);
        } else {
            diff = L->values[0].target - L->values[0].value;
        }

        if (diff < L->values[0].step) {
            L->values[0].value = L->values[0].target;
            L->values[0].step = 0.0f;
        } else if (L->values[0].target < L->values[0].value) {
            L->values[0].value -= L->values[0].step;
        } else {
            L->values[0].value += L->values[0].step;
        }
    }

    if (L->values[1].step > 0.001) {
        if (L->values[1].target < L->values[1].value) {
            diff = -(L->values[1].target - L->values[1].value);
        } else {
            diff = L->values[1].target - L->values[1].value;
        }

        if (diff < L->values[1].step) {
            L->values[1].value = L->values[1].target;
            L->values[1].step = 0.0f;
        } else if (L->values[1].target < L->values[1].value) {
            L->values[1].value -= L->values[1].step;
        } else {
            L->values[1].value += L->values[1].step;
        }
    }

    if (L->values[2].step > 0.001) {
        if (L->values[2].target < L->values[2].value) {
            diff = -(L->values[2].target - L->values[2].value);
        } else {
            diff = L->values[2].target - L->values[2].value;
        }

        if (diff < L->values[2].step) {
            L->values[2].value = L->values[2].target;
            L->values[2].step = 0.0f;
        } else if (L->values[2].target < L->values[2].value) {
            L->values[2].value -= L->values[2].step;
        } else {
            L->values[2].value += L->values[2].step;
        }
    }

    if (L->values[3].step > 0.001) {
        if (L->values[3].target < L->values[3].value) {
            diff = -(L->values[3].target - L->values[3].value);
        } else {
            diff = L->values[3].target - L->values[3].value;
        }

        if (diff < L->values[3].step) {
            L->values[3].value = L->values[3].target;
            L->values[3].step = 0.0f;
        } else if (L->values[3].target < L->values[3].value) {
            L->values[3].value -= L->values[3].step;
        } else {
            L->values[3].value += L->values[3].step;
        }
    }

    gfx = L->dl;
    obj->init_glist = (Gfx *)((unsigned int)gfx | ANIME_GLIST_COPY);
    monotone_draw(gfx, L->colour[0], L->colour[1], L->colour[2], L->colour[3], L->colour[4],
                  L->colour[5], L->values[2].value, L->values[0].value, L->values[1].value,
                  L->values[3].value);
}

void monotone_set_duration(Task *task, float duration)
{
    MonotoneWork *L = MONOTONE_WORK(task);

    L->duration = duration;
}

void monotone_move(Task *task, int target0, int target1)
{
    MonotoneWork *L = MONOTONE_WORK(task);

    L->values[0].target = target0;
    L->values[1].target = target1;
    L->values[0].step = ABS_DIFF(L->values[0].target, L->values[0].value) / L->duration;
    L->values[1].step = ABS_DIFF(L->values[1].target, L->values[1].value) / L->duration;
}

void monotone_set_scale(Task *task, float target)
{
    MonotoneWork *L = MONOTONE_WORK(task);

    L->values[3].target = target;
    L->values[3].step = ((target < L->values[3].value) ? -(L->values[3].target - L->values[3].value)
                                                       : L->values[3].target - L->values[3].value)
                      / L->duration;
}

void monotone_set_alpha(Task *task, float target)
{
    MonotoneWork *L = MONOTONE_WORK(task);

    L->values[2].target = target;
    L->values[2].step = ((target < L->values[2].value) ? -(L->values[2].target - L->values[2].value)
                                                       : L->values[2].target - L->values[2].value)
                      / L->duration;
}

Task *monotone_create(Task *parent, unsigned char colour0, unsigned char colour1,
                      unsigned char colour2, unsigned char colour3, unsigned char colour4,
                      unsigned char colour5)
{
    Task *task = (*tsk_create_last_from)(parent, monotone_task, FILE_STAFF_ROLL_TLB);
    MonotoneWork *L;

    PRINTF(("monotone_create: in \n"));

    if (task == NULL) {
        return NULL;
    }

    task->status = 0;
    L = MONOTONE_WORK(task);
    L->dl = (*amem_alloc)(g_sys->memory_blocks, 3600);
    if (L->dl == NULL) {
        PRINTF(("Error: not enough memory in tinfo_create\n"));
    }

    L->colour[0] = colour0;
    L->colour[1] = colour1;
    L->colour[2] = colour2;
    L->colour[3] = colour3;
    L->colour[4] = colour4;
    L->colour[5] = colour5;
    L->values[2].value = 0.0f;
    L->values[3].value = 1.0f;
    L->values[0].value = 8.0f;
    L->values[1].value = 16.0f;

    monotone_copy_screen();
    (*yamamoto_alloc_solid_back)(task, 11);
    PRINTF(("monotone_create: out \n"));
    return task;
}

void tfade_task(Task *task, ObjSolid *obj)
{
    TfadeWork *L = TFADE_WORK(task);
    float diff;
    Gfx *gfx;

    if (L->step > 0.001) {
        if (L->target < L->alpha) {
            diff = -(L->target - L->alpha);
        } else {
            diff = L->target - L->alpha;
        }

        if (diff < L->step) {
            L->alpha = L->target;
            L->step = 0.0f;
        } else if (L->target < L->alpha) {
            L->alpha -= L->step;
        } else {
            L->alpha += L->step;
        }
    }

    gfx = L->dl;
    obj->init_glist = (Gfx *)((unsigned int)gfx | ANIME_GLIST_COPY);
    gfx = (*yamamoto_begin_fill)(gfx);

    if (L->alpha >= 1.0) {
        (*yamamoto_fill_rect)(gfx, 0, 0, 320, 240, L->r, L->g, L->b, (int)L->alpha);
    }
}

int tfade_delete(Task *task)
{
    TfadeWork *L = TFADE_WORK(task);

    if (L->dl != NULL) {
        (*amem_free)(g_sys->memory_blocks, L->dl);
    }

    (*tsk_kill_with_children)(task);
    return 0;
}

void tfade_set_duration(Task *task, float duration)
{
    TfadeWork *L = TFADE_WORK(task);

    L->duration = duration;
}

void staff_roll_nop(void) {}

void staff_roll_nop_2(void) {}

void tfade_set_alpha(Task *task, float target)
{
    TfadeWork *L = TFADE_WORK(task);

    L->target = target;
    L->step = ABS_DIFF(L->target, L->alpha) / L->duration;
}

Task *tfade_create(Task *parent)
{
    Task *task = (*tsk_create_last_from)(parent, tfade_task, FILE_STAFF_ROLL_TLB);
    Gfx *dl;
    Task *header;
    TfadeWork *L;

    if (task == NULL) {
        return NULL;
    }

    header = task;
    header->status = 0;
    L = TFADE_WORK(task);
    dl = (*amem_alloc)(g_sys->memory_blocks, 0x20);
    L->dl = dl;

    if (dl == NULL) {
        PRINTF(("Error: not enough memory in tfade_create\n"));
        (*tfade_delete)(task);
        return NULL;
    }

    (*yamamoto_alloc_solid_front)(header, 11);
    L->duration = 16.0f;
    L->alpha = 255.0f;
    return task;
}

void kneko_load(void)
{
    (*wave_uty_load_list)(g_staff_roll_wave_ids);
    g_staff_roll_kneko_tex =
        (*yamamoto_alloc_tex)(64, 32, 16, 0, g_status_tex_maneki_neko, FILE_STATUS_UNI_TEX);
}

// Defined here to match the order of .rodata
#if defined(JAPAN_0) || defined(JAPAN_1)
// クリアおめでとう！
unsigned short g_staff_roll_clear_title[] = { 0x65, 0x85, 0x5E, 0x12, 0x2F,
                                              0x4D, 0x21, 0x10, 0xD4, 0 };
// あつめたマネキネコのかず
unsigned short g_staff_roll_clear_count[] = { 0xE,  0x1F, 0x2F, 0x1D, 0x7C, 0x75, 0x64,
                                              0x75, 0x67, 0x26, 0x13, 0x47, 0 };
// オプションに「連戦！巨大ボスモード」\nがついかされました
unsigned short g_staff_roll_clear_unlock[] = { 0x62,  0xA6,  0x69,  0x8F,  0x8B, 0x23, 0x127, 0x120,
                                               0x121, 0xD4,  0x122, 0x123, 0xA3, 0x6A, 0x80,  0xAF,
                                               0x9E,  0x129, 1,     0x40,  0x1F, 0xF,  0x13,  0x18,
                                               0x37,  0x2C,  0x19,  0x1D,  0 };
#else
unsigned char *g_staff_roll_clear_title =
    "Congratulations\x01              on completing the game!";
unsigned char *g_staff_roll_clear_count = "The number of Fortune Dolls you collected";
unsigned char *g_staff_roll_clear_unlock =
    (unsigned char
         *)"The ^Consecutive Fighting!\x01                 Large Boss Mode\"\x01has been added to the Option Screen.";
#endif

void kneko_task(Task *header, ObjSolid *model)
{
    KnekoWork *L = KNEKO_WORK(header);
    Task *task = header;
    int x;
    int y;
    int i;
    Gfx *dl;
    Gfx *gfx;

    switch (L->state) {
        case KNEKO_COUNT:
            if (L->timer % 3 == 0) {
                L->count += L->speed;

                if (L->max < L->count) {
                    L->count = L->max;

#ifndef JAPAN_0
                    (*osWritebackDCache)(g_pak_header, sizeof(ContPakHeader));
#endif

                    if ((*pak_write_header)((ContPakHeader *)g_pak_header)) {
                        PRINTF(("終了データのセーブに失敗しました \n"));
                    }

                    (*SdSet)(0x354);
                    L->timer = 0;
                    L->state = KNEKO_COUNTED;
                }
            }

            (*yamamoto_clear_sp_screen)(L->sprite);
            x = 0x34;
            y = 0x40;

            for (i = 0; i < L->count; i++) {
                if (i % 9 == 0) {
                    x = 0x34;
                    y += 0x18;
                }

                (*write_sprite)(L->sprite, x, y, 0x18, 0x18, g_staff_roll_kneko_tex, 0, 0);
                x += 0x18;
            }

            (*yamamoto_finish_sp_screen)(L->sprite);
            break;

        case KNEKO_COUNTED:
            if (L->timer == 60) {
                if (L->count == 45) {
                    (*SdSet)(0x144);
                    L->state = KNEKO_ALL_FOUND;
                }
            }
            break;

        case KNEKO_ALL_FOUND:
            break;
    }

    dl = L->dl;
    L->model->init_glist = (Gfx *)((unsigned int)dl | ANIME_GLIST_COPY);

    gfx = (*yamamoto_begin_text)(dl);
#if defined(JAPAN_0) || defined(JAPAN_1)
    (*yamamoto_set_font_size)(16, 16, 2, 4);
    (*yamamoto_set_font_pal)(gfx, 4);
    gfx = (*yamamoto_draw_text)(gfx, 0x51, 0x1D, g_staff_roll_clear_title);
    (*yamamoto_set_font_pal)(gfx, 0);
    gfx = (*yamamoto_draw_text)(gfx, 0x50, 0x1C, g_staff_roll_clear_title);
    (*yamamoto_set_font_size)(13, 13, 1, 4);
    gfx = (*yamamoto_draw_text)(gfx, 0x4C, 0x40, g_staff_roll_clear_count);

    if (L->count >= 45) {
        *(int *)g_pak_header = 1;
        gfx = (*yamamoto_begin_fill)(gfx);
        gfx = (*yamamoto_fill_rect)(gfx, 0x25, 0x6C, 0xF6, 0x26, 0, 0x80, 0, 0xA0);
        gfx = (*yamamoto_begin_text)(gfx);
        (*yamamoto_set_font_size)(12, 14, 1, 2);
        gfx = (*yamamoto_draw_text)(gfx, 0x2B, 0x70, g_staff_roll_clear_unlock);
    }
#else
    (*yamamoto_set_font_size)(8, 12, 2, 4);
    STAFF_ROLL_DRAW_TEXT(gfx, 4, 0x1F, 0x1D, g_staff_roll_clear_title);
    STAFF_ROLL_DRAW_TEXT(gfx, 0, 0x1E, 0x1C, g_staff_roll_clear_title);
    (*yamamoto_set_font_size)(8, 12, 1, 4);
    gfx = (*yamamoto_draw_text)(gfx, 0x1A, 0x40, g_staff_roll_clear_count);

    if (L->count >= 45) {
        *(int *)g_pak_header = 1;
        gfx = (*yamamoto_begin_fill)(gfx);
        gfx = (*yamamoto_fill_rect)(gfx, 0x25, 0x6C, 0xF6, 0x29, 0, 0x80, 0, 0xA0);
        gfx = (*yamamoto_begin_text)(gfx);
        (*yamamoto_set_font_size)(8, 12, 1, 1);
        gfx = (*yamamoto_draw_text)(gfx, 0x2B, 0x6E, g_staff_roll_clear_unlock);
    }
#endif
    PRINTF(("dlp=%d \r", (gfx - L->dl) * sizeof(Gfx)));
    L->timer++;
}

void kneko_count(Task *task)
{
    KnekoWork *L = KNEKO_WORK(task);

    L->speed = 1;
}

Task *kneko_create(Task *parent)
{
    Task *task;
    KnekoWork *L;
    ObjSprite *node;
    int x;
    int y;

    task = (*tsk_create_last_from)(parent, kneko_task, FILE_STAFF_ROLL_TLB);
    if (task == NULL) {
        PRINTF(("Error: not enough memory in kneko_create\n"));
        return NULL;
    }

    task->status = 0;
    kneko_load();

    L = KNEKO_WORK(task);
#if defined(JAPAN_0) || defined(JAPAN_1)
    L->dl = (*amem_alloc)(g_sys->memory_blocks, 5400);
#else
    L->dl = (*amem_alloc)(g_sys->memory_blocks, 6400);
#endif

    L->model = (*yamamoto_alloc_solid_front)(task, 9);
    if (L->model == NULL) {
        PRINTF((" Error: not create dummy3D \n"));
    }

    L->sprite = (*yamamoto_create_sp_screen)(task, 45, 8);
    if (L->sprite == -1) {
        PRINTF(("Error: not create sprite screen!\n"));
        return NULL;
    }

    L->background = (*yamamoto_create_sp_screen)(task, 45, 7);
    if (L->background == -1) {
        PRINTF(("Error: not create sprite screen!\n"));
        return NULL;
    }

    node = (ObjSprite *)task->obj_tail;
    node->flags.mode = 2;
    node->r = 255;
    node->g = 255;
    node->b = 255;
    node->a = 96;

    for (y = 88; y < 208; y += 24) {
        for (x = 52; x < 268; x += 24) {
            (*write_sprite)(L->background, x, y, 24, 24, g_staff_roll_kneko_tex, 0, 0);
        }
    }

    (*yamamoto_finish_sp_screen)(L->background);
    L->max = g_save.fortune_dolls_found;
    PRINTF(("集めた招き猫の数=%d \n", L->max));

    if (L->max > 45) {
        L->max = 45;
    }

#if !defined(JAPAN_0) && !defined(JAPAN_1)
    if (L->max == 45) {
        *(int *)g_pak_header = 1;
    }
#endif

    return task;
}

void staff_roll_give_all(void)
{
    int i;

    for (i = 0; i < 4; i++) {
        g_save.chr_joined[i] = 1;
        g_save.weapon_level[i] = 0;
        g_save.has_weapon_2[i] = 1;
        g_save.has_weapon_3[i] = 1;
        g_save.has_charge[i] = 1;
        g_save.has_ability[i] = 1;
    }

    g_stats.max_health = 40;
    g_stats.health = 40;
    g_stats.money = 1000;

    (*flag_clear)(SAVE_FLAG_START_TALK_DONE);
    (*flag_clear)(SAVE_FLAG_GHOST_TOYS_TORCH_1);
    (*flag_clear)(SAVE_FLAG_GHOST_TOYS_TORCH_2);

    g_save.has_miracle_item[0] = 1;
    g_save.has_miracle_item[1] = 1;
    g_save.has_miracle_item[2] = 1;
    g_save.has_miracle_item[3] = 1;
}

void magic_task(Task *task, ObjSolid *obj)
{
    MagicWork *L = MAGIC_WORK(task);
    Task *monotone;
    Task *dispname;

    switch (L->state) {
        case MAGIC_INIT_STEP:
            task->status = 0;
            L->timer = 0;
            PRINTF(("magic_task: INIT_STEP stage=%d \n", g_yamamoto_dispname_id));

            if (g_yamamoto_dispname_id <= 0) {
                g_yamamoto_dispname_id *= -1;
                g_staff_roll_scenes[g_yamamoto_dispname_id].stage =
                    ABS(g_staff_roll_scenes[g_yamamoto_dispname_id].stage) * -1;
                staff_roll_give_all();
                L->state = MAGIC_NEXT_SCENE_STEP;
            } else {
                L->state = MAGIC_REC_WAIT_STEP;
            }
            break;

        case MAGIC_NONE_STEP:
            break;

        case MAGIC_REC_WAIT_STEP:
            if (g_sys->controller[0].btn_held_down & L_TRIG) {
                if (g_joypad_demo_rec == 1) {
                    g_joypad_demo_rec = 0;
                }

                L->timer = 0;
                L->state = MAGIC_PAUSE_STEP;
            }
            break;

        case MAGIC_PAUSE_STEP:
            if (L->timer == 1) {
                PRINTF(("magic_task: game_tsk_pause \n"));
                (*play_stop_game_update)();
                g_sys->retraces_per_game_step = 2;
            } else if (L->timer == 10) {
                PRINTF(("magic_task: monotone_create \n"));
                monotone = monotone_create(task, 0xFF, 0xE0, 0xA0, 0x50, 0x30, 0x10);
                L->monotone = monotone;
                monotone_set_duration(monotone, 16.0f);
                monotone_set_alpha(L->monotone, 255.0f);
            } else if (L->timer == 30) {
                (*play_stop_game_draw)();
                monotone_set_scale(L->monotone, 0.5f);

                switch (g_staff_roll_scenes[g_yamamoto_dispname_id].panel) {
                    case 0:
                        monotone_move(L->monotone, 24, 32);
                        break;
                    case 1:
                        monotone_move(L->monotone, 84, 32);
                        break;
                    case 2:
                        monotone_move(L->monotone, 144, 32);
                        break;
                    case 3:
                        monotone_move(L->monotone, 24, 104);
                        break;
                    case 4:
                        monotone_move(L->monotone, 84, 104);
                        break;
                    case 5:
                        monotone_move(L->monotone, 144, 104);
                        break;
                }
            } else if (L->timer == 50) {
                L->timer = 0;
                L->state = MAGIC_PICTURE_STEP;
            }
            break;

        case MAGIC_PICTURE_STEP:
            if (L->timer == 1) {
#ifdef EUROPE
                STAFF_ROLL_PLAY_PICTURE_SE(g_staff_roll_scenes[g_yamamoto_dispname_id].picture, 31,
                                           0xC0);
#else
                STAFF_ROLL_PLAY_PICTURE_SE(g_staff_roll_scenes[g_yamamoto_dispname_id].picture, 29,
                                           0xC0);
#endif
                dispname =
                    dispname_create(task, g_staff_roll_scenes[g_yamamoto_dispname_id].picture);
                L->dispname = dispname;
                dispname_set_duration(dispname, 16.0f);
                dispname_set_alpha(L->dispname, 255.0f);
            } else if (L->timer == 25) {
                if (g_staff_roll_scenes[g_yamamoto_dispname_id].count == 1
                    && g_staff_roll_scenes[g_yamamoto_dispname_id].stage > 0) {
                    g_sys->disable_graphics_tasks = 1;
                    g_sys->pl_event_mode = 1;
                    L->player_flags = g_pl_1->status;
                    g_pl_1->status = 0;
                    g_pl_tasks[0]->status = 0;
                    g_stats.weapon = WEAPON_MAIN;
                    PRINTF(("magic_task: プレイヤーチェンジ \n"));
                    (*pl_change_start_as_chr)(
                        g_pl_1, g_staff_roll_scenes[g_yamamoto_dispname_id].character);
                }
            } else if (L->timer == 120) {
                PRINTF(("Error: プレイヤーチェンジが終了していません \n "));
                PRINTF(("プレイヤーチェンジは、終了しています \n "));

                if (L->player_flags != 0) {
                    g_sys->disable_graphics_tasks = 0;
                    g_sys->pl_event_mode = 0;
                    g_pl_1->status = L->player_flags;
                    g_pl_tasks[0]->status = 0x01;
                }

                g_staff_roll_scenes[g_yamamoto_dispname_id].count--;

                if (g_staff_roll_scenes[g_yamamoto_dispname_id].count == 0) {
                    L->timer = 0;
                    L->state = MAGIC_FADE_STEP;
                }

                g_staff_roll_scenes[g_yamamoto_dispname_id].picture++;
                dispname_set_alpha(L->dispname, 0.0f);
            } else if (L->timer == 140) {
                L->dispname = dispname_delete(L->dispname);
                L->timer = 0;
            }
            break;

        case MAGIC_FADE_STEP:
            if (L->timer == 1) {
                if (L->dispname != NULL) {
                    dispname_set_alpha(L->dispname, 0.0f);
                }
                if (L->monotone != NULL) {
                    monotone_set_alpha(L->monotone, 0.0f);
                }
            } else if (L->timer == 20) {
                if (L->dispname != NULL) {
                    L->dispname = dispname_delete(L->dispname);
                }

                if (L->monotone != NULL) {
                    (*tsk_kill_with_children)(L->monotone);
                    L->monotone = NULL;
                }

                L->timer = 0;
                L->state = MAGIC_NEXT_SCENE_STEP;
            }
            break;

        case MAGIC_NEXT_SCENE_STEP: {
            SceneEntry *entry = &g_staff_roll_scenes[g_yamamoto_dispname_id++];

            switch (entry->stage) {
                case -1:
                    L->timer = 0;
                    L->state = MAGIC_PICTURE_STEP;
                    break;

                case -2:
                    L->timer = 0;
                    L->state = MAGIC_CAT_COUNT_STEP;
                    break;

                case -3:
                    (*demo_warp_to_bomber)(3, entry->file_id, entry->address);
                    (*tsk_kill_self_and_children)();
                    return;

                case -4:
                    g_sys->retraces_per_game_step = 1;
                    (*demo_start_boss3d)(2, 0, 0);
                    (*tsk_kill_self_and_children)();
                    return;

                case -5:
                    (*demo_warp_to_boss3d)(2, 0, 0);
                    (*tsk_kill_self_and_children)();
                    return;

                default:
                    g_stats.character = entry->character;
                    g_stats.weapon = WEAPON_MAIN;

                    if (g_sys->controller[1].btn_held_down & A_BUTTON) {
                        entry->file_id = 0xFFFF;
                        entry->address = 0;
                        g_joypad_demo_rec = 1;
                    }

                    if (entry->stage < 0) {
                        (*demo_start_staff_roll)(-entry->stage, entry->x, entry->y, entry->z,
                                                 entry->angle, entry->cam_yaw_step, entry->file_id,
                                                 entry->address);
                    } else {
                        (*demo_change_stage)(entry->stage, entry->x, entry->y, entry->z,
                                             entry->angle, entry->cam_yaw_step, entry->file_id,
                                             entry->address);
                    }

                    (*tsk_kill_self_and_children)();
                    return;
            }
            break;
        }

        case MAGIC_CAT_COUNT_STEP:
            if (L->timer == 90) {
                L->fade = tfade_create(task);
                L->kneko = kneko_create(task);
                tfade_set_duration(L->fade, 32.0f);
                tfade_set_alpha(L->fade, 0.0f);
            } else if (L->timer == 130) {
                kneko_count(L->kneko);
            } else if (L->timer == 260) {
                L->state = MAGIC_START_WAIT_STEP;
            }
            break;

        case MAGIC_START_WAIT_STEP:
            if (g_sys->controller[0].btn_held_down & START_BUTTON) {
                L->timer = 0;
                L->state = MAGIC_LEAVE_STEP;
            }
            break;

        case MAGIC_LEAVE_STEP:
            if (L->timer == 1) {
                tfade_set_alpha(L->fade, 255.0f);
            } else if (L->timer == 40) {
                (*warp_to_konami_logo)();
            }
            break;
    }

    L->timer++;
}

Task *magic_create(Task *parent)
{
    Task *task;

    PRINTF(("magic_create: in \n"));
    (*init_sp_screen)();
    (*wave_uty_load)(FILE_ENDING_PHOTO);
    g_staff_roll_screen_copy =
        (unsigned short *)(*GetAddress)((int)g_ending_photo_tex_1, FILE_ENDING_PHOTO);
    PRINTF(("magicfix: gbuff=%08X \n", g_staff_roll_screen_copy));

    task = (*tsk_create_last_from)(parent, magic_task, FILE_STAFF_ROLL_TLB);
    if (task == NULL) {
        return NULL;
    }

    PRINTF(("magic_create: out \n"));
    return task;
}

void staff_roll_start_once(Task *task, ObjSolid *obj)
{
    StaffRollSceneStartWork *L = STAFF_ROLL_SCENE_START_WORK(task);

    switch (L->state) {
        case 0:
            L->magic = (*magic_create)(g_tsk_list.head);
            L->state = 1;
            break;
        case 1:
            break;
    }
}
