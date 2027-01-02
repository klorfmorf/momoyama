/*
 * Author: Masahiro Yamamoto
 */

#include "opening/geton_objs.h"
#include "math_types.h"
#include "douchu/pl_init.h"
#include "opening/opening.h"
#include "opening/opening_objs.h"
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
#include "gfx/butai/butai.h"
#include "gfx/debris/debris.h"
#include "gfx/ebisumaru_demo/ebisumaru_demo.h"
#include "gfx/geton_beam/geton_beam.h"
#include "gfx/geton_machinery/geton_machinery.h"
#include "gfx/goemon_demo/goemon_demo.h"
#include "gfx/goemon_wink/goemon_wink.h"
#include "gfx/haikei_hangar/haikei_hangar.h"
#include "gfx/haikei_sky/haikei_sky.h"
#include "gfx/haikei_sunset/haikei_sunset.h"
#include "gfx/impact/impact.h"
#include "gfx/impact_bust/impact_bust.h"
#include "gfx/sakura/sakura.h"
#include "gfx/sasuke_demo/sasuke_demo.h"
#include "gfx/stage_douchu_6/stage_douchu_6.h"
#include "gfx/stage_siro_156/stage_siro_156.h"
#include "gfx/stage_siro_193/stage_siro_193.h"
#include "gfx/yae_demo/yae_demo.h"

// clang-format off

// <<<<< data >>>>>
Gfx g_geton_objs_fog_dl[] = {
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
    gsDPSetFogColor(0, 0, 0, 0x80),
    gsSPFogPosition(900, 1000),
    gsSPEndDisplayList(),
};

Gfx g_geton_objs_metal_dl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                          G_TEXTURE_GEN_LINEAR),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BACK | G_LIGHTING | G_TEXTURE_GEN),
    gsDPSetAlphaDither(G_AD_DISABLE),
    gsDPSetColorDither(G_CD_MAGICSQ),
    gsDPSetCombineKey(G_CK_NONE),
    gsDPSetTextureLOD(G_TL_TILE),
    gsDPSetTextureDetail(G_TD_CLAMP),
    gsDPSetTextureLUT(G_TT_NONE),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsDPSetTextureFilter(G_TF_BILERP),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetBlendColor(0, 0, 0, 1),
    gsDPSetRenderMode(G_RM_AA_ZB_OPA_SURF, G_RM_AA_ZB_OPA_SURF2),
    gsDPPipeSync(),
    gsSPTexture(0x800, 0x1000, 0, G_TX_RENDERTILE, G_ON),
    gsSPEndDisplayList(),
};

Gfx g_geton_objs_eye_dl[] = {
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
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BACK | G_LIGHTING),
    gsDPSetRenderMode(G_RM_AA_ZB_TEX_EDGE, G_RM_AA_ZB_TEX_EDGE2),
    gsSPEndDisplayList(),
};

unsigned short g_geton_objs_pl_files[4] = { FILE_GOEMON_DEMO, FILE_EBISUMARU_DEMO, FILE_SASUKE_DEMO, FILE_YAE_DEMO };

OpeningImgFrame g_geton_objs_goe_imgs[] = { { g_goemon_demo_tex_6, FILE_GOEMON_DEMO }, { NULL, 0 } };

OpeningImgFrame g_geton_objs_goe_wink_imgs[] = {
    { g_goemon_wink_tex_1, FILE_GOEMON_WINK },
    { g_goemon_demo_tex_6, FILE_GOEMON_DEMO },
    { NULL, 0 },
};

unsigned short g_geton_objs_haikei_files[][10] = {
    { FILE_DOUCHU_TEX, FILE_DOUCHU_AREA_TEX_2, FILE_STAGE_DOUCHU_6, FILE_HAIKEI_SUNSET, 0 },
    { FILE_SIRO_3_TEX, FILE_SIRO_3_AREA_TEX_2, FILE_STAGE_SIRO_156, FILE_HAIKEI_SKY, 0 },
    { FILE_SIRO_193_TEX, FILE_SIRO_4_AREA_TEX_0, FILE_STAGE_SIRO_193, FILE_HAIKEI_HANGAR, FILE_BUTAI, 0 },
};
// clang-format on

void geton_objs_triton_shell_main(Task *triton_shell, ObjSolid *obj)
{
    GetonObjsTritonShellWork *L = GETON_OBJS_TRITON_SHELL_WORK(triton_shell);
    ObjSolid *src = (ObjSolid *)L->target->obj_head;

    if (src != NULL) {
        obj->tx = src->tx;
        obj->ty = src->ty;
        obj->tz = src->tz;
        obj->rx = src->rx;
        obj->ry = src->ry;
        obj->rz = src->rz;
        obj->sx = src->sx;
        obj->sy = src->sy;
        obj->sz = src->sz;
        obj->time = src->time;
    }
}

Task *geton_objs_triton_shell_create(Task *task, int character, float x, float y, float z)
{
    Task *triton_shell = tsk_create_last_from(task, geton_objs_triton_shell_main, 0);
    unsigned int id;

    if (triton_shell == NULL) {
        return NULL;
    }

    GETON_OBJS_TRITON_SHELL_WORK(triton_shell)->target = task;

    switch (character) {
        case CHR_GOE:
        default:
            id = (unsigned int)g_debris_anim_1D0 + ANIME_KIND_ANIME;
            break;
        case CHR_EBI:
            id = (unsigned int)g_debris_anim_3B0 + ANIME_KIND_ANIME;
            break;
        case CHR_SAS:
            id = (unsigned int)g_debris_anim_574 + ANIME_KIND_ANIME;
            break;
        case CHR_YAE:
            id = (unsigned int)g_debris_anim_74C + ANIME_KIND_ANIME;
            break;
    }

    okutani_add_solid(triton_shell, id, g_gfx_data_lit_opa_dl, x, y, z, 0, 0, 0, 0.1f, 0.1f, 0.1f,
                      FILE_DEBRIS, 0);
    return triton_shell;
}

void geton_objs_impact_bust_main(Task *impact, ObjSolid *obj)
{
    GetonObjsImpactBustWork *L = GETON_OBJS_IMPACT_BUST_WORK(impact);
    float last;

    L->model->time += L->anim_speed;
    last = anime_get_frame_count(L->model) - 1.0f;
    if (last < L->model->time) {
        if (L->loop == 1) {
            L->model->time = 0.0f;
        } else {
            L->model->time = last;
        }
    }

    L->eyes->time += OPENING_SPEED(L->anim_speed);
    last = anime_get_frame_count(L->eyes) - 1.0f;
    if (last < L->eyes->time) {
        if (L->loop == 1) {
            L->eyes->time = 0.0f;
        } else {
            L->eyes->time = last;
        }
    }

    OPENING_TRACK_STEP(L->x, L->x_track, 0.0001);
    OPENING_TRACK_STEP(L->y, L->y_track, 0.0001);
    OPENING_TRACK_STEP(L->z, L->z_track, 0.0001);

    L->model->ry = L->angle;
    L->model->tx = L->x;
    L->model->ty = L->y;
    L->model->tz = L->z;
    L->eyes->ry = L->angle;
    L->eyes->tx = L->x;
    L->eyes->ty = L->y;
    L->eyes->tz = L->z;

    OPENING_TRACK_STEP(L->model->sz, L->scale_track, ((1e-05) / 100));
    L->eyes->sx = L->eyes->sy = L->eyes->sz = L->model->sx = L->model->sy = L->model->sz;

    if (0.0001 < L->alpha_track.speed) {
        OPENING_TRACK_MOVE(L->alpha, L->alpha_track);

        if (L->alpha < 0.0001) {
            tsk_kill_self_and_children();
            return;
        }
    }

    OPENING_TRACK_STEP(L->eye_alpha, L->eye_alpha_track, 0.0001);
    L->model->init_glist = (Gfx *)((unsigned int)g_opening_ldl | ANIME_GLIST_COPY);
    L->eyes->init_glist = (Gfx *)((unsigned int)g_opening_ldl | ANIME_GLIST_COPY);

    if ((unsigned int)L->alpha >= 255) {
        gSPDisplayList(g_opening_ldl++, g_gfx_data_lit_tex_edge_dl);
    } else {
        gSPDisplayList(g_opening_ldl++, g_opening_objs_xlu_zupd_dl);
    }

    gDPSetEnvColor(g_opening_ldl++, 0, 0, 0, (unsigned int)L->alpha);
    gSPEndDisplayList(g_opening_ldl++);

    ANIME_WRITEBACK(L->model->init_glist, g_opening_ldl);

    if (L->eye_alpha_set) {
        L->eyes->init_glist = (Gfx *)((unsigned int)g_opening_ldl | ANIME_GLIST_COPY);

        if ((unsigned int)L->eye_alpha >= 255) {
            gSPDisplayList(g_opening_ldl++, g_geton_objs_eye_dl);
        } else {
            gSPDisplayList(g_opening_ldl++, g_opening_objs_xlu_zupd_dl);
        }

        gDPSetEnvColor(g_opening_ldl++, 0, 0, 0, (unsigned int)L->eye_alpha);
        gSPEndDisplayList(g_opening_ldl++);

        ANIME_WRITEBACK(L->model->init_glist, g_opening_ldl);
    }
}

