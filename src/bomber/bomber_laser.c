/*
 * Author: Takayuki Inoue
 */

#include "bomber/bomber_laser.h"
#include "math_types.h"
#include "bomber/bomber.h"
#include "bomber/bomber_bigs.h"
#include "bomber/bomber_dl.h"
#include "bomber/bomber_gauge.h"
#include "bomber/bomber_hit.h"
#include "bomber/bomber_spark.h"
#include "bomber/bomber_util.h"
#include "sys/anime.h"
#include "sys/math.h"
#include "sys/obj_alloc.h"
#include "sys/sd_main.h"
#include "sys/solid_atari.h"
#include "sys/tsk.h"
#include "sys/wave_uty.h"
#include "files/enums.h"
#include "gfx/bomber_big3/bomber_big3.h"

// clang-format off

// <<<<< data >>>>>
unsigned char (*g_bomber_laser_states[])(Task *, ObjSolid *) = {
    bomber_laser_burst,
    bomber_laser_fade,
    NULL,
    NULL,
};
// clang-format on

void bomber_laser_init(Task *task, ObjSolid *obj)
{
    ObjSolid *node = (ObjSolid *)obj_alloc_back(task, 2, 1);
    Gwords *dl;

    if (node == NULL) {
        bomber_bigs_remove(task);
        return;
    }

    obj->AModel = ANIME_MODEL(g_bomber_big3_laser_emitters_dl);
    obj->init_glist = g_bomber_dl_model;
    node->AModel = ANIME_MODEL(g_bomber_big3_laser_dl);
    dl = BOMBER_LASER_WORK(task)->dl;
    gSPDisplayList(dl++, g_bomber_dl_effect);
    gDPSetPrimColor(dl++, 0, 0, 255, 255, 255, 0);
    gDPSetEnvColor(dl++, 255, 255, 0, 0);
    gSPEndDisplayList(dl++);

    node->init_glist = (Gfx *)((unsigned int)BOMBER_LASER_WORK(task)->dl | ANIME_GLIST_COPY);
    BOMBER_LASER_WORK(task)->prim_alpha = 0;
    BOMBER_LASER_WORK(task)->env_alpha = 0;
    node->SegWave[0].file_id = FILE_BOMBER_BIG3;
    wave_uty_set_solid_segments(node);
    node = obj;

    do {
        node->rx = 0;
        node->ry = 0x200;
        node->rz = 0;
        node = (ObjSolid *)node->header.next;
    } while (node != NULL);

    bomber_hit_set_shape(task, BOMBER_HIT_BY_PL, 300.0f, 60.0f, 25.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                         0.0f);
    tsk_chg_run(bomber_laser_main);
}

void bomber_laser_main(Task *task, ObjSolid *obj)
{
    BomberGame *game;
    ObjSolid *second;
    Vec3f dir;

    if (BOMBER_WORK(task)->hit.flags < 0) {
        BOMBER_WORK(task)->state = 0;
        BOMBER_WORK(task)->step = 0;
        tsk_chg_run(bomber_laser_hit);
        return;
    }

    if (bomber_util_is_out(task)) {
        bomber_bigs_remove(task);
        return;
    }

    bomber_util_place_models(task);
    bomber_util_set_depth_pri(BOMBER_WORK(task)->z, task);
    second = (ObjSolid *)obj->header.next;
    game = BOMBER_WORK(task)->game;
    second->ty += 45.0 * obj->sy;

    dir.x = 1.0f;
    dir.y = 0.0f;
    dir.z = 0.0f;

    math_normalize(&dir);
    math_tilt_rotation(&second->rx, &dir, 0,
                       math_angle_to_point(second, &dir, game->camera.eye.x, game->camera.eye.y,
                                           game->camera.eye.z),
                       0);
    second->header.pri = 9;
}

void bomber_laser_hit(Task *task, ObjSolid *obj)
{
    BomberGame *game;
    ObjSolid *second;
    Vec3f dir;

    if (g_bomber_laser_states[BOMBER_WORK(task)->state](task, obj) || bomber_util_is_out(task)) {
        bomber_bigs_remove(task);
        return;
    }

    bomber_util_place_models(task);
    second = (ObjSolid *)obj->header.next;
    game = BOMBER_WORK(task)->game;
    second->ty += 45.0 * obj->sy;

    dir.x = 1.0f;
    dir.y = 0.0f;
    dir.z = 0.0f;

    math_normalize(&dir);
    math_tilt_rotation(&second->rx, &dir, 0,
                       math_angle_to_point(second, &dir, game->camera.eye.x, game->camera.eye.y,
                                           game->camera.eye.z),
                       0);
}

