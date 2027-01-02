/*
 * Author: Masahiro Yamamoto
 */

#include "opening/opening_objs.h"
#include "math_types.h"
#include "opening/opening.h"
#include "sys/anime.h"
#include "sys/gfx_data.h"
#include "sys/math.h"
#include "sys/okutani.h"
#include "sys/trig.h"
#include "sys/tsk.h"
#include "sys/wave_uty.h"
#include "sys/yamamoto.h"
#include "waves/enums.h"
#include "gfx/bspark/bspark.h"
#include "gfx/edo_tobira/edo_tobira.h"
#include "gfx/ksmoke/ksmoke.h"
#include "gfx/lball/lball.h"
#include "gfx/ooedo_tobira/ooedo_tobira.h"
#include "gfx/opening_danshin_ranko/opening_danshin_ranko.h"
#include "gfx/opening_siro/opening_siro.h"
#include "gfx/senkan/senkan.h"

// clang-format off

// <<<<< data >>>>>
Gfx g_opening_objs_battleship_dl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_2CYCLE),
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
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                          G_TEXTURE_GEN_LINEAR),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BACK | G_FOG | G_LIGHTING),
    gsDPSetAlphaCompare(G_AC_NONE),
    gsDPSetRenderMode(G_RM_FOG_SHADE_A, G_RM_AA_ZB_TEX_EDGE2),
    gsDPSetCombineMode(G_CC_MODULATEIDECALA, G_CC_PASS2),
    gsDPSetFogColor(0xA0, 0xD0, 0xFF, 0x80),
    gsSPFogPosition(980, 1000),
    gsSPEndDisplayList(),
};

Gfx g_opening_objs_xlu_dl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsSPClearGeometryMode(G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                          G_TEXTURE_GEN_LINEAR | G_LOD),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BACK),
    gsDPSetRenderMode(G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetBlendColor(0, 0, 0, 1),
    gsSPEndDisplayList(),
};

Gfx g_opening_objs_xlu_zcmp_dl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                          G_TEXTURE_GEN_LINEAR | G_LOD),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BACK),
    gsDPSetRenderMode(G_RM_AA_ZB_XLU_SURF, G_RM_AA_ZB_XLU_SURF2),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetBlendColor(0, 0, 0, 1),
    gsSPEndDisplayList(),
};

Gfx g_opening_objs_xlu_zupd_dl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                          G_TEXTURE_GEN_LINEAR | G_LOD),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BACK),
    gsDPSetRenderMode(G_RM_AA_ZB_XLU_SURF | Z_UPD, G_RM_AA_ZB_XLU_SURF2),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetBlendColor(0, 0, 0, 1),
    gsSPEndDisplayList(),
};

Gfx g_opening_objs_barrier_dl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                          G_TEXTURE_GEN_LINEAR | G_LOD),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BACK),
    gsDPSetRenderMode(G_RM_AA_ZB_XLU_SURF, G_RM_AA_ZB_XLU_SURF2),
    gsDPSetEnvColor(0x40, 0xFF, 0x40, 0xC0),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetBlendColor(0, 0, 0, 1),
    gsSPEndDisplayList(),
};

int g_opening_objs_img_segments[3] = { 3, 4, 5 };

OpeningImgFrame g_opening_objs_ksmoke_imgs[] = {
    { g_ksmoke_tex_16, WAVE_KSMOKE },
    { g_ksmoke_tex_1, WAVE_KSMOKE },
    { g_ksmoke_tex_2, WAVE_KSMOKE },
    { g_ksmoke_tex_3, WAVE_KSMOKE },
    { g_ksmoke_tex_4, WAVE_KSMOKE },
    { g_ksmoke_tex_5, WAVE_KSMOKE },
    { g_ksmoke_tex_6, WAVE_KSMOKE },
    { g_ksmoke_tex_7, WAVE_KSMOKE },
    { g_ksmoke_tex_8, WAVE_KSMOKE },
    { g_ksmoke_tex_9, WAVE_KSMOKE },
    { g_ksmoke_tex_10, WAVE_KSMOKE },
    { g_ksmoke_tex_11, WAVE_KSMOKE },
    { g_ksmoke_tex_12, WAVE_KSMOKE },
    { g_ksmoke_tex_13, WAVE_KSMOKE },
    { g_ksmoke_tex_14, WAVE_KSMOKE },
    { g_ksmoke_tex_15, WAVE_KSMOKE },
    { NULL, 0 },
};

