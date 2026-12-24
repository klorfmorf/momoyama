/*
 * Author: Takayuki Inoue
 */

#include "bomber/bomber_nagasibina.h"
#include "math_types.h"
#include "bomber/bomber.h"
#include "bomber/bomber_dl.h"
#include "bomber/bomber_enes.h"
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
#include "data/files/enums.h"
#include "data/gfx/bomber_enemy3/bomber_enemy3.h"

void bomber_nagasibina_init(Task *task, ObjSolid *obj)
{
    ObjSolid *second = (ObjSolid *)obj_alloc_back(task, 2, 1);
    Gwords *dl;

    if (second == NULL) {
        bomber_enes_remove(task);
        return;
    }

    obj->AModel = 0x40000000 + (unsigned int)g_bomber_enemy3_nagasibina_dl;
    obj->init_glist = g_bomber_dl_model;
    second->AModel = 0x40000000 + (unsigned int)g_bomber_enemy3_nagasibina_jet_dl;
    dl = BOMBER_CAR_WORK(task)->dl;
    gSPDisplayList(dl++, g_bomber_dl_effect);
    gDPSetPrimColor(dl++, 0, 0, 0xFF, 0xFF, 0xFF, 0);
    gDPSetEnvColor(dl++, 0x20, 0x80, 0xFF, 0);
    gSPEndDisplayList(dl++);

    second->init_glist = (Gfx *)((unsigned int)BOMBER_CAR_WORK(task)->dl | ANIME_GLIST_COPY);
    second->SegWave[0].file_id = FILE_BOMBER_ENEMY3;
    second->sx = second->sy = second->sz = 0.1f;

    wave_uty_set_solid_segments(second);
    BOMBER_CAR_WORK(task)->frame = 0;
    bomber_hit_set_shape(task, BOMBER_HIT_BY_PL | BOMBER_HIT_BY_ATK, 40.0f, -50.0f, 0.0f, 0.0f,
                         0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    tsk_chg_run(bomber_nagasibina_main);
}

void bomber_nagasibina_main(Task *task, ObjSolid *obj)
{
    BomberGame *game;
    ObjSolid *second;
    Vec3f dir;
    float pulse;
    short frame;

    if (BOMBER_WORK(task)->hit.flags < 0) {
        BOMBER_WORK(task)->state = 0;
        BOMBER_WORK(task)->step = 0;
        tsk_chg_run(bomber_nagasibina_defeat);
        return;
    }

    BOMBER_WORK(task)->z += -20.0;

    if (bomber_util_is_out(task)) {
        bomber_enes_remove(task);
        return;
    }

    bomber_util_place_models(task);
    bomber_util_set_depth_pri(BOMBER_WORK(task)->z, task);
    dir.x = 0.0f;
    dir.y = 0.0f;
    dir.z = -1.0f;

    math_normalize(&dir);
    math_tilt_rotation(&obj->rx, &dir, 0,
                       math_angle_to_point(obj, &dir, obj->tx, obj->ty - 100.0f, obj->tz), 0);
    game = BOMBER_WORK(task)->game;
    second = (ObjSolid *)obj->header.next;

    dir.x = 0.0f;
    dir.y = obj->sy * -50.0;
    dir.z = obj->sz * -2.0;
    solid_atari_rotate(obj->rx, obj->ry, obj->rz, &dir.x, &dir.y, &dir.z);

    second->tx += dir.x;
    second->ty += dir.y;
    second->tz += dir.z;

    dir.x = 0.0f;
    dir.y = 1.0f;
    dir.z = 0.0f;
    solid_atari_rotate(obj->rx, obj->ry, obj->rz, &dir.x, &dir.y, &dir.z);
    math_normalize(&dir);
    math_tilt_rotation(&second->rx, &dir, 0,
                       math_angle_to_point(second, &dir, game->camera.eye.x, game->camera.eye.y,
                                           game->camera.eye.z),
                       0);
    second->header.pri = 9;
    frame = (BOMBER_CAR_WORK(task)->frame + 1) & 3;
    BOMBER_CAR_WORK(task)->frame = frame;
    pulse = frame * 0.05;
    second->sx = 0.2 - pulse;
    second->sz = second->sx;
    second->sy = pulse + 0.05;
}

void bomber_nagasibina_hold(Task *task, ObjSolid *obj)
{
    int speed = BOMBER_CAR_WORK(task)->bob_speed;
    short timer;

    BOMBER_WORK(task)->y += speed / 1000.0f;
    timer = BOMBER_CAR_WORK(task)->frame - 1;
    BOMBER_CAR_WORK(task)->frame = timer;

    if (timer == 0) {
        BOMBER_WORK(task)->state = 1;
        BOMBER_CAR_WORK(task)->bob_accel = -BOMBER_CAR_WORK(task)->bob_accel;
    }
}

void bomber_nagasibina_swing(Task *task, ObjSolid *obj)
{
    int speed = BOMBER_CAR_WORK(task)->bob_speed;

    BOMBER_WORK(task)->y += speed / 1000.0f;
    speed += BOMBER_CAR_WORK(task)->bob_accel;

    if (ABS(speed) >= 4000.0) {
        BOMBER_WORK(task)->state = 0;
        BOMBER_CAR_WORK(task)->frame = 15;
    }

    BOMBER_CAR_WORK(task)->bob_speed = speed;
}

void bomber_nagasibina_defeat(Task *task, ObjSolid *obj)
{
    bomber_util_create_burst(task, NULL, 40.0f, 4, 0xC9, 5, 0xF, 0x80, BOMBER_WORK(task)->x,
                             BOMBER_WORK(task)->y, BOMBER_WORK(task)->z, 32.0f, 0, 0, 0xC0, 0x300);
    bomber_spark_create(task, 0, 150.0f, 1, 0xC0, BOMBER_WORK(task)->x, BOMBER_WORK(task)->y,
                        BOMBER_WORK(task)->z, 0.0f, 0.0f, 0.0f);
    BOMBER_PLAY_BURST(task);
    bomber_gauge_add_ryo(task, 5);
    bomber_enes_remove(task);
}
