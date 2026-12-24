/*
 * Author: Takayuki Inoue
 */

#include "bomber/bomber_long_stilt_house.h"
#include "bomber/bomber.h"
#include "bomber/bomber_dl.h"
#include "bomber/bomber_gauge.h"
#include "bomber/bomber_hit.h"
#include "bomber/bomber_props.h"
#include "bomber/bomber_spark.h"
#include "bomber/bomber_util.h"
#include "sys/anime.h"
#include "sys/okutani.h"
#include "sys/sd_main.h"
#include "sys/solid_atari.h"
#include "sys/trig.h"
#include "sys/tsk.h"
#include "data/gfx/bomber_prop2/bomber_prop2.h"

void bomber_long_stilt_house_init(Task *task, ObjSolid *obj)
{
    BomberGame *game;
    float y;

    obj->AModel = ANIME_MODEL(g_bomber_prop2_long_stilt_house_dl);
    obj->init_glist = g_bomber_dl_model;
    obj->cull = 0;

    if (BOMBER_WORK(task)->sub_step) {
        obj->rx = 0;
        obj->ry = 0x100;
        obj->rz = 0;
        bomber_hit_set_shape(
            task, BOMBER_HIT_BY_PL | BOMBER_HIT_BY_ATK | BOMBER_HIT_DEPTH | BOMBER_HIT_AXIS_X,
            90.0f, 50.0f, 25.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    } else {
        obj->rx = 0;
        obj->ry = 0x200;
        obj->rz = 0;
        bomber_hit_set_shape(
            task, BOMBER_HIT_BY_PL | BOMBER_HIT_BY_ATK | BOMBER_HIT_DEPTH | BOMBER_HIT_AXIS_Z,
            25.0f, 50.0f, 90.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    }

    game = BOMBER_WORK(task)->game;
    y = game->water_y + 20.0f;
    BOMBER_WORK(task)->y = y;
    tsk_chg_run(bomber_long_stilt_house_main);
}

void bomber_long_stilt_house_main(Task *task, ObjSolid *obj)
{
    if (BOMBER_WORK(task)->hit.flags < 0) {
        BOMBER_WORK(task)->state = 0;
        BOMBER_WORK(task)->step = 0;
        tsk_chg_run(bomber_long_stilt_house_defeat);
    } else if (bomber_util_is_out(task)) {
        bomber_props_remove(task);
    } else {
        bomber_util_place_models(task);
        bomber_util_set_depth_pri(BOMBER_WORK(task)->z, task);
    }
}

void bomber_long_stilt_house_defeat(Task *task, ObjSolid *obj)
{
    Task *burst;
    float pos[3];
    float side[3];
    float up[3];
    float step[3];
    float size;
    float a;
    float b;
    float c;
    BomberGame *game;
    unsigned short yaw;
    unsigned char i;
    float scale[3];
    unsigned short rot[3];
    float dir[3];

    scale[0] = obj->sx * 10.0;
    scale[1] = obj->sy * 10.0;
    scale[2] = obj->sz * 10.0;

    rot[0] = obj->rx;
    rot[1] = obj->ry;
    rot[2] = obj->rz;

    pos[0] = scale[0] * 0;
    pos[1] = scale[1] * 25.0f;
    pos[2] = scale[2] * -45.0f;
    solid_atari_rotate(rot[0], rot[1], rot[2], &pos[0], &pos[1], &pos[2]);

    pos[0] += BOMBER_WORK(task)->x;
    pos[1] += BOMBER_WORK(task)->y;
    pos[2] += BOMBER_WORK(task)->z;

    step[0] = 0;
    step[1] = 0;
    step[2] = 90.0f;
    solid_atari_rotate(rot[0], rot[1], rot[2], &step[0], &step[1], &step[2]);

    dir[0] = 0;
    dir[1] = 0;
    dir[2] = 1.0f;
    solid_atari_rotate(rot[0], rot[1], rot[2], &dir[0], &dir[1], &dir[2]);
    yaw = trig_atan2(dir[0], dir[2]) + 0xC0;
    i = 2;
    burst = NULL;

    do {
        burst = bomber_util_create_burst(task, burst, 40.0f, 4, 0x63, 0x43, 0x14, 0x80, pos[0],
                                         pos[1], pos[2], 32.0f, 0x280, yaw, 0xC0, 0x300);
        pos[0] += step[0];
        pos[1] += step[1];
        pos[2] += step[2];
        yaw += 0x200;
        i--;
    } while (i != 0);

    pos[0] = scale[0] * -25.0f;
    pos[1] = scale[1] * 0;
    pos[2] = scale[2] * -90.0f;
    solid_atari_rotate(rot[0], rot[1], rot[2], &pos[0], &pos[1], &pos[2]);

    pos[0] += BOMBER_WORK(task)->x;
    pos[1] += BOMBER_WORK(task)->y;
    pos[2] += BOMBER_WORK(task)->z;

    side[0] = 50.0f;
    side[1] = 0;
    side[2] = 0;
    solid_atari_rotate(rot[0], rot[1], rot[2], &side[0], &side[1], &side[2]);

    up[0] = 0;
    up[1] = 50.0f;
    up[2] = 0;
    solid_atari_rotate(rot[0], rot[1], rot[2], &up[0], &up[1], &up[2]);

    step[0] = 0;
    step[1] = 0;
    step[2] = 60.0f;
    solid_atari_rotate(rot[0], rot[1], rot[2], &step[0], &step[1], &step[2]);
    i = 3;
    burst = bomber_spark_attach(task, NULL, 0);

    do {
        BOMBER_RAND_SPREAD(a);
        BOMBER_RAND_SPREAD(b);
        BOMBER_RAND_SPREAD(c);

        size = 100.0f;
        size += ((okutani_rand(20) + 1) & ~1) - 10;
        size = size / 100.0 * 90.0;
        bomber_spark_add(burst, size, 1, 0xC0, pos[0] + side[0] * a + up[0] * b + step[0] * c,
                         pos[1] + side[1] * a + up[1] * b + step[1] * c,
                         pos[2] + side[2] * a + up[2] * b + step[2] * c, 0, 0, 0);
        pos[0] += step[0];
        pos[1] += step[1];
        pos[2] += step[2];
        i--;
    } while (i != 0);

    BOMBER_PLAY_BIG_BURST(task, game);
    bomber_gauge_add_oil(task, 4);
    bomber_props_remove(task);
}
