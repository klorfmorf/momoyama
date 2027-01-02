/*
 * Author: Takayuki Inoue
 */

#include "bomber/bomber_yakkodako.h"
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
#include "gfx/bomber_enemy/bomber_enemy.h"

// clang-format off

// <<<<< data >>>>>
TaskFunc g_bomber_yakkodako_states[] = {
    bomber_yakkodako_dash,
    bomber_yakkodako_drift,
};
// clang-format on

void bomber_yakkodako_init(Task *task, ObjSolid *obj)
{
    obj->AModel = (unsigned int)g_bomber_enemy_yakkodako_anim + ANIME_KIND_ANIME;
    obj->init_glist = g_bomber_dl_model;
    obj->rx = 0;
    obj->ry = 0x200;
    obj->rz = 0;
    obj->time = 0.0f;

    bomber_yakkodako_to_dash(task);
    BOMBER_WORK(task)->y -= 60.0f;
    bomber_hit_set_shape(task, BOMBER_HIT_BY_PL | BOMBER_HIT_BY_ATK, 35.0f, -50.0f, 0.0f, 0.0f,
                         -10.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    tsk_chg_run(bomber_yakkodako_main);
}

void bomber_yakkodako_main(Task *task, ObjSolid *obj)
{
    float step;
    float frame;

    if (BOMBER_WORK(task)->hit.flags < 0) {
        BOMBER_WORK(task)->state = 0;
        BOMBER_WORK(task)->step = 0;
        tsk_chg_run(bomber_yakkodako_defeat);
        return;
    }

    g_bomber_yakkodako_states[BOMBER_WORK(task)->state](task, obj);

    if (bomber_util_is_out(task)) {
        bomber_enes_remove(task);
        return;
    }

    step = -(BOMBER_YAKKODAKO_WORK(task)->speed_z / 2000.0);
    step *= 0.1;
    frame = obj->time + (1.0 + step);
    while (frame >= 11.0f) {
        frame -= 11.0f;
    }

    obj->time = frame;
    bomber_util_place_models(task);
    bomber_util_set_depth_pri(BOMBER_WORK(task)->z, task);
}

void bomber_yakkodako_dash(Task *task, ObjSolid *obj)
{
    int speed = BOMBER_YAKKODAKO_WORK(task)->speed_z;

    BOMBER_WORK(task)->y += 6.0f;
    BOMBER_WORK(task)->z += speed / 1000.0f;
    speed += 2000.0;

    if (speed == 0) {
        bomber_yakkodako_to_drift(task);
    }

    BOMBER_YAKKODAKO_WORK(task)->speed_z = speed;
    okutani_align_solid(obj, 0.0f, 9.0f, speed / 1000.0f, 0x200);
}

void bomber_yakkodako_drift(Task *task, ObjSolid *obj)
{
    short timer;
    int offset;

    BOMBER_WORK(task)->y += -2.0f;
    timer = BOMBER_YAKKODAKO_WORK(task)->timer - 1;
    BOMBER_YAKKODAKO_WORK(task)->timer = timer;

    if (timer == 0) {
        bomber_yakkodako_to_dash(task);
    }

    if (timer < 20) {
        offset = (20 - timer) * -1000.0;
        okutani_align_solid(obj, 0.0f, 9.0f, offset / 1000.0f, 0x200);
    }
}

void bomber_yakkodako_to_dash(Task *task)
{
    BOMBER_WORK(task)->state = 0;
    BOMBER_YAKKODAKO_WORK(task)->speed_z = -20000;
}

void bomber_yakkodako_to_drift(Task *task)
{
    BOMBER_WORK(task)->state = 1;
    BOMBER_YAKKODAKO_WORK(task)->timer = 30;
}

void bomber_yakkodako_defeat(Task *task, ObjSolid *obj)
{
    Vec3f pos;
    Vec3f *p = &pos;
    unsigned short rot_x;
    unsigned short rot_y;
    unsigned short rot_z;

    p->x = obj->sx * 10.0 * 0;
    p->y = obj->sy * 10.0 * -10.0;
    p->z = obj->sz * 10.0 * 0;

    rot_x = obj->rx;
    rot_y = obj->ry;
    rot_z = obj->rz;
    solid_atari_rotate(rot_x, rot_y, rot_z, &p->x, &p->y, &p->z);
    bomber_util_create_burst(task, NULL, 40.0f, 4, 0xFF, 0xFF, 0xFF, 0x80,
                             p->x + BOMBER_WORK(task)->x, p->y + BOMBER_WORK(task)->y,
                             p->z + BOMBER_WORK(task)->z, 32.0f, 0, 0, 0xC0, 0x300);
    bomber_spark_create(task, 0, 150.0f, 1, 0xC0, p->x + BOMBER_WORK(task)->x,
                        p->y + BOMBER_WORK(task)->y, p->z + BOMBER_WORK(task)->z, 0.0f, 0.0f, 0.0f);
    BOMBER_PLAY_BURST(task);
    bomber_gauge_add_ryo(task, 5);
    bomber_enes_remove(task);
}
