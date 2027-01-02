/*
 * Author: Takayuki Inoue
 */

#include "bomber/bomber_tatuguruma.h"
#include "math_types.h"
#include "bomber/bomber.h"
#include "bomber/bomber_ball.h"
#include "bomber/bomber_dl.h"
#include "bomber/bomber_enes.h"
#include "bomber/bomber_gauge.h"
#include "bomber/bomber_hit.h"
#include "bomber/bomber_smoke.h"
#include "bomber/bomber_spark.h"
#include "bomber/bomber_util.h"
#include "sys/anime.h"
#include "sys/obj_alloc.h"
#include "sys/okutani.h"
#include "sys/sd_location.h"
#include "sys/sd_main.h"
#include "sys/solid_atari.h"
#include "sys/trig.h"
#include "sys/tsk.h"
#include "sys/wave_uty.h"
#include "waves/enums.h"
#include "gfx/bomber_enemy/bomber_enemy.h"

// clang-format off

// <<<<< data >>>>>
TaskFunc g_bomber_tatuguruma_states[] = {
    bomber_tatuguruma_wait,
    bomber_tatuguruma_coast,
    bomber_tatuguruma_recharge,
    bomber_tatuguruma_brake,
    bomber_tatuguruma_charge,
};

TaskFunc g_bomber_tatuguruma_shoot_steps[] = {
    bomber_tatuguruma_aim,
    bomber_tatuguruma_shoot,
};
// clang-format on

void bomber_tatuguruma_init(Task *task, ObjSolid *obj)
{
    ObjSolid *node = (ObjSolid *)obj_alloc_back(task, 2, 1);

    if (node == NULL) {
        bomber_enes_remove(task);
        return;
    }

    obj->AModel = (unsigned int)g_bomber_enemy_tatuguruma_anim + ANIME_KIND_ANIME;
    node->AModel = (unsigned int)g_bomber_enemy_tatuguruma_2_anim + ANIME_KIND_ANIME;
    node->SegWave[0].wave_no = WAVE_BOMBER_ENEMY;
    node->sx = 0.1f;
    node->sy = 0.1f;
    node->sz = 0.1f;

    wave_uty_set_solid_segments(node);
    node = obj;

    do {
        node->init_glist = g_bomber_dl_model;
        node->rx = 0;
        node->ry = 0x200;
        node->rz = 0;
        node->cull = 0;
        node->time = 0.0f;
        node = (ObjSolid *)node->header.next;
    } while (node != NULL);

    BOMBER_CAR_WORK(task)->speed = 0;
    BOMBER_CAR_WORK(task)->shoot_timer = 0;
    bomber_hit_set_shape(task, BOMBER_HIT_BY_PL | BOMBER_HIT_BY_ATK, 30.0f, 80.0f, 0.0f, 0.0f, 0.0f,
                         0.0f, 0.0f, 0.0f, 0.0f);
    tsk_chg_run(bomber_tatuguruma_main);
}

void bomber_tatuguruma_main(Task *task, ObjSolid *obj)
{
    int speed;
    float step;
    float frame;
    ObjSolid *body;

    if (BOMBER_WORK(task)->hit.flags < 0) {
        BOMBER_WORK(task)->state = 0;
        BOMBER_WORK(task)->step = 0;
        tsk_chg_run(bomber_tatuguruma_defeat);
        return;
    }

    g_bomber_tatuguruma_states[BOMBER_WORK(task)->state](task, obj);

    if (bomber_util_is_out(task)) {
        bomber_enes_remove(task);
        return;
    }

    BOMBER_WORK(task)->y = bomber_util_get_ground_y(BOMBER_WORK(task)->z, 0.0f);
    g_bomber_tatuguruma_shoot_steps[BOMBER_WORK(task)->step](task, obj);

    speed = BOMBER_CAR_WORK(task)->speed;
    if (speed != 0) {
        body = (ObjSolid *)obj->header.next;
        step = -((float)speed * (34.0 / 136.0 / 1000.0));
        frame = body->time + step;
        if (frame < 0.0f) {
            frame = 34.0f + frame;
        } else {
            while (frame >= 34.0f) {
                frame -= 34.0f;
            }
        }

        body->time = frame;
    }

    bomber_util_place_models(task);
    bomber_util_set_depth_pri(BOMBER_WORK(task)->z, task);
}

void bomber_tatuguruma_wait(Task *task, ObjSolid *obj)
{
    if (bomber_util_get_pl_dist(task, 0) < 2000.0f) {
        bomber_tatuguruma_start(task, 0);
    }
}

void bomber_tatuguruma_coast(Task *task, ObjSolid *obj)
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
                bomber_tatuguruma_stop(task, 1);
            }
        }
    } else {
        bomber_tatuguruma_stop(task, 0);
    }
}

void bomber_tatuguruma_recharge(Task *task, ObjSolid *obj)
{
    int speed = BOMBER_CAR_WORK(task)->speed;

    BOMBER_WORK(task)->z += speed / 1000.0f;

    if (bomber_util_get_pl_dist(task, 0) < 750.0) {
        bomber_tatuguruma_stop(task, 0);
        return;
    }

    speed += BOMBER_CAR_WORK(task)->accel;

    if (ABS(speed) >= 8000.0) {
        BOMBER_WORK(task)->state = 1;
    }

    BOMBER_CAR_WORK(task)->speed = speed;
}

