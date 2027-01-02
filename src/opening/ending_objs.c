/*
 * Author: Masahiro Yamamoto
 */

#include "opening/ending_objs.h"
#include "math_types.h"
#include "memory_map.h"
#include "douchu/stage_main.h"
#include "opening/opening.h"
#include "sys/anime.h"
#include "sys/gfx_data.h"
#include "sys/math.h"
#include "sys/obj_alloc.h"
#include "sys/okutani.h"
#include "sys/sys.h"
#include "sys/trig.h"
#include "sys/tsk.h"
#include "sys/wave_uty.h"
#include "sys/yamamoto.h"
#include "files/enums.h"
#include "gfx/ending_photo/ending_photo.h"
#include "gfx/ending_space/ending_space.h"
#include "gfx/haikei_space/haikei_space.h"
#include "gfx/haikei_sunset/haikei_sunset.h"
#include "gfx/impact/impact.h"
#include "gfx/kirakira/kirakira.h"

// clang-format off

// <<<<< data >>>>>
Gfx g_ending_objs_portrait_dl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetTextureFilter(G_TF_POINT),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                          G_TEXTURE_GEN_LINEAR | G_LOD),
    gsSPSetGeometryMode(G_CULL_BACK),
    gsDPSetRenderMode(G_RM_XLU_SURF, G_RM_XLU_SURF2),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetBlendColor(0, 0, 0, 1),
    gsSPEndDisplayList(),
};

Vtx g_ending_objs_space_quad[4] = {
    { { { 0, 0, 0 }, 0, { 0, 60 << 6 }, { 0, 0, 0x7E, 0xFF } } },
    { { { 0, 2, 0 }, 0, { 0, 0 }, { 0, 0, 0x7E, 0xFF } } },
    { { { 1, 2, 0 }, 0, { 30 << 6, 0 }, { 0, 0, 0x7E, 0xFF } } },
    { { { 1, 0, 0 }, 0, { 30 << 6, 60 << 6 }, { 0, 0, 0x7E, 0xFF } } },
};

Gfx g_ending_objs_photo_dl[] = {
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
    gsDPSetCombineLERP(PRIMITIVE, ENVIRONMENT, TEXEL0, ENVIRONMENT, 0, 0, 0, ENVIRONMENT,
                       PRIMITIVE, ENVIRONMENT, TEXEL0, ENVIRONMENT, 0, 0, 0, ENVIRONMENT),
    gsDPSetRenderMode(G_RM_XLU_SURF, G_RM_XLU_SURF2),
    gsSPEndDisplayList(),
};

// <<<<< bss >>>>>
Vtx g_ending_objs_space_vtx[80][4];
Gfx g_ending_objs_space_dl[6600];
unsigned int g_ending_objs_photo_img;
// clang-format on

void xpot_main(Task *escape_pod, ObjSolid *obj)
{
    XpotWork *L = XPOT_WORK(escape_pod);
    Vec3f dir;
    unsigned short rot[3];
    float x = L->link.offset_x;
    float y = L->link.offset_y;
    float z = L->link.offset_z;

    rot[0] = L->link.rx;
    rot[1] = L->link.ry;
    rot[2] = L->link.rz;

    dir.x = L->x_track.target - x;
    dir.y = L->y_track.target - y;
    dir.z = L->z_track.target - z;

    math_normalize(&dir);
    L->spin_x += 12;
    L->spin_x &= ANGLE_MASK;
    L->spin_y += 6;
    L->spin_y &= ANGLE_MASK;
    L->spin_z += 3;
    L->spin_z &= ANGLE_MASK;

    math_tilt_rotation(rot, &dir, L->spin_x, L->spin_y, L->spin_z);
    L->link.offset_rx = rot[0];
    L->link.offset_ry = rot[1];
    L->link.offset_rz = rot[2];

    OPENING_TRACK_STEP(L->model->sz, L->scale_track, (1e-05) / 10);
    L->model->sx = L->model->sy = L->model->sz;
    OPENING_TRACK_STEP(x, L->x_track, 0.0001);
    OPENING_TRACK_STEP(y, L->y_track, 0.0001);
    OPENING_TRACK_STEP(z, L->z_track, 0.0001);

    L->link.offset_x = x;
    L->link.offset_y = y;
    L->link.offset_z = z;
    link3D_update(escape_pod);
}

void xpot_set_frames(Task *escape_pod, float frames)
{
    XpotWork *L = XPOT_WORK(escape_pod);

    L->frames = frames;
}

void xpot_set_pos(Task *escape_pod, float x, float y, float z)
{
    XpotWork *L = XPOT_WORK(escape_pod);

    L->link.offset_x = x;
    L->link.offset_y = y;
    L->link.offset_z = z;
}

void xpot_get_pos(Task *escape_pod, float *x, float *y, float *z)
{
    XpotWork *L = XPOT_WORK(escape_pod);

    *x = L->link.offset_x;
    *y = L->link.offset_y;
    *z = L->link.offset_z;
}

