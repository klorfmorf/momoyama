/*
 * Author: Masahiro Yamamoto
 */

#include "opening/ending_chr.h"
#include "math_types.h"
#include "douchu/pl_init.h"
#include "opening/opening_objs.h"
#include "sys/anime.h"
#include "sys/gfx_data.h"
#include "sys/okutani.h"
#include "sys/sys.h"
#include "sys/trig.h"
#include "sys/tsk.h"
#include "sys/wave_uty.h"
#include "sys/yamamoto.h"
#include "waves/enums.h"
#include "gfx/ebisumaru_demo/ebisumaru_demo.h"
#include "gfx/ending_mati/ending_mati.h"
#include "gfx/ending_yama/ending_yama.h"
#include "gfx/sasuke_demo/sasuke_demo.h"
#include "gfx/yae_demo/yae_demo.h"

void ending_chr_sas_main(Task *sasuke, ObjSolid *obj)
{
    ObjSolid *model = obj;
    OpeningChrWork *L = OPENING_CHR_WORK(sasuke);
    float count;
    float last;

    if (L->still == 0) {
        OPENING_TRACK_STEP(L->x, L->x_track, 0.0001);
        OPENING_TRACK_STEP(L->z, L->z_track, 0.0001);

        if (L->turn_frames != 0) {
            L->angle = (L->angle + L->turn_step) & ANGLE_MASK;
            L->turn_frames--;
        }
    }

    if (model->blend < 0.1) {
        model->time += L->anim_speed;
        count = anime_get_frame_count(model);
        last = count - 1.0f;
        if (last < model->time) {
            if (L->loop == 1) {
                model->time = 0.0f;
            } else {
                model->time = last;
            }
        }
    }

    model->ry = L->angle;
    model->tx = L->x;
    model->ty = L->y;
    model->tz = L->z;

    L->shadow->sy = 0.0f;
    L->shadow->ry = L->angle;
    L->shadow->tx = L->x;
    L->shadow->ty = L->y;
    L->shadow->tz = L->z;
    L->shadow->SegWave[0] = model->SegWave[0];
    L->shadow->SegWave[1].wave_no = WAVE_EFFECT_UNI;
    L->shadow->SegWave[2].wave_no = g_sys->common_wave_no;
    L->shadow->SegWave[3].wave_no = 0;
    L->shadow->SegWave[4].wave_no = 0;
    L->shadow->SegWave[5].wave_no = 0;

    wave_uty_set_solid_segments(L->shadow);
    L->shadow->AModel = model->AModel + ANIME_SHADOW;
    L->shadow->init_glist = g_pl_shadow_obj->init_glist;
    L->shadow->time = model->time;
    L->shadow->blend = model->blend;
}

void ending_chr_sas_set_anim(Task *sasuke, int anim, float blend)
{
    OpeningChrWork *L = OPENING_CHR_WORK(sasuke);
    ObjSolid *model = (ObjSolid *)sasuke->obj_head;

    switch (anim) {
        case ENDING_ANIM_GASP:
            L->loop = 0;
            L->anim_speed = 0.25f;
            model->AModel = (unsigned int)g_sasuke_demo_anim_2CD8 + ANIME_KIND_JCHAR;
            break;

        case ENDING_ANIM_TALK:
            L->loop = 1;
            L->anim_speed = 0.25f;
            model->AModel = (unsigned int)g_sasuke_demo_anim_1D18 + ANIME_KIND_JCHAR;
            break;

        case ENDING_ANIM_TALK_2:
            L->loop = 1;
            L->anim_speed = 0.25f;
            model->AModel = (unsigned int)g_sasuke_demo_anim_1D18 + ANIME_KIND_JCHAR;
            break;

        case ENDING_ANIM_IDLE:
            L->loop = 1;
            L->anim_speed = 0.1f;
            model->AModel = (unsigned int)g_sasuke_demo_anim_758 + ANIME_KIND_JCHAR;
            break;

        case ENDING_ANIM_LOOK_BEHIND:
            L->loop = 0;
            L->anim_speed = 0.1f;
            model->AModel = (unsigned int)g_sasuke_demo_anim_2040 + ANIME_KIND_JCHAR;
            break;
    }

    model->blend = blend;
    model->time = 0.0f;
}

void ending_chr_sas_set_frames(Task *sasuke, float frames)
{
    OpeningChrWork *L = OPENING_CHR_WORK(sasuke);

    L->frames = frames;
}

void ending_chr_sas_set_pos(Task *sasuke, float x, float y, float z)
{
    OpeningChrWork *L = OPENING_CHR_WORK(sasuke);

    L->x = x;
    L->y = y;
    L->z = z;
}

void ending_chr_sas_get_pos(Task *sasuke, float *x, float *y, float *z)
{
    OpeningChrWork *L = OPENING_CHR_WORK(sasuke);

    *x = L->x;
    *y = L->y;
    *z = L->z;
}

void ending_chr_sas_stop(Task *sasuke)
{
    OpeningChrWork *L = OPENING_CHR_WORK(sasuke);

    L->x_track.speed = 0.0f;
    L->z_track.speed = 0.0f;
}

