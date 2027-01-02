/*
 * Author: Masahiro Yamamoto
 */

#include "pause/atlas.h"
#include "math_types.h"
#include "bomber/bomber.h"
#include "douchu/pl_init.h"
#include "opening/opening.h"
#include "pause/atlas_place.h"
#include "pause/koryuta.h"
#include "sys/anime.h"
#include "sys/gfx_data.h"
#include "sys/obj.h"
#include "sys/obj_alloc.h"
#include "sys/okutani.h"
#include "sys/play.h"
#include "sys/sys.h"
#include "sys/tsk.h"
#include "sys/wave_uty.h"
#include "sys/yamamoto.h"
#include "waves/enums.h"
#include "gfx/atlas/atlas.h"
#include "gfx/atlas_face/atlas_face.h"
#include "gfx/backdrop_1/backdrop_1.h"

// clang-format off

// <<<<< data >>>>>
AnimeLight g_atlas_light = { { 100, 100, 100 }, { 0xFF, 0xFF, 0xFF } };

AnimeAmbient g_atlas_ambient = { { 0x60, 0x60, 0x60 }, 0 };

Gfx g_atlas_opa_dl[] = {
    gsDPPipeSync(),
    gsDPPipelineMode(G_PM_NPRIMITIVE),
    gsDPSetAlphaDither(G_AD_DISABLE),
    gsDPSetColorDither(G_CD_MAGICSQ),
    gsDPSetCombineKey(G_CK_NONE),
    gsDPSetTextureLOD(G_TL_TILE),
    gsDPSetTextureDetail(G_TD_CLAMP),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsDPSetTextureFilter(G_TF_BILERP),
    gsDPSetTextureConvert(G_TC_FILT),
    gsDPSetTextureLUT(G_TT_NONE),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                          G_TEXTURE_GEN_LINEAR),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BACK),
    gsDPSetRenderMode(G_RM_AA_ZB_TEX_EDGE, G_RM_AA_ZB_TEX_EDGE2),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetBlendColor(0, 0, 0, 1),
    gsSPEndDisplayList(),
};

Gfx g_atlas_tex_edge_dl[] = {
    gsDPPipeSync(),
    gsDPPipelineMode(G_PM_NPRIMITIVE),
    gsDPSetAlphaDither(G_AD_DISABLE),
    gsDPSetColorDither(G_CD_MAGICSQ),
    gsDPSetCombineKey(G_CK_NONE),
    gsDPSetTextureLOD(G_TL_TILE),
    gsDPSetTextureDetail(G_TD_CLAMP),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsDPSetTextureFilter(G_TF_BILERP),
    gsDPSetTextureConvert(G_TC_FILT),
    gsDPSetTextureLUT(G_TT_NONE),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsSPClearGeometryMode(G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                          G_TEXTURE_GEN_LINEAR),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BACK),
    gsDPSetRenderMode(G_RM_AA_TEX_EDGE, G_RM_AA_TEX_EDGE2),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetBlendColor(0, 0, 0, 1),
    gsSPEndDisplayList(),
};

AnimeCamera g_atlas_map_cam = {
    { 0.0f, 0.0f, 100.0f }, { 0.0f, 0.0f, 0.0f }, 0, 0xA00, 50.0f, 2000.0f, { 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f },
    32, 32, 0, 0, NULL, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f,
};

float g_atlas_cam_heights[2] = { 40.0f, 200.0f };

float g_atlas_cam_height_2 = 500.0f;

float g_atlas_cam_height_3 = 1124.0f;

int g_atlas_last_zoom = 1;

#if defined(JAPAN_0) || defined(JAPAN_1)
unsigned short g_atlas_waves[] = { WAVE_ATLAS, WAVE_ATLAS_FACE, WAVE_BACKDROP_1, 0 };
#elif defined(EUROPE)
unsigned short g_atlas_waves[] = { WAVE_ATLAS, WAVE_ATLAS_FACE, WAVE_ATLAS, 0 };
#else
unsigned short g_atlas_waves[] = { WAVE_ATLAS, WAVE_ATLAS_FACE, 0 };
#endif

// <<<<< bss >>>>>
Gfx g_atlas_fog_dl[24];
Gfx g_atlas_scroll_dl[32];
Gfx g_atlas_fade_dl[8];
// clang-format on