void geton_objs_impact_bust_set_anim(Task *impact, int anim)
{
    GetonObjsImpactBustWork *L = GETON_OBJS_IMPACT_BUST_WORK(impact);

    switch (anim) {
        case GETON_IMPACT_RAISE_HEAD:
            L->loop = 0;
            L->anim_speed = 0.2f;
            L->model->AModel = (unsigned int)g_impact_bust_anim_37C + ANIME_KIND_ANIME;
            L->eyes->AModel = (unsigned int)g_impact_bust_anim_3C8 + ANIME_KIND_ANIME;
            break;

        case GETON_IMPACT_HEAD_RAISED:
            L->loop = 0;
            L->anim_speed = 0.0f;
            L->model->AModel = (unsigned int)g_impact_bust_anim_37C + ANIME_KIND_ANIME;
            L->eyes->AModel = (unsigned int)g_impact_bust_anim_3C8 + ANIME_KIND_ANIME;
            L->model->time = anime_get_frame_count(L->model) - 1.0f;
            L->eyes->time = anime_get_frame_count(L->eyes) - 1.0f;
            return;
    }

    L->model->time = 0.0f;
    L->eyes->time = 0.0f;
}

void geton_objs_impact_bust_face(Task *impact, float x, float z)
{
    GetonObjsImpactBustWork *L = GETON_OBJS_IMPACT_BUST_WORK(impact);

    L->angle = trig_atan2(x - L->x, z - L->z) & ANGLE_MASK;
}

void geton_objs_impact_bust_move_to(Task *impact, float x, float y, float z)
{
    GetonObjsImpactBustWork *L = GETON_OBJS_IMPACT_BUST_WORK(impact);

    L->x_track.target = x;
    L->y_track.target = y;
    L->z_track.target = z;
    L->x_track.speed = ABS_DIFF(L->x_track.target, L->x) / L->frames;
    L->y_track.speed = ABS_DIFF(L->y_track.target, L->y) / L->frames;
    L->z_track.speed = ABS_DIFF(L->z_track.target, L->z) / L->frames;
}

void geton_objs_impact_bust_set_draw_list(Task *impact, int draw_list)
{
    GetonObjsImpactBustWork *L = GETON_OBJS_IMPACT_BUST_WORK(impact);

    L->eyes->header.pri = draw_list;
    L->model->header.pri = draw_list;
}

void geton_objs_impact_bust_set_frames(Task *impact, float frames)
{
    GetonObjsImpactBustWork *L = GETON_OBJS_IMPACT_BUST_WORK(impact);

    L->frames = frames;
}

void geton_objs_impact_bust_get_pos(Task *impact, float *x, float *y, float *z)
{
    GetonObjsImpactBustWork *L = GETON_OBJS_IMPACT_BUST_WORK(impact);

    *x = L->x;
    *y = L->y;
    *z = L->z;
}

void geton_objs_impact_bust_scale_to(Task *impact, float scale)
{
    GetonObjsImpactBustWork *L = GETON_OBJS_IMPACT_BUST_WORK(impact);

    L->scale_track.target = scale;
    L->scale_track.speed = ABS_DIFF(L->scale_track.target, L->model->sz) / L->frames;
}

void geton_objs_impact_bust_set_scale(Task *impact, float scale)
{
    GetonObjsImpactBustWork *L = GETON_OBJS_IMPACT_BUST_WORK(impact);

    L->model->sz = scale;
    L->model->sx = L->model->sy = L->model->sz;
    L->eyes->sz = scale;
    L->eyes->sx = L->eyes->sy = L->eyes->sz;
}

void geton_objs_impact_bust_fade_to(Task *impact, unsigned char target)
{
    GetonObjsImpactBustWork *L = GETON_OBJS_IMPACT_BUST_WORK(impact);

    L->alpha_track.target = target;
    L->alpha_track.speed = ABS_DIFF(L->alpha_track.target, L->alpha) / L->frames;
}

void geton_objs_impact_bust_set_alpha(Task *impact, unsigned char value)
{
    GetonObjsImpactBustWork *L = GETON_OBJS_IMPACT_BUST_WORK(impact);

    L->alpha = value;
}

void geton_objs_impact_bust_fade_eyes_to(Task *impact, unsigned char target)
{
    GetonObjsImpactBustWork *L = GETON_OBJS_IMPACT_BUST_WORK(impact);

    L->eye_alpha_track.target = target;
    L->eye_alpha_track.speed = ABS_DIFF(L->eye_alpha_track.target, L->eye_alpha) / L->frames;
    L->eye_alpha_set = 1;
}

void geton_objs_impact_bust_set_eye_alpha(Task *impact, unsigned char value)
{
    GetonObjsImpactBustWork *L = GETON_OBJS_IMPACT_BUST_WORK(impact);

    L->eye_alpha = value;
    L->eye_alpha_set = 1;
}

Task *geton_objs_impact_bust_create(Task *task, float x, float y, float z)
{
    Task *impact = tsk_create_last_from(task, geton_objs_impact_bust_main, 0);
    GetonObjsImpactBustWork *L;

    if (impact == NULL) {
        return NULL;
    }

    L = GETON_OBJS_IMPACT_BUST_WORK(impact);
    L->model = okutani_add_solid(impact, (unsigned int)g_impact_bust_anim_37C + ANIME_KIND_ANIME,
                                 g_geton_objs_eye_dl, x, y, z, 0, 0, 0, 0.3f, 0.3f, 0.3f,
                                 FILE_IMPACT_BUST, 0);
    L->eyes = okutani_add_solid(impact, (unsigned int)g_impact_bust_anim_3C8 + ANIME_KIND_ANIME,
                                g_geton_objs_eye_dl, x, y, z, 0, 0, 0, 0.3f, 0.3f, 0.3f,
                                FILE_IMPACT_BUST, 0);
    L->x = x;
    L->y = y;
    L->z = z;
    L->alpha = 255.0f;

    return impact;
}

void geton_objs_beam_main(Task *beam, ObjSolid *obj)
{
    OpeningBeamWork *L = OPENING_BEAM_WORK(beam);

    OPENING_TRACK_STEP(L->scale_x, L->scale_x_track, 0.0001);
    OPENING_TRACK_STEP(L->scale_y, L->scale_y_track, 0.0001);
    L->model->tx = L->x;
    L->model->ty = L->y;
    L->model->tz = L->z;
    L->model->sx = L->scale_x;
    L->model->sz = L->scale_x;
    L->model->sy = L->scale_y;
    L->model->init_glist = (Gfx *)((unsigned int)g_opening_ldl | ANIME_GLIST_COPY);

    gSPDisplayList(g_opening_ldl++, g_opening_objs_xlu_zcmp_dl);
    gDPSetEnvColor(g_opening_ldl++, (unsigned int)L->r, (unsigned int)L->g, (unsigned int)L->b,
                   (unsigned int)L->alpha);
    gSPEndDisplayList(g_opening_ldl++);

    ANIME_WRITEBACK(L->model->init_glist, g_opening_ldl);
}

void geton_objs_beam_set_frames(Task *beam, float frames)
{
    OpeningBeamWork *L = OPENING_BEAM_WORK(beam);

    L->frames = frames;
}

void geton_objs_beam_scale_x_to(Task *beam, float target)
{
    OpeningBeamWork *L = OPENING_BEAM_WORK(beam);

    L->scale_x_track.target = target;
    L->scale_x_track.speed = ABS_DIFF(L->scale_x_track.target, L->scale_x) / L->frames;
}

void geton_objs_beam_scale_y_to(Task *beam, float target)
{
    OpeningBeamWork *L = OPENING_BEAM_WORK(beam);

    L->scale_y_track.target = target;
    L->scale_y_track.speed = ABS_DIFF(L->scale_y_track.target, L->scale_y) / L->frames;
}