void ending_chr_sas_turn_to(Task *sasuke, float x, float z)
{
    OpeningChrWork *L = OPENING_CHR_WORK(sasuke);
    unsigned short heading = trig_atan2(x - L->x, z - L->z) & ANGLE_MASK;

    L->turn_frames = L->frames + 0.5;
    L->turn_step = (heading - L->angle) / L->turn_frames;
}

void ending_chr_sas_face(Task *sasuke, float x, float z)
{
    OpeningChrWork *L = OPENING_CHR_WORK(sasuke);

    L->angle = trig_atan2(x - L->x, z - L->z) & ANGLE_MASK;
}

void ending_chr_sas_walk_to(Task *sasuke, float x, float z)
{
    OpeningChrWork *L = OPENING_CHR_WORK(sasuke);

    L->x_track.target = x;
    L->z_track.target = z;
    L->x_track.speed = ABS_DIFF(L->x_track.target, L->x) / L->frames;
    L->z_track.speed = ABS_DIFF(L->z_track.target, L->z) / L->frames;
    L->angle = trig_atan2(L->x_track.target - L->x, L->z_track.target - L->z) & ANGLE_MASK;
}

void ending_chr_sas_hide(Task *sasuke)
{
    OpeningChrWork *L = OPENING_CHR_WORK(sasuke);
    ObjSolid *model = (ObjSolid *)sasuke->obj_head;

    model->hidden = 1;
    L->shadow->hidden = 1;
}

void ending_chr_sas_show(Task *sasuke)
{
    OpeningChrWork *L = OPENING_CHR_WORK(sasuke);
    ObjSolid *model = (ObjSolid *)sasuke->obj_head;

    model->hidden = 0;
    L->shadow->hidden = 0;
}

Task *ending_chr_sas_create(Task *task, float x, float y, float z)
{
    Task *sasuke = tsk_create_last_from(task, ending_chr_sas_main, 0);
    ObjSolid *second;
    OpeningChrWork *L;

    if (sasuke == NULL) {
        return NULL;
    }

    L = OPENING_CHR_WORK(sasuke);
    okutani_add_solid(sasuke, (unsigned int)g_sasuke_demo_anim_758 + ANIME_KIND_JCHAR,
                      (Gfx *)((unsigned int)g_gfx_data_lit_tex_edge_dl | ANIME_GLIST_RELOAD), x, y,
                      z, 0, 0, 0, 0.1f, 0.1f, 0.1f, WAVE_SASUKE_DEMO, 0);
    L->x = x;
    L->y = y;
    L->z = z;

    second = yamamoto_alloc_solid_back(sasuke, 9);
    L->shadow = second;
    return sasuke;
}

void ending_chr_yae_main(Task *yae, ObjSolid *obj)
{
    ObjSolid *model = obj;
    OpeningChrWork *L = OPENING_CHR_WORK(yae);
    float count;
    float last;

    if (L->still == 0) {
        OPENING_TRACK_STEP(L->x, L->x_track, 0.0001);
        OPENING_TRACK_STEP(L->z, L->z_track, 0.0001);

        if (L->turn_frames != 0) {
            L->angle = (L->angle + L->turn_step) & ANGLE_MASK;
            L->turn_frames--;
        }
    }

    if (model->blend < 0.1) {
        model->time += L->anim_speed;
        count = anime_get_frame_count(model);
        last = count - 1.0f;
        if (last < model->time) {
            if (L->loop == 1) {
                model->time = 0.0f;
            } else {
                model->time = last;
            }
        }
    }

    model->ry = L->angle;
    model->tx = L->x;
    model->ty = L->y;
    model->tz = L->z;

    L->shadow->sy = 0.0f;
    L->shadow->ry = L->angle;
    L->shadow->tx = L->x;
    L->shadow->ty = L->y;
    L->shadow->tz = L->z;
    L->shadow->SegWave[0] = model->SegWave[0];
    L->shadow->SegWave[1].wave_no = WAVE_EFFECT_UNI;
    L->shadow->SegWave[2].wave_no = g_sys->common_wave_no;
    L->shadow->SegWave[3].wave_no = 0;
    L->shadow->SegWave[4].wave_no = 0;
    L->shadow->SegWave[5].wave_no = 0;

    wave_uty_set_solid_segments(L->shadow);
    L->shadow->AModel = model->AModel + ANIME_SHADOW;
    L->shadow->init_glist = g_pl_shadow_obj->init_glist;
    L->shadow->time = model->time;
    L->shadow->blend = model->blend;
}

void ending_chr_yae_set_anim(Task *yae, int anim, float blend)
{
    OpeningChrWork *L = OPENING_CHR_WORK(yae);
    ObjSolid *model = (ObjSolid *)yae->obj_head;

    switch (anim) {
        case ENDING_ANIM_IDLE:
            L->loop = 1;
            L->anim_speed = 0.1f;
            model->AModel = (unsigned int)g_yae_demo_anim_CFC + ANIME_KIND_JCHAR;
            break;

        case ENDING_ANIM_LOOK_BEHIND:
            L->loop = 0;
            L->anim_speed = 0.0f;
            model->AModel = (unsigned int)g_yae_demo_anim_2768 + ANIME_KIND_JCHAR;
            break;

        case ENDING_ANIM_TURN_BACK:
            L->loop = 0;
            L->anim_speed = 0.25f;
            model->AModel = (unsigned int)g_yae_demo_anim_2768 + ANIME_KIND_JCHAR;
            break;

        case ENDING_ANIM_GASP:
            L->loop = 0;
            L->anim_speed = 0.25f;
            model->AModel = (unsigned int)g_yae_demo_anim_31DC + ANIME_KIND_JCHAR;
            break;

        case ENDING_ANIM_TALK:
            L->loop = 1;
            L->anim_speed = 0.2f;
            model->AModel = (unsigned int)g_yae_demo_anim_2B80 + ANIME_KIND_JCHAR;
            break;
    }

    model->blend = blend;
    model->time = 0.0f;
}

