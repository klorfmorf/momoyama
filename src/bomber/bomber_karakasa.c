/*
 * Author: Takayuki Inoue
 */

#include "bomber/bomber_karakasa.h"
#include "math_types.h"
#include "bomber/bomber.h"
#include "bomber/bomber_dl.h"
#include "bomber/bomber_enes.h"
#include "bomber/bomber_gauge.h"
#include "bomber/bomber_hit.h"
#include "bomber/bomber_spark.h"
#include "bomber/bomber_util.h"
#include "sys/anime.h"
#include "sys/sd_main.h"
#include "sys/tsk.h"
#include "gfx/bomber_enemy/bomber_enemy.h"

// clang-format off

// <<<<< data >>>>>
TaskFunc g_bomber_karakasa_states[] = {
    bomber_karakasa_hold,
    bomber_karakasa_swing,
};
// clang-format on

void bomber_karakasa_init(Task *task, ObjSolid *obj)
{
    obj->AModel = (unsigned int)g_bomber_enemy_karakasa_anim + ANIME_KIND_ANIME;
    obj->init_glist = g_bomber_dl_model;
    obj->rx = 0;
    obj->ry = 0x200;
    obj->rz = 0;
    obj->time = 0.0f;

    BOMBER_KARAKASA_WORK(task)->speed = 4000;
    BOMBER_KARAKASA_WORK(task)->accel = 800;
    BOMBER_KARAKASA_WORK(task)->timer = 7;

    bomber_hit_set_shape(task, BOMBER_HIT_BY_PL | BOMBER_HIT_BY_ATK, 35.0f, -45.0f, 0.0f, 0.0f,
                         0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    tsk_chg_run(bomber_karakasa_main);
}

void bomber_karakasa_main(Task *task, ObjSolid *obj)
{
    int turn;
    float frame;

    if (BOMBER_WORK(task)->hit.flags < 0) {
        BOMBER_WORK(task)->state = 0;
        BOMBER_WORK(task)->step = 0;
        tsk_chg_run(bomber_karakasa_defeat);
        return;
    }

    g_bomber_karakasa_states[BOMBER_WORK(task)->state](task, obj);
    BOMBER_WORK(task)->z += -4.0;

    if (bomber_util_is_out(task)) {
        bomber_enes_remove(task);
        return;
    }

    turn = BOMBER_KARAKASA_WORK(task)->speed * 15 / 1000 + obj->ry;
    obj->ry = turn & 0x3FF;

    frame = obj->time + 1.0;
    while (frame >= 19.0f) {
        frame -= 19.0f;
    }

    obj->time = frame;
    bomber_util_place_models(task);
    bomber_util_set_depth_pri(BOMBER_WORK(task)->z, task);
}

void bomber_karakasa_hold(Task *task, ObjSolid *obj)
{
    int speed = BOMBER_KARAKASA_WORK(task)->speed;
    int accel;
    short timer;

    BOMBER_WORK(task)->y += speed / 1000.0f;
    timer = BOMBER_KARAKASA_WORK(task)->timer - 1;
    BOMBER_KARAKASA_WORK(task)->timer = timer;

    if (timer == 0) {
        BOMBER_WORK(task)->state = 1;
        accel = -BOMBER_KARAKASA_WORK(task)->accel;
        BOMBER_KARAKASA_WORK(task)->accel = accel;
        BOMBER_KARAKASA_WORK(task)->speed = speed + accel;
    }
}

void bomber_karakasa_swing(Task *task, ObjSolid *obj)
{
    int speed = BOMBER_KARAKASA_WORK(task)->speed;

    BOMBER_WORK(task)->y += speed / 1000.0f;
    speed += BOMBER_KARAKASA_WORK(task)->accel;

    if (ABS(speed) >= 4000.0) {
        BOMBER_WORK(task)->state = 0;
        BOMBER_KARAKASA_WORK(task)->timer = 15;
    }

    BOMBER_KARAKASA_WORK(task)->speed = speed;
}

void bomber_karakasa_defeat(Task *task, ObjSolid *obj)
{
    bomber_util_create_burst(task, NULL, 40.0f, 4, 0xCF, 0xA, 0, 0x80, BOMBER_WORK(task)->x,
                             BOMBER_WORK(task)->y, BOMBER_WORK(task)->z, 32.0f, 0, 0, 0xC0, 0x300);
    bomber_spark_create(task, 0, 135.0f, 1, 0xC0, BOMBER_WORK(task)->x, BOMBER_WORK(task)->y,
                        BOMBER_WORK(task)->z, 0.0f, 0.0f, 0.0f);
    BOMBER_PLAY_BURST(task);
    bomber_gauge_add_ryo(task, 5);
    bomber_enes_remove(task);
}