OpeningImgFrame g_opening_objs_explosion_imgs[] = {
    { g_bspark_tex_16, WAVE_BSPARK },
    { g_bspark_tex_1, WAVE_BSPARK },
    { g_bspark_tex_2, WAVE_BSPARK },
    { g_bspark_tex_3, WAVE_BSPARK },
    { g_bspark_tex_4, WAVE_BSPARK },
    { g_bspark_tex_5, WAVE_BSPARK },
    { g_bspark_tex_6, WAVE_BSPARK },
    { g_bspark_tex_7, WAVE_BSPARK },
    { g_bspark_tex_8, WAVE_BSPARK },
    { g_bspark_tex_9, WAVE_BSPARK },
    { g_bspark_tex_10, WAVE_BSPARK },
    { g_bspark_tex_11, WAVE_BSPARK },
    { g_bspark_tex_12, WAVE_BSPARK },
    { g_bspark_tex_13, WAVE_BSPARK },
    { g_bspark_tex_14, WAVE_BSPARK },
    { g_bspark_tex_15, WAVE_BSPARK },
    { NULL, 0 },
};
// clang-format on

void opening_objs_img_start(ObjSolid *obj, OpeningImgFrame *frames, unsigned char index)
{
    OpeningImgAnim *anim = &OPENING_IMG_ANIM(obj)[index];

    if (obj != NULL) {
        anim->timer = 0;
        anim->index = 0;
        anim->frames = frames;
        obj->SegWave[g_opening_objs_img_segments[index]].data =
            GetAddress((int)frames->image, frames->wave_no);
    }
}

int opening_objs_img_step(ObjSolid *obj, unsigned char index, unsigned char period)
{
    OpeningImgAnim *anim = &OPENING_IMG_ANIM(obj)[index];
    OpeningImgFrame *frames;
    unsigned char *image;
    unsigned char next;
    unsigned int wave;

    if (obj == NULL) {
        return 0;
    }

    frames = anim->frames;
    if (frames == NULL) {
        return 0;
    }

    if (anim->timer >= period) {
        anim->timer = 0;
        next = anim->index + 1;
        image = frames[next].image;

        wave = frames[next].wave_no;
        if (wave != 0) {
            anim->index++;
            obj->SegWave[g_opening_objs_img_segments[index]].data = GetAddress((int)image, wave);
            return 1;
        }

        return 0;
    }

    anim->timer++;
    return 1;
}

int opening_objs_img_step_loop(ObjSolid *obj, unsigned char index, unsigned char period)
{
    OpeningImgAnim *anim = &OPENING_IMG_ANIM(obj)[index];
    OpeningImgFrame *frames;
    unsigned char *image;
    unsigned char next;
    unsigned short wave;

    if (obj == NULL) {
        return 0;
    }

    frames = anim->frames;

    if (anim->frames == NULL) {
        return 0;
    }

    if (anim->timer >= period) {
        anim->timer = 0;
        next = anim->index + 1;
        image = frames[next].image;

        if (wave = frames[next].wave_no) {
            anim->index++;
            obj->SegWave[g_opening_objs_img_segments[index]].data = GetAddress((int)image, wave);
            return 1;
        }

        anim->index = 0;
        next = anim->index;
        image = frames[next].image;
        wave = frames[next].wave_no;
        obj->SegWave[g_opening_objs_img_segments[index]].data = GetAddress((int)image, wave);

        return 0;
    }

    anim->timer++;
    return 1;
}

void opening_objs_battleship_main(Task *battleship, ObjSolid *obj)
{
    OpeningMoveWork *L = OPENING_MOVE_WORK(battleship);

    if (L->still == 0) {
        OPENING_TRACK_STEP(L->x, L->x_track, 0.0001);
        OPENING_TRACK_STEP(L->y, L->y_track, 0.0001);
        OPENING_TRACK_STEP(L->z, L->z_track, 0.0001);

        if (L->turn_frames != 0) {
            L->angle = (L->angle + L->turn_step) & ANGLE_MASK;
            L->turn_frames--;
        }
    }

    L->model->ry = L->angle;
    L->model->tx = L->x;
    L->model->ty = L->y;
    L->model->tz = L->z;
    L->barrier->ry = L->angle;
    L->barrier->tx = L->x;
    L->barrier->ty = L->y;
    L->barrier->tz = L->z;
}

void opening_objs_battleship_set_frames(Task *battleship, float frames)
{
    OpeningMoveWork *L = OPENING_MOVE_WORK(battleship);

    L->frames = frames;
}

void opening_objs_battleship_set_scale(Task *battleship, float scale)
{
    OpeningMoveWork *L = OPENING_MOVE_WORK(battleship);

    L->model->sz = scale;
    L->model->sx = L->model->sy = L->model->sz;
    L->barrier->sx = L->barrier->sy = L->barrier->sz = scale / 2;
}