void ending_chr_yae_set_frames(Task *yae, float frames)
{
    OpeningChrWork *L = OPENING_CHR_WORK(yae);

    L->frames = frames;
}

void ending_chr_yae_face(Task *yae, float x, float z)
{
    OpeningChrWork *L = OPENING_CHR_WORK(yae);

    L->angle = trig_atan2(x - L->x, z - L->z) & ANGLE_MASK;
}

void ending_chr_yae_set_pos(Task *yae, float x, float y, float z)
{
    OpeningChrWork *L = OPENING_CHR_WORK(yae);

    L->x = x;
    L->y = y;
    L->z = z;
}

void ending_chr_yae_get_pos(Task *yae, float *x, float *y, float *z)
{
    OpeningChrWork *L = OPENING_CHR_WORK(yae);

    *x = L->x;
    *y = L->y;
    *z = L->z;
}

void ending_chr_yae_stop(Task *yae)
{
    OpeningChrWork *L = OPENING_CHR_WORK(yae);

    L->x_track.speed = 0.0f;
    L->z_track.speed = 0.0f;
}

void ending_chr_yae_turn_to(Task *yae, float x, float z)
{
    OpeningChrWork *L = OPENING_CHR_WORK(yae);
    unsigned short heading = trig_atan2(x - L->x, z - L->z) & ANGLE_MASK;

    L->turn_frames = L->frames + 0.5;
    L->turn_step = (heading - L->angle) / L->turn_frames;
}

void ending_chr_yae_walk_to(Task *yae, float x, float z)
{
    OpeningChrWork *L = OPENING_CHR_WORK(yae);

    L->x_track.target = x;
    L->z_track.target = z;
    L->x_track.speed = ABS_DIFF(L->x_track.target, L->x) / L->frames;
    L->z_track.speed = ABS_DIFF(L->z_track.target, L->z) / L->frames;
    L->angle = trig_atan2(L->x_track.target - L->x, L->z_track.target - L->z) & ANGLE_MASK;
}

void ending_chr_yae_hide(Task *yae)
{
    OpeningChrWork *L = OPENING_CHR_WORK(yae);
    ObjSolid *model = (ObjSolid *)yae->obj_head;

    model->hidden = 1;
    L->shadow->hidden = 1;
}

void ending_chr_yae_show(Task *yae)
{
    OpeningChrWork *L = OPENING_CHR_WORK(yae);
    ObjSolid *model = (ObjSolid *)yae->obj_head;

    model->hidden = 0;
    L->shadow->hidden = 0;
}

Task *ending_chr_yae_create(Task *task, float x, float y, float z)
{
    Task *yae = tsk_create_last_from(task, ending_chr_yae_main, 0);
    ObjSolid *second;
    OpeningChrWork *L;

    if (yae == NULL) {
        return NULL;
    }

    L = OPENING_CHR_WORK(yae);
    okutani_add_solid(yae, (unsigned int)g_yae_demo_anim_CFC + ANIME_KIND_JCHAR,
                      (Gfx *)((unsigned int)g_gfx_data_lit_opa_dl | ANIME_GLIST_RELOAD), x, y, z, 0,
                      0, 0, 0.1f, 0.1f, 0.1f, WAVE_YAE_DEMO, 0);
    L->x = x;
    L->y = y;
    L->z = z;

    second = yamamoto_alloc_solid_back(yae, 9);
    L->shadow = second;
    return yae;
}

void ending_chr_ebi_main(Task *ebisumaru, ObjSolid *obj)
{
    ObjSolid *model = obj;
    OpeningChrWork *L = OPENING_CHR_WORK(ebisumaru);
    float count;
    float last;

    if (L->still == 0) {
        OPENING_TRACK_STEP(L->x, L->x_track, 0.0001);
        OPENING_TRACK_STEP(L->z, L->z_track, 0.0001);

        if (L->turn_frames != 0) {
            L->angle = (L->angle + L->turn_step) & ANGLE_MASK;
            L->turn_frames--;
        }
    }

    if (model->blend < 0.1) {
        model->time += L->anim_speed;
        count = anime_get_frame_count(model);
        last = count - 1.0f;
        if (last < model->time) {
            if (L->loop == 1) {
                model->time = 0.0f;
            } else {
                model->time = last;
            }
        }
    }

    model->ry = L->angle;
    model->tx = L->x;
    model->ty = L->y;
    model->tz = L->z;

    L->shadow->sy = 0.0f;
    L->shadow->ry = L->angle;
    L->shadow->tx = L->x;
    L->shadow->ty = L->y;
    L->shadow->tz = L->z;
    L->shadow->SegWave[0] = model->SegWave[0];
    L->shadow->SegWave[1].wave_no = WAVE_EFFECT_UNI;
    L->shadow->SegWave[2].wave_no = g_sys->common_wave_no;
    L->shadow->SegWave[3].wave_no = 0;
    L->shadow->SegWave[4].wave_no = 0;
    L->shadow->SegWave[5].wave_no = 0;

    wave_uty_set_solid_segments(L->shadow);
    L->shadow->AModel = model->AModel + ANIME_SHADOW;
    L->shadow->init_glist = g_pl_shadow_obj->init_glist;
    L->shadow->time = model->time;
    L->shadow->blend = model->blend;
}

