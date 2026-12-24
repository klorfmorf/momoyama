/*
 * Author: Takayuki Inoue
 */

#include "bomber/bomber_bamboo_samurai.h"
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
#include "sys/math.h"
#include "sys/sd_location.h"
#include "sys/sd_main.h"
#include "sys/solid_atari.h"
#include "sys/tsk.h"
#include "data/gfx/bomber_enemy/bomber_enemy.h"

int trig_atan2(float y, float x);

// clang-format off

// <<<<< data >>>>>
static unsigned int images[] = { (unsigned int)g_bomber_enemy_tex_1, (unsigned int)g_bomber_enemy_tex_2 };

static TaskFunc states[] = {
    bomber_bamboo_samurai_wait, bomber_bamboo_samurai_fly_in, bomber_bamboo_samurai_swerve, bomber_bamboo_samurai_shoot, bomber_bamboo_samurai_leave,
};

static TaskFunc shoot_steps[] = { bomber_bamboo_samurai_aim, bomber_bamboo_samurai_fire, bomber_bamboo_samurai_fire_end };
// clang-format on

void bomber_bamboo_samurai_init(Task *task, ObjSolid *obj)
{
    obj->AModel = 0;
    obj->init_glist = g_bomber_dl_model;
    obj->rx = 0x100;
    obj->ry = 0;
    obj->rz = 0;
    obj->time = 0.0f;

    bomber_util_seg_anim_start(obj, images, 0, 2, 2, NULL, obj->SegWave[0].file_id, 8);
    BOMBER_WORK(task)->x = 400.0f;
    tsk_chg(bomber_bamboo_samurai_main);
}

void bomber_bamboo_samurai_main(Task *task, ObjSolid *obj)
{
    if (BOMBER_WORK(task)->state != 0 && BOMBER_WORK(task)->hit.flags < 0) {
        BOMBER_WORK(task)->state = 0;
        BOMBER_WORK(task)->step = 0;
        tsk_chg_run(bomber_bamboo_samurai_defeat);
        return;
    }

    states[BOMBER_WORK(task)->state](task, obj);

    if (BOMBER_WORK(task)->state != 0) {
        if (bomber_util_is_out(task)) {
            bomber_enes_remove(task);
            return;
        }

        bomber_util_seg_anim_step(obj, images, 0, NULL, 8);
        bomber_util_place_models(task);
        bomber_util_set_depth_pri(BOMBER_WORK(task)->z, task);
    }
}

void bomber_bamboo_samurai_wait(Task *task, ObjSolid *obj)
{
    if (bomber_util_get_dist_to_front(task) > 3500.0f) {
        BOMBER_WORK(task)->state = 1;
        obj->AModel = (unsigned int)g_bomber_enemy_bamboo_samurai_anim + ANIME_KIND_ANIME;
        BOMBER_BAMBOO_SAMURAI_WORK(task)->speed_z = 0xD160;
        bomber_hit_set_shape(task, BOMBER_HIT_BY_PL | BOMBER_HIT_BY_ATK, 40.0f, -50.0f, 0.0f, 0.0f,
                             0.0f, -10.0f, 0.0f, 0.0f, 0.0f);
    }
}

void bomber_bamboo_samurai_fly_in(Task *task, ObjSolid *obj)
{
    unsigned char lane;
    float time;
    float distance;
    int accel;

    BOMBER_WORK(task)->z += 53.6;

    if (bomber_util_get_dist_to_front(task) <= 3207.6) {
        BOMBER_WORK(task)->state = 2;
        BOMBER_BAMBOO_SAMURAI_WORK(task)->speed_z = 0xD160;

        if (BOMBER_WORK(task)->sub_step != 0) {
            lane = BOMBER_WORK(task)->sub_step - 1;
        } else {
            lane = bomber_util_get_pl_lane(task);
        }

        time = 8.0f;
        BOMBER_BAMBOO_SAMURAI_WORK(task)->timer = time;
        distance = 400.0f - (lane * 100 + 100);
        accel = distance * 1000.0f / (time * time);
        BOMBER_BAMBOO_SAMURAI_WORK(task)->speed_x = BOMBER_BAMBOO_SAMURAI_WORK(task)->accel_x =
            -accel;
        BOMBER_BAMBOO_SAMURAI_WORK(task)->drift =
            ((accel + accel * time) * time / 2 / 1000.0f * 2 - distance) / 16 * 1000.0f;
    }
}