void xpot_stop(Task *escape_pod)
{
    XpotWork *L = XPOT_WORK(escape_pod);

    L->x_track.speed = 0.0f;
    L->y_track.speed = 0.0f;
    L->z_track.speed = 0.0f;
}

void xpot_face(Task *escape_pod, float x, float z) {}

void xpot_scale_to(Task *escape_pod, float scale)
{
    XpotWork *L = XPOT_WORK(escape_pod);

    L->scale_track.target = scale;
    L->scale_track.speed = ABS_DIFF(L->scale_track.target, L->model->sz) / L->frames;
}

void xpot_set_scale(Task *escape_pod, float scale)
{
    XpotWork *L = XPOT_WORK(escape_pod);

    L->model->sz = scale;
    L->model->sx = L->model->sy = L->model->sz;
    L->scale_track.speed = 0.0f;
}

void xpot_move_to(Task *escape_pod, float x, float y, float z)
{
    XpotWork *L = XPOT_WORK(escape_pod);

    L->x_track.target = x;
    L->y_track.target = y;
    L->z_track.target = z;
    L->x_track.speed = ABS_DIFF(L->x_track.target, L->link.offset_x) / L->frames;
    L->y_track.speed = ABS_DIFF(L->y_track.target, L->link.offset_y) / L->frames;
    L->z_track.speed = ABS_DIFF(L->z_track.target, L->link.offset_z) / L->frames;
}

Task *xpot_create(Task *task, float x, float y, float z)
{
    Task *escape_pod = tsk_create_last_from(task, xpot_main, 0);
    XpotWork *L;
    ObjSolid *model;

    PRINTF(("xpot_create: in \n"));

    if (escape_pod == NULL) {
        PRINTF(("Error: _type_=%d \n"));
        return NULL;
    }

    L = XPOT_WORK(escape_pod);
    link3D_set_parent(escape_pod, NULL);
    link3D_set_pos(escape_pod, x, y, z);
    link3D_update(escape_pod);

    model = okutani_add_solid(escape_pod, ANIME_MODEL(g_ending_space_pod_dl),
                              g_gfx_data_lit_tex_edge_dl, L->link.x, L->link.y, L->link.z, 0, 0, 0,
                              0.1f, 0.1f, 0.1f, FILE_ENDING_SPACE, 0);
    L->model = model;
    PRINTF(("xpot_create: out \n"));
    return escape_pod;
}

void spback_main(Task *backdrop, ObjSolid *obj)
{
    SpbackWork *L = SPBACK_WORK(backdrop);

    switch (L->mode) {
        case SPBACK_SPACE:
            if (L->steps > 0) {
                L->x += L->x_speed;
                L->steps--;
                L->y += L->y_speed;
            }

            L->image->u = L->x;
            L->image->v = L->y;
            break;

        case SPBACK_SUNSET:
            stage_main_backdrop_scroll(L->image, L->image->tex_width, L->image->tex_height);
            break;
    }
}

void spback_check(Task *backdrop)
{
    SpbackWork *L = SPBACK_WORK(backdrop);

    PRINTF(("spback_check: D[%08X] L[%08X] \n", backdrop, L));
    PRINTF(("spback_check: L->x[%f] \n", L->x));
}

void spback_set_frames(Task *backdrop, float frames)
{
    SpbackWork *L = SPBACK_WORK(backdrop);

    L->frames = frames;
}

void spback_scroll_to(Task *backdrop, float x, float y)
{
    SpbackWork *L = SPBACK_WORK(backdrop);

    L->target_x = x;
    L->target_y = y;
    L->x_speed = ABS_DIFF(L->target_x, L->x) / L->frames;
    L->y_speed = ABS_DIFF(L->target_y, L->y) / L->frames;
}

void spback_scroll(Task *backdrop, float speed_x, float speed_y, int steps)
{
    SpbackWork *L = SPBACK_WORK(backdrop);

    L->steps = steps;
    L->x_speed = speed_x;
    L->y_speed = speed_y;
}

Task *spback_create(Task *task, float x, float y, int mode)
{
    Task *backdrop = tsk_create_last_from(task, spback_main, 0);
    SpbackWork *L;

    if (backdrop == NULL) {
        return NULL;
    }

    SPBACK_WORK(backdrop)->x = x;
    SPBACK_WORK(backdrop)->y = y;
    SPBACK_WORK(backdrop)->mode = mode;

    L = SPBACK_WORK(backdrop);
    L->image = (ObjGbg *)obj_alloc_back(backdrop, 5, 1);
    if (L->image == NULL) {
        PRINTF(("Error: in spback_create\n"));
        return NULL;
    }

    L->image->u = L->x;
    L->image->v = L->y;
    L->image->header.pri = 1;
    L->image->tex_width = 640;
    L->image->tex_height = 240;
    L->image->w = 319.0f;
    L->image->h = 239.0f;
    L->image->x = 0.0f;
    L->image->y = 0.0f;

    switch (mode) {
        case SPBACK_SPACE:
            L->image->flags = 0x2009;
            L->image->tex_data =
                (unsigned char *)GetAddress((int)g_haikei_space_tex_1, FILE_HAIKEI_SPACE);
            L->image->pal_data = (unsigned char *)GetAddress(
                (int)(g_haikei_space_tex_1 + 640 * 240), FILE_HAIKEI_SPACE);
            L->image->file_id = FILE_HAIKEI_SPACE;
            break;

        case SPBACK_SUNSET:
            L->image->flags = 0xA009;
            L->image->tex_data =
                (unsigned char *)GetAddress((int)g_haikei_sunset_tex_1, FILE_HAIKEI_SUNSET);
            L->image->pal_data = (unsigned char *)GetAddress(
                (int)(g_haikei_sunset_tex_1 + 640 * 240), FILE_HAIKEI_SUNSET);
            L->image->file_id = FILE_HAIKEI_SUNSET;
            break;
    }

    return backdrop;
}