void opening_objs_battleship_set_pos(Task *battleship, float x, float y, float z,
                                     unsigned short rot)
{
    OpeningMoveWork *L = OPENING_MOVE_WORK(battleship);

    L->x = x;
    L->y = y;
    L->z = z;
    L->angle = rot;
}

void opening_objs_battleship_get_pos(Task *battleship, float *x, float *y, float *z)
{
    OpeningMoveWork *L = OPENING_MOVE_WORK(battleship);

    *x = L->x;
    *y = L->y;
    *z = L->z;
}

void opening_objs_battleship_stop(Task *battleship)
{
    OpeningMoveWork *L = OPENING_MOVE_WORK(battleship);

    L->x_track.speed = 0.0f;
    L->y_track.speed = 0.0f;
    L->z_track.speed = 0.0f;
}

void opening_objs_battleship_turn_to(Task *battleship, float x, float z)
{
    OpeningMoveWork *L = OPENING_MOVE_WORK(battleship);
    unsigned short heading = trig_atan2(x - L->x, z - L->z) & ANGLE_MASK;

    L->turn_frames = L->frames + 0.5;
    L->turn_step = (heading - L->angle) / L->turn_frames;
}

void opening_objs_battleship_move_to(Task *battleship, float x, float y, float z)
{
    OpeningMoveWork *L = OPENING_MOVE_WORK(battleship);

    L->x_track.target = x;
    L->y_track.target = y;
    L->z_track.target = z;
    L->x_track.speed = ABS_DIFF(L->x_track.target, L->x) / L->frames;
    L->y_track.speed = ABS_DIFF(L->y_track.target, L->y) / L->frames;
    L->z_track.speed = ABS_DIFF(L->z_track.target, L->z) / L->frames;
    L->angle = trig_atan2(L->x_track.target - L->x, L->z_track.target - L->z) & ANGLE_MASK;
}

Task *opening_objs_battleship_create(Task *task, float x, float y, float z)
{
    Task *battleship = tsk_create_last_from(task, opening_objs_battleship_main, 0);
    ObjSolid *model;
    OpeningMoveWork *L;

    if (battleship == NULL) {
        return NULL;
    }

    L = OPENING_MOVE_WORK(battleship);
    L->model =
        okutani_add_solid(battleship, ANIME_MODEL(g_senkan_dl_4260), g_opening_objs_battleship_dl,
                          x, y, z, 0, 0, 0, 2.0f, 2.0f, 2.0f, WAVE_SENKAN, 0);
    model = okutani_add_solid(battleship, ANIME_MODEL(g_senkan_dl_51A0), g_opening_objs_barrier_dl,
                              x, y, z, 0, 0, 0, 1.0f, 1.0f, 1.0f, WAVE_SENKAN, 0);
    L->barrier = model;
    model->hidden = 1;

    L->x = x;
    L->y = y;
    L->z = z;
    return battleship;
}

void opening_objs_doors_main(Task *task, ObjSolid *obj) {}

Task *opening_objs_doors_create(Task *task)
{
    Task *door = tsk_create_last_from(task, opening_objs_doors_main, 0);

    if (door == NULL) {
        return NULL;
    }

    okutani_add_solid(door, (unsigned int)g_ooedo_tobira_anim_38 + ANIME_KIND_ANIME,
                      g_gfx_data_lit_opa_dl, -281.0f, 0.0f, 85.0f, 0, 0x200, 0, 0.1f, 0.1f, 0.1f,
                      WAVE_OOEDO_TOBIRA, WAVE_DOOR_DOTYU_UNI_TEX);
    okutani_add_solid(door, (unsigned int)g_edo_tobira_anim_58 + ANIME_KIND_ANIME,
                      g_gfx_data_lit_opa_dl, -162.0f, 0.0f, 297.0f, 0, 0x200, 0, 0.1f, 0.1f, 0.1f,
                      WAVE_EDO_TOBIRA, WAVE_DOOR_DOTYU_UNI_TEX);
    return door;
}

void opening_objs_castle_main(Task *door, ObjSolid *obj) {}

void opening_objs_castle_set_rot(Task *castle, float rot)
{
    ObjSolid *model = (ObjSolid *)castle->obj_head;

    model->ry = rot;
}

Task *opening_objs_castle_create(Task *task, float x, float y, float z)
{
    Task *castle = tsk_create_last_from(task, opening_objs_castle_main, 0);

    if (castle == NULL) {
        return NULL;
    }

    okutani_add_solid(castle, ANIME_MODEL(g_opening_siro_dl_1870), g_gfx_data_lit_opa_dl, x, y, z,
                      0, 0, 0, 0.1f, 0.1f, 0.1f, WAVE_OPENING_SIRO, 0);
    return castle;
}

