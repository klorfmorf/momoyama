/*
 * Author: Takayuki Inoue
 */

#include "bomber/bomber_bridge.h"
#include "bomber/bomber.h"
#include "bomber/bomber_bigs.h"
#include "bomber/bomber_dl.h"
#include "bomber/bomber_gauge.h"
#include "bomber/bomber_hit.h"
#include "bomber/bomber_spark.h"
#include "bomber/bomber_util.h"
#include "sys/anime.h"
#include "sys/okutani.h"
#include "sys/sd_main.h"
#include "sys/solid_atari.h"
#include "sys/trig.h"
#include "sys/tsk.h"
#include "data/gfx/bomber_big/bomber_big.h"

void bomber_bridge_init(Task *task, ObjSolid *obj)
{
    obj->AModel = ANIME_MODEL(g_bomber_big_bridge_dl);
    obj->init_glist = g_bomber_dl_model;
    obj->rx = 0;
    obj->ry = 0x200;
    obj->rz = 0;
    bomber_hit_set_shape(
        task, BOMBER_HIT_BY_PL | BOMBER_HIT_BY_ATK | BOMBER_HIT_DEPTH | BOMBER_HIT_AXIS_X, 300.0f,
        60.0f, 50.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    tsk_chg_run(bomber_bridge_main);
}

void bomber_bridge_main(Task *task, ObjSolid *obj)
{
    if (BOMBER_WORK(task)->hit.flags < 0) {
        BOMBER_WORK(task)->state = 0;
        BOMBER_WORK(task)->step = 0;
        tsk_chg_run(bomber_bridge_defeat);
    } else if (bomber_util_is_out(task)) {
        bomber_bigs_remove(task);
    } else {
        bomber_util_place_models(task);
        bomber_util_set_depth_pri(BOMBER_WORK(task)->z, task);
    }
}

void bomber_bridge_defeat(Task *task, ObjSolid *obj)
{
    Task *burst;
    float pos[3];
    float step[3];
    float up[3];
    float side[3];
    float size;
    BomberGame *game;
    float a;
    float b;
    float c;
    unsigned short yaw;
    unsigned short spin;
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

    pos[0] = scale[0] * -250.0;
    pos[1] = scale[1] * 30.0f;
    pos[2] = scale[2] * 0;
    solid_atari_rotate(rot[0], rot[1], rot[2], &pos[0], &pos[1], &pos[2]);

    pos[0] += BOMBER_WORK(task)->x;
    pos[1] += BOMBER_WORK(task)->y;
    pos[2] += BOMBER_WORK(task)->z;

    step[0] = 100.0f;
    step[1] = 0;
    step[2] = 0;
    solid_atari_rotate(rot[0], rot[1], rot[2], &step[0], &step[1], &step[2]);

    dir[0] = 0;
    dir[1] = 0;
    dir[2] = 1.0f;
    solid_atari_rotate(rot[0], rot[1], rot[2], &dir[0], &dir[1], &dir[2]);
    yaw = trig_atan2(dir[0], dir[2]) + 0xC0;
    burst = bomber_util_create_burst(task, NULL, 30.0f, 4, 0xDE, 9, 7, 0x80, pos[0], pos[1], pos[2],
                                     32.0f, 0x80, yaw, 0xC0, 0x340);

    pos[0] += step[0];
    pos[1] += step[1];
    pos[2] += step[2];

    spin = yaw + 0x80;
    yaw -= 0x60;
    i = 4;

    do {
        burst = bomber_util_create_burst(task, burst, 30.0f, 3, 0xDE, 9, 7, 0x80, pos[0], pos[1],
                                         pos[2], 32.0f, 0x60, yaw, 0xC0, 0x340);
        burst = bomber_util_create_burst(task, burst, 30.0f, 3, 0xDE, 9, 7, 0x80, pos[0], pos[1],
                                         pos[2], 32.0f, 0x60, spin, 0xC0, 0x340);
        pos[0] += step[0];
        pos[1] += step[1];
        pos[2] += step[2];

        yaw -= 0x60;
        spin += 0x60;
        i--;
    } while (i != 0);

    bomber_util_create_burst(task, burst, 30.0f, 4, 0xDE, 9, 7, 0x80, pos[0], pos[1], pos[2], 32.0f,
                             0x80, spin, 0xC0, 0x340);
    pos[0] = scale[0] * -300.0f;
    pos[1] = scale[1] * 0;
    pos[2] = scale[2] * -50.0f;
    solid_atari_rotate(rot[0], rot[1], rot[2], &pos[0], &pos[1], &pos[2]);

    pos[0] += BOMBER_WORK(task)->x;
    pos[1] += BOMBER_WORK(task)->y;
    pos[2] += BOMBER_WORK(task)->z;

    step[0] = 120.0f;
    step[1] = 0;
    step[2] = 0;
    solid_atari_rotate(rot[0], rot[1], rot[2], &step[0], &step[1], &step[2]);

    up[0] = 0;
    up[1] = 60.0f;
    up[2] = 0;
    solid_atari_rotate(rot[0], rot[1], rot[2], &up[0], &up[1], &up[2]);

    side[0] = 0;
    side[1] = 0;
    side[2] = 100.0f;
    solid_atari_rotate(rot[0], rot[1], rot[2], &side[0], &side[1], &side[2]);
    i = 5;
    burst = bomber_spark_attach(task, NULL, 0);

    do {
        BOMBER_RAND_SPREAD(a);
        BOMBER_RAND_SPREAD(b);
        BOMBER_RAND_SPREAD(c);

        size = 100.0f;
        size += ((okutani_rand(20) + 1) & ~1) - 10;
        size = size / 100.0 * 180.0;
        bomber_spark_add(burst, size, 1, 0xC0, pos[0] + step[0] * a + up[0] * b + side[0] * c,
                         pos[1] + step[1] * a + up[1] * b + side[1] * c,
                         pos[2] + step[2] * a + up[2] * b + side[2] * c, 0, 0, 0);
        pos[0] += step[0];
        pos[1] += step[1];
        pos[2] += step[2];
        i--;
    } while (i != 0);

    BOMBER_PLAY_BIG_BURST(task, game);
    bomber_gauge_add_oil(task, 6);
    bomber_bigs_remove(task);
}