void geton_objs_beam_face_away(Task *beam, float x, float y, float z)
{
    OpeningBeamWork *L = OPENING_BEAM_WORK(beam);
    Vec3f dir;
    unsigned short rot[3];

    dir.x = -(x - L->x);
    dir.y = -(y - L->y);
    dir.z = -(z - L->z);

    rot[0] = rot[1] = rot[2] = 0;
    math_tilt_rotation(rot, &dir, 0, 0, 0);
    L->model->rx = rot[0];
    L->model->ry = rot[1];
    L->model->rz = rot[2];
}

Task *geton_objs_beam_create(Task *task, float x, float y, float z, unsigned char a)
{
    Task *beam = tsk_create_last_from(task, geton_objs_beam_main, 0);
    OpeningBeamWork *L;

    if (beam == NULL) {
        return NULL;
    }

    OPENING_BEAM_WORK(beam)->x = x;
    OPENING_BEAM_WORK(beam)->y = y;
    OPENING_BEAM_WORK(beam)->z = z;
    OPENING_BEAM_WORK(beam)->alpha = a;
    OPENING_BEAM_WORK(beam)->scale_x = 0.0f;
    OPENING_BEAM_WORK(beam)->scale_y = 0.0f;

    L = OPENING_BEAM_WORK(beam);
    L->model = okutani_add_solid(beam, ANIME_MODEL(g_geton_beam_dl_90),
                                 (Gfx *)((unsigned int)g_opening_ldl | ANIME_GLIST_COPY), x, y, z,
                                 0, 0, 0, 0.0f, 0.0f, 0.0f, FILE_GETON_BEAM, 0);
    if (L->model == NULL) {
        PRINTF(("Error: solid work が確保できませんでした \n"));
        return NULL;
    }

    L->model->header.pri++;
    gSPDisplayList(g_opening_ldl++, g_opening_objs_xlu_zcmp_dl);
    gDPSetEnvColor(g_opening_ldl++, L->r, L->g, L->b, L->alpha);
    gSPEndDisplayList(g_opening_ldl++);

    ANIME_WRITEBACK(L->model->init_glist, g_opening_ldl);
    return beam;
}

void geton_objs_tube_main(Task *task, ObjSolid *obj) {}

void geton_objs_tube_set_pos(Task *tube, float x, float y, float z)
{
    ObjSolid *model = (ObjSolid *)tube->obj_head;

    model->tx = x;
    model->ty = y;
    model->tz = z;
}

void geton_objs_tube_set_rot(Task *tube, float rot)
{
    ObjSolid *model = (ObjSolid *)tube->obj_head;

    model->ry = rot;
}

Task *geton_objs_tube_create(Task *task, float x, float y, float z)
{
    Task *tube = tsk_create_last_from(task, geton_objs_tube_main, 0);

    if (tube == NULL) {
        PRINTF(("Error: task work が確保出来ませんでした \n"));
        return NULL;
    }

    okutani_add_solid(tube, ANIME_MODEL(g_geton_machinery_tube_dl), g_geton_objs_fog_dl, x, y, z, 0,
                      0, 0, 0.3f, 0.3f, 0.3f, FILE_GETON_MACHINERY, 0);
    return tube;
}

void geton_objs_foot_machinery_main(Task *foot_machinery, ObjSolid *obj)
{
    GetonObjsFootMachineryWork *L = GETON_OBJS_FOOT_MACHINERY_WORK(foot_machinery);
    float last;

    OPENING_TRACK_STEP(L->y, L->y_track, 0.0001);
    L->model->tx = L->x;
    L->model->ty = L->y;
    L->model->tz = L->z;
    L->model->time += OPENING_SPEED(L->anim_speed);

    last = anime_get_frame_count(L->model) - 1.0f;
    if (last < L->model->time) {
        if (L->loop == 1) {
            L->model->time = 0.0f;
        } else {
            L->model->time = last;
        }
    }

    L->model->init_glist = (Gfx *)((unsigned int)g_opening_ldl | ANIME_GLIST_COPY);
    gSPDisplayList(g_opening_ldl++, g_geton_objs_metal_dl);
    gDPPipeSync(g_opening_ldl++);
    gDPSetTextureImage(g_opening_ldl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, g_geton_machinery_tex_1);
    gDPSetTile(g_opening_ldl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 0, 0, G_TX_LOADTILE, 0,
               G_TX_NOMIRROR | G_TX_WRAP, 5, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_WRAP, 6, G_TX_NOLOD);
    gDPLoadSync(g_opening_ldl++);
    gDPLoadBlock(g_opening_ldl++, G_TX_LOADTILE, 0, 0, 64 * 32 - 1,
                 CALC_DXT(64, G_IM_SIZ_16b_BYTES));
    gDPPipeSync(g_opening_ldl++);
    gDPSetTile(g_opening_ldl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 16, 0, G_TX_RENDERTILE, 0,
               G_TX_NOMIRROR | G_TX_WRAP, 5, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_WRAP, 6, G_TX_NOLOD);
    gDPSetTileSize(g_opening_ldl++, G_TX_RENDERTILE, 0, L->scroll, (64 - 1) << G_TEXTURE_IMAGE_FRAC,
                   (32 - 1) << G_TEXTURE_IMAGE_FRAC);
    gSPTexture(g_opening_ldl++, 0x1000, 0x0800, 0, G_TX_RENDERTILE, G_ON);
    gSPEndDisplayList(g_opening_ldl++);

    ANIME_WRITEBACK(L->model->init_glist, g_opening_ldl);
    L->scroll++;
}

void geton_objs_foot_machinery_set_frames(Task *foot_machinery, float frames)
{
    GetonObjsFootMachineryWork *L = GETON_OBJS_FOOT_MACHINERY_WORK(foot_machinery);

    L->frames = frames;
}

void geton_objs_foot_machinery_set_anim(Task *foot_machinery, int anim)
{
    GetonObjsFootMachineryWork *L = GETON_OBJS_FOOT_MACHINERY_WORK(foot_machinery);

    if (anim == 6) {
        L->loop = 0;
        L->anim_speed = 0.2f;
        L->model->AModel = (unsigned int)g_geton_machinery_foot_anim + ANIME_KIND_ANIME;
    }

    GETON_OBJS_FOOT_MACHINERY_WORK(foot_machinery)->model->time = 0.0f;
}

void geton_objs_foot_machinery_get_pos(Task *foot_machinery, float *x, float *y, float *z)
{
    GetonObjsFootMachineryWork *L = GETON_OBJS_FOOT_MACHINERY_WORK(foot_machinery);

    *x = L->model->tx;
    *y = L->model->ty;
    *z = L->model->tz;
}

void geton_objs_foot_machinery_rise_to(Task *foot_machinery, float y)
{
    GetonObjsFootMachineryWork *L = GETON_OBJS_FOOT_MACHINERY_WORK(foot_machinery);

    L->y_track.target = y;
    L->y_track.speed = ABS_DIFF(L->y_track.target, L->y) / L->frames;
}

Task *geton_objs_foot_machinery_create(Task *task, float x, float y, float z)
{
    Task *foot_machinery = tsk_create_last_from(task, geton_objs_foot_machinery_main, 0);

    if (foot_machinery == NULL) {
        PRINTF(("Error: task work が確保出来ませんでした \n"));
        return NULL;
    }

    // clang-format off
    GETON_OBJS_FOOT_MACHINERY_WORK(foot_machinery)->x = x; GETON_OBJS_FOOT_MACHINERY_WORK(foot_machinery)->y = y; GETON_OBJS_FOOT_MACHINERY_WORK(foot_machinery)->z = z;
    // clang-format on
    GETON_OBJS_FOOT_MACHINERY_WORK(foot_machinery)->model = okutani_add_solid(
        foot_machinery, (unsigned int)g_geton_machinery_foot_anim + ANIME_KIND_ANIME,
        (Gfx *)((unsigned int)g_geton_objs_metal_dl | ANIME_GLIST_LOOKAT), x, y, z, 0, 0, 0, 0.1f,
        0.1f, 0.1f, FILE_GETON_MACHINERY, 0);
    return foot_machinery;
}