void ending_chr_ebi_set_anim(Task *ebisumaru, int anim, float blend)
{
    OpeningChrWork *L = OPENING_CHR_WORK(ebisumaru);
    ObjSolid *model = (ObjSolid *)ebisumaru->obj_head;

    switch (anim) {
        case ENDING_ANIM_IDLE:
            L->loop = 1;
            L->anim_speed = 0.1f;
            model->AModel = (unsigned int)g_ebisumaru_demo_anim_4B4 + ANIME_KIND_JCHAR;
            break;

        case ENDING_ANIM_TALK:
            L->loop = 1;
            L->anim_speed = 0.2f;
            model->AModel = (unsigned int)g_ebisumaru_demo_anim_834 + ANIME_KIND_JCHAR;
            break;

        case ENDING_ANIM_LAUGH:
            L->loop = 1;
            L->anim_speed = 0.25f;
            model->AModel = (unsigned int)g_ebisumaru_demo_anim_B84 + ANIME_KIND_JCHAR;
            break;

        case ENDING_ANIM_LAUGH_ONCE:
            L->loop = 0;
            L->anim_speed = 0.25f;
            model->AModel = (unsigned int)g_ebisumaru_demo_anim_B84 + ANIME_KIND_JCHAR;
            break;

        case ENDING_ANIM_GASP:
            L->loop = 0;
            L->anim_speed = 0.25f;
            model->AModel = (unsigned int)g_ebisumaru_demo_anim_1D88 + ANIME_KIND_JCHAR;
            break;

        case ENDING_ANIM_RUN:
            L->loop = 1;
            L->anim_speed = 0.5f;
            model->AModel = (unsigned int)g_ebisumaru_demo_anim_1200 + ANIME_KIND_JCHAR;
            break;

        case ENDING_ANIM_STOP:
            L->loop = 1;
            L->anim_speed = 0.25f;
            model->AModel = (unsigned int)g_ebisumaru_demo_anim_1660 + ANIME_KIND_JCHAR;
            break;
    }

    model->blend = blend;
    model->time = 0.0f;
}

void ending_chr_ebi_set_frames(Task *ebisumaru, float frames)
{
    OpeningChrWork *L = OPENING_CHR_WORK(ebisumaru);

    L->frames = frames;
}

void ending_chr_ebi_face(Task *ebisumaru, float x, float z)
{
    OpeningChrWork *L = OPENING_CHR_WORK(ebisumaru);

    L->angle = trig_atan2(x - L->x, z - L->z) & ANGLE_MASK;
}

void ending_chr_ebi_set_pos(Task *ebisumaru, float x, float y, float z)
{
    OpeningChrWork *L = OPENING_CHR_WORK(ebisumaru);

    L->x = x;
    L->y = y;
    L->z = z;
}

void ending_chr_ebi_get_pos(Task *ebisumaru, float *x, float *y, float *z)
{
    OpeningChrWork *L = OPENING_CHR_WORK(ebisumaru);

    *x = L->x;
    *y = L->y;
    *z = L->z;
}

void ending_chr_ebi_stop(Task *ebisumaru)
{
    OpeningChrWork *L = OPENING_CHR_WORK(ebisumaru);

    L->x_track.speed = 0.0f;
    L->z_track.speed = 0.0f;
}

void ending_chr_ebi_turn_to(Task *ebisumaru, float x, float z)
{
    OpeningChrWork *L = OPENING_CHR_WORK(ebisumaru);
    unsigned short heading = trig_atan2(x - L->x, z - L->z) & ANGLE_MASK;

    L->turn_frames = L->frames + 0.5;
    L->turn_step = (heading - L->angle) / L->turn_frames;
}

void ending_chr_ebi_walk_to(Task *ebisumaru, float x, float z)
{
    OpeningChrWork *L = OPENING_CHR_WORK(ebisumaru);

    L->x_track.target = x;
    L->z_track.target = z;
    L->x_track.speed = ABS_DIFF(L->x_track.target, L->x) / L->frames;
    L->z_track.speed = ABS_DIFF(L->z_track.target, L->z) / L->frames;
    L->angle = trig_atan2(L->x_track.target - L->x, L->z_track.target - L->z) & ANGLE_MASK;
}

void ending_chr_ebi_hide(Task *ebisumaru)
{
    OpeningChrWork *L = OPENING_CHR_WORK(ebisumaru);
    ObjSolid *model = (ObjSolid *)ebisumaru->obj_head;

    model->hidden = 1;
    L->shadow->hidden = 1;
}

