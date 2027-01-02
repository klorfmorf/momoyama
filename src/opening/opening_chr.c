/*
 * Author: Masahiro Yamamoto
 */

#include "opening/opening_chr.h"
#include "math_types.h"
#include "douchu/pl_init.h"
#include "opening/opening.h"
#include "sys/anime.h"
#include "sys/gfx_data.h"
#include "sys/okutani.h"
#include "sys/sys.h"
#include "sys/trig.h"
#include "sys/tsk.h"
#include "sys/wave_uty.h"
#include "sys/yamamoto.h"
#include "files/enums.h"
#include "gfx/dango_plate/dango_plate.h"
#include "gfx/opening_ebisumaru/opening_ebisumaru.h"
#include "gfx/tombi/tombi.h"
#include "gfx/townsfolk_blue_man/townsfolk_blue_man.h"
#include "gfx/townsfolk_boy/townsfolk_boy.h"
#include "gfx/townsfolk_brown_man/townsfolk_brown_man.h"
#include "gfx/townsfolk_old_man/townsfolk_old_man.h"
#include "gfx/townsfolk_red_woman/townsfolk_red_woman.h"

// clang-format off

// <<<<< bss >>>>>
float g_opening_chr_ebi_x;
float g_opening_chr_ebi_z;
// clang-format on

void opening_chr_pl_main(Task *player, ObjSolid *obj)
{
    OpeningChrPlWork *L = OPENING_CHR_PL_WORK(player);

    if (!L->still) {
        OPENING_TRACK_STEP(L->x, L->x_track, 0.001);
        OPENING_TRACK_STEP(L->y, L->y_track, 0.001);
        OPENING_TRACK_STEP(L->z, L->z_track, 0.001);
        OPENING_TRACK_STEP(L->scale, L->scale_track, 0.000001);

        if (L->turn_frames != 0) {
            L->angle = (L->angle + L->turn_step) & ANGLE_MASK;
            L->turn_frames--;
        }
    }

    if (L->hold_time) {
        g_pl_1_sld->time = L->held_time;
        g_pl_shadow_obj->sy = L->held_time;
    }

    g_pl_1_sld->sx = g_pl_1_sld->sy = g_pl_1_sld->sz = L->scale;
    g_pl_1_sld->ry = L->angle;
    g_pl_1_sld->tx = L->x;
    g_pl_1_sld->ty = L->y;
    g_pl_1_sld->tz = L->z;

    g_pl_shadow_obj->sy = 0.0f;
    g_pl_shadow_obj->sx = g_pl_shadow_obj->sz = L->scale;
    g_pl_shadow_obj->ry = L->angle;
    g_pl_shadow_obj->tx = L->x;
    g_pl_shadow_obj->ty = L->y;
    g_pl_shadow_obj->tz = L->z;
    g_pl_shadow_obj->header.pri = 9;
}

void opening_chr_pl_set_frames(Task *player, float frames)
{
    OpeningChrPlWork *L = OPENING_CHR_PL_WORK(player);

    L->frames = frames;
}

void opening_chr_pl_hold_time(Task *player)
{
    OpeningChrPlWork *L = OPENING_CHR_PL_WORK(player);

    L->hold_time = 1;
    L->held_time = g_pl_1_sld->time;
}

void opening_chr_pl_release_time(Task *player)
{
    OpeningChrPlWork *L = OPENING_CHR_PL_WORK(player);

    L->hold_time = 0;
}

void opening_chr_pl_set_pos(Task *player, float x, float y, float z)
{
    OpeningChrPlWork *L = OPENING_CHR_PL_WORK(player);

    L->x = x;
    L->y = y;
    L->z = z;
}

void opening_chr_pl_get_pos(Task *player, float *x, float *y, float *z)
{
    OpeningChrPlWork *L = OPENING_CHR_PL_WORK(player);

    *x = L->x;
    *y = L->y;
    *z = L->z;
}

void opening_chr_pl_stop(Task *player)
{
    OpeningChrPlWork *L = OPENING_CHR_PL_WORK(player);

    L->x_track.speed = 0.0f;
    L->z_track.speed = 0.0f;
}

