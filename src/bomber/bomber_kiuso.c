/*
 * Author: Takayuki Inoue
 */

#include "bomber/bomber_kiuso.h"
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
#include "gfx/bomber_big3/bomber_big3.h"

// clang-format off

// <<<<< data >>>>>
TaskFunc g_bomber_kiuso_states[] = {
    bomber_kiuso_wait,
    bomber_kiuso_fall,
    bomber_kiuso_landed,
    NULL,
};
// clang-format on

void bomber_kiuso_init(Task *task, ObjSolid *obj)
{
    obj->AModel = ANIME_MODEL(g_bomber_big3_kiuso_dl);
    obj->init_glist = g_bomber_dl_model;
    obj->rx = 0;
    obj->ry = 0x200;
    obj->rz = 0;

    BOMBER_WORK(task)->y = 230.0f;
    bomber_hit_set_shape(task,
                         BOMBER_HIT_BY_PL | BOMBER_HIT_BY_ATK | BOMBER_HIT_WALL | BOMBER_HIT_AXIS_Y,
                         50.0f, 210.0f, 50.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    tsk_chg_run(bomber_kiuso_main);
}

void bomber_kiuso_main(Task *task, ObjSolid *obj)
{
    if (BOMBER_WORK(task)->hit.flags < 0) {
        BOMBER_WORK(task)->state = 0;
        BOMBER_WORK(task)->step = 0;
        tsk_chg_run(bomber_kiuso_defeat);
        return;
    }

    g_bomber_kiuso_states[BOMBER_WORK(task)->state](task, obj);

    if (bomber_util_is_out(task)) {
        bomber_bigs_remove(task);
        return;
    }

    bomber_util_place_models(task);
    bomber_util_set_depth_pri(BOMBER_WORK(task)->z, task);
}

void bomber_kiuso_wait(Task *task, ObjSolid *obj)
{
    if (bomber_util_get_dist_to_front(task) >= 2000.0f) {
        BOMBER_WORK(task)->state = 1;
        BOMBER_KIUSO_WORK(task)->speed_y = -4000;
    }
}

void bomber_kiuso_fall(Task *task, ObjSolid *obj)
{
    BomberGame *game;
    int speed = BOMBER_KIUSO_WORK(task)->speed_y;
    float y = BOMBER_WORK(task)->y + speed / 1000.0f;
    float ground;

    BOMBER_KIUSO_WORK(task)->speed_y = speed - 4000;
    ground = bomber_util_get_ground_y(BOMBER_WORK(task)->z, 0.0f);
    if (y <= ground) {
        game = BOMBER_WORK(task)->game;
        BOMBER_WORK(task)->state = 2;
        game->shake_size = 1.8f;
        game->shake_count = 3;
        game->shake_length = 12;
        game->shake_timer = 12;
        y = ground;

        if (!(BOMBER_WORK(task)->game->se_flags & BOMBER_SE_FALL)) {
            SdSet(0x2A0);
            BOMBER_WORK(task)->game->se_flags |= BOMBER_SE_FALL;
        }
    }

    BOMBER_WORK(task)->y = y;
}

void bomber_kiuso_landed(Task *task, ObjSolid *obj) {}

void bomber_kiuso_defeat(Task *task, ObjSolid *obj)
{
    Task *burst;
    float pos[3];
    float side[3];
    float step[3];
    float depth[3];
    float size;
    BomberGame *game;
    float a;
    float b;
    float c;
    unsigned short spin;
    unsigned char i;
    float scale[3];
    unsigned short rot[3];

    scale[0] = obj->sx * 10.0;
    scale[1] = obj->sy * 10.0;
    scale[2] = obj->sz * 10.0;

    rot[0] = obj->rx;
    rot[1] = obj->ry;
    rot[2] = obj->rz;

    pos[0] = scale[0] * 0;
    pos[1] = scale[1] * 182.0;
    pos[2] = scale[2] * 0;
    solid_atari_rotate(rot[0], rot[1], rot[2], &pos[0], &pos[1], &pos[2]);

    pos[0] += BOMBER_WORK(task)->x;
    pos[1] += BOMBER_WORK(task)->y;
    pos[2] += BOMBER_WORK(task)->z;

    step[0] = 0;
    step[1] = -(scale[1] * 52.0f);
    step[2] = 0;
    solid_atari_rotate(rot[0], rot[1], rot[2], &step[0], &step[1], &step[2]);
    spin = 0x300;
    i = 4;
    burst = NULL;

    do {
        burst = bomber_util_create_burst(task, burst, 40.0f, 4, 0x74, 0x74, 0x38, 0x80, pos[0],
                                         pos[1], pos[2], 32.0f, 0, 0, 0x30, spin);
        pos[0] += step[0];
        pos[1] += step[1];
        pos[2] += step[2];
        spin += 0x30;
        continue;
    } while (--i);

    pos[0] = scale[0] * -50.0f;
    pos[1] = scale[1] * 0;
    pos[2] = scale[2] * -50.0f;
    solid_atari_rotate(rot[0], rot[1], rot[2], &pos[0], &pos[1], &pos[2]);

    pos[0] += BOMBER_WORK(task)->x;
    pos[1] += BOMBER_WORK(task)->y;
    pos[2] += BOMBER_WORK(task)->z;

    side[0] = 100.0f;
    side[1] = 0;
    side[2] = 0;
    solid_atari_rotate(rot[0], rot[1], rot[2], &side[0], &side[1], &side[2]);

    step[0] = 0;
    step[1] = 52.5f;
    step[2] = 0;
    solid_atari_rotate(rot[0], rot[1], rot[2], &step[0], &step[1], &step[2]);

    depth[0] = 0;
    depth[1] = 0;
    depth[2] = 100.0f;
    solid_atari_rotate(rot[0], rot[1], rot[2], &depth[0], &depth[1], &depth[2]);
    i = 4;
    burst = bomber_spark_attach(task, NULL, 0);

    do {
        BOMBER_RAND_SPREAD(a);
        BOMBER_RAND_SPREAD(b);
        BOMBER_RAND_SPREAD(c);

        size = 100.0f;
        size += ((okutani_rand(20) + 1) & ~1) - 10;
        size = size / 100.0 * 150.0;
        bomber_spark_add(burst, size, 1, 0xC0, pos[0] + side[0] * a + step[0] * b + depth[0] * c,
                         pos[1] + side[1] * a + step[1] * b + depth[1] * c,
                         pos[2] + side[2] * a + step[2] * b + depth[2] * c, 0, 0, 0);
        pos[0] += step[0];
        pos[1] += step[1];
        pos[2] += step[2];
        i--;
    } while (i != 0);

    BOMBER_PLAY_BIG_BURST(task, game);
    bomber_gauge_add_oil(task, 4);
    bomber_bigs_remove(task);
}