unsigned char bomber_laser_burst(Task *task, ObjSolid *obj)
{
    unsigned char count;
    Task *burst;
    Task *puffs;
    Vec3f pos;
    Vec3f dir;
    unsigned char done;
    float scale[3];
    unsigned short rot[3];
    Vec3f offset;
    ObjSolid *second;

    offset.x = -270.0f;
    offset.y = 50.0f;
    offset.z = 0;

    scale[0] = obj->sx * 10.0;
    scale[1] = obj->sy * 10.0;
    scale[2] = obj->sz * 10.0;

    rot[0] = obj->rx;
    rot[1] = obj->ry;
    rot[2] = obj->rz;

    pos.x = scale[0] * offset.x;
    pos.y = scale[1] * offset.y;
    pos.z = scale[2] * offset.z;
    solid_atari_rotate(rot[0], rot[1], rot[2], &pos.x, &pos.y, &pos.z);

    pos.x += BOMBER_WORK(task)->x;
    pos.y += BOMBER_WORK(task)->y;
    pos.z += BOMBER_WORK(task)->z;

    dir.x = 540.0f;
    dir.y = 0;
    dir.z = 0;
    solid_atari_rotate(rot[0], rot[1], rot[2], &dir.x, &dir.y, &dir.z);
    count = 2;
    burst = NULL;
    puffs = bomber_spark_attach(task, NULL, 0);

    do {
        burst = bomber_util_create_burst(task, burst, 60.0f, 5, 0x99, 0x99, 0x99, 0x80, pos.x,
                                         pos.y, pos.z, 32.0f, 0, 0, 0xC0, 0x300);
        bomber_spark_add(puffs, 90.0f, 1, 0xC0, pos.x, pos.y, pos.z, 0, 0, 0);
        pos.x += dir.x;
        pos.y += dir.y;
        pos.z += dir.z;
    } while (--count);

    BOMBER_WORK(task)->state = 1;
    BOMBER_WORK(task)->hit.flags = 0;
    second = (ObjSolid *)obj->header.next;
    obj->hidden = 1;
    second->header.pri = 9;

    BOMBER_LASER_WORK(task)->shrink = second->sx / 16;
    BOMBER_LASER_WORK(task)->prim_step = (256 - BOMBER_LASER_WORK(task)->prim_alpha) / 16;
    BOMBER_LASER_WORK(task)->env_step = (256 - BOMBER_LASER_WORK(task)->env_alpha) / 16;

    BOMBER_PLAY_BURST(task);
    bomber_gauge_add_oil(task, 6);
    done = bomber_laser_fade(task, obj);
    return done;
}

unsigned char bomber_laser_fade(Task *task, ObjSolid *obj)
{
    unsigned char prim_step;
    unsigned char prim_alpha;
    unsigned char env_alpha;
    unsigned char env_step;
    Gwords *dl;
    unsigned char done;

    prim_alpha = BOMBER_LASER_WORK(task)->prim_alpha;
    prim_step = BOMBER_LASER_WORK(task)->prim_step;
    if (prim_step >= 256 - prim_alpha) {
        prim_alpha = 255;
    } else {
        prim_alpha += prim_step;
    }

    env_alpha = BOMBER_LASER_WORK(task)->env_alpha;
    env_step = BOMBER_LASER_WORK(task)->env_step;
    BOMBER_LASER_WORK(task)->prim_alpha = prim_alpha;

    done = env_step >= 256 - env_alpha;
    if (!done) {
        env_alpha += env_step;
        BOMBER_LASER_WORK(task)->env_alpha = env_alpha;
        dl = BOMBER_LASER_WORK(task)->dl;
        gSPDisplayList(dl++, g_bomber_dl_effect);
        gDPSetPrimColor(dl++, 0, 0, 255, 255, 255, prim_alpha);
        gDPSetEnvColor(dl++, 255, 255, 0, env_alpha);
        gDPSetAlphaCompare(dl++, G_AC_DITHER);
        gSPEndDisplayList(dl++);

        obj = (ObjSolid *)obj->header.next;
        obj->sx -= BOMBER_LASER_WORK(task)->shrink;
    }

    return done;
}