Gfx *atlas_make_fog_dl(int fog_min)
{
    Gfx *gfx = g_atlas_fog_dl;

    if (fog_min <= 0) {
        return gfx;
    }

    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_2CYCLE);
    gDPPipelineMode(gfx++, G_PM_NPRIMITIVE);
    gDPSetAlphaDither(gfx++, G_AD_DISABLE);
    gDPSetColorDither(gfx++, G_CD_MAGICSQ);
    gDPSetCombineKey(gfx++, G_CK_NONE);
    gDPSetTextureLOD(gfx++, G_TL_TILE);
    gDPSetTextureDetail(gfx++, G_TD_CLAMP);
    gDPSetTexturePersp(gfx++, G_TP_PERSP);
    gDPSetTextureFilter(gfx++, G_TF_BILERP);
    gDPSetTextureConvert(gfx++, G_TC_FILT);
    gDPSetTextureLUT(gfx++, G_TT_NONE);
    gSPClearGeometryMode(gfx++, G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG
                                    | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR);
    gSPSetGeometryMode(gfx++,
                       G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BACK | G_FOG | G_LIGHTING);
    gDPSetAlphaCompare(gfx++, G_AC_NONE);
    gDPSetRenderMode(gfx++, G_RM_FOG_SHADE_A, G_RM_AA_ZB_TEX_EDGE2);
    gDPSetCombineMode(gfx++, G_CC_MODULATERGBDECALA, G_CC_PASS2);
    gDPSetFogColor(gfx++, 255, 255, 255, 128);
    gSPFogPosition(gfx++, fog_min, 1000);
    gSPEndDisplayList(gfx++);

    ANIME_WRITEBACK(g_atlas_fog_dl, gfx);
    return g_atlas_fog_dl;
}

Gfx *atlas_make_scroll_dl(int alpha, Gfx *dl, int layers, int tmem, void *image, unsigned int width,
                          unsigned int height, int uls, int ult, int uls2, int ult2, int masks,
                          int maskt)
{
    Gfx *gfx = g_atlas_scroll_dl;

    gSPDisplayList(gfx++, dl);
    gDPSetPrimColor(gfx++, 0, 0, 0, 0, 0, alpha);
    GDP_LOAD_SCROLLED_BLOCK(gfx++, image, 0, G_TX_RENDERTILE, G_IM_FMT_RGBA, G_IM_SIZ_16b, width,
                            height, uls, ult, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP,
                            masks, maskt, G_TX_NOLOD, G_TX_NOLOD);

    if (layers == 2) {
        GDP_LOAD_SCROLLED_BLOCK(gfx++, image, tmem, 1, G_IM_FMT_RGBA, G_IM_SIZ_16b, width, height,
                                uls2, ult2, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP,
                                masks, maskt, G_TX_NOLOD, G_TX_NOLOD);
    }

    gSPEndDisplayList(gfx++);

    ANIME_WRITEBACK(g_atlas_scroll_dl, gfx);
    return g_atlas_scroll_dl;
}

void atlas_fade_main(Task *fade, ObjSolid *obj)
{
    AtlasFadeWork *L = ATLAS_FADE_WORK(fade);
    Gfx *gfx;

    if (0.001 < L->alpha_speed) {
        if (ABS_DIFF(L->target_alpha, L->alpha) < L->alpha_speed) {
            L->alpha = L->target_alpha;
            L->alpha_speed = 0.0f;
        } else if (L->target_alpha < L->alpha) {
            L->alpha -= L->alpha_speed;
        } else {
            L->alpha += L->alpha_speed;
        }
    }

    gfx = (Gfx *)L->gfx;
    obj->init_glist = (Gfx *)((unsigned int)gfx | ANIME_GLIST_COPY);
    gfx = (*yamamoto_begin_fill)(gfx);

    if (1.0 <= L->alpha) {
        (*yamamoto_fill_rect)(gfx, 0, 0, 320, 240, L->r, L->g, L->b, (int)L->alpha);
    }
}

void atlas_fade_nop(void) {}

void atlas_fade_nop_2(void) {}

void atlas_fade_nop_3(void) {}