void bomber_bamboo_samurai_swerve(Task *task, ObjSolid *obj)
{
    short timer = BOMBER_BAMBOO_SAMURAI_WORK(task)->timer;
    short angle;
    int step;
    int drift;
    unsigned short heading;
    unsigned short swing;
    int depth;
    float new_x;
    Vec3f dir;
    float y;
    float x;
    float z;
    unsigned short bank;

    if (timer == 0) {
        BOMBER_BAMBOO_SAMURAI_WORK(task)->accel_x = -BOMBER_BAMBOO_SAMURAI_WORK(task)->accel_x;
    }

    step = BOMBER_BAMBOO_SAMURAI_WORK(task)->speed_x;
    drift = BOMBER_BAMBOO_SAMURAI_WORK(task)->drift;
    timer--;
    swing = (timer << 9) + 0x1000;
    BOMBER_BAMBOO_SAMURAI_WORK(task)->timer = timer;
    new_x = BOMBER_WORK(task)->x + step / 1000.0f;
    BOMBER_WORK(task)->x = drift / 1000.0f + new_x;

    if (timer != 0) {
        step += BOMBER_BAMBOO_SAMURAI_WORK(task)->accel_x;
        BOMBER_BAMBOO_SAMURAI_WORK(task)->speed_x = step;
    }

    depth = BOMBER_BAMBOO_SAMURAI_WORK(task)->speed_z;
    BOMBER_WORK(task)->z += depth / 1000.0f;
    depth -= 1600.0;

    if (depth <= 28000.0) {
        BOMBER_WORK(task)->state = 3;
        BOMBER_WORK(task)->step = 0;
        obj->rx = 0x100;
        obj->ry = 0x200;
        obj->rz = 0;

        return;
    }

    BOMBER_BAMBOO_SAMURAI_WORK(task)->speed_z = depth;
    dir.x = 0.0f;
    dir.y = 0.0f;
    dir.z = 1.0f;

    angle = (swing / 16 + 0x200) & 0x3FF;
    solid_atari_rotate(0, angle, 0, &dir.x, &dir.y, &dir.z);
    math_normalize(&dir);
    bomber_util_place_models(task);
    y = (BOMBER_WORK(task)->y - 15000.0f) * 0.1;
    x = BOMBER_WORK(task)->x * 0.1;
    z = BOMBER_WORK(task)->z * 0.1;
    heading = math_angle_to_point(obj, &dir, x, y, z);
    bank = trig_atan2(step, 15000.0f);
    math_tilt_rotation(&obj->rx, &dir, 0, (heading - bank) & 0x3FF, 0);
}

void bomber_bamboo_samurai_shoot(Task *task, ObjSolid *obj)
{
    shoot_steps[BOMBER_WORK(task)->step](task, obj);
    BOMBER_WORK(task)->z += 28.0;
}

void bomber_bamboo_samurai_aim(Task *task, ObjSolid *obj)
{
    BOMBER_WORK(task)->step = 1;
    BOMBER_BAMBOO_SAMURAI_WORK(task)->timer = 8;
}

