/*
 * Author: Takayuki Inoue
 */

#include "bomber/bomber_kijiguruma.h"
#include "math_types.h"
#include "bomber/bomber.h"
#include "bomber/bomber_dl.h"
#include "bomber/bomber_enes.h"
#include "bomber/bomber_gauge.h"
#include "bomber/bomber_hit.h"
#include "bomber/bomber_nagasibina.h"
#include "bomber/bomber_spark.h"
#include "bomber/bomber_util.h"
#include "sys/anime.h"
#include "sys/math.h"
#include "sys/sd_main.h"
#include "sys/solid_atari.h"
#include "sys/tsk.h"
#include "gfx/bomber_enemy3/bomber_enemy3.h"

// clang-format off

// <<<<< data >>>>>
TaskFunc g_bomber_kijiguruma_states[] = {
    bomber_kijiguruma_wait,
    bomber_kijiguruma_coast,
    bomber_kijiguruma_recharge,
    bomber_kijiguruma_brake,
    bomber_kijiguruma_charge,
    NULL,
    NULL,
    NULL,
    bomber_nagasibina_hold,
    bomber_nagasibina_swing,
};
// clang-format on

void bomber_kijiguruma_init(Task *task, ObjSolid *obj)
{
    obj->AModel = (unsigned int)g_bomber_enemy3_kijiguruma_anim + ANIME_KIND_ANIME;
    obj->init_glist = g_bomber_dl_model;
    obj->rx = 0;
    obj->ry = 0x200;
    obj->rz = 0;
    obj->time = 0.0f;

    bomber_hit_set_shape(task, BOMBER_HIT_BY_PL | BOMBER_HIT_BY_ATK, 35.0f, 75.0f, 0.0f, 0.0f, 0.0f,
                         0.0f, 0.0f, 0.0f, 0.0f);
    tsk_chg_run(bomber_kijiguruma_main);
}

void bomber_kijiguruma_main(Task *task, ObjSolid *obj)
{
    int speed;
    float step;
    float frame;

    if (BOMBER_WORK(task)->hit.flags < 0) {
        BOMBER_WORK(task)->state = 0;
        BOMBER_WORK(task)->step = 0;
        tsk_chg_run(bomber_kijiguruma_defeat);
        return;
    }

    g_bomber_kijiguruma_states[BOMBER_WORK(task)->state](task, obj);

    if (bomber_util_is_out(task)) {
        bomber_enes_remove(task);
        return;
    }

    speed = BOMBER_CAR_WORK(task)->speed;
    if (speed != 0) {
        step = -((float)speed * (10.0 / 136.0 / 1000.0));
        frame = obj->time + step;
        if (frame < 0.0f) {
            frame = 10.0f + frame;
        } else {
            while (frame >= 10.0f) {
                frame -= 10.0f;
            }
        }

        obj->time = frame;
    }

    bomber_util_place_models(task);
    bomber_util_set_depth_pri(BOMBER_WORK(task)->z, task);
}

void bomber_kijiguruma_wait(Task *task, ObjSolid *obj)
{
    if (bomber_util_get_pl_dist(task, 0) < 2000.0f) {
        bomber_kijiguruma_start(task, 0);
    }
}

void bomber_kijiguruma_coast(Task *task, ObjSolid *obj)
{
    int speed = BOMBER_CAR_WORK(task)->speed;
    BomberGame *game;
    Task *player;
    float player_z;
    float z;

    BOMBER_WORK(task)->z = z = BOMBER_WORK(task)->z + speed / 1000.0f;

    if (bomber_util_get_pl_dist(task, 0) < 2500.0f) {
        if (bomber_util_get_pl_dist(task, 0) >= 250.0) {
            game = BOMBER_WORK(task)->game;
            player = game->pl;
            player_z = BOMBER_WORK(player)->z;
            if ((speed < 0) == (player_z < z) && bomber_util_get_pl_dist(task, 0) < 750.0) {
                bomber_kijiguruma_stop(task, 1);
            }
        }
    } else {
        bomber_kijiguruma_stop(task, 0);
    }
}

void bomber_kijiguruma_recharge(Task *task, ObjSolid *obj)
{
    int speed = BOMBER_CAR_WORK(task)->speed;

    BOMBER_WORK(task)->z += speed / 1000.0f;

    if (bomber_util_get_pl_dist(task, 0) < 750.0) {
        bomber_kijiguruma_stop(task, 0);
        return;
    }

    speed += BOMBER_CAR_WORK(task)->accel;

    if (ABS(speed) >= 8000.0) {
        BOMBER_WORK(task)->state = 1;
    }

    BOMBER_CAR_WORK(task)->speed = speed;
}

void bomber_kijiguruma_brake(Task *task, ObjSolid *obj)
{
    int speed = BOMBER_CAR_WORK(task)->speed;

    BOMBER_WORK(task)->z += speed / 1000.0f;
    speed += BOMBER_CAR_WORK(task)->accel;

    if (speed == 0) {
        BOMBER_WORK(task)->state = 0;
    }

    BOMBER_CAR_WORK(task)->speed = speed;
}

void bomber_kijiguruma_charge(Task *task, ObjSolid *obj)
{
    int speed = BOMBER_CAR_WORK(task)->speed;

    BOMBER_WORK(task)->z += speed / 1000.0f;
    speed += BOMBER_CAR_WORK(task)->accel;

    if (ABS(speed) >= 8000.0) {
        BOMBER_WORK(task)->state = 1;
    }

    BOMBER_CAR_WORK(task)->speed = speed;
}

void bomber_kijiguruma_start(Task *task, unsigned char away)
{
    BomberGame *game = BOMBER_WORK(task)->game;
    Task *player;
    float z;
    float player_z;

    BOMBER_WORK(task)->state = 2;
    player = game->pl;
    z = BOMBER_WORK(task)->z;
    player_z = BOMBER_WORK(player)->z;
    BOMBER_CAR_WORK(task)->accel = (((z < player_z) ^ (away != 0)) * 2 - 1) * 1000.0;
}

void bomber_kijiguruma_stop(Task *task, unsigned char flag)
{
    int dir;

    BOMBER_WORK(task)->state = (flag != 0) + 3;
    dir = (BOMBER_CAR_WORK(task)->speed < 0) * 2 - 1;
    BOMBER_CAR_WORK(task)->accel = dir * 1000.0;
}

void bomber_kijiguruma_defeat(Task *task, ObjSolid *obj)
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
    bomber_util_create_burst(task, NULL, 40.0f, 4, 0xF7, 0x9D, 0x4D, 0x80,
                             p->x + BOMBER_WORK(task)->x, p->y + BOMBER_WORK(task)->y,
                             p->z + BOMBER_WORK(task)->z, 32.0f, 0, 0, 0xC0, 0x300);
    bomber_spark_create(task, 0, 112.5f, 1, 0xC0, p->x + BOMBER_WORK(task)->x,
                        p->y + BOMBER_WORK(task)->y, p->z + BOMBER_WORK(task)->z, 0.0f, 0.0f, 0.0f);
    BOMBER_PLAY_BURST(task);
    bomber_gauge_add_ryo(task, 5);
    bomber_enes_remove(task);
}
