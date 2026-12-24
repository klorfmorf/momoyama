/*
 * Author: Takayuki Inoue
 */

#include "bomber/bomber_steel_wall.h"
#include "bomber/bomber.h"
#include "bomber/bomber_bigs.h"
#include "bomber/bomber_dl.h"
#include "bomber/bomber_gauge.h"
#include "bomber/bomber_hit.h"
#include "bomber/bomber_spark.h"
#include "bomber/bomber_util.h"
#include "sys/anime.h"
#include "sys/math.h"
#include "sys/okutani.h"
#include "sys/sd_main.h"
#include "sys/solid_atari.h"
#include "sys/trig.h"
#include "sys/tsk.h"
#include "data/gfx/bomber_big3/bomber_big3.h"

void bomber_steel_wall_init(Task *task, ObjSolid *obj)
{
    obj->AModel = ANIME_MODEL(g_bomber_big3_steel_wall_dl);
    obj->init_glist = g_bomber_dl_model;
    obj->rx = 0;
    obj->ry = 0x200;
    obj->rz = 0;
    bomber_hit_set_shape(task,
                         BOMBER_HIT_BY_PL | BOMBER_HIT_BY_ATK | BOMBER_HIT_WALL | BOMBER_HIT_DEPTH
                             | BOMBER_HIT_AXIS_Y_SLIDE,
                         250.0f, 440.0f, 20.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    tsk_chg_run(bomber_steel_wall_main);
}

void bomber_steel_wall_main(Task *task, ObjSolid *obj)
{
    if (BOMBER_WORK(task)->hit.flags < 0) {
        BOMBER_WORK(task)->state = 0;
        BOMBER_WORK(task)->step = 0;
        tsk_chg_run(bomber_steel_wall_defeat);
    } else if (bomber_util_is_out(task)) {
        bomber_bigs_remove(task);
    } else {
        bomber_util_place_models(task);
        bomber_util_set_depth_pri(BOMBER_WORK(task)->z, task);
    }
}

void bomber_steel_wall_defeat(Task *task, ObjSolid *obj)
{
    Task *burst;
    float row[3];
    float pos[3];
    float across[3];
    float down[3];
    float size;
    float a;
    float b;
    int jitter;
    unsigned short yaw;
    unsigned short spin;
    unsigned short spin_row;
    unsigned char i;
    unsigned char j;
    float scale[3];
    unsigned short rot[3];
    float dir[3];

    scale[0] = obj->sx * 10.0;
    scale[1] = obj->sy * 10.0;
    scale[2] = obj->sz * 10.0;

    rot[0] = obj->rx;
    rot[1] = obj->ry;
    rot[2] = obj->rz;

    pos[0] = scale[0] * 250.0f;
    pos[1] = scale[1] * 440.0f;
    pos[2] = scale[2] * 0;
    solid_atari_rotate(rot[0], rot[1], rot[2], &pos[0], &pos[1], &pos[2]);

    pos[0] += BOMBER_WORK(task)->x;
    pos[1] += BOMBER_WORK(task)->y;
    pos[2] += BOMBER_WORK(task)->z;

    dir[0] = 0;
    dir[1] = 0;
    dir[2] = 1.0f;
    solid_atari_rotate(rot[0], rot[1], rot[2], &dir[0], &dir[1], &dir[2]);
    yaw = trig_atan2(dir[0], dir[2]) + 0x180;

    across[0] = -100.0f;
    across[1] = 0;
    across[2] = 0;
    solid_atari_rotate(rot[0], rot[1], rot[2], &across[0], &across[1], &across[2]);

    down[0] = 0;
    down[1] = -88.0f;
    down[2] = 0;
    solid_atari_rotate(rot[0], rot[1], rot[2], &down[0], &down[1], &down[2]);
    spin_row = 0x340;
    burst = NULL;
    i = 5;

    do {
        row[0] = pos[0];
        row[1] = pos[1];
        row[2] = pos[2];
        spin = yaw;
        j = 5;

        do {
            a = okutani_rand(4);
            a += 0.5;
            a /= 4;

            b = okutani_rand(4);
            b += 0.5;
            b /= 4;

            burst = bomber_util_create_burst(
                task, burst, 60.0f, 3, 0x33, 0x3A, 0x4A, 0x80, row[0] + across[0] * a + down[0] * b,
                row[1] + across[1] * a + down[1] * b, row[2] + across[2] * a + down[2] * b, 32.0f,
                0x33, spin, 0x19, spin_row);
            row[0] += across[0];
            row[1] += across[1];
            row[2] += across[2];

            spin += 0x33;
            j--;
        } while (j != 0);

        pos[0] += down[0];
        pos[1] += down[1];
        pos[2] += down[2];
        spin_row += 0x19;
        i--;
    } while (i != 0);

    pos[0] = scale[0] * 250.0f;
    pos[1] = scale[1] * 0;
    pos[2] = scale[2] * 0;
    solid_atari_rotate(rot[0], rot[1], rot[2], &pos[0], &pos[1], &pos[2]);

    pos[0] += BOMBER_WORK(task)->x;
    pos[1] += BOMBER_WORK(task)->y;
    pos[2] += BOMBER_WORK(task)->z;

    across[0] = -125.0f;
    across[1] = 0;
    across[2] = 0;
    solid_atari_rotate(rot[0], rot[1], rot[2], &across[0], &across[1], &across[2]);

    down[0] = 0;
    down[1] = 110.0f;
    down[2] = 0;
    solid_atari_rotate(rot[0], rot[1], rot[2], &down[0], &down[1], &down[2]);
    i = 4;
    burst = bomber_spark_attach(task, NULL, 0);

    do {
        row[0] = pos[0];
        row[1] = pos[1];
        row[2] = pos[2];
        j = 4;

        do {
            BOMBER_RAND_SPREAD(a);
            BOMBER_RAND_SPREAD(b);
            size = 100.0f;
            jitter = ((okutani_rand(20) + 1) & ~1) - 10;
            size += jitter;
            size = size / 100.0 * 187.5;
            bomber_spark_add(burst, size, 1, 0xC0, row[0] + across[0] * a + down[0] * b,
                             row[1] + across[1] * a + down[1] * b,
                             row[2] + across[2] * a + down[2] * b, 0, 0, 0);
            row[0] += across[0];
            row[1] += across[1];
            row[2] += across[2];
            j--;
        } while (j != 0);

        pos[0] += down[0];
        pos[1] += down[1];
        pos[2] += down[2];
        i--;
    } while (i != 0);

    if (!(BOMBER_WORK(task)->game->se_flags & BOMBER_SE_WARSHIP)) {
        SdSet(0x14D);
        BOMBER_WORK(task)->game->se_flags |= BOMBER_SE_WARSHIP;
    }

    bomber_gauge_add_oil(task, 4);
    bomber_bigs_remove(task);
}