void opening_chr_pl_turn_to(Task *player, float x, float z)
{
    OpeningChrPlWork *L = OPENING_CHR_PL_WORK(player);
    int heading;
    int delta;

    L->turn_frames = L->frames + 0.5;
    heading = trig_atan2(x - L->x, z - L->z) & ANGLE_MASK;
    L->angle &= ANGLE_MASK;

    delta = (heading - L->angle) & ANGLE_MASK;
    if (delta > ANGLE_HALF) {
        delta -= ANGLE_FULL;
    }

    L->turn_step = delta / L->turn_frames;
}

void opening_chr_pl_face(Task *player, float x, float z)
{
    OpeningChrPlWork *L = OPENING_CHR_PL_WORK(player);

    L->angle = trig_atan2(x - L->x, z - L->z) & ANGLE_MASK;
}

void opening_chr_pl_walk_to(Task *player, float x, float z)
{
    OpeningChrPlWork *L = OPENING_CHR_PL_WORK(player);

    L->x_track.target = x;
    L->z_track.target = z;
    L->x_track.speed = ABS_DIFF(L->x_track.target, L->x) / L->frames;
    L->z_track.speed = ABS_DIFF(L->z_track.target, L->z) / L->frames;
    L->angle = trig_atan2(L->x_track.target - L->x, L->z_track.target - L->z) & ANGLE_MASK;
}

void opening_chr_pl_scale_to(Task *player, float target)
{
    OpeningChrPlWork *L = OPENING_CHR_PL_WORK(player);

    L->scale_track.target = target;
    L->scale_track.speed = ABS_DIFF(L->scale_track.target, L->scale) / L->frames;
}

void opening_chr_pl_move_to(Task *player, float x, float y, float z)
{
    OpeningChrPlWork *L = OPENING_CHR_PL_WORK(player);

    L->x_track.target = x;
    L->y_track.target = y;
    L->z_track.target = z;
    L->x_track.speed = ABS_DIFF(L->x_track.target, L->x) / L->frames;
    L->y_track.speed = ABS_DIFF(L->y_track.target, L->y) / L->frames;
    L->z_track.speed = ABS_DIFF(L->z_track.target, L->z) / L->frames;
    L->angle = trig_atan2(L->x_track.target - L->x, L->z_track.target - L->z) & ANGLE_MASK;
}

void opening_chr_pl_hide(Task *player)
{
    g_pl_1_sld->hidden = 1;
    g_pl_shadow_obj->hidden = 1;
}

void opening_chr_pl_show(Task *player)
{
    g_pl_1_sld->hidden = 0;
    g_pl_shadow_obj->hidden = 0;
}

Task *opening_chr_pl_create(Task *task, float x, float y, float z)
{
    Task *player = tsk_create_last_from(task, opening_chr_pl_main, 0);

    PRINTF(("GOEMON_CREAT1\n"));

    if (player == NULL) {
        return NULL;
    }

    OPENING_CHR_PL_WORK(player)->frames = 20.0f;
    OPENING_CHR_PL_WORK(player)->x = x;
    OPENING_CHR_PL_WORK(player)->y = y;
    OPENING_CHR_PL_WORK(player)->z = z;
    OPENING_CHR_PL_WORK(player)->scale = 0.1f;
    PRINTF(("GOEMON_CREAT_END\n"));

    return player;
}