void ending_chr_ebi_show(Task *ebisumaru)
{
    OpeningChrWork *L = OPENING_CHR_WORK(ebisumaru);
    ObjSolid *model = (ObjSolid *)ebisumaru->obj_head;

    model->hidden = 0;
    L->shadow->hidden = 0;
}

Task *ending_chr_ebi_create(Task *task, float x, float y, float z)
{
    Task *ebisumaru = tsk_create_last_from(task, ending_chr_ebi_main, 0);
    ObjSolid *second;
    OpeningChrWork *L;

    if (ebisumaru == NULL) {
        return NULL;
    }

    L = OPENING_CHR_WORK(ebisumaru);
    okutani_add_solid(ebisumaru, (unsigned int)g_ebisumaru_demo_anim_4B4 + ANIME_KIND_JCHAR,
                      (Gfx *)((unsigned int)g_gfx_data_lit_opa_dl | ANIME_GLIST_RELOAD), x, y, z, 0,
                      0, 0, 0.1f, 0.1f, 0.1f, WAVE_EBISUMARU_DEMO, 0);
    L->x = x;
    L->y = y;
    L->z = z;

    second = yamamoto_alloc_solid_back(ebisumaru, 9);
    L->shadow = second;
    return ebisumaru;
}

void ending_chr_tombi_main(Task *tombi, ObjSolid *obj)
{
    OpeningMoveWork *L = OPENING_MOVE_WORK(tombi);

    OPENING_TRACK_STEP(L->x, L->x_track, 0.0001);
    OPENING_TRACK_STEP(L->y, L->y_track, 0.0001);
    OPENING_TRACK_STEP(L->z, L->z_track, 0.0001);

    L->model->ry = L->angle;
    L->model->tx = L->x;
    L->model->ty = L->y;
    L->model->tz = L->z;
    L->model->time += 1.0 / 6;

    if (anime_get_frame_count(L->model) - 1.0f < L->model->time) {
        L->model->time = 0.0f;
    }
}

void ending_chr_tombi_set_frames(Task *tombi, float frames)
{
    OpeningMoveWork *L = OPENING_MOVE_WORK(tombi);

    L->frames = frames;
}

void ending_chr_tombi_move_to(Task *tombi, float x, float y, float z)
{
    OpeningMoveWork *L = OPENING_MOVE_WORK(tombi);

    L->x_track.target = x;
    L->y_track.target = y;
    L->z_track.target = z;
    L->x_track.speed = ABS_DIFF(L->x_track.target, L->x) / L->frames;
    L->y_track.speed = ABS_DIFF(L->y_track.target, L->y) / L->frames;
    L->z_track.speed = ABS_DIFF(L->z_track.target, L->z) / L->frames;
    L->angle = trig_atan2(L->x_track.target - L->x, L->z_track.target - L->z) & ANGLE_MASK;
}

Task *ending_chr_tombi_create(Task *task, float x, float y, float z)
{
    Task *tombi = tsk_create_last_from(task, ending_chr_tombi_main, 0);

    if (tombi == NULL) {
        return NULL;
    }

    // clang-format off
    OPENING_MOVE_WORK(tombi)->x = x; OPENING_MOVE_WORK(tombi)->y = y; OPENING_MOVE_WORK(tombi)->z = z;
    // clang-format on
    OPENING_MOVE_WORK(tombi)->model = okutani_add_solid(
        tombi, (unsigned int)g_ending_yama_anim_8D8 + ANIME_KIND_ANIME, g_gfx_data_lit_opa_dl, x, y,
        z, 0, 0, 0, 0.1f, 0.1f, 0.1f, WAVE_ENDING_YAMA, 0);
    return tombi;
}

void ending_chr_town_main(Task *task, ObjSolid *obj) {}

Task *ending_chr_town_create(Task *task, float x, float y, float z)
{
    Task *town = tsk_create_last_from(task, ending_chr_town_main, 0);

    if (town == NULL) {
        return NULL;
    }

    okutani_add_solid(town, ANIME_MODEL(g_ending_mati_dl_6240), g_gfx_data_lit_tex_edge_dl, x, y, z,
                      0, 0, 0, 1.0f, 1.0f, 1.0f, WAVE_ENDING_MATI, 0);
    return town;
}

void ending_chr_mountains_main(Task *mountains, ObjSolid *obj) {}

Task *ending_chr_mountains_create(Task *task, float x, float y, float z)
{
    Task *mountains = tsk_create_last_from(task, ending_chr_mountains_main, 0);

    if (mountains == NULL) {
        return NULL;
    }

    okutani_add_solid(mountains, ANIME_MODEL(g_ending_yama_dl_4A70), g_gfx_data_lit_tex_edge_dl, x,
                      y, z, 0, 0x300, 0, 0.1f, 0.1f, 0.1f, WAVE_ENDING_YAMA, 0);
    return mountains;
}

void ending_chr_fence_main(Task *fence, ObjSolid *obj) {}

Task *ending_chr_fence_create(Task *task, float x, float y, float z)
{
    Task *fence = tsk_create_last_from(task, ending_chr_fence_main, 0);

    if (fence == NULL) {
        return NULL;
    }

    okutani_add_solid(fence, ANIME_MODEL(g_ending_mati_dl_32D0), g_gfx_data_lit_tex_edge_dl, x, y,
                      z, 0, 0, 0, 0.5f, 0.5f, 0.5f, WAVE_ENDING_MATI, 0);
    return fence;
}