void spback2_main(Task *backdrop, ObjSolid *obj)
{
    Spback2Work *L = SPBACK2_WORK(backdrop);

    if (L->alpha_speed > 0.0001) {
        if (ABS_DIFF(L->target_alpha, L->alpha) < L->alpha_speed) {
            L->alpha = L->target_alpha;
            L->alpha_speed = 0.0f;
        } else if (L->target_alpha < L->alpha) {
            L->alpha -= L->alpha_speed;
        } else {
            L->alpha += L->alpha_speed;
        }
    }

    if (L->alpha > 255.0f) {
        L->image->alpha = 255;
    } else if (L->alpha < 0.0f) {
        L->image->alpha = 0;
    } else {
        L->image->alpha = (int)L->alpha;
    }

    if (L->steps > 0) {
        L->u += L->u_speed;
        L->steps--;
        L->v += L->v_speed;
    }

    L->image->u = L->u;
    L->image->v = L->v;
}

void spback2_scroll(Task *backdrop, float speed_x, float speed_y, int steps)
{
    Spback2Work *L = SPBACK2_WORK(backdrop);

    L->steps = steps;
    L->u_speed = speed_x;
    L->alpha = speed_y;
}

void spback2_set_frames(Task *backdrop, float frames)
{
    Spback2Work *L = SPBACK2_WORK(backdrop);

    L->frames = frames;
}

void spback2_fade_to(Task *backdrop, unsigned char alpha)
{
    Spback2Work *L;

    SPBACK2_WORK(backdrop)->target_alpha = alpha;
    L = SPBACK2_WORK(backdrop);
    L->alpha_speed = ABS_DIFF(L->target_alpha, L->alpha) / L->frames;
}

Task *spback2_create(Task *task, float x, float y, int draw_list)
{
    Task *backdrop = tsk_create_last_from(task, spback2_main, 0);
    Spback2Work *L;
    unsigned int texels;
    unsigned int palette;

    if (backdrop == NULL) {
        return NULL;
    }

    SPBACK2_WORK(backdrop)->u = x;
    SPBACK2_WORK(backdrop)->v = y;

    L = SPBACK2_WORK(backdrop);
    L->image = (ObjGbg *)obj_alloc_back(backdrop, 5, 1);
    if (L->image == NULL) {
        PRINTF(("Error: in spback2_create\n"));
        return NULL;
    }

    texels = GetAddress((int)g_haikei_space_tex_1, FILE_HAIKEI_SPACE);
    L->image->tex_data = (unsigned char *)texels;
    palette = GetAddress((int)(g_haikei_space_tex_1 + 640 * 240), FILE_HAIKEI_SPACE);
    L->image->pal_data = (unsigned char *)palette;
    L->image->file_id = FILE_HAIKEI_SPACE;
    L->image->u = x;
    L->image->v = y;
    L->image->flags = 0x2019;
    L->image->header.pri = draw_list;
    L->image->tex_width = 640;
    L->image->tex_height = 240;
    L->image->w = 319.0f;
    L->image->h = 239.0f;
    L->image->x = 0.0f;
    L->image->y = 0.0f;
    L->image->alpha = L->alpha;

    return backdrop;
}

void ending_objs_dancin_portrait_main(Task *dancin, ObjSolid *obj)
{
    EndingObjsPortraitWork *L = ENDING_OBJS_PORTRAIT_WORK(dancin);

    if (L->alpha_speed > 0.0001) {
        if (ABS_DIFF(L->target_alpha, L->alpha) < L->alpha_speed) {
            L->alpha = L->target_alpha;
            L->alpha_speed = 0.0f;
        } else if (L->target_alpha < L->alpha) {
            L->alpha -= L->alpha_speed;
        } else {
            L->alpha += L->alpha_speed;
        }
    }

    obj->init_glist = (Gfx *)((unsigned int)g_opening_ldl | ANIME_GLIST_COPY);
    gSPDisplayList(g_opening_ldl++, L->gfx);
    gDPSetEnvColor(g_opening_ldl++, 0, 0, 0, L->alpha);
    gSPEndDisplayList(g_opening_ldl++);
}