void bomber_tatuguruma_brake(Task *task, ObjSolid *obj)
{
    int speed = BOMBER_CAR_WORK(task)->speed;

    BOMBER_WORK(task)->z += speed / 1000.0f;
    speed += BOMBER_CAR_WORK(task)->accel;

    if (speed == 0) {
        BOMBER_WORK(task)->state = 0;
    }

    BOMBER_CAR_WORK(task)->speed = speed;
}

void bomber_tatuguruma_charge(Task *task, ObjSolid *obj)
{
    int speed = BOMBER_CAR_WORK(task)->speed;

    BOMBER_WORK(task)->z += speed / 1000.0f;
    speed += BOMBER_CAR_WORK(task)->accel;

    if (ABS(speed) >= 8000.0) {
        BOMBER_WORK(task)->state = 1;
    }

    BOMBER_CAR_WORK(task)->speed = speed;
}

void bomber_tatuguruma_aim(Task *task, ObjSolid *obj)
{
    short wait = BOMBER_CAR_WORK(task)->shoot_timer;

    if (wait != 0) {
        wait--;
        BOMBER_CAR_WORK(task)->shoot_timer = wait;

        if (wait != 0) {
            return;
        }
    }

    if (bomber_util_get_pl_dist(task, 0) < 1000.0) {
        BOMBER_WORK(task)->step = 1;
        obj->time += 0.5;
    }
}

void bomber_tatuguruma_shoot(Task *task, ObjSolid *obj)
{
    unsigned char before;
    float frame;
    int random;
    float start[3];
    float vel[3];
    unsigned short angle;

    frame = obj->time;
    before = frame < 5.0f;
    frame += 0.5;

    if (frame >= 9.0f) {
        BOMBER_WORK(task)->step = 0;
        random = okutani_rand(40);
        BOMBER_CAR_WORK(task)->shoot_timer = ((random + 2) & ~3) + 30;
        obj->time = 0.0f;

        return;
    }

    obj->time = frame;
    before &= frame >= 5.0f;

    if (before) {
        start[0] = 0;
        start[0] *= obj->sx * 10.0;
        start[1] = 60.0f;
        start[1] *= obj->sy * 10.0;
        start[2] = 30.0f;
        start[2] *= obj->sz * 10.0;
        solid_atari_rotate(obj->rx, obj->ry, obj->rz, &start[0], &start[1], &start[2]);

        start[0] += BOMBER_WORK(task)->x;
        start[1] += BOMBER_WORK(task)->y;
        start[2] += BOMBER_WORK(task)->z;

        angle = (trig_atan2(1000.0f, 200.0f) - 0x100) & 0x3FF;
        vel[0] = 0.0f;
        vel[1] = -(__sinf(angle * M_PI / 512) * 20.0f);
        vel[2] = __cosf(angle * M_PI / 512) * 20.0f;
        solid_atari_rotate(obj->rx, obj->ry, obj->rz, &vel[0], &vel[1], &vel[2]);
        bomber_ball_create(task, 0, 20.0f, start[0], start[1], start[2], vel[0], vel[1], vel[2]);
        bomber_smoke_create(task, 0, 120.0f, 1, 0xFF, 0xFF, 0xFF, 0xC0, start[0], start[1],
                            start[2], 0.0f, 0.0f, 0.0f);

        if (!(BOMBER_WORK(task)->game->se_flags & BOMBER_SE_TATUGURUMA)) {
            sd_location_play_solid_yaw_range(0x22E, &BOMBER_WORK(task)->game->camera, obj, 320.0f);
            BOMBER_WORK(task)->game->se_flags |= BOMBER_SE_TATUGURUMA;
        }
    }
}

void bomber_tatuguruma_start(Task *task, unsigned char away)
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

void bomber_tatuguruma_stop(Task *task, unsigned char flag)
{
    int dir;

    BOMBER_WORK(task)->state = (flag != 0) + 3;
    dir = (BOMBER_CAR_WORK(task)->speed < 0) * 2 - 1;
    BOMBER_CAR_WORK(task)->accel = dir * 1000.0;
}

void bomber_tatuguruma_defeat(Task *task, ObjSolid *obj)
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
    bomber_util_create_burst(task, NULL, 40.0f, 4, 0, 0x57, 0x2B, 0x80, p->x + BOMBER_WORK(task)->x,
                             p->y + BOMBER_WORK(task)->y, p->z + BOMBER_WORK(task)->z, 32.0f, 0, 0,
                             0xC0, 0x300);
    bomber_spark_create(task, 0, 120.0f, 1, 0xC0, p->x + BOMBER_WORK(task)->x,
                        p->y + BOMBER_WORK(task)->y, p->z + BOMBER_WORK(task)->z, 0.0f, 0.0f, 0.0f);
    BOMBER_PLAY_BURST(task);
    bomber_gauge_add_ryo(task, 5);
    bomber_enes_remove(task);
}
