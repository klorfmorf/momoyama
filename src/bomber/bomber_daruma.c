/*
 * Author: Takayuki Inoue
 */

#include "bomber/bomber_daruma.h"
#include "math_types.h"
#include "bomber/bomber.h"
#include "bomber/bomber_dl.h"
#include "bomber/bomber_enes.h"
#include "bomber/bomber_gauge.h"
#include "bomber/bomber_hit.h"
#include "bomber/bomber_spark.h"
#include "bomber/bomber_util.h"
#include "sys/anime.h"
#include "sys/okutani.h"
#include "sys/sd_main.h"
#include "sys/solid_atari.h"
#include "sys/tsk.h"
#include "gfx/bomber_enemy2/bomber_enemy2.h"

// clang-format off

// <<<<< data >>>>>
TaskFunc g_bomber_daruma_states[] = {
    bomber_daruma_fall,
    bomber_daruma_level,
    bomber_daruma_fly,
};
// clang-format on

void bomber_daruma_init(Task *task, ObjSolid *obj)
{
    obj->AModel = ANIME_MODEL(g_bomber_enemy2_daruma_dl);
    obj->init_glist = g_bomber_dl_model;
    BOMBER_DARUMA_WORK(task)->speed_y = -24000;
    BOMBER_DARUMA_WORK(task)->speed_z = 0;
    BOMBER_DARUMA_WORK(task)->roll = 0;
    BOMBER_DARUMA_WORK(task)->goal_y = BOMBER_WORK(task)->y;
    BOMBER_WORK(task)->y += 1548.0;

    bomber_hit_set_shape(task, BOMBER_HIT_BY_PL | BOMBER_HIT_BY_ATK, 35.0f, -50.0f, 0.0f, 0.0f,
                         10.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    tsk_chg_run(bomber_daruma_main);
}

void bomber_daruma_main(Task *task, ObjSolid *obj)
{
    int angle;

    if (BOMBER_WORK(task)->hit.flags < 0) {
        BOMBER_WORK(task)->state = 0;
        BOMBER_WORK(task)->step = 0;
        tsk_chg_run(bomber_daruma_defeat);
        return;
    }

    angle = BOMBER_DARUMA_WORK(task)->roll;
    okutani_align_solid(obj, 0.0f, BOMBER_DARUMA_WORK(task)->speed_y,
                        BOMBER_DARUMA_WORK(task)->speed_z, angle);
    angle += 0x30;
    BOMBER_DARUMA_WORK(task)->roll = angle & 0x3FF;
    g_bomber_daruma_states[BOMBER_WORK(task)->state](task, obj);

    if (bomber_util_is_out(task)) {
        bomber_enes_remove(task);
        return;
    }

    bomber_util_place_models(task);
    bomber_util_set_depth_pri(BOMBER_WORK(task)->z, task);
}

void bomber_daruma_fall(Task *task, ObjSolid *obj)
{
    int speed = BOMBER_DARUMA_WORK(task)->speed_y;
    float y = BOMBER_WORK(task)->y + speed / 1000.0f;

    BOMBER_WORK(task)->y = y;
    y -= 348.0;

    if (y <= BOMBER_DARUMA_WORK(task)->goal_y) {
        BOMBER_WORK(task)->state = 1;
        BOMBER_DARUMA_WORK(task)->speed_y += 800.0;
        BOMBER_DARUMA_WORK(task)->speed_z = -800;
    }
}

void bomber_daruma_level(Task *task, ObjSolid *obj)
{
    int speed = BOMBER_DARUMA_WORK(task)->speed_z;

    BOMBER_WORK(task)->z += speed / 1000.0f;
    BOMBER_DARUMA_WORK(task)->speed_z = speed - 800.0;
    speed = BOMBER_DARUMA_WORK(task)->speed_y;
    BOMBER_WORK(task)->y += speed / 1000.0f;
    speed += 800.0;

    if (speed == 0) {
        BOMBER_WORK(task)->state = 2;
    }

    BOMBER_DARUMA_WORK(task)->speed_y = speed;
}

void bomber_daruma_fly(Task *task, ObjSolid *obj)
{
    int speed_z = BOMBER_DARUMA_WORK(task)->speed_z;

    BOMBER_WORK(task)->z += speed_z / 1000.0f;
}

void bomber_daruma_defeat(Task *task, ObjSolid *obj)
{
    Vec3f pos;
    Vec3f *p = &pos;
    unsigned short rot_x;
    unsigned short rot_y;
    unsigned short rot_z;

    p->x = obj->sx * 10.0 * 0;
    p->y = obj->sy * 10.0 * 10.0;
    p->z = obj->sz * 10.0 * 0;

    rot_x = obj->rx;
    rot_y = obj->ry;
    rot_z = obj->rz;
    solid_atari_rotate(rot_x, rot_y, rot_z, &p->x, &p->y, &p->z);
    bomber_util_create_burst(task, NULL, 40.0f, 4, 0xCF, 0x17, 0, 0x80, p->x + BOMBER_WORK(task)->x,
                             p->y + BOMBER_WORK(task)->y, p->z + BOMBER_WORK(task)->z, 32.0f, 0, 0,
                             0xC0, 0x300);
    bomber_spark_create(task, 0, 150.0f, 1, 0xC0, p->x + BOMBER_WORK(task)->x,
                        p->y + BOMBER_WORK(task)->y, p->z + BOMBER_WORK(task)->z, 0.0f, 0.0f, 0.0f);
    BOMBER_PLAY_BURST(task);
    bomber_gauge_add_ryo(task, 5);
    bomber_enes_remove(task);
}