void ending_chr_kyushu_main(Task *kyushu, ObjSolid *obj)
{
    OpeningMoveWork *L = OPENING_MOVE_WORK(kyushu);

    OPENING_TRACK_STEP(L->x, L->x_track, 0.0001);
    OPENING_TRACK_STEP(L->y, L->y_track, 0.0001);
    OPENING_TRACK_STEP(L->z, L->z_track, 0.0001);
    L->model->ry = L->angle;
    L->model->tx = L->x;
    L->model->ty = L->y;
    L->model->tz = L->z;
}

void ending_chr_kyushu_set_frames(Task *kyushu, float frames)
{
    OpeningMoveWork *L = OPENING_MOVE_WORK(kyushu);

    L->frames = frames;
}

void ending_chr_kyushu_set_scale(Task *kyushu, float scale)
{
    OpeningMoveWork *L = OPENING_MOVE_WORK(kyushu);

    L->model->sz = scale;
    L->model->sx = L->model->sy = L->model->sz;
    L->barrier->sx = L->barrier->sy = L->barrier->sz = scale / 2;
}

void ending_chr_kyushu_set_pos(Task *kyushu, float x, float y, float z, unsigned short rot)
{
    OpeningMoveWork *L = OPENING_MOVE_WORK(kyushu);

    L->x = x;
    L->y = y;
    L->z = z;
    L->angle = rot;
}

void ending_chr_kyushu_get_pos(Task *kyushu, float *x, float *y, float *z)
{
    OpeningMoveWork *L = OPENING_MOVE_WORK(kyushu);

    *x = L->x;
    *y = L->y;
    *z = L->z;
}

void ending_chr_kyushu_stop(Task *kyushu)
{
    OpeningMoveWork *L = OPENING_MOVE_WORK(kyushu);

    L->x_track.speed = 0.0f;
    L->y_track.speed = 0.0f;
    L->z_track.speed = 0.0f;
}

void ending_chr_kyushu_move_to(Task *kyushu, float x, float y, float z)
{
    OpeningMoveWork *L = OPENING_MOVE_WORK(kyushu);

    L->x_track.target = x;
    L->y_track.target = y;
    L->z_track.target = z;
    L->x_track.speed = ABS_DIFF(L->x_track.target, L->x) / L->frames;
    L->y_track.speed = ABS_DIFF(L->y_track.target, L->y) / L->frames;
    L->z_track.speed = ABS_DIFF(L->z_track.target, L->z) / L->frames;
}

Task *ending_chr_kyushu_create(Task *task, float x, float y, float z)
{
    Task *kyushu = tsk_create_last_from(task, ending_chr_kyushu_main, 0);
    OpeningMoveWork *L;

    if (kyushu == NULL) {
        return NULL;
    }

    L = OPENING_MOVE_WORK(kyushu);
    L->model = okutani_add_solid(kyushu, ANIME_MODEL(g_ending_yama_dl_4380), g_gfx_data_lit_opa_dl,
                                 x, y, z, 0, 0x200, 0, 0.4f, 0.4f, 0.4f, WAVE_ENDING_YAMA, 0);
    L->x = x;
    L->y = y;
    L->z = z;
    L->angle = 0x200;

    return kyushu;
}

void ending_chr_crowd_main(Task *crowd, ObjSolid *obj)
{
    OpeningMoveWork *L = OPENING_MOVE_WORK(crowd);
    Task *spark;
    int offset_x;
    int offset_y;

    OPENING_TRACK_STEP(L->x, L->x_track, 0.0001);
    OPENING_TRACK_STEP(L->y, L->y_track, 0.0001);
    OPENING_TRACK_STEP(L->z, L->z_track, 0.0001);

    offset_x = okutani_rand(60) - 30;
    offset_y = okutani_rand(10) / 10;
    spark = ksmoke_create(crowd, offset_x + L->x, offset_y + L->y, L->z - 10.0f, 0.4f, 0xD0, 0xC0,
                          0xA0, 0xFF, 0);
    ksmoke_set_frames(spark, 30.0f);
    ksmoke_move_to(spark, offset_x + L->x, offset_y + L->y + 20.0f, L->z - 10.0f);
    ksmoke_color_to(spark, 0xD0, 0xD0, 0xD0, 0);
    ksmoke_scale_to(spark, 0.0f);

    L->model->tx = L->x;
    L->model->ty = L->y;
    L->model->tz = L->z;

    if (L->timer & 4) {
        L->model->ty += 0.5;
    }

    L->timer++;
}

void ending_chr_crowd_set_frames(Task *crowd, float frames)
{
    OpeningMoveWork *L = OPENING_MOVE_WORK(crowd);

    L->frames = frames;
}

void ending_chr_crowd_set_scale(Task *crowd, float scale)
{
    OpeningMoveWork *L = OPENING_MOVE_WORK(crowd);

    L->model->sz = scale;
    L->model->sx = L->model->sy = L->model->sz;
}

void ending_chr_crowd_set_pos(Task *crowd, float x, float y, float z, unsigned short rot)
{
    OpeningMoveWork *L = OPENING_MOVE_WORK(crowd);

    L->x = x;
    L->y = y;
    L->z = z;
    L->angle = rot;
}