void opening_objs_western_castle_main(Task *western_castle, ObjSolid *obj)
{
    OpeningObjsWesternCastleWork *L = OPENING_OBJS_WESTERN_CASTLE_WORK(western_castle);

    if (0.0001 < L->scale_speed) {
        if (ABS_DIFF(L->target_scale, obj->sz) < L->scale_speed) {
            obj->sz = L->target_scale;
            L->scale_speed = 0.0f;
        } else if (L->target_scale < obj->sz) {
            obj->sz -= L->scale_speed;
        } else {
            obj->sz += L->scale_speed;
        }
    }

    obj->sx = obj->sy = obj->sz;
}

void opening_objs_western_castle_set_frames(Task *western_castle, float frames)
{
    OpeningObjsWesternCastleWork *L = OPENING_OBJS_WESTERN_CASTLE_WORK(western_castle);

    L->frames = frames;
}

void opening_objs_western_castle_set_scale(Task *western_castle, float scale)
{
    ObjSolid *model = (ObjSolid *)western_castle->obj_head;

    model->sx = model->sy = model->sz = scale;
}

void opening_objs_western_castle_set_rot(Task *western_castle, float rot)
{
    ObjSolid *model = (ObjSolid *)western_castle->obj_head;

    model->ry = rot;
}

void opening_objs_western_castle_scale_to(Task *western_castle, float target)
{
    ObjSolid *model = (ObjSolid *)western_castle->obj_head;
    OpeningObjsWesternCastleWork *L = OPENING_OBJS_WESTERN_CASTLE_WORK(western_castle);

    L->target_scale = target;
    L->scale_speed = ABS_DIFF(L->target_scale, model->sz) / L->frames;
}

Task *opening_objs_western_castle_create(Task *task, float x, float y, float z)
{
    Task *western_castle = tsk_create_last_from(task, opening_objs_western_castle_main, 0);

    if (western_castle == NULL) {
        return NULL;
    }

    okutani_add_solid(western_castle, ANIME_MODEL(g_opening_siro_dl_4570), g_gfx_data_lit_opa_dl, x,
                      y, z, 0, 0, 0, 0.1f, 0.1f, 0.1f, WAVE_OPENING_SIRO, 0);
    return western_castle;
}

void lball_main(Task *light_ball, ObjSolid *obj)
{
    LBALL_W *L = LBALL_WORK(light_ball);

    OPENING_TRACK_STEP(obj->tx, L->x_track, 0.0001);
    OPENING_TRACK_STEP(obj->ty, L->y_track, 0.0001);
    OPENING_TRACK_STEP(obj->tz, L->z_track, 0.0001);

    if (0.0001 < L->scale_track.speed) {
        OPENING_TRACK_MOVE(obj->sz, L->scale_track);

        if (obj->sz < 0.0001) {
            tsk_kill_self_and_children();
            return;
        }
    }

    obj->sx = obj->sy = obj->sz;
    OPENING_TRACK_STEP(L->r, L->r_track, 0.0001);
    OPENING_TRACK_STEP(L->g, L->g_track, 0.0001);
    OPENING_TRACK_STEP(L->b, L->b_track, 0.0001);
    OPENING_TRACK_STEP(L->alpha, L->alpha_track, 0.0001);

    obj->init_glist = (Gfx *)((unsigned int)g_opening_ldl | ANIME_GLIST_COPY);
    gSPDisplayList(g_opening_ldl++, L->gfx);
    gDPSetEnvColor(g_opening_ldl++, (unsigned int)L->r, (unsigned int)L->g, (unsigned int)L->b,
                   (unsigned int)L->alpha);
    gSPEndDisplayList(g_opening_ldl++);

    ANIME_WRITEBACK(obj->init_glist, g_opening_ldl);
}

void lball_set_frames(Task *light_ball, float frames)
{
    LBALL_W *L = LBALL_WORK(light_ball);

    L->frames = frames;
}

void lball_scale_to(Task *light_ball, float scale)
{
    ObjSolid *model = (ObjSolid *)light_ball->obj_head;
    LBALL_W *L = LBALL_WORK(light_ball);

    L->scale_track.target = scale;
    L->scale_track.speed = ABS_DIFF(L->scale_track.target, model->sz) / L->frames;
}

void lball_move_to(Task *light_ball, float x, float y, float z)
{
    LBALL_W *L = LBALL_WORK(light_ball);
    ObjSolid *model = (ObjSolid *)light_ball->obj_head;

    L->x_track.target = x;
    L->y_track.target = y;
    L->z_track.target = z;
    L->x_track.speed = ABS_DIFF(L->x_track.target, model->tx) / L->frames;
    L->y_track.speed = ABS_DIFF(L->y_track.target, model->ty) / L->frames;
    L->z_track.speed = ABS_DIFF(L->z_track.target, model->tz) / L->frames;
}