void atlas_fade_nop_4(void) {}

void atlas_fade_to(Task *fade, float target)
{
    AtlasFadeWork *L = ATLAS_FADE_WORK(fade);

    L->target_alpha = target;
    L->alpha_speed = ABS_DIFF(L->target_alpha, L->alpha) / L->frames;
}

Task *atlas_fade_create(Task *task)
{
    Task *fade = (*tsk_create_last_from)(task, atlas_fade_main, WAVE_STAFF_ROLL_TLB);
    AtlasFadeWork *L;

    if (fade == NULL) {
        return NULL;
    }

    L = ATLAS_FADE_WORK(fade);
    (*yamamoto_alloc_solid_front)(fade, 11);
    L->frames = 16.0f;
    L->alpha = 255.0f;

    return fade;
}

void atlas_cam_main(Task *cam, ObjSolid *obj)
{
    AtlasCamWork *L = ATLAS_CAM_WORK(cam);
    float a;
    float b;
    float disc;
    float y;

    OPENING_TRACK_STEP(L->x, L->x_track, 0.001);
    OPENING_TRACK_STEP(L->y, L->y_track, 0.001);
    OPENING_TRACK_STEP(L->z, L->z_track, 0.001);

    if (L->clamp == 1) {
        if (L->y < 40.0f) {
            L->y = 40.0f;
        } else if (1124.0f < L->y) {
            L->y = 1124.0f;
        }

        if (L->x < -360.0 + 262.0 / 1084.0 * (L->y - 40.0f)) {
            L->x = -360.0 + 262.0 / 1084.0 * (L->y - 40.0f);
        } else if (L->x > 181.0 - 279.0 / 1084.0 * (L->y - 40.0f)) {
            L->x = 181.0 - 279.0 / 1084.0 * (L->y - 40.0f);
        }

        if (L->z < -298.0 + 238.0 / 1084.0 * (L->y - 40.0f)) {
            L->z = -298.0 + 238.0 / 1084.0 * (L->y - 40.0f);
        } else if (L->z > 183.0 - 243.0 / 1084.0 * (L->y - 40.0f)) {
            L->z = 183.0 - 243.0 / 1084.0 * (L->y - 40.0f);
        }
    }

    g_atlas_map_cam.at.x = L->x;
    g_atlas_map_cam.at.z = L->z;
    g_atlas_map_cam.eye.x = L->x;
    g_atlas_map_cam.eye.z = L->z + 200.0;
    g_atlas_map_cam.eye.y = L->y;
    a = -75.14089f;
    b = 0.04516446f;

    // clang-format off
    y = L->y; disc = a * a - 4.0 * b * (31438.934f - y); if (0.0f < disc) {
        // clang-format on
        atlas_make_fog_dl((float)((sqrtf(disc) - a) / (2.0 * b)));
    }

    g_atlas_map_cam.fovy = ((L->y - 40.0f) * (60.0 / 1084.0) + 100.0) * 16.0;
}

void atlas_cam_set_clamp(Task *cam, int value)
{
    AtlasCamWork *L = ATLAS_CAM_WORK(cam);

    L->clamp = value;
}

void atlas_cam_set_pos(Task *cam, float x, int zoom, float z)
{
    AtlasCamWork *L = ATLAS_CAM_WORK(cam);

    L->x = x;
    L->y = g_atlas_cam_heights[zoom];
    L->z = z;
}

void atlas_cam_move_by(Task *cam, float dx, float dz)
{
    AtlasCamWork *L = ATLAS_CAM_WORK(cam);

    L->x += dx;
    L->z += dz;
}

void atlas_cam_move_to(Task *cam, float x, float z)
{
    AtlasCamWork *L = ATLAS_CAM_WORK(cam);

    if (ABS_DIFF(L->x_track.target, x) < 0.1 && ABS_DIFF(L->y_track.target, L->y) < 0.1
        && ABS_DIFF(L->z_track.target, z) < 0.1) {
        return;
    }

    L->z_track.target = z;
    L->x_track.target = x;
    L->x_track.speed = ABS_DIFF(L->x_track.target, L->x) / 12.0;
    L->z_track.speed = ABS_DIFF(L->z_track.target, L->z) / 12.0;
}