void geton_objs_foot_main(Task *foot, ObjSolid *obj)
{
    GetonObjsPartWork *L = GETON_OBJS_PART_WORK(foot);

    if (((1e-05) / 100) < L->scale_speed) {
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

    if (0.0001 < L->alpha_track.speed) {
        OPENING_TRACK_MOVE(L->alpha, L->alpha_track);

        if (L->alpha < 0.0001) {
            tsk_kill_self_and_children();
            return;
        }
    }

    obj->init_glist = (Gfx *)((unsigned int)g_opening_ldl | ANIME_GLIST_COPY);

    if ((unsigned int)L->alpha >= 255) {
        gSPDisplayList(g_opening_ldl++, g_gfx_data_lit_tex_edge_dl);
    } else {
        gSPDisplayList(g_opening_ldl++, g_opening_objs_xlu_zupd_dl);
    }

    gDPSetEnvColor(g_opening_ldl++, 0, 0, 0, (unsigned int)L->alpha);
    gSPEndDisplayList(g_opening_ldl++);

    ANIME_WRITEBACK(obj->init_glist, g_opening_ldl);
}

void geton_objs_foot_set_frames(Task *foot, float frames)
{
    GetonObjsPartWork *L = GETON_OBJS_PART_WORK(foot);

    L->frames = frames;
}

void geton_objs_foot_scale_to(Task *foot, float scale)
{
    ObjSolid *model = (ObjSolid *)foot->obj_head;
    GetonObjsPartWork *L = GETON_OBJS_PART_WORK(foot);

    L->target_scale = scale;
    L->scale_speed = ABS_DIFF(L->target_scale, model->sz) / L->frames;
}

void geton_objs_foot_set_scale(Task *foot, float scale)
{
    ObjSolid *model = (ObjSolid *)foot->obj_head;

    model->sx = model->sy = model->sz = scale;
}

void geton_objs_foot_fade_to(Task *foot, unsigned char target)
{
    GetonObjsPartWork *L = GETON_OBJS_PART_WORK(foot);

    L->alpha_track.target = target;
    L->alpha_track.speed = ABS_DIFF(L->alpha_track.target, L->alpha) / L->frames;
}

void geton_objs_foot_set_alpha(Task *foot, unsigned char alpha)
{
    GetonObjsPartWork *L = GETON_OBJS_PART_WORK(foot);

    L->alpha = alpha;
}

float geton_objs_foot_get_scale(Task *foot)
{
    ObjSolid *model = (ObjSolid *)foot->obj_head;

    return model->sz;
}

unsigned char geton_objs_foot_get_alpha(Task *foot)
{
    GetonObjsPartWork *L = GETON_OBJS_PART_WORK(foot);

    return L->alpha;
}

Task *geton_objs_foot_create(Task *task, float x, float y, float z)
{
    Task *foot = tsk_create_last_from(task, geton_objs_foot_main, 0);

    if (foot == NULL) {
        PRINTF(("Error: task work が確保出来ませんでした \n"));
        return NULL;
    }

    okutani_add_solid(foot, ANIME_MODEL(g_geton_machinery_foot_dl), g_opening_objs_xlu_zupd_dl, x,
                      y, z, 0, 0, 0, 0.1f, 0.1f, 0.1f, FILE_GETON_MACHINERY, 0);
    return foot;
}

void geton_objs_arm_machinery_main(Task *arm_machinery, ObjSolid *obj)
{
    GetonObjsArmMachineryWork *L = GETON_OBJS_ARM_MACHINERY_WORK(arm_machinery);
    int i;
    float last;

    L->loop = 1;
    L->anim_speed = 0.1f;

    for (i = 0; i < 5; i++) {
        L->models[i]->time += OPENING_SPEED(L->anim_speed);
        last = anime_get_frame_count(L->models[i]) - 1.0f;
        if (last < L->models[i]->time) {
            if (L->loop == 1) {
                L->models[i]->time = 0.0f;
            } else {
                L->models[i]->time = last;
            }
        }
    }

    for (i = 0; i < 5; i++) {
        L->models[i]->init_glist = (Gfx *)((unsigned int)g_opening_ldl | ANIME_GLIST_COPY);
    }

    gSPDisplayList(g_opening_ldl++, g_geton_objs_metal_dl);
    gDPPipeSync(g_opening_ldl++);
    gDPSetTextureImage(g_opening_ldl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, g_geton_machinery_tex_15);
    gDPSetTile(g_opening_ldl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 0, 0, G_TX_LOADTILE, 0,
               G_TX_NOMIRROR | G_TX_WRAP, 6, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_WRAP, 5, G_TX_NOLOD);
    gDPLoadSync(g_opening_ldl++);
    gDPLoadBlock(g_opening_ldl++, G_TX_LOADTILE, 0, 0, 32 * 64 - 1,
                 CALC_DXT(32, G_IM_SIZ_16b_BYTES));
    gDPPipeSync(g_opening_ldl++);
    gDPSetTile(g_opening_ldl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 8, 0, G_TX_RENDERTILE, 0,
               G_TX_NOMIRROR | G_TX_WRAP, 6, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_WRAP, 5, G_TX_NOLOD);
    gDPSetTileSize(g_opening_ldl++, G_TX_RENDERTILE, L->scroll, 0, (32 - 1) << G_TEXTURE_IMAGE_FRAC,
                   (64 - 1) << G_TEXTURE_IMAGE_FRAC);
    gSPEndDisplayList(g_opening_ldl++);

    ANIME_WRITEBACK(L->models[0]->init_glist, g_opening_ldl);
    L->scroll += 2;
}

Task *geton_objs_arm_machinery_create(Task *task, float x, float y, float z)
{
    Task *arm_machinery = tsk_create_last_from(task, geton_objs_arm_machinery_main, 0);
    GetonObjsArmMachineryWork *L;
    ObjSolid *model;
    int i;
    unsigned int dl = (unsigned int)g_geton_objs_metal_dl;

    if (arm_machinery == NULL) {
        return NULL;
    }

    L = GETON_OBJS_ARM_MACHINERY_WORK(arm_machinery);
    L->models[0] = okutani_add_solid(
        arm_machinery, (unsigned int)g_geton_machinery_arm_1_anim + ANIME_KIND_ANIME, (Gfx *)dl, x,
        y, z, 0, 0x300, 0, 0.1f, 0.1f, 0.1f, FILE_GETON_MACHINERY, 0);

    for (i = 1; i < 5; i++) {
        model = okutani_add_solid(
            arm_machinery, (unsigned int)g_geton_machinery_arm_2_anim + ANIME_KIND_ANIME, (Gfx *)dl,
            x, y + (i - 1) * 18.0, z, 0, 0x300, 0, 0.1f, 0.1f, 0.1f, FILE_GETON_MACHINERY, 0);
        L->models[i] = model;
        model->time = i * (float)2;
    }

    return arm_machinery;
}

void geton_objs_arm_main(Task *arm, ObjSolid *obj)
{
    GetonObjsPartWork *L = GETON_OBJS_PART_WORK(arm);

    if (((1e-05) / 100) < L->scale_speed) {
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

    if (0.0001 < L->alpha_track.speed) {
        OPENING_TRACK_MOVE(L->alpha, L->alpha_track);

        if (L->alpha < 0.0001) {
            tsk_kill_self_and_children();
            return;
        }
    }

    obj->init_glist = (Gfx *)((unsigned int)g_opening_ldl | ANIME_GLIST_COPY);

    if ((unsigned int)L->alpha >= 255) {
        gSPDisplayList(g_opening_ldl++, g_gfx_data_lit_tex_edge_dl);
    } else {
        gSPDisplayList(g_opening_ldl++, g_opening_objs_xlu_zupd_dl);
    }

    gDPSetEnvColor(g_opening_ldl++, 0, 0, 0, (unsigned int)L->alpha);
    gSPEndDisplayList(g_opening_ldl++);

    ANIME_WRITEBACK(obj->init_glist, g_opening_ldl);
}

void geton_objs_arm_set_frames(Task *arm, float frames)
{
    GetonObjsPartWork *L = GETON_OBJS_PART_WORK(arm);

    L->frames = frames;
}

void geton_objs_arm_scale_to(Task *arm, float scale)
{
    ObjSolid *model = (ObjSolid *)arm->obj_head;
    GetonObjsPartWork *L = GETON_OBJS_PART_WORK(arm);

    L->target_scale = scale;
    L->scale_speed = ABS_DIFF(L->target_scale, model->sz) / L->frames;
}

void geton_objs_arm_set_scale(Task *arm, float scale)
{
    ObjSolid *model = (ObjSolid *)arm->obj_head;

    model->sx = model->sy = model->sz = scale;
}

void geton_objs_arm_fade_to(Task *arm, unsigned char target)
{
    GetonObjsPartWork *L = GETON_OBJS_PART_WORK(arm);

    L->alpha_track.target = target;
    L->alpha_track.speed = ABS_DIFF(L->alpha_track.target, L->alpha) / L->frames;
}

void geton_objs_arm_set_alpha(Task *arm, unsigned char alpha)
{
    GetonObjsPartWork *L = GETON_OBJS_PART_WORK(arm);

    L->alpha = alpha;
}

Task *geton_objs_arm_create(Task *task, float x, float y, float z)
{
    Task *arm = tsk_create_last_from(task, geton_objs_arm_main, 0);

    if (arm == NULL) {
        PRINTF(("Error: task work が確保出来ませんでした \n"));
        return NULL;
    }

    okutani_add_solid(arm, ANIME_MODEL(g_geton_machinery_arm_dl), g_opening_objs_xlu_zupd_dl, x,
                      y + 2.0f, z, 0x8000, 0x8000, 0x8000, 0.1f, 0.1f, 0.1f, FILE_GETON_MACHINERY,
                      0);
    return arm;
}

void geton_objs_head_machinery_main(Task *head_machinery, ObjSolid *obj)
{
    GetonObjsHeadMachineryWork *L = GETON_OBJS_HEAD_MACHINERY_WORK(head_machinery);
    float last;

    L->loop = 1;
    L->anim_speed = 0.75f;
    L->model->time += OPENING_SPEED(L->anim_speed);

    last = anime_get_frame_count(L->model) - 1.0f;
    if (last < L->model->time) {
        if (L->loop == 1) {
            L->model->time = 0.0f;
        } else {
            L->model->time = last;
        }
    }

    L->model->init_glist = (Gfx *)((unsigned int)g_opening_ldl | ANIME_GLIST_COPY);
    gSPDisplayList(g_opening_ldl++, g_geton_objs_metal_dl);
    gDPPipeSync(g_opening_ldl++);
    gDPSetTextureImage(g_opening_ldl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, g_geton_machinery_tex_15);
    gDPSetTile(g_opening_ldl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 0, 0, G_TX_LOADTILE, 0,
               G_TX_NOMIRROR | G_TX_WRAP, 6, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_WRAP, 5, G_TX_NOLOD);
    gDPLoadSync(g_opening_ldl++);
    gDPLoadBlock(g_opening_ldl++, G_TX_LOADTILE, 0, 0, 32 * 64 - 1,
                 CALC_DXT(32, G_IM_SIZ_16b_BYTES));
    gDPPipeSync(g_opening_ldl++);
    gDPSetTile(g_opening_ldl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 8, 0, G_TX_RENDERTILE, 0,
               G_TX_NOMIRROR | G_TX_WRAP, 6, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_WRAP, 5, G_TX_NOLOD);
    gDPSetTileSize(g_opening_ldl++, G_TX_RENDERTILE, L->scroll, 0, (32 - 1) << G_TEXTURE_IMAGE_FRAC,
                   (64 - 1) << G_TEXTURE_IMAGE_FRAC);
    gSPEndDisplayList(g_opening_ldl++);

    ANIME_WRITEBACK(L->model->init_glist, g_opening_ldl);
}

Task *geton_objs_head_machinery_create(Task *task, float x, float y, float z)
{
    Task *head_machinery = tsk_create_last_from(task, geton_objs_head_machinery_main, 0);

    if (head_machinery == NULL) {
        PRINTF(("Error: task work が確保出来ませんでした \n"));
        return NULL;
    }

    GETON_OBJS_HEAD_MACHINERY_WORK(head_machinery)->model = okutani_add_solid(
        head_machinery, (unsigned int)g_geton_machinery_head_anim + ANIME_KIND_ANIME,
        g_geton_objs_metal_dl, x, y, z, 0, 0, 0, 0.1f, 0.1f, 0.1f, FILE_GETON_MACHINERY, 0);
    return head_machinery;
}

void geton_objs_body_machinery_main(Task *body_machinery, ObjSolid *obj)
{
    GetonObjsBodyMachineryWork *L = GETON_OBJS_BODY_MACHINERY_WORK(body_machinery);
    float last;

    L->loop = 1;
    L->anim_speed = 0.1f;
    L->model->time += OPENING_SPEED(L->anim_speed);

    last = anime_get_frame_count(L->model) - 1.0f;
    if (last < L->model->time) {
        if (L->loop == 1) {
            L->model->time = 0.0f;
        } else {
            L->model->time = last;
        }
    }

    OPENING_TRACK_STEP(L->alpha, L->alpha_track, 0.0001);
    L->model->init_glist = (Gfx *)((unsigned int)g_opening_ldl | ANIME_GLIST_COPY);
    gSPDisplayList(g_opening_ldl++, g_geton_objs_metal_dl);
    gDPPipeSync(g_opening_ldl++);
    gDPSetCycleType(g_opening_ldl++, G_CYC_2CYCLE);
    gDPSetTextureImage(g_opening_ldl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, g_geton_machinery_tex_1);
    gDPSetTile(g_opening_ldl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 0, 0, G_TX_LOADTILE, 0,
               G_TX_NOMIRROR | G_TX_WRAP, 5, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_WRAP, 6, G_TX_NOLOD);
    gDPLoadSync(g_opening_ldl++);
    gDPLoadBlock(g_opening_ldl++, G_TX_LOADTILE, 0, 0, 64 * 32 - 1,
                 CALC_DXT(64, G_IM_SIZ_16b_BYTES));
    gDPPipeSync(g_opening_ldl++);
    gDPSetTile(g_opening_ldl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 16, 0, G_TX_RENDERTILE, 0,
               G_TX_NOMIRROR | G_TX_WRAP, 5, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_WRAP, 6, G_TX_NOLOD);
    gDPSetTileSize(g_opening_ldl++, G_TX_RENDERTILE, L->scroll, 0, (64 - 1) << G_TEXTURE_IMAGE_FRAC,
                   (32 - 1) << G_TEXTURE_IMAGE_FRAC);
    gSPTexture(g_opening_ldl++, 0x1000, 0x0800, 0, G_TX_RENDERTILE, G_ON);
    gDPSetEnvColor(g_opening_ldl++, L->alpha, L->alpha, L->alpha, L->alpha);
    gDPSetCombineLERP(g_opening_ldl++, TEXEL0, 0, SHADE, 0, 0, 0, 0, TEXEL0, COMBINED, 0,
                      ENVIRONMENT, 0, 0, 0, 0, COMBINED);
    gDPSetRenderMode(g_opening_ldl++, G_RM_PASS, G_RM_AA_ZB_TEX_EDGE2);
    gDPSetAlphaCompare(g_opening_ldl++, G_AC_NONE);
    gSPEndDisplayList(g_opening_ldl++);
}

void geton_objs_body_machinery_set_frames(Task *body_machinery, float frames)
{
    GetonObjsBodyMachineryWork *L = GETON_OBJS_BODY_MACHINERY_WORK(body_machinery);

    L->frames = frames;
}

void geton_objs_body_machinery_fade_to(Task *body_machinery, unsigned char target)
{
    GetonObjsBodyMachineryWork *L = GETON_OBJS_BODY_MACHINERY_WORK(body_machinery);

    L->alpha_track.target = target;
    L->alpha_track.speed = ABS_DIFF(L->alpha_track.target, L->alpha) / L->frames;
}

Task *geton_objs_body_machinery_create(Task *task, float x, float y, float z)
{
    Task *body_machinery = tsk_create_last_from(task, geton_objs_body_machinery_main, 0);
    GetonObjsBodyMachineryWork *L;

    if (body_machinery == NULL) {
        return NULL;
    }

    L = GETON_OBJS_BODY_MACHINERY_WORK(body_machinery);
    L->model = okutani_add_solid(body_machinery,
                                 (unsigned int)g_geton_machinery_body_anim + ANIME_KIND_ANIME,
                                 (Gfx *)((unsigned int)g_geton_objs_metal_dl | ANIME_GLIST_LOOKAT),
                                 x, y, z, 0, 0, 0, 0.08f, 0.08f, 0.08f, FILE_GETON_MACHINERY, 0);
    L->alpha = 255.0f;
    return body_machinery;
}

void geton_objs_impact_main(Task *impact, ObjSolid *obj)
{
    GetonObjsImpactWork *L = GETON_OBJS_IMPACT_WORK(impact);
    float last;

    L->models[0]->time += OPENING_SPEED(L->anim_speed);
    last = anime_get_frame_count(L->models[0]) - 1.0f;
    if (last < L->models[0]->time) {
        if (L->loop == 1) {
            L->models[0]->time = 0.0f;
        } else {
            L->models[0]->time = last;
        }
    }

    L->models[2]->time = L->models[1]->time = L->models[0]->time;
    OPENING_TRACK_STEP(L->x, L->x_track, 0.0001);
    OPENING_TRACK_STEP(L->y, L->y_track, 0.0001);
    OPENING_TRACK_STEP(L->z, L->z_track, 0.0001);

    L->angle += L->angle_step;
    L->angle &= ANGLE_MASK;
    L->models[0]->ry = L->angle;
    L->models[0]->tx = L->x;
    L->models[0]->ty = L->y;
    L->models[0]->tz = L->z;

    anime_locate_joint(L->models[1], L->models[0], (unsigned int)g_impact_dl_8438);
    anime_locate_joint(L->models[2], L->models[1], (unsigned int)g_impact_dl_9000);

    if (L->stick_on) {
        L->stick_angle += g_sys->controller[0].stick_raw_x & ANGLE_MASK;
        L->models[2]->ry += L->stick_angle;
        L->models[2]->ty += g_sys->controller[0].stick_raw_y / 20;
    }
}

void geton_objs_impact_set_anim(Task *impact, int anim)
{
    GetonObjsImpactWork *L = GETON_OBJS_IMPACT_WORK(impact);

    if (anim == 6) {
        L->loop = 0;
        L->stick_on = 1;
        L->anim_speed = 0.5f;
    }

    L->models[0]->time = 0.0f;
    L->models[1]->time = 0.0f;
    L->models[2]->time = 0.0f;
}

void geton_objs_impact_set_spin(Task *impact, int angle)
{
    GetonObjsImpactWork *L = GETON_OBJS_IMPACT_WORK(impact);

    L->angle_step = angle & ANGLE_MASK;
}

void geton_objs_impact_face(Task *impact, float x, float z)
{
    GetonObjsImpactWork *L = GETON_OBJS_IMPACT_WORK(impact);

    L->angle = trig_atan2(x - L->x, z - L->z) & ANGLE_MASK;
}

void geton_objs_impact_move_to(Task *impact, float x, float y, float z)
{
    GetonObjsImpactWork *L = GETON_OBJS_IMPACT_WORK(impact);

    L->x_track.target = x;
    L->y_track.target = y;
    L->z_track.target = z;
    L->x_track.speed = ABS_DIFF(L->x_track.target, L->x) / L->frames;
    L->y_track.speed = ABS_DIFF(L->y_track.target, L->y) / L->frames;
    L->z_track.speed = ABS_DIFF(L->z_track.target, L->z) / L->frames;
}

void geton_objs_impact_set_frames(Task *impact, float frames)
{
    GetonObjsImpactWork *L = GETON_OBJS_IMPACT_WORK(impact);

    L->frames = frames;
}

Task *geton_objs_impact_create(Task *task, float x, float y, float z)
{
    Task *impact = tsk_create_last_from(task, geton_objs_impact_main, 0);
    GetonObjsImpactWork *L;

    if (impact == NULL) {
        return NULL;
    }

    L = GETON_OBJS_IMPACT_WORK(impact);
    L->models[0] = okutani_add_solid(impact, (unsigned int)g_impact_anim_32C4 + ANIME_KIND_ANIME,
                                     g_gfx_data_lit_tex_edge_dl, x, y, z, 0, 0, 0, 0.5f, 0.5f, 0.5f,
                                     FILE_IMPACT, 0);
    L->models[1] = okutani_add_solid(impact, (unsigned int)g_impact_anim_3654 + ANIME_KIND_ANIME,
                                     g_gfx_data_lit_tex_edge_dl, x, y, z, 0, 0, 0, 0.5f, 0.5f, 0.5f,
                                     FILE_IMPACT, 0);
    L->models[2] = okutani_add_solid(impact, (unsigned int)g_impact_anim_36B0 + ANIME_KIND_ANIME,
                                     g_gfx_data_lit_tex_edge_dl, x, y, z, 0, 0, 0, 0.5f, 0.5f, 0.5f,
                                     FILE_IMPACT, 0);
    L->x = x;
    L->y = y;
    L->z = z;

    return impact;
}

void geton_objs_rising_sun_main(Task *rising_sun, ObjSolid *obj)
{
    obj->rz -= 4;
    obj->rz &= ANGLE_MASK;
}

Task *geton_objs_rising_sun_create(Task *task, float x, float y, float z)
{
    Task *rising_sun = tsk_create_last_from(task, geton_objs_rising_sun_main, 0);

    if (rising_sun == NULL) {
        return NULL;
    }

    okutani_add_solid(rising_sun, ANIME_MODEL(g_geton_machinery_rising_sun_dl),
                      g_gfx_data_lit_opa_dl, x, y, z, 0x100, 0, 0, 0.6f, 0.6f, 0.6f,
                      FILE_GETON_MACHINERY, 0);
    return rising_sun;
}

void geton_objs_seat_main(Task *seat, ObjSolid *obj)
{
    GetonObjsSeatWork *L = GETON_OBJS_SEAT_WORK(seat);

    OPENING_TRACK_STEP(L->y, L->y_track, 0.0001);
    obj->tx = L->x;
    obj->ty = L->y;
    obj->tz = L->z;
}

void geton_objs_seat_set_frames(Task *seat, float frames)
{
    GetonObjsSeatWork *L = GETON_OBJS_SEAT_WORK(seat);

    L->frames = frames;
}

void geton_objs_seat_rise_to(Task *seat, float y)
{
    GetonObjsSeatWork *L = GETON_OBJS_SEAT_WORK(seat);

    L->y_track.target = y;
    L->y_track.speed = ABS_DIFF(L->y_track.target, L->y) / L->frames;
}

Task *geton_objs_seat_create(Task *task, float x, float y, float z)
{
    Task *seat = tsk_create_last_from(task, geton_objs_seat_main, 0);
    GetonObjsSeatWork *L;

    if (seat == NULL) {
        return NULL;
    }

    L = GETON_OBJS_SEAT_WORK(seat);
    okutani_add_solid(seat, ANIME_MODEL(g_geton_machinery_seat_dl), g_gfx_data_lit_opa_dl, x, y, z,
                      0, 0, 0, 0.03f, 0.03f, 0.03f, FILE_GETON_MACHINERY, 0);
    L->x = x;
    L->y = y;
    L->z = z;

    return seat;
}

void geton_objs_petals_main(Task *petals, ObjSolid *obj)
{
    GetonObjsPetalsWork *L = GETON_OBJS_PETALS_WORK(petals);
    float end;

    L->loop = 1;
    L->anim_speed = 0.2f;
    obj->time += OPENING_SPEED(L->anim_speed);

    end = anime_get_frame_count(obj) - 1.0f;
    if (end < obj->time) {
        if (L->loop == 1) {
            obj->time = 0.0f;
        } else {
            obj->time = end;
        }
    }

    obj->rx += 1;
    obj->ry += 2;
    obj->rz += 3;
}

Task *geton_objs_petals_create(Task *task, float x, float y, float z, int rot_x)
{
    Task *petals = tsk_create_last_from(task, geton_objs_petals_main, 0);
    GetonObjsPetalsWork *L;

    if (petals == NULL) {
        return NULL;
    }

    L = GETON_OBJS_PETALS_WORK(petals);
    okutani_add_solid(petals, (unsigned int)g_sakura_anim_164 + ANIME_KIND_ANIME,
                      g_gfx_data_lit_tex_edge_dl, x, y, z, rot_x & ANGLE_MASK, 0, 0, 0.1f, 0.1f,
                      0.1f, FILE_SAKURA, FILE_SAKURA_UNI_TEX);
    L->x = x;
    L->y = y;
    L->z = z;

    return petals;
}

void geton_objs_pl_main(Task *player, ObjSolid *obj)
{
    ObjSolid *model = obj;
    GetonObjsPlWork *L = GETON_OBJS_PL_WORK(player);
    float count;
    float last;

    OPENING_TRACK_STEP(L->x, L->x_track, 0.0001);
    OPENING_TRACK_STEP(L->y, L->y_track, 0.0001);
    OPENING_TRACK_STEP(L->z, L->z_track, 0.0001);
    OPENING_TRACK_STEP(L->scale, L->scale_track, 0.0001);

    if (L->turn_frames != 0) {
        L->angle = (L->angle + L->turn_step) & ANGLE_MASK;
        L->turn_frames--;
    }

    model->ry = L->angle;
    model->tx = L->x;
    model->ty = L->y;
    model->tz = L->z;
    model->sx = model->sy = model->sz = L->scale;

    if (model->blend < 0.1) {
        model->time += OPENING_SPEED(L->anim_speed * 2);
        count = anime_get_frame_count(model);
        last = count - 1.0f;
        if (last < model->time) {
            if (L->loop == 1) {
                model->time = 0.0f;
            } else {
                model->time = last;
                L->anim_speed = 0.0f;
            }
        }
    }

    if (L->img_period) {
        opening_objs_img_step_loop(model, 0, L->img_period);
    }
}

void geton_objs_pl_set_anim(Task *player, int act, float frame)
{
    GetonObjsPlWork *L = GETON_OBJS_PL_WORK(player);
    ObjSolid *model = (ObjSolid *)player->obj_head;

    switch (L->character) {
        case CHR_GOE:
            switch (act) {
                case 7:
                default:
                    L->loop = 1;
                    L->anim_speed = 0.1f;
                    model->AModel = (unsigned int)g_goemon_demo_anim_BDC + ANIME_KIND_JCHAR;
                    opening_objs_img_start(model, g_geton_objs_goe_imgs, 0);
                    L->img_period = 4;
                    break;

                case GETON_PL_IDLE:
                    L->loop = 1;
                    L->anim_speed = 0.1f;
                    model->AModel = (unsigned int)g_goemon_demo_anim_2EE8 + ANIME_KIND_JCHAR;
                    opening_objs_img_start(model, g_geton_objs_goe_imgs, 0);
                    L->img_period = 4;
                    break;

                case GETON_PL_RISE:
                    L->loop = 0;
                    L->anim_speed = 0.1f;
                    model->AModel = (unsigned int)g_goemon_demo_anim_1338 + ANIME_KIND_JCHAR;
                    opening_objs_img_start(model, g_geton_objs_goe_imgs, 0);
                    L->img_period = 4;
                    break;

                case GETON_PL_FALL:
                    L->loop = 0;
                    L->anim_speed = 0.1f;
                    model->AModel = (unsigned int)g_goemon_demo_anim_17A8 + ANIME_KIND_JCHAR;
                    opening_objs_img_start(model, g_geton_objs_goe_imgs, 0);
                    L->img_period = 4;
                    break;

                case GETON_PL_BLOW_SHELL:
                    L->loop = 0;
                    L->anim_speed = 0.25f;
                    model->AModel = (unsigned int)g_goemon_demo_anim_272C + ANIME_KIND_JCHAR;
                    opening_objs_img_start(model, g_geton_objs_goe_wink_imgs, 0);
                    L->img_period = 100;
                    break;

                case GETON_PL_SEAT:
                    L->loop = 0;
                    L->anim_speed = 0.1f;
                    model->AModel = (unsigned int)g_goemon_demo_anim_2894 + ANIME_KIND_JCHAR;
                    opening_objs_img_start(model, g_geton_objs_goe_imgs, 0);
                    L->img_period = 4;
                    break;
            }
            break;

        case CHR_EBI:
            switch (act) {
                case 7:
                default:
                    L->loop = 1;
                    L->anim_speed = 0.1f;
                    model->AModel = (unsigned int)g_ebisumaru_demo_anim_4B4 + ANIME_KIND_JCHAR;
                    break;

                case GETON_PL_IDLE:
                    L->loop = 1;
                    L->anim_speed = 0.1f;
                    model->AModel = (unsigned int)g_ebisumaru_demo_anim_37C8 + ANIME_KIND_JCHAR;
                    break;

                case GETON_PL_RISE:
                    L->loop = 0;
                    L->anim_speed = 0.1f;
                    model->AModel = (unsigned int)g_ebisumaru_demo_anim_2FF8 + ANIME_KIND_JCHAR;
                    break;

                case GETON_PL_FALL:
                    L->loop = 1;
                    L->anim_speed = 0.25f;
                    model->AModel = (unsigned int)g_ebisumaru_demo_anim_32FC + ANIME_KIND_JCHAR;
                    break;

                case GETON_PL_BLOW_SHELL:
                    L->loop = 0;
                    L->anim_speed = 0.25f;
                    model->AModel = (unsigned int)g_ebisumaru_demo_anim_2C30 + ANIME_KIND_JCHAR;
                    break;

                case GETON_PL_SEAT:
                    L->loop = 0;
                    L->anim_speed = 0.1f;
                    model->AModel = (unsigned int)g_ebisumaru_demo_anim_4EAC + ANIME_KIND_JCHAR;
                    break;
            }
            break;

        case CHR_SAS:
            switch (act) {
                case 7:
                default:
                    L->loop = 1;
                    L->anim_speed = 0.1f;
                    model->AModel = (unsigned int)g_sasuke_demo_anim_758 + ANIME_KIND_JCHAR;
                    break;

                case GETON_PL_IDLE:
                    L->loop = 1;
                    L->anim_speed = 0.1f;
                    model->AModel = (unsigned int)g_sasuke_demo_anim_5C80 + ANIME_KIND_JCHAR;
                    break;

                case GETON_PL_RISE:
                    L->loop = 0;
                    L->anim_speed = 0.1f;
                    model->AModel = (unsigned int)g_sasuke_demo_anim_3AF4 + ANIME_KIND_JCHAR;
                    break;

                case GETON_PL_FALL:
                    L->loop = 0;
                    L->anim_speed = 0.1f;
                    model->AModel = (unsigned int)g_sasuke_demo_anim_43B4 + ANIME_KIND_JCHAR;
                    break;

                case GETON_PL_BLOW_SHELL:
                    L->loop = 0;
                    L->anim_speed = 0.25f;
                    model->AModel = (unsigned int)g_sasuke_demo_anim_5520 + ANIME_KIND_JCHAR;
                    break;

                case GETON_PL_SEAT:
                    L->loop = 0;
                    L->anim_speed = 0.1f;
                    model->AModel = (unsigned int)g_sasuke_demo_anim_6BD4 + ANIME_KIND_JCHAR;
                    break;
            }
            break;

        case CHR_YAE:
            switch (act) {
                case 7:
                    L->loop = 1;
                    L->anim_speed = 0.1f;
                    model->AModel = (unsigned int)g_yae_demo_anim_CFC + ANIME_KIND_JCHAR;
                    break;

                case GETON_PL_IDLE:
                    L->loop = 1;
                    L->anim_speed = 0.1f;
                    model->AModel = (unsigned int)g_yae_demo_anim_5980 + ANIME_KIND_JCHAR;
                    break;

                case GETON_PL_RISE:
                    L->loop = 0;
                    L->anim_speed = 0.1f;
                    model->AModel = (unsigned int)g_yae_demo_anim_4038 + ANIME_KIND_JCHAR;
                    break;

                case GETON_PL_FALL:
                    L->loop = 0;
                    L->anim_speed = 0.1f;
                    model->AModel = (unsigned int)g_yae_demo_anim_1090 + ANIME_KIND_JCHAR;
                    break;

                case GETON_PL_BLOW_SHELL:
                    L->loop = 0;
                    L->anim_speed = 0.25f;
                    model->AModel = (unsigned int)g_yae_demo_anim_5470 + ANIME_KIND_JCHAR;
                    break;

                case GETON_PL_SEAT:
                    L->loop = 0;
                    L->anim_speed = 0.1f;
                    model->AModel = (unsigned int)g_yae_demo_anim_7434 + ANIME_KIND_JCHAR;
                    break;
            }
            break;
    }

    model->time = 0.0f;
    model->blend = frame;
}

void geton_objs_pl_set_frames(Task *player, float frames)
{
    GetonObjsPlWork *L = GETON_OBJS_PL_WORK(player);

    L->frames = frames;
}

int geton_objs_pl_get_anim_speed(Task *player)
{
    GetonObjsPlWork *L = GETON_OBJS_PL_WORK(player);

    return L->anim_speed * 1000.0f;
}

void geton_objs_pl_set_pos(Task *player, float x, float y, float z)
{
    GetonObjsPlWork *L = GETON_OBJS_PL_WORK(player);

    L->x = x;
    L->y = y;
    L->z = z;
}

void geton_objs_pl_get_pos(Task *player, float *x, float *y, float *z)
{
    GetonObjsPlWork *L = GETON_OBJS_PL_WORK(player);

    *x = L->x;
    *y = L->y;
    *z = L->z;
}

void geton_objs_pl_stop(Task *player)
{
    GetonObjsPlWork *L = GETON_OBJS_PL_WORK(player);

    L->x_track.speed = 0.0f;
    L->z_track.speed = 0.0f;
}

void geton_objs_pl_turn_to(Task *player, float x, float z)
{
    GetonObjsPlWork *L = GETON_OBJS_PL_WORK(player);
    unsigned short heading = trig_atan2(x - L->x, z - L->z) & ANGLE_MASK;

    L->turn_frames = L->frames + 0.5;
    L->turn_step = (heading - L->angle) / L->turn_frames;
}

void geton_objs_pl_face(Task *player, float x, float z)
{
    GetonObjsPlWork *L = GETON_OBJS_PL_WORK(player);

    L->angle = trig_atan2(x - L->x, z - L->z) & ANGLE_MASK;
}

void geton_objs_pl_walk_to(Task *player, float x, float z)
{
    GetonObjsPlWork *L = GETON_OBJS_PL_WORK(player);

    L->x_track.target = x;
    L->z_track.target = z;
    L->x_track.speed = ABS_DIFF(L->x_track.target, L->x) / L->frames;
    L->z_track.speed = ABS_DIFF(L->z_track.target, L->z) / L->frames;
    L->angle = trig_atan2(L->x_track.target - L->x, L->z_track.target - L->z) & ANGLE_MASK;
}

void geton_objs_pl_scale_to(Task *player, float target)
{
    GetonObjsPlWork *L = GETON_OBJS_PL_WORK(player);

    L->scale_track.target = target;
    L->scale_track.speed = ABS_DIFF(L->scale_track.target, L->scale) / L->frames;
}

void geton_objs_pl_move_to(Task *player, float x, float y, float z)
{
    GetonObjsPlWork *L = GETON_OBJS_PL_WORK(player);

    L->x_track.target = x;
    L->y_track.target = y;
    L->z_track.target = z;
    L->x_track.speed = ABS_DIFF(L->x_track.target, L->x) / L->frames;
    L->y_track.speed = ABS_DIFF(L->y_track.target, L->y) / L->frames;
    L->z_track.speed = ABS_DIFF(L->z_track.target, L->z) / L->frames;
    L->angle = trig_atan2(L->x_track.target - L->x, L->z_track.target - L->z) & ANGLE_MASK;
}

void geton_objs_pl_hide(Task *player)
{
    GetonObjsPlWork *L = GETON_OBJS_PL_WORK(player);
    ObjSolid *model = (ObjSolid *)player->obj_head;

    model->hidden = 1;
    L->shadow->hidden = 1;
}

void geton_objs_pl_show(Task *player)
{
    GetonObjsPlWork *L = GETON_OBJS_PL_WORK(player);
    ObjSolid *model = (ObjSolid *)player->obj_head;

    model->hidden = 0;
    L->shadow->hidden = 0;
}

Task *geton_objs_pl_create(Task *task, int character, float x, float y, float z)
{
    Task *player = tsk_create_last_from(task, geton_objs_pl_main, 0);
    GetonObjsPlWork *L;

    if (x < y) {
    }

    if (player == NULL) {
        return NULL;
    }

    L = GETON_OBJS_PL_WORK(player);
    // clang-format off
    L->x = x; L->y = y;
    // clang-format on
    L->character = character;
    L->z = z;
    L->scale = 0.1f;

    okutani_add_solid(player, ANIME_MODEL(g_yamamoto_empty_dl),
                      (Gfx *)((unsigned int)g_gfx_data_lit_tex_edge_dl | ANIME_GLIST_RELOAD), x, y,
                      z, 0, 0, 0, 0.1f, 0.1f, 0.1f, g_geton_objs_pl_files[character], 0);
    L->shadow = yamamoto_alloc_solid_back(player, 9);
    geton_objs_pl_set_anim(player, 0, 0.0f);

    return player;
}

void geton_objs_pl_load(int index)
{
    wave_uty_load(g_geton_objs_pl_files[index]);
}

void haikei_main(Task *task, ObjSolid *obj) {}

void haikei_hide(Task *background)
{
    HaikeiWork *L = HAIKEI_WORK(background);
    int i;

    for (i = 0; i < 4; i++) {
        if (L->models[i] != NULL) {
            L->models[i]->hidden = 1;
        }
    }
}

Task *haikei_create(Task *task, int kind, float x, float y, float z)
{
    Task *background = tsk_create_last_from(task, haikei_main, 0);
    HaikeiWork *L;
    int i;

    if (background == NULL) {
        return NULL;
    }

    HAIKEI_WORK(background)->kind = kind;

    switch (kind) {
        case HAIKEI_SUNSET:
            g_sys->common_file_id = FILE_DOUCHU_TEX;
            HAIKEI_WORK(background)->models[0] = okutani_add_solid(
                background, ANIME_MODEL(g_stage_douchu_6_dl),
                (Gfx *)((unsigned int)g_geton_objs_fog_dl | ANIME_GLIST_RELOAD), x, y, z, 0, 0, 0,
                1.0f, 1.0f, 1.0f, FILE_STAGE_DOUCHU_6, FILE_DOUCHU_AREA_TEX_2);
            break;

        case HAIKEI_SKY:
            g_sys->common_file_id = FILE_SIRO_3_TEX;
            HAIKEI_WORK(background)->models[0] = okutani_add_solid(
                background, ANIME_MODEL(g_stage_siro_156_dl),
                (Gfx *)((unsigned int)g_gfx_data_lit_opa_dl | ANIME_GLIST_RELOAD), x, y, z, 0, 0, 0,
                1.0f, 1.0f, 1.0f, FILE_STAGE_SIRO_156, FILE_SIRO_3_AREA_TEX_2);
            break;

        case HAIKEI_HANGAR:
            g_sys->common_file_id = FILE_SIRO_193_TEX;
            L = HAIKEI_WORK(background);
            L->models[0] = okutani_add_solid(
                background, ANIME_MODEL(g_stage_siro_193_dl),
                (Gfx *)((unsigned int)g_gfx_data_lit_opa_dl | ANIME_GLIST_RELOAD), x, y, z, 0, 0, 0,
                1.0f, 1.0f, 1.0f, FILE_STAGE_SIRO_193, FILE_SIRO_4_AREA_TEX_0);
            L->models[1] = okutani_add_solid(
                background, ANIME_MODEL(g_butai_dl_D68),
                (Gfx *)((unsigned int)g_gfx_data_lit_opa_dl | ANIME_GLIST_RELOAD), x + 233.0f,
                y - 140.0f, z - 5.0f, 0, 0x300, 0, 1.0f, 1.0f, 1.0f, FILE_BUTAI, 0);

            for (i = 0; i < 1500; i += 500) {
                okutani_add_solid(background, ANIME_MODEL(g_haikei_hangar_dl_280),
                                  (Gfx *)((unsigned int)g_geton_objs_fog_dl | ANIME_GLIST_RELOAD),
                                  x, y - 200.0f, z - 500.0f + i, 0, 0, 0, 1.0f, 1.5f, 1.0f,
                                  FILE_HAIKEI_HANGAR, 0);
            }
            break;

        default:
            PRINTF(("Error: _type_=%d \n", kind));
            break;
    }

    if (kind != HAIKEI_HANGAR) {
        L = HAIKEI_WORK(background);
        L->image = (ObjGbg *)obj_alloc_back(background, 5, 1);
        if (L->image == NULL) {
            PRINTF(("Error: in haikei_create\n"));
            return NULL;
        }

        L->image->u = 160.0f;
        L->image->v = 0.0f;
        L->image->header.pri = 1;
        L->image->tex_width = 640;
        L->image->tex_height = 240;
        L->image->w = 319.0f;
        L->image->h = 239.0f;
        L->image->x = 0.0f;
        L->image->y = 0.0f;
        L->image->flags = 0x2009;

        switch (kind) {
            case HAIKEI_SUNSET:
            default:
                L->image->tex_data =
                    (unsigned char *)GetAddress((int)g_haikei_sunset_tex_1, FILE_HAIKEI_SUNSET);
                L->image->pal_data = (unsigned char *)GetAddress(
                    (int)(g_haikei_sunset_tex_1 + 640 * 240), FILE_HAIKEI_SUNSET);
                L->image->file_id = FILE_HAIKEI_SUNSET;
                break;

            case HAIKEI_SKY:
                L->image->tex_data =
                    (unsigned char *)GetAddress((int)g_haikei_sky_tex_1, FILE_HAIKEI_SKY);
                L->image->pal_data = (unsigned char *)GetAddress(
                    (int)(g_haikei_sky_tex_1 + 640 * 240), FILE_HAIKEI_SKY);
                L->image->file_id = FILE_HAIKEI_SKY;
                break;
        }
    }

    return background;
}

void haikei_load(int index)
{
    wave_uty_load_list(g_geton_objs_haikei_files[index]);
}