void lball_color_to(Task *light_ball, unsigned char r, unsigned char g, unsigned char b,
                    unsigned char a)
{
    LBALL_W *L = LBALL_WORK(light_ball);

    L->r_track.target = r;
    L->g_track.target = g;
    L->b_track.target = b;
    L->alpha_track.target = a;
    L->r_track.speed = ABS_DIFF(L->r_track.target, L->r) / L->frames;
    L->g_track.speed = ABS_DIFF(L->g_track.target, L->g) / L->frames;
    L->b_track.speed = ABS_DIFF(L->b_track.target, L->b) / L->frames;
    L->alpha_track.speed = ABS_DIFF(L->alpha_track.target, L->alpha) / L->frames;
}

Task *lball_create(Task *task, float x, float y, float z, float scale, unsigned char r,
                   unsigned char g, unsigned char b, unsigned char a, int kind)
{
    Task *light_ball = tsk_create_last_from(task, lball_main, 0);
    ObjSolid *model;

    if (light_ball == NULL) {
        PRINTF(("Error: LBALL_W=%d \n", sizeof(LBALL_W)));
        return NULL;
    }

    LBALL_WORK(light_ball)->r = r;
    LBALL_WORK(light_ball)->g = g;
    LBALL_WORK(light_ball)->b = b;
    LBALL_WORK(light_ball)->alpha = a;

    if (kind == 1) {
        LBALL_WORK(light_ball)->gfx = g_opening_objs_xlu_zcmp_dl;
    } else {
        LBALL_WORK(light_ball)->gfx = g_opening_objs_xlu_dl;
    }

    model = okutani_add_solid(light_ball, ANIME_MODEL(g_lball_dl_120),
                              (Gfx *)((unsigned int)g_opening_ldl | ANIME_GLIST_COPY), x, y, z,
                              0x8000, 0x8000, 0x8000, scale, scale, scale, WAVE_LBALL, 0);
    model->header.pri++;
    gSPDisplayList(g_opening_ldl++, LBALL_WORK(light_ball)->gfx);
    gDPSetEnvColor(g_opening_ldl++, r, g, b, a);
    gSPEndDisplayList(g_opening_ldl++);

    ANIME_WRITEBACK(model->init_glist, g_opening_ldl);
    return light_ball;
}

void opening_objs_monitor_main(Task *monitor, ObjSolid *obj)
{
    OpeningObjsMonitorWork *L = OPENING_OBJS_MONITOR_WORK(monitor);

    switch (L->timer & 7) {
        case 0:
        case 1:
            L->screen->hidden = 0;
            L->frame->hidden = 0;
            L->frame->sz = 0.09f;
            break;

        case 4:
        case 5:
            L->screen->hidden = 0;
            L->frame->hidden = 0;
            L->frame->sz = 0.11f;
            break;

        case 2:
        case 3:
        case 6:
        case 7:
            L->screen->hidden = 1;
            L->frame->hidden = 1;
            break;
    }

    L->timer++;
}

Task *opening_objs_monitor_create(Task *task, float x, float y, float z, float to_x, float to_z)
{
    Task *monitor = tsk_create_last_from(task, opening_objs_monitor_main, 0);
    OpeningObjsMonitorWork *L;
    int angle;
    unsigned short heading;

    if (monitor == NULL) {
        return NULL;
    }

    angle = trig_atan2(to_x - x, to_z - z);
    heading = (angle + 0x200) & 0x3FF;
    L = OPENING_OBJS_MONITOR_WORK(monitor);
    L->screen = okutani_add_solid(monitor, ANIME_MODEL(g_opening_danshin_ranko_monitor_screen_dl),
                                  g_gfx_data_lit_opa_dl, x, y, z, 0x40, heading, 0, 0.1f, 0.1f,
                                  0.1f, WAVE_OPENING_DANSHIN_RANKO, 0);
    L->frame = okutani_add_solid(monitor, ANIME_MODEL(g_opening_danshin_ranko_monitor_frame_dl),
                                 g_gfx_data_lit_opa_dl, x, y, z, 0x40, heading, 0, 0.1f, 0.1f, 0.1f,
                                 WAVE_OPENING_DANSHIN_RANKO, 0);

    return monitor;
}