void atlas_cam_zoom_to(Task *cam, int zoom)
{
    AtlasCamWork *L = ATLAS_CAM_WORK(cam);

    L->y_track.target = g_atlas_cam_heights[zoom];
    L->y_track.speed = ABS_DIFF(L->y_track.target, L->y) / 12.0;

    if (&g_atlas_cam_height_2 == &g_atlas_cam_heights[zoom] && L->saved == 1) {
        atlas_cam_move_to(cam, L->saved_x, L->saved_z);
        L->saved = 0;
    } else if (&g_atlas_cam_height_3 == &g_atlas_cam_heights[zoom] && L->saved == 0) {
        L->saved = 1;
        L->saved_x = L->x;
        L->saved_z = L->z;
    }
}

Task *atlas_cam_create(Task *task)
{
    Task *cam = tsk_create_last_from(task, atlas_cam_main, 0);
    ObjSolid *model;
    AtlasCamWork *L;

    if (cam == NULL) {
        return NULL;
    }

    L = ATLAS_CAM_WORK(cam);
    model = (ObjSolid *)obj_alloc_back(cam, 2, 1);
    if (model == NULL) {
        PRINTF(("Error: in atlas_create\n"));
        return NULL;
    }

    model->header.kind = 2;
    model->AModel = (unsigned int)&g_atlas_map_cam + ANIME_KIND_CAMERA;
    model->header.pri = 0;

    L->saved = 0;
    L->clamp = 1;
    L->x = 0.0f;
    L->z = 0.0f;
    L->y = 500.0f;

    return cam;
}

void atlas_map_main(Task *map, ObjSolid *obj)
{
    int scroll;
    AtlasMapWork *L = ATLAS_MAP_WORK(map);
    int i;
    void *image;
    Gfx *dl;
    Gfx *list;

    image = (void *)GetAddress((int)g_atlas_tex_12, WAVE_ATLAS);
    dl = atlas_make_scroll_dl(255, g_gfx_data_water_dl, 2, 0x100, image, 64, 32, scroll = L->scroll,
                              L->scroll + 5, 30 - L->scroll, scroll, 6, 5);
    list = (Gfx *)((unsigned int)dl | ANIME_GLIST_COPY);
    L->ground->init_glist = list;
    L->scroll++;

    if (L->cursor != NULL) {
        L->cursor->ry += 0x20;
        L->cursor->ry &= ANGLE_MASK;
    }

    if (++L->blink_timer > 20 && !L->hidden) {
        if (L->places[0] != NULL) {
            L->places[0]->hidden ^= 1;
        }

        for (i = 0; i < 15; i++) {
            if (L->places[i + 1] != NULL) {
                L->places[i + 1]->hidden ^= 1;
            }
        }

        L->blink_timer = 0;
    }
}

void atlas_map_show(Task *map)
{
    AtlasMapWork *L = ATLAS_MAP_WORK(map);
    int i;

    if (map != NULL) {
        L->hidden == 0;

        if (L->places[0] != NULL) {
            L->places[0]->hidden == 0;
        }

        for (i = 0; i < 15; i++) {
            if (L->places[i + 1] != NULL) {
                L->places[i + 1]->hidden == 0;
            }
        }
    }
}

void atlas_map_hide(Task *map)
{
    AtlasMapWork *L = ATLAS_MAP_WORK(map);
    int i;

    if (map != NULL) {
        L->hidden = 1;

        if (L->places[0] != NULL) {
            L->places[0]->hidden = 1;
        }

        for (i = 0; i < 15; i++) {
            if (L->places[i + 1] != NULL) {
                L->places[i + 1]->hidden = 1;
            }
        }
    }
}

void atlas_map_set_cursor(Task *map, float x, float y, float z)
{
    AtlasMapWork *L = ATLAS_MAP_WORK(map);

    if (map != NULL) {
        if (L->cursor != NULL) {
            L->cursor->tx = x;
            L->cursor->ty = y;
            L->cursor->tz = z;
            L->cursor->hidden = 0;
        }
    }
}

