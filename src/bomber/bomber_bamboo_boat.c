/*
 * Author: Takayuki Inoue
 */

#include "bomber/bomber_bamboo_boat.h"
#include "math_types.h"
#include "bomber/bomber.h"
#include "bomber/bomber_dl.h"
#include "bomber/bomber_enes.h"
#include "bomber/bomber_gauge.h"
#include "bomber/bomber_hit.h"
#include "bomber/bomber_spark.h"
#include "bomber/bomber_spray.h"
#include "bomber/bomber_util.h"
#include "sys/anime.h"
#include "sys/math.h"
#include "sys/okutani.h"
#include "sys/sd_main.h"
#include "sys/solid_atari.h"
#include "sys/tsk.h"
#include "gfx/bomber_enemy2/bomber_enemy2.h"

// clang-format off

// <<<<< data >>>>>
TaskFunc g_bomber_bamboo_boat_sway_states[] = {
    bomber_bamboo_boat_sway_hold,
    bomber_bamboo_boat_sway_swing,
};

TaskFunc g_bomber_bamboo_boat_bob_states[] = {
    bomber_bamboo_boat_bob_hold,
    bomber_bamboo_boat_bob_swing,
};
// clang-format on

void bomber_bamboo_boat_init(Task *task, ObjSolid *obj)
{
    obj->AModel = ANIME_MODEL(g_bomber_enemy2_bamboo_boat_dl);
    obj->init_glist = g_bomber_dl_model;
    obj->rx = 0;
    obj->ry = 0x200;
    obj->rz = 0;

    BOMBER_WORK(task)->state = 0;
    BOMBER_BAMBOO_BOAT_WORK(task)->sway_speed = 4800;
    BOMBER_BAMBOO_BOAT_WORK(task)->sway_accel = 800;
    BOMBER_BAMBOO_BOAT_WORK(task)->sway_timer = 5;
    BOMBER_WORK(task)->step = 1;
    BOMBER_BAMBOO_BOAT_WORK(task)->home_x = BOMBER_WORK(task)->x;
    BOMBER_BAMBOO_BOAT_WORK(task)->bob_y = 6.3f;
    BOMBER_BAMBOO_BOAT_WORK(task)->bob_speed = 0;
    BOMBER_BAMBOO_BOAT_WORK(task)->bob_accel = -600;
    BOMBER_BAMBOO_BOAT_WORK(task)->spray = NULL;
    BOMBER_BAMBOO_BOAT_WORK(task)->spray_x = BOMBER_WORK(task)->x;
    BOMBER_BAMBOO_BOAT_WORK(task)->spray_z = BOMBER_WORK(task)->z;

    bomber_hit_set_shape(task, BOMBER_HIT_BY_PL | BOMBER_HIT_BY_ATK, 40.0f, -55.0f, 0.0f, 0.0f,
                         40.0f, 0.0f, 0.0f, 0.0f, 1.0f);
    tsk_chg_run(bomber_bamboo_boat_main);
}

void bomber_bamboo_boat_main(Task *task, ObjSolid *obj)
{
    BomberGame *game;
    unsigned short turn;
    float level;
    float x;
    float base_y;
    float z;
    float dx;
    float dz;
    float dist;
    float size;
    Task *effect;
    Vec3f dir;
    int random;

    if (BOMBER_WORK(task)->hit.flags < 0) {
        BOMBER_WORK(task)->state = 0;
        BOMBER_WORK(task)->step = 0;
        tsk_chg_run(bomber_bamboo_boat_defeat);
        return;
    }

    z = BOMBER_WORK(task)->z + -16.0;
    BOMBER_WORK(task)->z = z;

    if (bomber_util_is_out(task)) {
        bomber_spray_release(BOMBER_BAMBOO_BOAT_WORK(task)->spray);
        bomber_enes_remove(task);
        return;
    }

    g_bomber_bamboo_boat_sway_states[BOMBER_WORK(task)->state](task, obj);
    g_bomber_bamboo_boat_bob_states[BOMBER_WORK(task)->step](task, obj);
    game = BOMBER_WORK(task)->game;
    level = game->water_y;
    x = BOMBER_WORK(task)->x;
    base_y = level - 9.6;
    BOMBER_WORK(task)->y = BOMBER_BAMBOO_BOAT_WORK(task)->bob_y + base_y;
    dx = x - BOMBER_BAMBOO_BOAT_WORK(task)->spray_x;

    dz = z - BOMBER_BAMBOO_BOAT_WORK(task)->spray_z;
    dist = sqrtf(dx * dx + dz * dz);
    if (dist >= 50.0f) {
        BOMBER_BAMBOO_BOAT_WORK(task)->spray_x = x;
        BOMBER_BAMBOO_BOAT_WORK(task)->spray_z = z;
        random = okutani_rand(20);
        size = ((random + 1) & ~1) + 40;
        effect = bomber_spray_hold(task, BOMBER_BAMBOO_BOAT_WORK(task)->spray, 0);
        BOMBER_BAMBOO_BOAT_WORK(task)->spray = effect;
        bomber_spray_add(effect, size, 0.5f, 0xEF, 0xFF, 0xFF, 0, 10, 80, 0x93, 0x20, x, level, z,
                         0.0f, 0.0f, 0.0f);
    }

    bomber_util_place_models(task);
    dir.x = BOMBER_BAMBOO_BOAT_WORK(task)->home_x - BOMBER_WORK(task)->x;
    dir.y = 163.2f;
    dir.z = 0.0f;
    turn = math_angle_to_point(obj, &dir, obj->tx, obj->ty, obj->tz + -16.0);
    math_tilt_rotation(&obj->rx, &dir, 0, turn, 0);
    bomber_util_set_depth_pri(BOMBER_WORK(task)->z, task);
}