void opening_objs_beam_main(Task *beam, ObjSolid *obj)
{
    OpeningBeamWork *L = OPENING_BEAM_WORK(beam);

    OPENING_TRACK_STEP(L->scale_x, L->scale_x_track, 0.0001);
    OPENING_TRACK_STEP(L->scale_y, L->scale_y_track, 0.0001);
    L->model->tx = L->x;
    L->model->ty = L->y;
    L->model->tz = L->z;
    L->model->sx = L->scale_x;
    L->model->sy = L->scale_y;
    L->model->init_glist = (Gfx *)((unsigned int)g_opening_ldl | ANIME_GLIST_COPY);

    gSPDisplayList(g_opening_ldl++, g_opening_objs_xlu_dl);
    gDPSetEnvColor(g_opening_ldl++, (unsigned int)L->r, (unsigned int)L->g, (unsigned int)L->b,
                   (unsigned int)L->alpha);
    gSPEndDisplayList(g_opening_ldl++);

    ANIME_WRITEBACK(L->model->init_glist, g_opening_ldl);
}

void opening_objs_beam_set_frames(Task *beam, float frames)
{
    OpeningBeamWork *L = OPENING_BEAM_WORK(beam);

    L->frames = frames;
}

void opening_objs_beam_scale_x_to(Task *beam, float target)
{
    OpeningBeamWork *L = OPENING_BEAM_WORK(beam);

    L->scale_x_track.target = target;
    L->scale_x_track.speed = ABS_DIFF(L->scale_x_track.target, L->scale_x) / L->frames;
}

void opening_objs_beam_scale_y_to(Task *beam, float target)
{
    OpeningBeamWork *L = OPENING_BEAM_WORK(beam);

    L->scale_y_track.target = target;
    L->scale_y_track.speed = ABS_DIFF(L->scale_y_track.target, L->scale_y) / L->frames;
}

void opening_objs_beam_face(Task *beam, float x, float y, float z, float to_x, float to_y,
                            float to_z)
{
    OpeningBeamWork *L = OPENING_BEAM_WORK(beam);
    Vec3f dir;
    unsigned short rot[3];
    unsigned short angle;

    dir.x = x - L->x;
    dir.y = y - L->y;
    dir.z = z - L->z;

    angle = math_angle_to_point(L->model, &dir, to_x, to_y, to_z);
    dir.x = x - L->x;
    dir.y = y - L->y;
    dir.z = z - L->z;

    math_tilt_rotation(rot, &dir, 0, angle, 0);
    L->model->rx = rot[0];
    L->model->ry = rot[1];
    L->model->rz = rot[2];
}

Task *opening_objs_beam_create(Task *task, float x, float y, float z, unsigned char r,
                               unsigned char g, unsigned char b, unsigned char a)
{
    Task *beam = tsk_create_last_from(task, opening_objs_beam_main, 0);
    OpeningBeamWork *L;

    if (beam == NULL) {
        return NULL;
    }

    // clang-format off
    OPENING_BEAM_WORK(beam)->x = x; OPENING_BEAM_WORK(beam)->y = y; OPENING_BEAM_WORK(beam)->z = z;
    // clang-format on
    OPENING_BEAM_WORK(beam)->r = r;
    OPENING_BEAM_WORK(beam)->g = g;
    OPENING_BEAM_WORK(beam)->b = b;
    OPENING_BEAM_WORK(beam)->alpha = a;
    OPENING_BEAM_WORK(beam)->scale_x = 0.1f;
    OPENING_BEAM_WORK(beam)->scale_y = 0.0f;

    L = OPENING_BEAM_WORK(beam);
    L->model = okutani_add_solid(beam, ANIME_MODEL(g_lball_dl_40),
                                 (Gfx *)((unsigned int)g_opening_ldl | ANIME_GLIST_COPY), x, y, z,
                                 0x8000, 0x8000, 0x8000, 0.1f, 0.0f, 0.1f, WAVE_LBALL, 0);
    L->model->header.pri++;

    gSPDisplayList(g_opening_ldl++, g_opening_objs_xlu_dl);
    gDPSetEnvColor(g_opening_ldl++, r, g, b, a);
    gSPEndDisplayList(g_opening_ldl++);

    ANIME_WRITEBACK(L->model->init_glist, g_opening_ldl);
    return beam;
}