Task *atlas_map_create(Task *task, int count, int character, int stage, float stage_x,
                       float stage_y)
{
    Task *map = tsk_create_last_from(task, atlas_map_main, 0);
    float x;
    float y;
    float z;
    AtlasMapWork *L;
    ObjSolid *model;
    ObjGbg *image;
    unsigned int id;
    int i;

    if (map == NULL) {
        return NULL;
    }

    model = okutani_add_solid(map, (unsigned int)g_atlas_anim_F0 + ANIME_KIND_ANIME,
                              (Gfx *)((unsigned int)g_atlas_opa_dl | ANIME_GLIST_COPY), 0.0f, 0.0f,
                              0.0f, 0, 0, 0, 0.1f, 0.1f, 0.1f, WAVE_ATLAS, 0);
    model->header.pri = 8;
    model = okutani_add_solid(map, ANIME_MODEL(g_atlas_map_dl),
                              (Gfx *)((unsigned int)atlas_make_fog_dl(970) | ANIME_GLIST_COPY),
                              0.0f, 0.0f, 0.0f, 0, 0, 0, 0.1f, 0.1f, 0.1f, WAVE_ATLAS, 0);
    model->header.pri = 8;

    if (g_save.seen_time_bomb_scene == 0) {
        model = okutani_add_solid(map, ANIME_MODEL(g_atlas_dl_D1E0),
                                  (Gfx *)((unsigned int)atlas_make_fog_dl(970) | ANIME_GLIST_COPY),
                                  0.0f, 0.0f, 0.0f, 0, 0, 0, 0.1f, 0.1f, 0.1f, WAVE_ATLAS, 0);
        model->header.pri = 8;
    }

    L = ATLAS_MAP_WORK(map);
    L->ground = okutani_add_solid(map, ANIME_MODEL(g_atlas_ground_dl),
                                  (Gfx *)((unsigned int)atlas_make_fog_dl(970) | ANIME_GLIST_COPY),
                                  0.0f, 0.0f, 0.0f, 0, 0, 0, 0.1f, 0.1f, 0.1f, WAVE_ATLAS, 0);
    L->ground->header.pri = 8;

    image = (ObjGbg *)obj_alloc_back(map, 5, 1);
    if (image == NULL) {
        PRINTF(("Error: in atlas_create\n"));
        return NULL;
    }

#if defined(JAPAN_0) || defined(JAPAN_1)
    image->tex_data = (unsigned char *)GetAddress((int)g_backdrop_1_tex_1, WAVE_BACKDROP_1);
    image->pal_data =
        (unsigned char *)GetAddress((int)(g_backdrop_1_tex_1 + 640 * 240), WAVE_BACKDROP_1);
#else
    image->tex_data = (unsigned char *)GetAddress((int)g_atlas_tex_1, WAVE_ATLAS);
    image->pal_data = (unsigned char *)GetAddress((int)(g_atlas_tex_1 + 640 * 240), WAVE_ATLAS);
#endif

    image->u = 0.0f;
    image->flags = 0x8000 | 0x2000 | 0x8 | 0x1;
    image->header.pri = 0;
    image->v = 280.0f;

    switch (character) {
        case CHR_GOE:
        default:
            id = ANIME_MODEL(g_atlas_face_goemon_dl);
            break;
        case CHR_EBI:
            id = ANIME_MODEL(g_atlas_face_ebisumaru_dl);
            break;
        case CHR_SAS:
            id = ANIME_MODEL(g_atlas_face_sasuke_dl);
            break;
        case CHR_YAE:
            id = ANIME_MODEL(g_atlas_face_yae_dl);
            break;
    }

    L->cursor = okutani_add_solid(map, ANIME_MODEL(g_atlas_cursor_dl), g_gfx_data_lit_opa_dl, 0.0f,
                                  -10.0f, 0.0f, 0, 0, 0, 0.3f, 0.3f, 0.3f, WAVE_ATLAS, 0);
    L->cursor->header.pri = 8;
    L->cursor->hidden = 1;

    atlas_place_get_stage_pos(stage, stage_x, stage_y, &x, &y, &z);
    L->places[0] =
        okutani_add_solid(map, id, (Gfx *)((unsigned int)g_atlas_tex_edge_dl | ANIME_GLIST_COPY), x,
                          y, z, 0x8000, 0x8000, 0x8000, 0.2f, 0.2f, 0.2f, WAVE_ATLAS_FACE, 0);
    L->places[0]->header.pri = 9;

    for (i = 0; i < 15; i++) {
        if (atlas_place_get_pos(i, count, &x, &y, &z) == 1) {
            L->places[i + 1] = okutani_add_solid(
                map, ANIME_MODEL(g_atlas_face_place_dl),
                (Gfx *)((unsigned int)g_atlas_tex_edge_dl | ANIME_GLIST_COPY), x, y, z, 0x8000,
                0x8000, 0x8000, 0.2f, 0.2f, 0.2f, WAVE_ATLAS_FACE, 0);
            L->places[i + 1]->hidden ^= 1;
            L->places[i + 1]->header.pri = 9;
        }
    }

    return map;
}