void ending_objs_dancin_portrait_set_frames(Task *dancin, float frames)
{
    EndingObjsPortraitWork *L = ENDING_OBJS_PORTRAIT_WORK(dancin);

    L->frames = frames;
}

void ending_objs_dancin_portrait_fade_to(Task *dancin, unsigned char alpha)
{
    EndingObjsPortraitWork *L;

    ENDING_OBJS_PORTRAIT_WORK(dancin)->target_alpha = alpha;
    L = ENDING_OBJS_PORTRAIT_WORK(dancin);
    L->alpha_speed = ABS_DIFF(L->target_alpha, L->alpha) / L->frames;
}

Task *ending_objs_dancin_portrait_create(Task *task, float x, float y, float z)
{
    Task *dancin = tsk_create_last_from(task, ending_objs_dancin_portrait_main, 0);
    EndingObjsPortraitWork *L;
    ObjSolid *model;

    if (dancin == NULL) {
        return NULL;
    }

    L = ENDING_OBJS_PORTRAIT_WORK(dancin);
    L->gfx = g_ending_objs_portrait_dl;
    model = okutani_add_solid(dancin, ANIME_MODEL(g_ending_space_danshin_dl),
                              (Gfx *)((unsigned int)g_opening_ldl | ANIME_GLIST_COPY), x, y, z,
                              0x8000, 0x8000, 0x8000, 50.0f, 50.0f, 50.0f, FILE_ENDING_SPACE, 0);
    model->header.pri--;

    gSPDisplayList(g_opening_ldl++, L->gfx);
    gDPSetEnvColor(g_opening_ldl++, 0, 0, 0, L->alpha);
    gSPEndDisplayList(g_opening_ldl++);
    return dancin;
}

void ending_objs_lily_portrait_main(Task *lily, ObjSolid *obj)
{
    EndingObjsPortraitWork *L = ENDING_OBJS_PORTRAIT_WORK(lily);

    if (L->alpha_speed > 0.0001) {
        if (ABS_DIFF(L->target_alpha, L->alpha) < L->alpha_speed) {
            L->alpha = L->target_alpha;
            L->alpha_speed = 0.0f;
        } else if (L->target_alpha < L->alpha) {
            L->alpha -= L->alpha_speed;
        } else {
            L->alpha += L->alpha_speed;
        }
    }

    obj->init_glist = (Gfx *)((unsigned int)g_opening_ldl | ANIME_GLIST_COPY);
    gSPDisplayList(g_opening_ldl++, L->gfx);
    gDPSetEnvColor(g_opening_ldl++, 0, 0, 0, L->alpha);
    gSPEndDisplayList(g_opening_ldl++);
}

void ending_objs_lily_portrait_set_frames(Task *lily, float frames)
{
    EndingObjsPortraitWork *L = ENDING_OBJS_PORTRAIT_WORK(lily);

    L->frames = frames;
}

void ending_objs_lily_portrait_fade_to(Task *lily, unsigned char alpha)
{
    EndingObjsPortraitWork *L;

    ENDING_OBJS_PORTRAIT_WORK(lily)->target_alpha = alpha;
    L = ENDING_OBJS_PORTRAIT_WORK(lily);
    L->alpha_speed = ABS_DIFF(L->target_alpha, L->alpha) / L->frames;
}

Task *ending_objs_lily_portrait_create(Task *task, float x, float y, float z)
{
    Task *lily = tsk_create_last_from(task, ending_objs_lily_portrait_main, 0);
    EndingObjsPortraitWork *L;
    ObjSolid *model;

    if (lily == NULL) {
        return NULL;
    }

    L = ENDING_OBJS_PORTRAIT_WORK(lily);
    L->gfx = g_ending_objs_portrait_dl;
    model = okutani_add_solid(lily, ANIME_MODEL(g_ending_space_ranko_dl),
                              (Gfx *)((unsigned int)g_opening_ldl | ANIME_GLIST_COPY), x, y, z,
                              0x8000, 0x8000, 0x8000, 50.0f, 50.0f, 50.0f, FILE_ENDING_SPACE, 0);
    model->header.pri--;

    gSPDisplayList(g_opening_ldl++, L->gfx);
    gDPSetEnvColor(g_opening_ldl++, 0, 0, 0, L->alpha);
    gSPEndDisplayList(g_opening_ldl++);
    return lily;
}