void ksmoke_main(Task *smoke, ObjSolid *obj)
{
    KSMOKE_W *L = KSMOKE_WORK(smoke);

    OPENING_TRACK_STEP(obj->tx, L->x_track, 0.0001);
    OPENING_TRACK_STEP(obj->ty, L->y_track, 0.0001);
    OPENING_TRACK_STEP(obj->tz, L->z_track, 0.0001);

    if (0.0001 < L->scale_track.speed) {
        OPENING_TRACK_MOVE(obj->sz, L->scale_track);

        if (obj->sz < 0.0001) {
            tsk_kill_self_and_children();
            return;
        }
    }

    obj->sx = obj->sy = obj->sz;
    OPENING_TRACK_STEP(L->r, L->r_track, 0.0001);
    OPENING_TRACK_STEP(L->g, L->g_track, 0.0001);
    OPENING_TRACK_STEP(L->b, L->b_track, 0.0001);

    if (0.0001 < L->alpha_track.speed) {
        OPENING_TRACK_MOVE(L->alpha, L->alpha_track);

        if (L->alpha < 0.0001) {
            tsk_kill_self_and_children();
            return;
        }
    }

    opening_objs_img_step_loop(obj, 0, 4);
    obj->init_glist = (Gfx *)((unsigned int)g_opening_ldl | ANIME_GLIST_COPY);
    gSPDisplayList(g_opening_ldl++, L->gfx);
    gDPSetEnvColor(g_opening_ldl++, (unsigned int)L->r, (unsigned int)L->g, (unsigned int)L->b,
                   (unsigned int)L->alpha);
    gSPEndDisplayList(g_opening_ldl++);

    ANIME_WRITEBACK(obj->init_glist, g_opening_ldl);
}

void ksmoke_set_frames(Task *smoke, float frames)
{
    KSMOKE_W *L = KSMOKE_WORK(smoke);

    L->frames = frames;
}

void ksmoke_scale_to(Task *smoke, float scale)
{
    ObjSolid *model = (ObjSolid *)smoke->obj_head;
    KSMOKE_W *L = KSMOKE_WORK(smoke);

    L->scale_track.target = scale;
    L->scale_track.speed = ABS_DIFF(L->scale_track.target, model->sz) / L->frames;
}

void ksmoke_move_to(Task *smoke, float x, float y, float z)
{
    KSMOKE_W *L = KSMOKE_WORK(smoke);
    ObjSolid *model = (ObjSolid *)smoke->obj_head;

    L->x_track.target = x;
    L->y_track.target = y;
    L->z_track.target = z;
    L->x_track.speed = ABS_DIFF(L->x_track.target, model->tx) / L->frames;
    L->y_track.speed = ABS_DIFF(L->y_track.target, model->ty) / L->frames;
    L->z_track.speed = ABS_DIFF(L->z_track.target, model->tz) / L->frames;
}

void ksmoke_color_to(Task *smoke, unsigned char r, unsigned char g, unsigned char b,
                     unsigned char a)
{
    KSMOKE_W *L = KSMOKE_WORK(smoke);

    L->r_track.target = r;
    L->g_track.target = g;
    L->b_track.target = b;
    L->alpha_track.target = a;
    L->r_track.speed = ABS_DIFF(L->r_track.target, L->r) / L->frames;
    L->g_track.speed = ABS_DIFF(L->g_track.target, L->g) / L->frames;
    L->b_track.speed = ABS_DIFF(L->b_track.target, L->b) / L->frames;
    L->alpha_track.speed = ABS_DIFF(L->alpha_track.target, L->alpha) / L->frames;
}

Task *ksmoke_create(Task *task, float x, float y, float z, float scale, unsigned char r,
                    unsigned char g, unsigned char b, unsigned char a, int kind)
{
    Task *smoke = tsk_create_last_from(task, ksmoke_main, 0);
    ObjSolid *model;

    if (smoke == NULL) {
        PRINTF(("Error: KSMOKE_W=%d \n", sizeof(KSMOKE_W)));
        return NULL;
    }

    KSMOKE_WORK(smoke)->r = r;
    KSMOKE_WORK(smoke)->g = g;
    KSMOKE_WORK(smoke)->b = b;
    KSMOKE_WORK(smoke)->alpha = a;

    if (kind == 1) {
        KSMOKE_WORK(smoke)->gfx = g_opening_objs_xlu_zcmp_dl;
    } else {
        KSMOKE_WORK(smoke)->gfx = g_opening_objs_xlu_dl;
    }

    model = okutani_add_solid(smoke, ANIME_MODEL(g_ksmoke_dl_40),
                              (Gfx *)((unsigned int)g_opening_ldl | ANIME_GLIST_COPY), x, y, z,
                              0x8000, 0x8000, 0x8000, scale, scale, scale, WAVE_KSMOKE, 0);
    model->header.pri++;
    gSPDisplayList(g_opening_ldl++, KSMOKE_WORK(smoke)->gfx);
    gDPSetEnvColor(g_opening_ldl++, r, g, b, a);
    gSPEndDisplayList(g_opening_ldl++);

    ANIME_WRITEBACK(model->init_glist, g_opening_ldl);
    opening_objs_img_start(model, g_opening_objs_ksmoke_imgs, 0);
    return smoke;
}