void atlas_fade_in(Task *atlas, ObjSolid *obj)
{
    AtlasWork *L = ATLAS_WORK(atlas);
    Gfx *gfx;

    if (L->fade < 0) {
        L->fade_obj->init_glist = NULL;

        if (L->control != NULL) {
            tsk_chg(L->control);
        }

        return;
    }

    L->fade_obj->init_glist = (Gfx *)((unsigned int)g_atlas_fade_dl | ANIME_GLIST_COPY);
    gfx = yamamoto_begin_fill(g_atlas_fade_dl);
    gfx = yamamoto_fill_rect(gfx, 0, 0, 320, 240, 0, 0, 0, L->fade * 28);

    ANIME_WRITEBACK(L->fade_obj->init_glist, (gfx + 1));
    L->fade--;
}

void atlas_fade_out(Task *atlas, ObjSolid *obj)
{
    AtlasWork *L = ATLAS_WORK(atlas);
    Gfx *gfx;

    if (L->fade >= 10) {
        L->fade = 9;
        g_sys->pause_close_state = PAUSE_CLOSE_DONE;
    }

    L->fade_obj->init_glist = (Gfx *)((unsigned int)g_atlas_fade_dl | ANIME_GLIST_COPY);
    gfx = yamamoto_begin_fill(g_atlas_fade_dl);
    gfx = yamamoto_fill_rect(gfx, 0, 0, 320, 240, 0, 0, 0, L->fade * 28);

    ANIME_WRITEBACK(L->fade_obj->init_glist, (gfx + 1));
    L->fade++;
}

void atlas_control(Task *atlas, ObjSolid *obj)
{
    AtlasWork *L = ATLAS_WORK(atlas);
    unsigned int held;

    if (g_sys->pause_close_state == PAUSE_CLOSE_START) {
        g_atlas_last_zoom = L->zoom;
        L->fade = 0;
        tsk_chg(atlas_fade_out);
        return;
    }

    held = g_sys->controller[0].btn_held_down;
    if ((held & U_CBUTTONS) && !(L->last_buttons & U_CBUTTONS)) {
        L->zoom--;
    } else if ((held & D_CBUTTONS) && !(L->last_buttons & D_CBUTTONS)) {
        L->zoom++;
    }

    if (L->zoom < 0) {
        L->zoom = 0;
    }
    if (L->zoom >= 4) {
        L->zoom = 3;
    }

    L->last_buttons = held;
    atlas_cam_zoom_to(L->cam, L->zoom);
    atlas_cam_move_by(L->cam, g_sys->controller[0].stick_raw_x / 30.0,
                      -g_sys->controller[0].stick_raw_y / 30.0);
}

void atlas_load_waves(void)
{
    wave_uty_load_list(g_atlas_waves);
}

void atlas_delete(Task *task)
{
    g_sys->retraces_per_game_step = 2;
    tsk_kill_with_children(task);
}