void kirakira_main(Task *twinkle, ObjSolid *obj)
{
    KirakiraWork *L = KIRAKIRA_WORK(twinkle);
    float wave;
    float alpha;

    L->model->time += L->anim_speed;

    if (L->anim_speed > 0.0f && L->model->time > 14.0f) {
        L->model->time = 14.0f;
        L->anim_speed *= -1.0f;
    } else if (L->anim_speed < 0.0f && L->model->time < 5.0f) {
        L->model->time = 5.0f;
        L->anim_speed *= -1.0f;
    }

    wave = trig_sin(L->model->time * 25.6);
    alpha = wave * 255.0;
    L->model->init_glist = (Gfx *)((unsigned int)g_opening_ldl | ANIME_GLIST_COPY);

    gSPDisplayList(g_opening_ldl++, L->gfx);
    gDPSetEnvColor(g_opening_ldl++, 0x20, 0x20, 0xFF, alpha);
    gSPEndDisplayList(g_opening_ldl++);

    L->model2->init_glist = (Gfx *)((unsigned int)g_opening_ldl | ANIME_GLIST_COPY);
    gSPDisplayList(g_opening_ldl++, L->gfx);
    gDPSetEnvColor(g_opening_ldl++, 0x60, 0x60, 0xFF, alpha);
    gSPEndDisplayList(g_opening_ldl++);
}

Task *kirakira_create(Task *task, float x, float y, float z, float scale)
{
    Task *twinkle = tsk_create_last_from(task, kirakira_main, 0);
    KirakiraWork *L;

    PRINTF(("kirakira_create: in \n"));

    if (twinkle == NULL) {
        return NULL;
    }

    L = KIRAKIRA_WORK(twinkle);
    L->anim_speed = 1.0f;
    L->gfx = g_okutani_kiran_dl;
    L->model = okutani_add_solid(twinkle, (unsigned int)g_kirakira_anim_48 + ANIME_KIND_ANIME,
                                 (Gfx *)((unsigned int)g_opening_ldl | ANIME_GLIST_COPY), x, y, z,
                                 0, 0, 0, scale, scale, scale, FILE_KIRAKIRA, 0);
    L->model->header.pri++;

    gSPDisplayList(g_opening_ldl++, L->gfx);
    gDPSetEnvColor(g_opening_ldl++, 0x20, 0x20, 0xFF, 0);
    gSPEndDisplayList(g_opening_ldl++);

    L->model2 = okutani_add_solid(twinkle, ANIME_MODEL(g_kirakira_dl_170),
                                  (Gfx *)((unsigned int)g_opening_ldl | ANIME_GLIST_COPY), x, y, z,
                                  0, 0, 0, scale, scale, scale, FILE_KIRAKIRA, 0);
    L->model2->header.pri += 2;
    gSPDisplayList(g_opening_ldl++, L->gfx);
    gDPSetEnvColor(g_opening_ldl++, 0x60, 0x60, 0xFF, 0);
    gSPEndDisplayList(g_opening_ldl++);

    PRINTF(("kirakira_create: out \n"));
    return twinkle;
}

void ending_objs_impact_main(Task *impact, ObjSolid *obj)
{
    EndingObjsImpactWork *L = ENDING_OBJS_IMPACT_WORK(impact);
    float last;

    OPENING_TRACK_STEP(obj->sz, L->scale_track, 0.0001);
    obj->sx = obj->sy = obj->sz;
    OPENING_TRACK_STEP(L->x, L->x_track, 0.0001);
    OPENING_TRACK_STEP(L->y, L->y_track, 0.0001);
    OPENING_TRACK_STEP(L->z, L->z_track, 0.0001);

    obj->tx = L->x;
    obj->ty = L->y;
    obj->tz = L->z;
    obj->time += L->anim_speed;

    last = anime_get_frame_count(obj) - 1.0f;
    if (last < obj->time) {
        if (L->act == 7) {
            ending_objs_impact_set_anim(impact, 1);
        } else if (L->act == 8) {
            ending_objs_impact_set_anim(impact, ENDING_IMPACT_STAND);
        } else if (L->act == 1) {
            obj->time = 0.0f;
        } else {
            obj->time = last;
        }
    } else if (obj->time < 0.0f) {
        if (L->act == 1) {
            obj->time = last;
        } else {
            obj->time = 0.0f;
        }
    }
}

void ending_objs_impact_set_frames(Task *impact, float frames)
{
    EndingObjsImpactWork *L = ENDING_OBJS_IMPACT_WORK(impact);

    L->frames = frames;
}

void ending_objs_impact_scale_to(Task *impact, float scale)
{
    ObjSolid *model = (ObjSolid *)impact->obj_head;
    EndingObjsImpactWork *L;

    ENDING_OBJS_IMPACT_WORK(impact)->scale_track.target = scale;
    L = ENDING_OBJS_IMPACT_WORK(impact);
    L->scale_track.speed = ABS_DIFF(L->scale_track.target, model->sz) / L->frames;
}

void ending_objs_impact_set_anim(Task *impact, int mode)
{
    EndingObjsImpactWork *L = ENDING_OBJS_IMPACT_WORK(impact);
    ObjSolid *model = (ObjSolid *)impact->obj_head;

    switch (mode) {
        case ENDING_IMPACT_STAND:
            L->act = 0;
            L->anim_speed = 0.1f;
            model->AModel = (unsigned int)g_impact_anim_39B0 + ANIME_KIND_ANIME;
            model->time = anime_get_frame_count(model) - 1.0f;
            return;

        case ENDING_IMPACT_FLY:
            L->act = 0;
            L->anim_speed = 0.1f;
            model->AModel = (unsigned int)g_impact_anim_3E70 + ANIME_KIND_ANIME;
            model->time = anime_get_frame_count(model) - 1.0f;
            return;
    }

    model->time = 0.0f;
}