void bspark_main(Task *explosion, ObjSolid *obj)
{
    BsparkWork *L = BSPARK_WORK(explosion);
    float x = L->link.offset_x;
    float y = L->link.offset_y;
    float z = L->link.offset_z;

    OPENING_TRACK_STEP(x, L->x_track, 0.0001);
    OPENING_TRACK_STEP(y, L->y_track, 0.0001);
    OPENING_TRACK_STEP(z, L->z_track, 0.0001);
    L->link.offset_x = x;
    L->link.offset_y = y;
    L->link.offset_z = z;

    if (0.0001 < L->scale_track.speed) {
        OPENING_TRACK_MOVE(obj->sz, L->scale_track);

        if (obj->sz < 0.0001) {
            tsk_kill_self_and_children();
            return;
        }
    }

    obj->sx = obj->sy = obj->sz;

    if (0.0001 < L->alpha_track.speed) {
        OPENING_TRACK_MOVE(L->alpha, L->alpha_track);

        if (L->alpha < 0.0001) {
            tsk_kill_self_and_children();
            return;
        }
    }

    opening_objs_img_step_loop(obj, 0, 2);
    obj->init_glist = (Gfx *)((unsigned int)g_opening_ldl | ANIME_GLIST_COPY);
    gSPDisplayList(g_opening_ldl++, L->gfx);
    gDPSetEnvColor(g_opening_ldl++, 0, 0, 0, (unsigned int)L->alpha);
    gSPEndDisplayList(g_opening_ldl++);
    link3D_update(explosion);
}

void bspark_set_frames(Task *explosion, float frames)
{
    BsparkWork *L = BSPARK_WORK(explosion);

    L->frames = frames;
}

void bspark_scale_to(Task *explosion, float scale)
{
    ObjSolid *model = (ObjSolid *)explosion->obj_head;
    BsparkWork *L;

    BSPARK_WORK(explosion)->scale_track.target = scale;
    L = BSPARK_WORK(explosion);
    L->scale_track.speed = ABS_DIFF(L->scale_track.target, model->sz) / L->frames;
}

void bspark_set_pos(Task *explosion, float x, float y, float z)
{
    BsparkWork *L = BSPARK_WORK(explosion);

    L->link.offset_x = x;
    L->link.offset_y = y;
    L->link.offset_z = z;
}

void bspark_move_to(Task *explosion, float x, float y, float z)
{
    BsparkWork *L;

    BSPARK_WORK(explosion)->x_track.target = x;
    BSPARK_WORK(explosion)->y_track.target = y;
    BSPARK_WORK(explosion)->z_track.target = z;
    L = BSPARK_WORK(explosion);
    L->x_track.speed = ABS_DIFF(L->x_track.target, L->link.offset_x) / L->frames;
    L->y_track.speed = ABS_DIFF(L->y_track.target, L->link.offset_y) / L->frames;
    L->z_track.speed = ABS_DIFF(L->z_track.target, L->link.offset_z) / L->frames;
}

void bspark_fade_to(Task *explosion, unsigned char alpha)
{
    BsparkWork *L;

    BSPARK_WORK(explosion)->alpha_track.target = alpha;
    L = BSPARK_WORK(explosion);
    L->alpha_track.speed = ABS_DIFF(L->alpha_track.target, L->alpha) / L->frames;
}

Task *bspark_create(Task *task, float x, float y, float z, float scale, unsigned char alpha,
                    int kind)
{
    Task *explosion = tsk_create_last_from(task, bspark_main, 0);
    BsparkWork *L;
    ObjSolid *model;

    PRINTF(("bspark_create: in \n"));

    if (explosion == NULL) {
        PRINTF(("Error: _type_=%d \n", kind));
        return NULL;
    }

    L = BSPARK_WORK(explosion);
    link3D_set_parent(explosion, task);
    link3D_set_pos(explosion, x, y, z);
    link3D_update(explosion);
    L->alpha = alpha;

    if (kind == 1) {
        L->gfx = g_opening_objs_xlu_zcmp_dl;
    } else {
        L->gfx = g_opening_objs_xlu_dl;
    }

    model = okutani_add_solid(explosion, ANIME_MODEL(g_bspark_dl_40),
                              (Gfx *)((unsigned int)g_opening_ldl | ANIME_GLIST_COPY), L->link.x,
                              L->link.y, L->link.z, 0x8000, 0x8000, 0x8000, scale, scale, scale,
                              WAVE_BSPARK, 0);
    model->header.pri++;
    gSPDisplayList(g_opening_ldl++, L->gfx);
    gDPSetEnvColor(g_opening_ldl++, 0, 0, 0, alpha);
    gSPEndDisplayList(g_opening_ldl++);

    opening_objs_img_start(model, g_opening_objs_explosion_imgs, 0);
    PRINTF(("bspark_create: out \n"));
    return explosion;
}