Task *atlas_create(Task *task, int mode, int count, int character, int stage, float stage_x,
                   float stage_y)
{
    Task *atlas;
    AtlasWork *L;
    float x;
    float y;
    float z;
    ObjSolid *node;
    int i;

    PRINTF(("atlas_create in stage=%d x=%3.0f y=%3.0f \n", stage, stage_x, stage_y));

    for (i = 0; i < 16; i++) {
        PRINTF(("%d[%d]", i, g_save.map_point_reached[i]));
    }

    PRINTF(("\n"));

    atlas = tsk_create_last_from(task, atlas_fade_in, 0);
    if (atlas == NULL) {
        return NULL;
    }

    atlas_load_waves();
    g_sys->retraces_per_game_step = 1;

    node = (ObjSolid *)obj_alloc_back(atlas, 2, 1);
    if (node == NULL) {
        PRINTF(("Error: in atlas_create\n"));
        atlas_delete(atlas);
        return NULL;
    }

    node->header.kind = 2;
    node->AModel = (unsigned int)&g_atlas_ambient + ANIME_KIND_AMBIENT;
    node->header.pri = 0;

    node = (ObjSolid *)obj_alloc_back(atlas, 2, 1);
    if (node == NULL) {
        PRINTF(("Error: in atlas_create\n"));
        atlas_delete(atlas);
        return NULL;
    }

    node->header.kind = 2;
    node->AModel = (unsigned int)&g_atlas_light + ANIME_KIND_LIGHT;
    node->header.pri = 0;
    L = ATLAS_WORK(atlas);

    switch (mode) {
        case 0:
            L->control = atlas_control;
            break;

        case 1:
            L->control = koryuta_select_place;
            L->info = dinfo_create(atlas, 30, 20, 10);
            L->place = 13;

#ifndef JAPAN_0
            dinfo_set_place(L->info, 13);
#endif
            break;
    }

    L->count = count;
    L->stage = stage;
    L->stage_x = stage_x;
    L->stage_y = stage_y;

    L->map = atlas_map_create(atlas, count, character, stage, stage_x, stage_y);
    atlas_place_get_stage_pos(stage, stage_x, stage_y, &x, &y, &z);
    L->zoom = g_atlas_last_zoom;
    L->cam = atlas_cam_create(atlas);
    atlas_cam_set_pos(L->cam, x * 10.0, L->zoom, z * 10.0);

    L->fade_obj = yamamoto_alloc_solid_front(atlas, 11);
    L->fade = 9;
    PRINTF(("atlas_create out \n"));

    return atlas;
}

Task *atlas_create_flight(Task *task, int which)
{
    Task *atlas;
    float x;
    float y;
    float z;
    AtlasWork *L;
    ObjSolid *node;
    Task *fade;

    PRINTF(("atlas_create in \n"));
    atlas = tsk_create_last_from(task, koryuta_fly_to_place, 0);
    if (atlas == NULL) {
        return NULL;
    }

    atlas_load_waves();
    g_sys->retraces_per_game_step = 1;

    node = (ObjSolid *)obj_alloc_back(atlas, 2, 1);
    if (node == NULL) {
        PRINTF(("Error: in atlas_create\n"));
        atlas_delete(atlas);
        return NULL;
    }

    node->header.kind = 2;
    node->AModel = (unsigned int)&g_atlas_ambient + ANIME_KIND_AMBIENT;
    node->header.pri = 0;

    node = (ObjSolid *)obj_alloc_back(atlas, 2, 1);
    if (node == NULL) {
        PRINTF(("Error: in atlas_create\n"));
        atlas_delete(atlas);
        return NULL;
    }

    node->header.kind = 2;
    node->AModel = (unsigned int)&g_atlas_light + ANIME_KIND_LIGHT;
    node->header.pri = 0;
    L = ATLAS_WORK(atlas);

    switch (which) {
        case 0:
            L->stage = 0x138;
            L->place = 5;
            L->stage_x = -120.0f;
            L->stage_y = -300.0f;
            break;

        case 1:
            L->stage = 0x177;
            L->place = 7;
            L->stage_x = 0.0f;
            L->stage_y = 0.0f;
            break;
    }

    atlas_place_get_stage_pos(L->stage, L->stage_x, L->stage_y, &x, &y, &z);
    L->zoom = 1;
    L->cam = atlas_cam_create(atlas);
    atlas_cam_set_pos(L->cam, x * 10.0, L->zoom, z * 10.0);
    L->map = atlas_map_create(atlas, 0, 0, L->stage, L->stage_x, L->stage_y);

    L->fade_obj = yamamoto_alloc_solid_front(atlas, 11);
    L->fade = 0;
    fade = atlas_fade_create(atlas);
    atlas_fade_to(fade, 0.0f);
    PRINTF(("atlas_create out \n"));

    return atlas;
}