void ending_objs_impact_face(Task *impact, float x, float z)
{
    EndingObjsImpactWork *L = ENDING_OBJS_IMPACT_WORK(impact);
    ObjSolid *model = (ObjSolid *)impact->obj_head;

    model->ry = trig_atan2(x - L->x, z - L->z) & ANGLE_MASK;
}

void ending_objs_impact_set_pos(Task *impact, float x, float y, float z)
{
    EndingObjsImpactWork *L = ENDING_OBJS_IMPACT_WORK(impact);

    L->x = x;
    L->y = y;
    L->z = z;
}

void ending_objs_impact_get_pos(Task *impact, float *x, float *y, float *z)
{
    EndingObjsImpactWork *L = ENDING_OBJS_IMPACT_WORK(impact);

    *x = L->x;
    *y = L->y;
    *z = L->z;
}

void ending_objs_impact_set_scale(Task *impact, float scale)
{
    ObjSolid *model = (ObjSolid *)impact->obj_head;

    model->sx = model->sy = model->sz = scale;
}

void ending_objs_impact_move_to(Task *impact, float x, float y, float z)
{
    EndingObjsImpactWork *L;

    ENDING_OBJS_IMPACT_WORK(impact)->x_track.target = x;
    ENDING_OBJS_IMPACT_WORK(impact)->y_track.target = y;
    ENDING_OBJS_IMPACT_WORK(impact)->z_track.target = z;
    L = ENDING_OBJS_IMPACT_WORK(impact);
    L->x_track.speed = ABS_DIFF(L->x_track.target, L->x) / L->frames;
    L->y_track.speed = ABS_DIFF(L->y_track.target, L->y) / L->frames;
    L->z_track.speed = ABS_DIFF(L->z_track.target, L->z) / L->frames;
}

Task *ending_objs_impact_create(Task *task, float x, float y, float z)
{
    Task *impact = tsk_create_last_from(task, ending_objs_impact_main, 0);

    if (impact == NULL) {
        return NULL;
    }

    ENDING_OBJS_IMPACT_WORK(impact)->x = x;
    ENDING_OBJS_IMPACT_WORK(impact)->y = y;
    ENDING_OBJS_IMPACT_WORK(impact)->z = z;
    okutani_add_solid(impact, (unsigned int)g_impact_anim_39B0 + ANIME_KIND_ANIME,
                      g_gfx_data_lit_tex_edge_dl, x, y, z, 0, 0, 0, 0.5f, 0.5f, 0.5f, FILE_IMPACT,
                      0);

    return impact;
}

void ending_objs_cockpit_main(Task *task, ObjSolid *obj) {}

Task *ending_objs_cockpit_create(Task *task, float x, float y, float z)
{
    Task *cockpit = tsk_create_last_from(task, ending_objs_cockpit_main, 0);

    if (cockpit == NULL) {
        return NULL;
    }

    okutani_add_solid(cockpit, ANIME_MODEL(g_ending_space_cockpit_dl), g_gfx_data_lit_opa_dl, x, y,
                      z, 0, 0, 0, 0.1f, 0.1f, 0.1f, FILE_ENDING_SPACE, 0);
    return cockpit;
}

void ending_objs_earth_main(Task *earth, ObjSolid *obj) {}

void ending_objs_earth_get_pos(Task *earth, float *x, float *y, float *z)
{
    ObjSolid *model = (ObjSolid *)earth->obj_head;

    *x = model->tx;
    *y = model->ty;
    *z = model->tz;
}

Task *ending_objs_earth_create(Task *task, float x, float y, float z)
{
    Task *earth = tsk_create_last_from(task, ending_objs_earth_main, 0);

    if (earth == NULL) {
        return NULL;
    }

    okutani_add_solid(earth, ANIME_MODEL(g_ending_space_earth_dl), g_gfx_data_lit_tex_edge_dl, x, y,
                      z, 0x8000, 0x8000, 0x8000, 0.3f, 0.3f, 0.3f, FILE_ENDING_SPACE, 0);
    return earth;
}

void ending_objs_space_main(Task *space, ObjSolid *obj)
{
    EndingObjsSpaceWork *L = ENDING_OBJS_SPACE_WORK(space);

    if (L->alpha_speed > 0.0001) {
        if (ABS_DIFF(L->target_alpha, L->alpha) < L->alpha_speed) {
            L->alpha = L->target_alpha;
            L->alpha_speed = 0.0f;
        } else if (L->target_alpha < L->alpha) {
            L->alpha -= L->alpha_speed;
        } else {
            L->alpha += L->alpha_speed;
        }
    }

    obj->init_glist = (Gfx *)((unsigned int)g_opening_ldl | ANIME_GLIST_COPY);
    gDPSetEnvColor(g_opening_ldl++, 0, 0, 0, ENDING_OBJS_SPACE_WORK(space)->alpha);
    gSPEndDisplayList(g_opening_ldl++);
}

