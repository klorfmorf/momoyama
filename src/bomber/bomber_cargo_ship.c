/*
 * Author: Takayuki Inoue
 */

#include "bomber/bomber_cargo_ship.h"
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
#include "sys/solid_atari.h"
#include "sys/tsk.h"
#include "gfx/bomber_enemy2/bomber_enemy2.h"

// clang-format off

// <<<<< data >>>>>
TaskFunc g_bomber_cargo_ship_states[] = {
    bomber_cargo_ship_hold,
    bomber_cargo_ship_swing,
};
// clang-format on

void bomber_cargo_ship_init(Task *task, ObjSolid *obj)
{
    unsigned short yaw;
    int turn;

    obj->AModel = ANIME_MODEL(g_bomber_enemy2_cargo_ship_dl);
    obj->init_glist = g_bomber_dl_model;
    yaw = BOMBER_WORK(task)->sub_step * 0x80;
    turn = yaw + 0x200;
    obj->rx = 0;
    obj->rz = 0;
    yaw = turn & 0x3FF;
    obj->ry = yaw;

    BOMBER_WORK(task)->state = 0;
    BOMBER_CARGO_SHIP_WORK(task)->bob_y = 0.0f;
    BOMBER_CARGO_SHIP_WORK(task)->speed = 80;
    BOMBER_CARGO_SHIP_WORK(task)->accel = 4;
    BOMBER_CARGO_SHIP_WORK(task)->timer = 15;

    bomber_hit_set_shape(task, BOMBER_HIT_BY_PL | BOMBER_HIT_BY_ATK, 40.0f, 75.0f, 0.0f, 0.0f, 0.0f,
                         0.0f, 0.0f, 0.0f, 0.0f);
    tsk_chg_run(bomber_cargo_ship_main);
}

void bomber_cargo_ship_main(Task *task, ObjSolid *obj)
{
    BomberGame *game;
    float floor;

    if (BOMBER_WORK(task)->hit.flags < 0) {
        BOMBER_WORK(task)->state = 0;
        BOMBER_WORK(task)->step = 0;
        tsk_chg_run(bomber_cargo_ship_defeat);
        return;
    }

    g_bomber_cargo_ship_states[BOMBER_WORK(task)->state](task, obj);

    if (bomber_util_is_out(task)) {
        bomber_enes_remove(task);
        return;
    }

    game = BOMBER_WORK(task)->game;
    floor = game->water_y - 6.54;
    BOMBER_WORK(task)->y = BOMBER_CARGO_SHIP_WORK(task)->bob_y + floor;
    bomber_util_place_models(task);
    bomber_util_set_depth_pri(BOMBER_WORK(task)->z, task);
}

void bomber_cargo_ship_hold(Task *task, ObjSolid *obj)
{
    int speed = BOMBER_CARGO_SHIP_WORK(task)->speed;
    int accel;
    short timer;

    BOMBER_CARGO_SHIP_WORK(task)->bob_y += speed / 1000.0f;
    timer = BOMBER_CARGO_SHIP_WORK(task)->timer - 1;
    BOMBER_CARGO_SHIP_WORK(task)->timer = timer;

    if (timer == 0) {
        BOMBER_WORK(task)->state = 1;
        accel = -BOMBER_CARGO_SHIP_WORK(task)->accel;
        BOMBER_CARGO_SHIP_WORK(task)->accel = accel;
        BOMBER_CARGO_SHIP_WORK(task)->speed = speed + accel;
    }
}

void bomber_cargo_ship_swing(Task *task, ObjSolid *obj)
{
    int speed = BOMBER_CARGO_SHIP_WORK(task)->speed;

    BOMBER_CARGO_SHIP_WORK(task)->bob_y += speed / 1000.0f;
    speed += BOMBER_CARGO_SHIP_WORK(task)->accel;

    if (ABS(speed) >= 80.0) {
        BOMBER_WORK(task)->state = 0;
        BOMBER_CARGO_SHIP_WORK(task)->timer = 30;
    }

    BOMBER_CARGO_SHIP_WORK(task)->speed = speed;
}

void bomber_cargo_ship_defeat(Task *task, ObjSolid *obj)
{
    Vec3f pos;
    Vec3f *p = &pos;
    unsigned short rot_x;
    unsigned short rot_y;
    unsigned short rot_z;

    p->x = obj->sx * 10.0 * 0;
    p->y = obj->sy * 10.0 * 37.0;
    p->z = obj->sz * 10.0 * 0;

    rot_x = obj->rx;
    rot_y = obj->ry;
    rot_z = obj->rz;
    solid_atari_rotate(rot_x, rot_y, rot_z, &p->x, &p->y, &p->z);
    bomber_util_create_burst(task, NULL, 40.0f, 4, 0x77, 0x3E, 0x10, 0x80,
                             p->x + BOMBER_WORK(task)->x, p->y + BOMBER_WORK(task)->y,
                             p->z + BOMBER_WORK(task)->z, 32.0f, 0, 0, 0xC0, 0x300);
    bomber_spark_create(task, 0, 112.5f, 1, 0xC0, p->x + BOMBER_WORK(task)->x,
                        p->y + BOMBER_WORK(task)->y, p->z + BOMBER_WORK(task)->z, 0.0f, 0.0f, 0.0f);
    BOMBER_PLAY_BURST(task);
    bomber_gauge_add_ryo(task, 5);
    bomber_enes_remove(task);
}
