/*
 * Author: Takayuki Inoue
 */

#include "bomber/bomber_kabuki_head.h"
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
#include "data/gfx/bomber_enemy3/bomber_enemy3.h"

void bomber_kabuki_head_init(Task *task, ObjSolid *obj)
{
    obj->AModel = ANIME_MODEL(g_bomber_enemy3_kabuki_head_dl);
    obj->init_glist = g_bomber_dl_model;
    obj->rx = 0;
    obj->ry = 0x200;
    obj->rz = 0;

    BOMBER_KABUKI_HEAD_WORK(task)->speed_x = -4000;
    BOMBER_KABUKI_HEAD_WORK(task)->accel_x = 400;
    BOMBER_KABUKI_HEAD_WORK(task)->speed_y = 0;
    BOMBER_KABUKI_HEAD_WORK(task)->accel_y = -400;

    bomber_hit_set_shape(task, BOMBER_HIT_BY_PL | BOMBER_HIT_BY_ATK, 35.0f, -35.0f, 0.0f, 0.0f,
                         10.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    tsk_chg_run(bomber_kabuki_head_main);
}

void bomber_kabuki_head_main(Task *task, ObjSolid *obj)
{
    int speed_x;
    int speed_y;
    int accel_x;
    int accel_y;

    if (BOMBER_WORK(task)->hit.flags < 0) {
        BOMBER_WORK(task)->state = 0;
        BOMBER_WORK(task)->step = 0;
        tsk_chg_run(bomber_kabuki_head_defeat);
        return;
    }

    BOMBER_WORK(task)->z += -4.0;

    if (bomber_util_is_out(task)) {
        bomber_enes_remove(task);
        return;
    }

    speed_x = BOMBER_KABUKI_HEAD_WORK(task)->speed_x;
    speed_y = BOMBER_KABUKI_HEAD_WORK(task)->speed_y;
    BOMBER_WORK(task)->x += speed_x / 1000.0f;
    BOMBER_WORK(task)->y += speed_y / 1000.0f;
    accel_x = BOMBER_KABUKI_HEAD_WORK(task)->accel_x;
    accel_y = BOMBER_KABUKI_HEAD_WORK(task)->accel_y;

    if (speed_x & speed_y) {
        speed_x += accel_x;
        speed_y += accel_y;
    } else if ((((speed_x ^ accel_x) & (-speed_x ^ speed_x))
                | ((speed_y ^ accel_y) & (-speed_y ^ speed_y)))
               >= 0) {
        if (speed_x != 0) {
            BOMBER_KABUKI_HEAD_WORK(task)->accel_x = -accel_x;
        } else {
            BOMBER_KABUKI_HEAD_WORK(task)->accel_y = -accel_y;
        }
    } else {
        speed_x += accel_x;
        speed_y += accel_y;
    }

    BOMBER_KABUKI_HEAD_WORK(task)->speed_x = speed_x;
    BOMBER_KABUKI_HEAD_WORK(task)->speed_y = speed_y;
    bomber_util_place_models(task);
    bomber_util_set_depth_pri(BOMBER_WORK(task)->z, task);
}

void bomber_kabuki_head_defeat(Task *task, ObjSolid *obj)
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
    bomber_util_create_burst(task, NULL, 50.0f, 4, 0xFF, 0xC6, 0x39, 0x80,
                             p->x + BOMBER_WORK(task)->x, p->y + BOMBER_WORK(task)->y,
                             p->z + BOMBER_WORK(task)->z, 32.0f, 0, 0, 0xC0, 0x300);
    bomber_spark_create(task, 0, 105.0f, 1, 0xC0, p->x + BOMBER_WORK(task)->x,
                        p->y + BOMBER_WORK(task)->y, p->z + BOMBER_WORK(task)->z, 0.0f, 0.0f, 0.0f);
    BOMBER_PLAY_BURST(task);
    bomber_gauge_add_ryo(task, 5);
    bomber_enes_remove(task);
}