unsigned int g_make_space(unsigned int texels, unsigned int palette)
{
    Gfx *gfx = g_ending_objs_space_dl;
    int i;
    int j;
    Vtx *v;

    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gSPClearGeometryMode(gfx++, G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG
                                    | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD);
    gSPSetGeometryMode(gfx++, G_CULL_BACK);
    gDPSetTexturePersp(gfx++, G_TP_NONE);
    gDPSetTextureDetail(gfx++, G_TD_CLAMP);
    gDPSetTextureLOD(gfx++, G_TL_TILE);
    gDPSetTextureFilter(gfx++, G_TF_BILERP);
    gDPSetTextureConvert(gfx++, G_TC_FILT);
    gDPSetCombineLERP(gfx++, 0, 0, 0, TEXEL0, 0, 0, 0, ENVIRONMENT, 0, 0, 0, TEXEL0, 0, 0, 0,
                      ENVIRONMENT);
    gDPSetAlphaCompare(gfx++, G_AC_NONE);
    gDPSetRenderMode(gfx++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
    gDPSetTextureLUT(gfx++, G_TT_RGBA16);
    gDPLoadTLUT_pal256(gfx++, palette);
    gSPTexture(gfx++, 0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON);

    for (j = 0; j < 4; j++) {
        for (i = 0; i < 20; i++) {
            v = g_ending_objs_space_vtx[i + j * 20] + 0;
            v->v = g_ending_objs_space_quad[0].v;
            v->v.ob[1] = 2 - j * 2;
            v->v.ob[0] = i - 10;

            v = g_ending_objs_space_vtx[i + j * 20] + 1;
            v->v = g_ending_objs_space_quad[1].v;
            v->v.ob[1] = 4 - j * 2;
            v->v.ob[0] = i - 10;

            v = g_ending_objs_space_vtx[i + j * 20] + 2;
            v->v = g_ending_objs_space_quad[2].v;
            v->v.ob[1] = 4 - j * 2;
            v->v.ob[0] = i - 9;

            v = g_ending_objs_space_vtx[i + j * 20] + 3;
            v->v = g_ending_objs_space_quad[3].v;
            v->v.ob[1] = 2 - j * 2;
            v->v.ob[0] = i - 9;

            SPACE_LOAD_TILE(gfx++, texels, i * 30, j * 60, i * 30 + 31, j * 60 + 63);
            gSPVertex(gfx++, g_ending_objs_space_vtx[i + j * 20], 4, 0);
            gSP2Triangles(gfx++, 2, 1, 0, 0, 3, 2, 0, 0);
        }
    }

    gSPEndDisplayList(gfx);
    PRINTF(("g_make_space: dl=%d \n", gfx - g_ending_objs_space_dl));
    osWritebackDCache(g_ending_objs_space_vtx, sizeof(g_ending_objs_space_vtx));
    osWritebackDCache(g_ending_objs_space_dl, sizeof(g_ending_objs_space_dl));

    return (unsigned int)g_ending_objs_space_dl;
}

void ending_objs_space_set_draw_list(Task *space, int draw_list)
{
    ObjSolid *model = (ObjSolid *)space->obj_head;

    model->header.pri = draw_list;
}

void ending_objs_space_set_frames(Task *space, float frames)
{
    EndingObjsSpaceWork *L = ENDING_OBJS_SPACE_WORK(space);

    L->frames = frames;
}

void ending_objs_space_fade_to(Task *space, unsigned char alpha)
{
    EndingObjsSpaceWork *L;

    ENDING_OBJS_SPACE_WORK(space)->target_alpha = alpha;
    L = ENDING_OBJS_SPACE_WORK(space);
    L->alpha_speed = ABS_DIFF(L->target_alpha, L->alpha) / L->frames;
}

Task *ending_objs_space_create(Task *task, float x, float y, float z, int draw_list,
                               unsigned char alpha)
{
    Task *space = tsk_create_last_from(task, ending_objs_space_main, 0);
    ObjSolid *model;
    unsigned int palette;
    unsigned int texels;

    if (space == NULL) {
        return NULL;
    }

    texels = GetAddress((int)g_haikei_space_tex_1, FILE_HAIKEI_SPACE);
    palette = GetAddress((int)(g_haikei_space_tex_1 + 640 * 240), FILE_HAIKEI_SPACE);
    ENDING_OBJS_SPACE_WORK(space)->alpha = alpha;
    model = okutani_add_solid(space, g_make_space(texels, palette) + ANIME_KIND_MODEL,
                              g_gfx_data_lit_opa_dl, x, y, z, 0, 0, 0, 50.0f, 50.0f, 50.0f, 0, 0);
    model->header.pri = draw_list;

    return space;
}

void ending_objs_photo_make(void)
{
    unsigned short *fb = g_frame_bufs[g_sys->cur_frame_buf];
    unsigned char *dst = (unsigned char *)g_ending_objs_photo_img;
    unsigned short *tile;
    int tile_y;
    int tile_x;
    int y = 0;
    int x;

    unsigned short pixel = 0;
    unsigned short r;
    unsigned short g;
    unsigned char out;

    for (tile_y = 0; tile_y < SCREEN_HEIGHT; tile_y += 60) {
        for (tile_x = 0, tile = fb; tile_x < SCREEN_WIDTH; tile_x += 32, tile += 32) {
            for (y = 0; y < 60; y++) {
                for (x = 0; x != 32;) {
                    pixel = tile[(tile_y + y) * SCREEN_WIDTH + x++];
                    r = (pixel >> 11) & 0x1F;
                    g = (pixel >> 6) & 0x1F;
                    pixel = (pixel >> 1) & 0x1F;
                    out = (r + g + pixel) / 3 / 2 << 4;
                    pixel = tile[(tile_y + y) * SCREEN_WIDTH + x++];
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

Gfx *ending_objs_photo_draw(Gfx *gfx, unsigned char r1, unsigned char g1, unsigned char b1,
                            unsigned char r2, unsigned char g2, unsigned char b2,
                            unsigned char alpha)
{
    unsigned char *image = (unsigned char *)g_ending_objs_photo_img;
    int width = 32;
    int height = 60;
    int size = width * height / 2;
    int i;
    int j;
    int y;

    gSPDisplayList(gfx++, g_ending_objs_photo_dl);
    gDPSetPrimColor(gfx++, 0, 0, r1, g1, b1, 255);
    gDPSetEnvColor(gfx++, r2, g2, b2, alpha);

    for (j = 0; j < 4; j++) {
        y = j * height;

        for (i = 0; i < 10; i++) {
            gDPPipeSync(gfx++);
            gDPLoadTextureBlock_4b(gfx++, image, G_IM_FMT_I, width, height, 0, G_TX_CLAMP,
                                   G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            gSPTextureRectangle(gfx++, (i * width) << 2, y << 2, (i * width + width) << 2,
                                (y + height) << 2, G_TX_RENDERTILE, 0, 0, 1 << 10, 1 << 10);
            image += size;
        }
    }

    gSPEndDisplayList(gfx);
    return gfx;
}

void ending_objs_photo_main(Task *photo, ObjSolid *obj)
{
    EndingObjsPhotoWork *L = ENDING_OBJS_PHOTO_WORK(photo);

    if (L->alpha_speed > 0.0001) {
        if (ABS_DIFF(L->target_alpha, L->alpha) < L->alpha_speed) {
            L->alpha = L->target_alpha;
            L->alpha_speed = 0.0f;
        } else if (L->target_alpha < L->alpha) {
            L->alpha -= L->alpha_speed;
        } else {
            L->alpha += L->alpha_speed;
        }
    }

    obj->init_glist = (Gfx *)((unsigned int)g_opening_ldl | ANIME_GLIST_COPY);
    g_opening_ldl =
        ending_objs_photo_draw(g_opening_ldl, L->r1, L->g1, L->b1, L->r2, L->g2, L->b2, L->alpha);
    g_opening_ldl++;
}

void ending_objs_photo_set_frames(Task *photo, float frames)
{
    EndingObjsPhotoWork *L = ENDING_OBJS_PHOTO_WORK(photo);

    L->frames = frames;
}

void ending_objs_photo_fade_to(Task *photo, float alpha)
{
    EndingObjsPhotoWork *L;

    ENDING_OBJS_PHOTO_WORK(photo)->target_alpha = alpha;
    L = ENDING_OBJS_PHOTO_WORK(photo);
    L->alpha_speed = ABS_DIFF(L->target_alpha, L->alpha) / L->frames;
}

Task *ending_objs_photo_create(Task *task, unsigned char r1, unsigned char g1, unsigned char b1,
                               unsigned char r2, unsigned char g2, unsigned char b2)
{
    Task *photo = tsk_create_last_from(task, ending_objs_photo_main, 0);

    if (photo == NULL) {
        return NULL;
    }

    ENDING_OBJS_PHOTO_WORK(photo)->r1 = r1;
    ENDING_OBJS_PHOTO_WORK(photo)->g1 = g1;
    ENDING_OBJS_PHOTO_WORK(photo)->b1 = b1;
    ENDING_OBJS_PHOTO_WORK(photo)->r2 = r2;
    ENDING_OBJS_PHOTO_WORK(photo)->g2 = g2;
    ENDING_OBJS_PHOTO_WORK(photo)->b2 = b2;
    ENDING_OBJS_PHOTO_WORK(photo)->alpha = 0.0f;

    g_ending_objs_photo_img = (*GetAddress)((int)g_ending_photo_tex_1, FILE_ENDING_PHOTO);
    ending_objs_photo_make();
    yamamoto_alloc_solid_back(photo, 9);
    return photo;
}
