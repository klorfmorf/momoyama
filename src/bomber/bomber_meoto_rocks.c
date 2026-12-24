/*
 * Author: Takayuki Inoue
 */

#include "bomber/bomber_meoto_rocks.h"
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
#include "sys/tsk.h"
#include "data/gfx/bomber_big2/bomber_big2.h"

void bomber_meoto_rocks_init(Task *task, ObjSolid *obj)
{
    obj->AModel = ANIME_MODEL(g_bomber_big2_meoto_rocks_dl);
    obj->init_glist = g_bomber_dl_model;
    obj->rx = 0;
    obj->ry = 0x200;
    obj->rz = 0;
    bomber_hit_set_shape(task, BOMBER_HIT_BY_PL, 300.0f, 60.0f, 25.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                         0.0f);
    tsk_chg_run(bomber_meoto_rocks_main);
}

void bomber_meoto_rocks_main(Task *task, ObjSolid *obj)
{
    if (BOMBER_WORK(task)->hit.flags < 0) {
        BOMBER_WORK(task)->state = 0;
        BOMBER_WORK(task)->step = 0;
        tsk_chg_run(bomber_meoto_rocks_defeat);
    } else if (bomber_util_is_out(task)) {
        bomber_bigs_remove(task);
    } else {
        bomber_util_place_models(task);
        bomber_util_set_depth_pri(BOMBER_WORK(task)->z, task);
    }
}

void bomber_meoto_rocks_defeat(Task *task, ObjSolid *obj)
{
    Task *burst;
    float pos[3];
    float step[3];
    float up[3];
    float side[3];
    Task *puffs;
    float size;
    float a;
    float b;
    float c;
    unsigned char i;
    float scale[3];
    unsigned short rot[3];
    BomberGame *game;
    ObjSolid *model = obj;

    scale[0] = model->sx * 10.0;
    scale[1] = model->sy * 10.0;
    scale[2] = model->sz * 10.0;

    rot[0] = model->rx;
    rot[1] = model->ry;
    rot[2] = model->rz;

    pos[0] = scale[0] * -270.0f;
    pos[1] = scale[1] * 50.0f;
    pos[2] = scale[2] * 0;

    solid_atari_rotate(rot[0], rot[1], rot[2], &pos[0], &pos[1], &pos[2]);
    pos[0] += BOMBER_WORK(task)->x;
    pos[1] += BOMBER_WORK(task)->y;
    pos[2] += BOMBER_WORK(task)->z;

    step[0] = 540.0f;
    step[1] = 0;
    step[2] = 0;
    solid_atari_rotate(rot[0], rot[1], rot[2], &step[0], &step[1], &step[2]);
    i = 2;
    burst = NULL;

    do {
        burst = bomber_util_create_burst(task, burst, 60.0f, 5, 0x21, 0x21, 0x21, 0x80, pos[0],
                                         pos[1], pos[2], 32.0f, 0, 0, 0xC0, 0x300);
        pos[0] += step[0];
        pos[1] += step[1];
        pos[2] += step[2];
        i--;
    } while (i != 0);

    pos[0] = scale[0] * -300.0f;
    pos[1] = scale[1] * 0;
    pos[2] = scale[2] * -25.0f;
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
    side[2] = 50.0f;
    solid_atari_rotate(rot[0], rot[1], rot[2], &side[0], &side[1], &side[2]);
    i = 5;
    puffs = bomber_spark_attach(task, NULL, 0);

    do {
        BOMBER_RAND_SPREAD(a);
        BOMBER_RAND_SPREAD(b);
        BOMBER_RAND_SPREAD(c);

        size = 100.0f;
        size += ((okutani_rand(20) + 1) & ~1) - 10;
        size = size / 100.0 * 180.0;
        bomber_spark_add(puffs, size, 1, 0xC0, pos[0] + step[0] * a + up[0] * b + side[0] * c,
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