void bomber_bamboo_boat_sway_hold(Task *task, ObjSolid *obj)
{
    int speed = BOMBER_BAMBOO_BOAT_WORK(task)->sway_speed;
    int accel;
    short timer;

    BOMBER_WORK(task)->x += speed / 1000.0f;
    timer = BOMBER_BAMBOO_BOAT_WORK(task)->sway_timer - 1;
    BOMBER_BAMBOO_BOAT_WORK(task)->sway_timer = timer;

    if (timer == 0) {
        BOMBER_WORK(task)->state = 1;
        accel = -BOMBER_BAMBOO_BOAT_WORK(task)->sway_accel;
        BOMBER_BAMBOO_BOAT_WORK(task)->sway_accel = accel;
        BOMBER_BAMBOO_BOAT_WORK(task)->sway_speed = speed + accel;
    }
}

void bomber_bamboo_boat_sway_swing(Task *task, ObjSolid *obj)
{
    int speed = BOMBER_BAMBOO_BOAT_WORK(task)->sway_speed;
    int accel = BOMBER_BAMBOO_BOAT_WORK(task)->sway_accel;

    BOMBER_WORK(task)->x += speed / 1000.0f;

    if (BOMBER_BAMBOO_BOAT_WORK(task)->sway_timer | speed) {
        speed += accel;
    } else {
        BOMBER_BAMBOO_BOAT_WORK(task)->sway_timer = 10;
    }

    if (ABS(speed) >= 4800.0) {
        BOMBER_WORK(task)->state = 0;
    }

    BOMBER_BAMBOO_BOAT_WORK(task)->sway_speed = speed;
}

void bomber_bamboo_boat_bob_hold(Task *task, ObjSolid *obj)
{
    int speed = BOMBER_BAMBOO_BOAT_WORK(task)->bob_speed;
    int accel;
    short timer;

    BOMBER_BAMBOO_BOAT_WORK(task)->bob_y += speed / 1000.0f;
    timer = BOMBER_BAMBOO_BOAT_WORK(task)->bob_timer - 1;
    BOMBER_BAMBOO_BOAT_WORK(task)->bob_timer = timer;

    if (timer == 0) {
        BOMBER_WORK(task)->step = 1;
        accel = -BOMBER_BAMBOO_BOAT_WORK(task)->bob_accel;
        BOMBER_BAMBOO_BOAT_WORK(task)->bob_accel = accel;
        BOMBER_BAMBOO_BOAT_WORK(task)->bob_speed = speed + accel;
    }
}

void bomber_bamboo_boat_bob_swing(Task *task, ObjSolid *obj)
{
    int speed = BOMBER_BAMBOO_BOAT_WORK(task)->bob_speed;

    BOMBER_BAMBOO_BOAT_WORK(task)->bob_y += speed / 1000.0f;

    if (BOMBER_BAMBOO_BOAT_WORK(task)->bob_timer | speed) {
        speed += BOMBER_BAMBOO_BOAT_WORK(task)->bob_accel;
    } else {
        BOMBER_BAMBOO_BOAT_WORK(task)->bob_timer = 5;
    }

    if (ABS(speed) >= 1800.0) {
        BOMBER_WORK(task)->step = 0;
    }

    BOMBER_BAMBOO_BOAT_WORK(task)->bob_speed = speed;
}

void bomber_bamboo_boat_defeat(Task *task, ObjSolid *obj)
{
    Vec3f pos;
    Vec3f *p = &pos;
    unsigned short rot_x;
    unsigned short rot_y;
    unsigned short rot_z;

    p->x = obj->sx * 10.0 * 0;
    p->y = obj->sy * 10.0 * 40.0;
    p->z = obj->sz * 10.0 * 0;

    rot_x = obj->rx;
    rot_y = obj->ry;
    rot_z = obj->rz;
    solid_atari_rotate(rot_x, rot_y, rot_z, &p->x, &p->y, &p->z);
    bomber_util_create_burst(task, NULL, 40.0f, 4, 0xBD, 0xF, 0, 0x80, p->x + BOMBER_WORK(task)->x,
                             p->y + BOMBER_WORK(task)->y, p->z + BOMBER_WORK(task)->z, 32.0f, 0, 0,
                             0xC0, 0x300);
    bomber_spark_create(task, 0, 165.0f, 1, 0xC0, p->x + BOMBER_WORK(task)->x,
                        p->y + BOMBER_WORK(task)->y, p->z + BOMBER_WORK(task)->z, 0.0f, 0.0f, 0.0f);
    BOMBER_PLAY_BURST(task);

    bomber_gauge_add_ryo(task, 5);
    bomber_spray_release(BOMBER_BAMBOO_BOAT_WORK(task)->spray);
    bomber_enes_remove(task);
}