void opening_chr_ebi_main(Task *ebisumaru, ObjSolid *obj)
{
    ObjSolid *model = obj;
    OpeningChrWork *L = OPENING_CHR_WORK(ebisumaru);
    float count;
    float last;

    if (L->still == 0) {
        OPENING_TRACK_STEP(L->x, L->x_track, 0.001);
        OPENING_TRACK_STEP(L->z, L->z_track, 0.001);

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

    g_opening_chr_ebi_x = L->x;
    g_opening_chr_ebi_z = L->z;
    L->shadow->sy = 0.0f;
    L->shadow->ry = L->angle;
    L->shadow->tx = L->x;
    L->shadow->ty = L->y;
    L->shadow->tz = L->z;
    L->shadow->SegWave[0] = model->SegWave[0];
    L->shadow->SegWave[1].file_id = FILE_EFFECT_UNI;
    L->shadow->SegWave[2].file_id = g_sys->common_file_id;
    L->shadow->SegWave[3].file_id = 0;
    L->shadow->SegWave[4].file_id = 0;
    L->shadow->SegWave[5].file_id = 0;

    wave_uty_set_solid_segments(L->shadow);
    L->shadow->AModel = model->AModel + ANIME_SHADOW;
    L->shadow->init_glist = g_pl_shadow_obj->init_glist;
    L->shadow->time = model->time;
    L->shadow->blend = model->blend;
}

void opening_chr_ebi_set_anim(Task *ebisumaru, int anim, float blend)
{
    OpeningChrWork *L = OPENING_CHR_WORK(ebisumaru);
    ObjSolid *model = (ObjSolid *)ebisumaru->obj_head;

    switch (anim) {
        case OPENING_EBI_RUN:
            L->loop = 1;
            L->anim_speed = 0.5f;
            model->AModel = (unsigned int)g_opening_ebisumaru_anim_B0C + ANIME_KIND_JCHAR;
            break;

        case OPENING_EBI_THROWN_OUT:
            L->loop = 0;
            L->anim_speed = 0.1f;
            model->AModel = (unsigned int)g_opening_ebisumaru_anim_1108 + ANIME_KIND_JCHAR;
            break;

        case OPENING_EBI_GET_UP:
            L->loop = 0;
            L->anim_speed = 0.2f;
            model->AModel = (unsigned int)g_opening_ebisumaru_anim_1B10 + ANIME_KIND_JCHAR;
            break;

        case OPENING_EBI_STOP:
            L->loop = 1;
            L->anim_speed = 0.25f;
            model->AModel = (unsigned int)g_opening_ebisumaru_anim_1F50 + ANIME_KIND_JCHAR;
            break;

        case OPENING_EBI_DANCE:
            L->loop = 1;
            L->anim_speed = 0.25f;
            model->AModel = (unsigned int)g_opening_ebisumaru_anim_22C4 + ANIME_KIND_JCHAR;
            break;

        case OPENING_EBI_SHAKEN:
            L->loop = 0;
            L->anim_speed = 0.1f;
            model->AModel = (unsigned int)g_opening_ebisumaru_anim_26F0 + ANIME_KIND_JCHAR;
            break;

        case OPENING_EBI_IDLE:
            L->loop = 1;
            L->anim_speed = 0.1f;
            model->AModel = (unsigned int)g_opening_ebisumaru_anim_4B0 + ANIME_KIND_JCHAR;
            break;

        case OPENING_EBI_LOOK_UP:
            L->loop = 1;
            L->anim_speed = 0.1f;
            model->AModel = (unsigned int)g_opening_ebisumaru_anim_2BB4 + ANIME_KIND_JCHAR;
            break;
    }

    model->blend = blend;
    model->time = 0.0f;
}

void opening_chr_ebi_set_frames(Task *ebisumaru, float frames)
{
    OpeningChrWork *L = OPENING_CHR_WORK(ebisumaru);

    L->frames = frames;
}

void opening_chr_ebi_set_pos(Task *ebisumaru, float x, float y, float z)
{
    OpeningChrWork *L = OPENING_CHR_WORK(ebisumaru);

    L->x = x;
    L->y = y;
    L->z = z;
}

void opening_chr_ebi_get_pos(Task *ebisumaru, float *x, float *y, float *z)
{
    OpeningChrWork *L = OPENING_CHR_WORK(ebisumaru);

    *x = L->x;
    *y = L->y;
    *z = L->z;
}

void opening_chr_ebi_stop(Task *ebisumaru)
{
    OpeningChrWork *L = OPENING_CHR_WORK(ebisumaru);

    L->x_track.speed = 0.0f;
    L->z_track.speed = 0.0f;
}

void opening_chr_ebi_turn_to(Task *ebisumaru, float x, float z)
{
    OpeningChrWork *L = OPENING_CHR_WORK(ebisumaru);
    unsigned short heading = trig_atan2(x - L->x, z - L->z) & ANGLE_MASK;

    L->turn_frames = L->frames + 0.5;
    L->turn_step = (heading - L->angle) / L->turn_frames;
}

void opening_chr_ebi_walk_to(Task *ebisumaru, float x, float z)
{
    OpeningChrWork *L = OPENING_CHR_WORK(ebisumaru);

    L->x_track.target = x;
    L->z_track.target = z;
    L->x_track.speed = ABS_DIFF(L->x_track.target, L->x) / L->frames;
    L->z_track.speed = ABS_DIFF(L->z_track.target, L->z) / L->frames;
    L->angle = trig_atan2(L->x_track.target - L->x, L->z_track.target - L->z) & ANGLE_MASK;
}

void opening_chr_ebi_hide(Task *ebisumaru)
{
    OpeningChrWork *L = OPENING_CHR_WORK(ebisumaru);
    ObjSolid *model = (ObjSolid *)ebisumaru->obj_head;

    model->hidden = 1;
    L->shadow->hidden = 1;
}

void opening_chr_ebi_show(Task *ebisumaru)
{
    OpeningChrWork *L = OPENING_CHR_WORK(ebisumaru);
    ObjSolid *model = (ObjSolid *)ebisumaru->obj_head;

    model->hidden = 0;
    L->shadow->hidden = 0;
}

Task *opening_chr_ebi_create(Task *task, float x, float y, float z)
{
    Task *ebisumaru = tsk_create_last_from(task, opening_chr_ebi_main, 0);
    ObjSolid *second;
    OpeningChrWork *L;

    if (ebisumaru == NULL) {
        return NULL;
    }

    L = OPENING_CHR_WORK(ebisumaru);
    okutani_add_solid(ebisumaru, (unsigned int)g_opening_ebisumaru_anim_B0C + ANIME_KIND_JCHAR,
                      (Gfx *)((unsigned int)g_gfx_data_lit_opa_dl | ANIME_GLIST_RELOAD), x, y, z, 0,
                      0, 0, 0.1f, 0.1f, 0.1f, FILE_OPENING_EBISUMARU, 0);
    L->x = x;
    L->y = y;
    L->z = z;

    second = yamamoto_alloc_solid_back(ebisumaru, 9);
    L->shadow = second;
    return ebisumaru;
}

void opening_chr_red_woman_main(Task *red_woman, ObjSolid *obj)
{
    OpeningChrRedWomanWork *L = OPENING_CHR_RED_WOMAN_WORK(red_woman);

    obj->tz += L->vel_z;

    if (L->turn_frames != 0) {
        L->angle = (L->angle + L->turn_step) & ANGLE_MASK;
        L->turn_frames--;
    }

    obj->ry = OPENING_CHR_RED_WOMAN_WORK(red_woman)->angle;
    obj->time += 0.25;

    if (anime_get_frame_count(obj) - 1.0f < obj->time) {
        obj->time = 0.0f;
    }
}

void opening_chr_red_woman_turn_to(Task *red_woman, float x, float z)
{
    OpeningChrRedWomanWork *L = OPENING_CHR_RED_WOMAN_WORK(red_woman);
    ObjSolid *model = (ObjSolid *)red_woman->obj_head;
    unsigned short heading = trig_atan2(x - model->tx, z - model->tz) & ANGLE_MASK;

    L->turn_frames = L->frames + 0.5;
    L->vel_z = 0.0f;
    L->turn_step = (heading - L->angle) / L->turn_frames;
    model->AModel = (unsigned int)g_townsfolk_red_woman_anim_7C4 + ANIME_KIND_ANIME;
}

Task *opening_chr_red_woman_create(Task *task, float x, float y, float z)
{
    Task *red_woman = tsk_create_last_from(task, opening_chr_red_woman_main, 0);
    ObjSolid *model;

    if (red_woman == NULL) {
        return NULL;
    }

    OPENING_CHR_RED_WOMAN_WORK(red_woman)->vel_z = 0.1f;
    OPENING_CHR_RED_WOMAN_WORK(red_woman)->frames = 40.0f;
    model = okutani_add_solid(
        red_woman, (unsigned int)g_townsfolk_red_woman_anim_3EC + ANIME_KIND_ANIME,
        g_gfx_data_lit_opa_dl, x, y, z, 0, 0, 0, 0.1f, 0.1f, 0.1f, FILE_TOWNSFOLK_RED_WOMAN, 0);
    model->SegWave[3].data = model->SegWave[0].data + (unsigned int)g_townsfolk_red_woman_tex_1
                           - FILE_SEGMENT_INDEX_ADDR(0);

    return red_woman;
}

void opening_chr_old_man_main(Task *old_man, ObjSolid *obj)
{
    OpeningChrMobWork *L = OPENING_CHR_MOB_WORK(old_man);

    if (L->still == 0) {
        obj->ry = ANGLE_HALF;
    }

    obj->time += 0.25;

    if (anime_get_frame_count(obj) - 1.0f < obj->time) {
        obj->time = 0.0f;
    }
}

Task *opening_chr_old_man_create(Task *task, float x, float y, float z)
{
    Task *old_man = tsk_create_last_from(task, opening_chr_old_man_main, 0);
    ObjSolid *model;

    if (old_man == NULL) {
        return NULL;
    }

    model =
        okutani_add_solid(old_man, (unsigned int)g_townsfolk_old_man_anim_960 + ANIME_KIND_ANIME,
                          g_gfx_data_lit_opa_dl, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0.1f, 0.1f, 0.1f,
                          FILE_TOWNSFOLK_OLD_MAN, 0);
    model->tx = x;
    model->ty = y;
    model->tz = z;
    model->SegWave[3].data = model->SegWave[0].data + (unsigned int)g_townsfolk_old_man_tex_1
                           - FILE_SEGMENT_INDEX_ADDR(0);

    return old_man;
}

void opening_chr_blue_man_main(Task *blue_man, ObjSolid *obj)
{
    OpeningChrMobWork *L = OPENING_CHR_MOB_WORK(blue_man);

    if (L->still == 0) {
    }
    obj->time += 0.25;

    if (anime_get_frame_count(obj) - 1.0f < obj->time) {
        obj->time = 0.0f;
    }
}

Task *opening_chr_blue_man_create(Task *task, float x, float y, float z)
{
    Task *blue_man = tsk_create_last_from(task, opening_chr_blue_man_main, 0);
    ObjSolid *model;

    if (blue_man == NULL) {
        return NULL;
    }

    model =
        okutani_add_solid(blue_man, (unsigned int)g_townsfolk_blue_man_anim_B08 + ANIME_KIND_ANIME,
                          g_gfx_data_lit_opa_dl, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0.1f, 0.1f, 0.1f,
                          FILE_TOWNSFOLK_BLUE_MAN, 0);
    model->tx = x;
    model->ty = y;
    model->tz = z;
    model->SegWave[3].data = model->SegWave[0].data + (unsigned int)g_townsfolk_blue_man_tex_1
                           - FILE_SEGMENT_INDEX_ADDR(0);

    return blue_man;
}

void opening_chr_boy_main(Task *boy, ObjSolid *obj)
{
    OpeningChrMobWork *L = OPENING_CHR_MOB_WORK(boy);

    if (L->still == 0) {
        obj->ry = trig_atan2(g_opening_chr_ebi_x - obj->tx, g_opening_chr_ebi_z - obj->tz);
    }

    obj->time += 0.25;

    if (anime_get_frame_count(obj) - 1.0f < obj->time) {
        obj->time = 0.0f;
    }
}

Task *opening_chr_boy_create(Task *task, float x, float y, float z)
{
    Task *boy = tsk_create_last_from(task, opening_chr_boy_main, 0);
    ObjSolid *model;

    if (boy == NULL) {
        return NULL;
    }

    model = okutani_add_solid(boy, (unsigned int)g_townsfolk_boy_anim_A68 + ANIME_KIND_ANIME,
                              g_gfx_data_lit_tex_edge_dl, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0.1f, 0.1f,
                              0.1f, FILE_TOWNSFOLK_BOY, 0);
    model->tx = x;
    model->ty = y;
    model->tz = z;
    model->SegWave[3].data =
        model->SegWave[0].data + (unsigned int)g_townsfolk_boy_tex_1 - FILE_SEGMENT_INDEX_ADDR(0);

    return boy;
}

void opening_chr_dango_plate_main(Task *dango_plate, ObjSolid *obj)
{
    OpeningChrDangoPlateWork *L = OPENING_CHR_DANGO_PLATE_WORK(dango_plate);
    float x = obj->tx;
    float y = obj->ty;
    float z = obj->tz;

    if (!L->still) {
        L->vel_y -= 0.1;
        x += L->vel_x;
        y += L->vel_y;
        z += L->vel_z;

        if (y < 0.0f) {
            L->vel_x = L->vel_x / 2;
            L->vel_y = L->vel_y / -2;
            L->vel_z = L->vel_z / 2;
            y = 0.0f;
        }
    }

    obj->tx = x;
    obj->ty = y;
    obj->tz = z;
}

Task *opening_chr_dango_plate_create(Task *task, int type, float x, float y, float z, float speed_x,
                                     float speed_y, float speed_z)
{
    Task *dango_plate = tsk_create_last_from(task, opening_chr_dango_plate_main, 0);
    OpeningChrDangoPlateWork *L;
    ObjSolid *model;
    unsigned int id;

    if (dango_plate == NULL) {
        return NULL;
    }

    L = OPENING_CHR_DANGO_PLATE_WORK(dango_plate);

    switch (type) {
        case 0:
            id = (unsigned int)g_dango_plate_anim_AC + ANIME_KIND_ANIME;
            break;
        case 1:
            id = ANIME_MODEL(g_dango_plate_dl_65F0);
            break;
        case 2:
            id = ANIME_MODEL(g_dango_plate_dl_3EC0);
            break;
    }

    model = okutani_add_solid(dango_plate, id, g_gfx_data_lit_tex_edge_dl, x, y, z, 0, 0, 0, 0.1f,
                              0.1f, 0.1f, FILE_DANGO_PLATE, 0);
    L->vel_x = speed_x;
    L->vel_y = speed_y;
    L->vel_z = speed_z;

    if (type == 0) {
        model->rx = model->ry = model->rz = ANGLE_BILLBOARD;
    }

    return dango_plate;
}

void opening_chr_tombi_main(Task *tombi, ObjSolid *obj)
{
    OpeningChrTombiWork *L = OPENING_CHR_TOMBI_WORK(tombi);

#ifdef EUROPE
    L->angle_sum += OPENING_SPEED(4);
    L->angle = L->angle_sum;
#else
    L->angle += 4;
#endif
    L->angle &= ANGLE_MASK;
    L->model->ry = -L->angle & ANGLE_MASK;
    L->model->tx = trig_cos(L->angle) * L->radius + L->center_x;
    L->model->tz = trig_sin(L->angle) * L->radius + L->center_z;
    L->model->ty = L->y;

    switch (L->state) {
        case 0:
            L->model->time += OPENING_SPEED(0.5);

            if (anime_get_frame_count(L->model) - 1.0f < L->model->time) {
                L->model->time = 0.0f;

                if (L->timer > 0) {
                    L->state = 1;
                }

                L->timer++;
            }
            break;

        case 1:
            L->model->time += OPENING_SPEED(0.5);

            if (anime_get_frame_count(L->model) - 1.0f < L->model->time) {
                L->model->time = 19.0f;
            }
            break;
    }
}

void opening_chr_tombi_get_pos(Task *tombi, float *x, float *y, float *z)
{
    OpeningChrTombiWork *L = OPENING_CHR_TOMBI_WORK(tombi);

    *x = L->model->tx;
    *y = L->model->ty;
    *z = L->model->tz;
}

Task *opening_chr_tombi_create(Task *task, float x, float y, float z)
{
    Task *tombi = tsk_create_last_from(task, opening_chr_tombi_main, 0);
    OpeningChrTombiWork *L;

    if (tombi == NULL) {
        return NULL;
    }

    L = OPENING_CHR_TOMBI_WORK(tombi);
    L->model = okutani_add_solid(tombi, (unsigned int)g_tombi_anim_1890 + ANIME_KIND_ANIME,
                                 g_gfx_data_lit_opa_dl, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0.1f, 0.1f, 0.1f,
                                 FILE_TOMBI, 0);
    L->center_x = x;
    L->y = y;
    L->center_z = z;
    L->angle = 0x20;
    L->radius = 80.0f;
#ifdef EUROPE
    L->angle_sum = L->angle;
#endif

    return tombi;
}

void opening_chr_manager_main(Task *manager, ObjSolid *obj)
{
    OpeningChrManagerWork *L = OPENING_CHR_MANAGER_WORK(manager);
    float end;

    if (!L->still) {
        OPENING_TRACK_STEP(L->x, L->x_track, 0.001);
        OPENING_TRACK_STEP(L->z, L->z_track, 0.001);
    }

    obj->time += L->anim_speed;
    end = anime_get_frame_count(obj) - 1.0f;
    if (end < obj->time) {
        if (L->loop == 1) {
            obj->time = 0.0f;
        } else {
            obj->time = end;
        }
    }

    obj->ry = L->angle;
    obj->tx = L->x;
    obj->ty = L->y;
    obj->tz = L->z;
}

void opening_chr_manager_set_anim(Task *manager, int type)
{
    OpeningChrManagerWork *L = OPENING_CHR_MANAGER_WORK(manager);
    ObjSolid *model = (ObjSolid *)manager->obj_head;

    switch (type) {
        case OPENING_MANAGER_IDLE:
            L->loop = 1;
            L->anim_speed = 0.2f;
            model->SegWave[0].file_id = FILE_TOWNSFOLK_BROWN_MAN;
            model->AModel = (unsigned int)g_townsfolk_brown_man_anim_9B4 + ANIME_KIND_ANIME;
            break;

        case OPENING_MANAGER_WALK:
            L->loop = 1;
            L->anim_speed = 0.3f;
            model->SegWave[0].file_id = FILE_TOWNSFOLK_BROWN_MAN;
            model->AModel = (unsigned int)g_townsfolk_brown_man_anim_554 + ANIME_KIND_ANIME;
            break;

        case OPENING_MANAGER_SCOLD:
            L->loop = 1;
            L->anim_speed = 0.2f;
            model->SegWave[0].file_id = FILE_TOMBI;
            model->AModel = (unsigned int)g_tombi_anim_1A3C + ANIME_KIND_ANIME;
            break;
    }

    wave_uty_set_solid_segments(model);
    model->time = 0.0f;
}

void opening_chr_manager_set_frames(Task *manager, float frames)
{
    OpeningChrManagerWork *L = OPENING_CHR_MANAGER_WORK(manager);

    L->frames = frames;
}

void opening_chr_manager_walk_to(Task *manager, float x, float z)
{
    OpeningChrManagerWork *L = OPENING_CHR_MANAGER_WORK(manager);

    L->x_track.target = x;
    L->z_track.target = z;
    L->x_track.speed = ABS_DIFF(L->x_track.target, L->x) / L->frames;
    L->z_track.speed = ABS_DIFF(L->z_track.target, L->z) / L->frames;
    L->angle = trig_atan2(L->x_track.target - L->x, L->z_track.target - L->z) & ANGLE_MASK;
}

Task *opening_chr_manager_create(Task *task, float x, float y, float z)
{
    Task *manager = tsk_create_last_from(task, opening_chr_manager_main, 0);
    ObjSolid *model;
    OpeningChrManagerWork *L;

    if (manager == NULL) {
        return NULL;
    }

    L = OPENING_CHR_MANAGER_WORK(manager);
    model =
        okutani_add_solid(manager, (unsigned int)g_townsfolk_brown_man_anim_554 + ANIME_KIND_ANIME,
                          g_gfx_data_lit_opa_dl, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0.1f, 0.1f, 0.1f,
                          FILE_TOWNSFOLK_BROWN_MAN, 0);
    L->x = x;
    L->y = y;
    L->z = z;

    model->SegWave[3].data = model->SegWave[0].data + (unsigned int)g_townsfolk_brown_man_tex_1
                           - FILE_SEGMENT_INDEX_ADDR(0);
    return manager;
}