void ending_chr_crowd_get_pos(Task *crowd, float *x, float *y, float *z)
{
    OpeningMoveWork *L = OPENING_MOVE_WORK(crowd);

    *x = L->x;
    *y = L->y;
    *z = L->z;
}

void ending_chr_crowd_stop(Task *crowd)
{
    OpeningMoveWork *L = OPENING_MOVE_WORK(crowd);

    L->x_track.speed = 0.0f;
    L->y_track.speed = 0.0f;
    L->z_track.speed = 0.0f;
}

void ending_chr_crowd_move_to(Task *crowd, float x, float y, float z)
{
    OpeningMoveWork *L;

    OPENING_MOVE_WORK(crowd)->x_track.target = x;
    OPENING_MOVE_WORK(crowd)->y_track.target = y;
    OPENING_MOVE_WORK(crowd)->z_track.target = z;
    L = OPENING_MOVE_WORK(crowd);
    L->x_track.speed = ABS_DIFF(L->x_track.target, L->x) / L->frames;
    L->y_track.speed = ABS_DIFF(L->y_track.target, L->y) / L->frames;
    L->z_track.speed = ABS_DIFF(L->z_track.target, L->z) / L->frames;
}

Task *ending_chr_crowd_create(Task *task, float x, float y, float z)
{
    Task *crowd = tsk_create_last_from(task, ending_chr_crowd_main, 0);

    if (crowd == NULL) {
        return NULL;
    }

    // clang-format off
    OPENING_MOVE_WORK(crowd)->x = x; OPENING_MOVE_WORK(crowd)->y = y; OPENING_MOVE_WORK(crowd)->z = z;
    // clang-format on
    OPENING_MOVE_WORK(crowd)->model =
        okutani_add_solid(crowd, ANIME_MODEL(g_ending_mati_dl_6ED0), g_gfx_data_lit_tex_edge_dl, x,
                          y, z, 0x8000, 0x8000, 0x8000, 0.15f, 0.15f, 0.15f, WAVE_ENDING_MATI, 0);
    return crowd;
}

void amazones2_main(Task *fan_girl, ObjSolid *obj)
{
    Amazones2Work *L = AMAZONES2_WORK(fan_girl);

    link3D_update(fan_girl);

    if (L->timer & 4) {
        obj->ty += 0.5;
    }

    L->timer++;
    obj->time += 0.3;

    if (anime_get_frame_count(obj) - 1.0f < obj->time) {
        obj->time = 0.0f;
    }
}

Task *amazones2_create(Task *task, int type, float x, float y, float z)
{
    Task *fan_girl = tsk_create_last_from(task, amazones2_main, 0);
    ObjSolid *model;
    unsigned int id;

    PRINTF(("amazones2_create: in \n"));

    if (fan_girl == NULL) {
        return NULL;
    }

    link3D_set_parent(fan_girl, task);
    link3D_set_pos(fan_girl, x, y, z);
    link3D_update(fan_girl);

    switch (type) {
        default:
            PRINTF(("Error: _type_=%d \n", type));

        case 0:
            id = (unsigned int)g_ending_mati_anim_10C;
            break;
        case 1:
            id = (unsigned int)g_ending_mati_anim_2D8;
            break;
        case 2:
            id = (unsigned int)g_ending_mati_anim_49C;
            break;
    }

    if (id != 0) {
        model = okutani_add_solid(fan_girl, id + ANIME_KIND_ANIME, g_gfx_data_lit_tex_edge_dl, x, y,
                                  z, 0, 0, 0, 0.15f, 0.15f, 0.15f, WAVE_ENDING_MATI, 0);
        model->time = okutani_rand(100) / 10.0;
    }

    AMAZONES2_WORK(fan_girl)->timer = okutani_rand(100);
    PRINTF(("amazones2_create: out \n"));
    return fan_girl;
}

void ending_chr_fan_girls_main(Task *fan_girls, ObjSolid *obj)
{
    EndingChrFanGirlsWork *L = ENDING_CHR_FAN_GIRLS_WORK(fan_girls);
    Task *spark;
    int offset_x;
    int offset_y;

    OPENING_TRACK_STEP(L->x, L->x_track, 0.0001);
    OPENING_TRACK_STEP(L->y, L->y_track, 0.0001);
    OPENING_TRACK_STEP(L->z, L->z_track, 0.0001);
    offset_x = okutani_rand(60) - 30;

    offset_y = okutani_rand(10) / 10;
    spark = ksmoke_create(fan_girls, offset_x + L->x, offset_y + L->y, L->z - 10.0f, 0.3f, 0xD0,
                          0xC0, 0xA0, 0xFF, 0);
    if (spark != NULL) {
        ksmoke_set_frames(spark, 30.0f);
        ksmoke_move_to(spark, offset_x + L->x, offset_y + L->y + 20.0f, L->z - 10.0f);
        ksmoke_color_to(spark, 0xD0, 0xD0, 0xD0, 0);
        ksmoke_scale_to(spark, 0.0f);
    }

    L->link.offset_x = L->x;
    L->link.offset_y = L->y;
    L->link.offset_z = L->z;
    link3D_update(fan_girls);
}