void bomber_bamboo_samurai_fire(Task *task, ObjSolid *obj)
{
    short timer;
    Vec3f pos;
    Vec3f dir;

    timer = BOMBER_BAMBOO_SAMURAI_WORK(task)->timer - 1;
    BOMBER_BAMBOO_SAMURAI_WORK(task)->timer = timer;

    if (timer == 0) {
        BOMBER_WORK(task)->step = 2;
        pos.x = obj->sx * 10.0 * -20.0;
        pos.y = obj->sy * 10.0 * 50.0;
        pos.z = obj->sz * 10.0 * 12.0;
        solid_atari_rotate(obj->rx, obj->ry, obj->rz, &pos.x, &pos.y, &pos.z);

        pos.x += BOMBER_WORK(task)->x;
        pos.y += BOMBER_WORK(task)->y;
        pos.z += BOMBER_WORK(task)->z;

        dir.x = 0.0f;
        dir.y = 20.0f;
        dir.z = 0.0f;
        solid_atari_rotate(obj->rx, obj->ry, obj->rz, &dir.x, &dir.y, &dir.z);
        bomber_ball_create(task, 2, 25.0f, pos.x, pos.y, pos.z, dir.x, dir.y, dir.z);
        bomber_smoke_create(task, 0, 150.0f, 1, 0xFF, 0xFF, 0xFF, 0xC0, pos.x, pos.y, pos.z, 0.0f,
                            0.0f, 0.0f);

        if (!(BOMBER_WORK(task)->game->se_flags & BOMBER_SE_TATUGURUMA)) {
            sd_location_play_solid_yaw_range(0x22E, &BOMBER_WORK(task)->game->camera, obj, 320.0f);
            BOMBER_WORK(task)->game->se_flags |= BOMBER_SE_TATUGURUMA;
        }

        BOMBER_BAMBOO_SAMURAI_WORK(task)->speed_z = 0x960;
        BOMBER_BAMBOO_SAMURAI_WORK(task)->drift = 0x9150;
    }
}

void bomber_bamboo_samurai_fire_end(Task *task, ObjSolid *obj)
{
    float frame;
    float time;
    float distance;

    BOMBER_WORK(task)->z += BOMBER_BAMBOO_SAMURAI_WORK(task)->drift / 1000;
    BOMBER_BAMBOO_SAMURAI_WORK(task)->drift -= BOMBER_BAMBOO_SAMURAI_WORK(task)->speed_z;
    BOMBER_BAMBOO_SAMURAI_WORK(task)->speed_z -= 80.0;

    frame = obj->time + 1.0;
    if (frame >= 29.0f) {
        time = 8.0f;
        distance = 300.0f;
        frame = 0.0f;
        BOMBER_WORK(task)->state = 4;
        BOMBER_BAMBOO_SAMURAI_WORK(task)->accel_x = -(int)(distance * 1000.0f / (time * time));
    }

    obj->time = frame;
}

void bomber_bamboo_samurai_leave(Task *task, ObjSolid *obj)
{
    int step = BOMBER_BAMBOO_SAMURAI_WORK(task)->speed_x;

    BOMBER_WORK(task)->z += 28.0;
    BOMBER_WORK(task)->x += step / 1000.0f;
    step += BOMBER_BAMBOO_SAMURAI_WORK(task)->accel_x;
    BOMBER_BAMBOO_SAMURAI_WORK(task)->speed_x = step;
    obj->rz = trig_atan2(-step, 15000.0f);
}

void bomber_bamboo_samurai_defeat(Task *task, ObjSolid *obj)
{
    Vec3f pos;
    Vec3f *p = &pos;
    unsigned short rot_x;
    unsigned short rot_y;
    unsigned short rot_z;

    p->x = obj->sx * 10.0 * 0;
    p->y = obj->sy * 10.0 * 0;
    p->z = obj->sz * 10.0 * -10.0;

    rot_x = obj->rx;
    rot_y = obj->ry;
    rot_z = obj->rz;
    solid_atari_rotate(rot_x, rot_y, rot_z, &p->x, &p->y, &p->z);
    bomber_util_create_burst(task, NULL, 40.0f, 4, 0x21, 0x4A, 0x10, 0x80,
                             p->x + BOMBER_WORK(task)->x, p->y + BOMBER_WORK(task)->y,
                             p->z + BOMBER_WORK(task)->z, 32.0f, 0, 0, 0xC0, 0x300);
    bomber_spark_create(task, 0, 150.0f, 1, 0xC0, p->x + BOMBER_WORK(task)->x,
                        p->y + BOMBER_WORK(task)->y, p->z + BOMBER_WORK(task)->z, 0.0f, 0.0f, 0.0f);
    BOMBER_PLAY_BURST(task);
    bomber_gauge_add_ryo(task, 5);
    bomber_enes_remove(task);
}