void ending_chr_fan_girls_set_frames(Task *fan_girls, float frames)
{
    EndingChrFanGirlsWork *L = ENDING_CHR_FAN_GIRLS_WORK(fan_girls);

    L->frames = frames;
}

void ending_chr_fan_girls_set_pos(Task *fan_girls, float x, float y, float z)
{
    EndingChrFanGirlsWork *L = ENDING_CHR_FAN_GIRLS_WORK(fan_girls);

    L->x = x;
    L->y = y;
    L->z = z;
}

void ending_chr_fan_girls_get_pos(Task *fan_girls, float *x, float *y, float *z)
{
    EndingChrFanGirlsWork *L = ENDING_CHR_FAN_GIRLS_WORK(fan_girls);

    *x = L->x;
    *y = L->y;
    *z = L->z;
}

void ending_chr_fan_girls_stop(Task *fan_girls)
{
    EndingChrFanGirlsWork *L = ENDING_CHR_FAN_GIRLS_WORK(fan_girls);

    L->x_track.speed = 0.0f;
    L->y_track.speed = 0.0f;
    L->z_track.speed = 0.0f;
}

void ending_chr_fan_girls_move_to(Task *fan_girls, float x, float y, float z)
{
    EndingChrFanGirlsWork *L;

    ENDING_CHR_FAN_GIRLS_WORK(fan_girls)->x_track.target = x;
    ENDING_CHR_FAN_GIRLS_WORK(fan_girls)->y_track.target = y;
    ENDING_CHR_FAN_GIRLS_WORK(fan_girls)->z_track.target = z;
    L = ENDING_CHR_FAN_GIRLS_WORK(fan_girls);
    L->x_track.speed = ABS_DIFF(L->x_track.target, L->x) / L->frames;
    L->y_track.speed = ABS_DIFF(L->y_track.target, L->y) / L->frames;
    L->z_track.speed = ABS_DIFF(L->z_track.target, L->z) / L->frames;
}

Task *ending_chr_fan_girls_create(Task *task, float x, float y, float z)
{
    Task *fan_girls = tsk_create_last_from(task, ending_chr_fan_girls_main, 0);

    if (fan_girls == NULL) {
        return NULL;
    }

    ENDING_CHR_FAN_GIRLS_WORK(fan_girls)->x = x;
    ENDING_CHR_FAN_GIRLS_WORK(fan_girls)->y = y;
    ENDING_CHR_FAN_GIRLS_WORK(fan_girls)->z = z;

    link3D_set_parent(fan_girls, NULL);
    link3D_set_pos(fan_girls, x, y, z);
    link3D_update(fan_girls);

    amazones2_create(fan_girls, 0, 0.0f, 0.0f, 4.0f);
    amazones2_create(fan_girls, 1, -20.0f, 0.0f, -15.0f);
    amazones2_create(fan_girls, 2, 10.0f, 0.0f, -30.0f);
    amazones2_create(fan_girls, 0, -25.0f, 0.0f, -45.0f);
    amazones2_create(fan_girls, 1, 25.0f, 0.0f, -30.0f);
    amazones2_create(fan_girls, 2, -12.0f, 0.0f, -30.0f);
    amazones2_create(fan_girls, 0, 18.0f, 0.0f, -60.0f);
    amazones2_create(fan_girls, 1, 5.0f, 0.0f, -60.0f);
    amazones2_create(fan_girls, 2, -10.0f, 0.0f, -60.0f);

    return fan_girls;
}

void ending_chr_straw_sandal_main(Task *straw_sandal, ObjSolid *obj)
{
    EndingChrStrawSandalWork *L = ENDING_CHR_STRAW_SANDAL_WORK(straw_sandal);

    switch (L->state) {
        case 0:
            L->vel_y -= 0.05;
            obj->tx += L->vel_x;
            obj->ty += L->vel_y;
            obj->tz += L->vel_z;
            obj->rx += 0x10;
            obj->rz += 4;

            if (obj->ty < 0.0f) {
                L->vel_x = L->vel_y = L->vel_z = 0.0f;
                obj->ty = 0.0f;
            }
            break;

        case 1:
            break;
    }
}

void ending_chr_straw_sandal_stop(Task *straw_sandal)
{
    EndingChrStrawSandalWork *L = ENDING_CHR_STRAW_SANDAL_WORK(straw_sandal);

    L->state = 1;
}

Task *ending_chr_straw_sandal_create(Task *task, float x, float y, float z, float vel_x,
                                     float vel_y, float vel_z)
{
    Task *straw_sandal = tsk_create_last_from(task, ending_chr_straw_sandal_main, 0);

    if (straw_sandal == NULL) {
        return NULL;
    }

    ENDING_CHR_STRAW_SANDAL_WORK(straw_sandal)->vel_x = vel_x;
    ENDING_CHR_STRAW_SANDAL_WORK(straw_sandal)->vel_y = vel_y;
    ENDING_CHR_STRAW_SANDAL_WORK(straw_sandal)->vel_z = vel_z;
    okutani_add_solid(straw_sandal, ANIME_MODEL(g_ending_mati_dl_7700), g_gfx_data_lit_tex_edge_dl,
                      x, y, z, 0, 0, 0, 0.1f, 0.1f, 0.1f, WAVE_ENDING_MATI, 0);

    return straw_sandal;
}
