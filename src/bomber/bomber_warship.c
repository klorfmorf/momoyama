/*
 * Author: Takayuki Inoue
 */

#include "bomber/bomber_warship.h"
#include "math_types.h"
#include "bomber/bomber.h"
#include "bomber/bomber_dl.h"
#include "bomber/bomber_enes.h"
#include "bomber/bomber_gauge.h"
#include "bomber/bomber_hit.h"
#include "bomber/bomber_smoke.h"
#include "bomber/bomber_spark.h"
#include "bomber/bomber_util.h"
#include "sys/anime.h"
#include "sys/math.h"
#include "sys/okutani.h"
#include "sys/sd_main.h"
#include "sys/solid_atari.h"
#include "sys/trig.h"
#include "sys/tsk.h"
#include "gfx/bomber_enemy2/bomber_enemy2.h"

// clang-format off

// <<<<< data >>>>>
Vec3f g_bomber_warship_blast_offsets[3] = { { 50.0f, -180.0f, 40.0f }, { -20.0f, -90.0f, -120.0f }, { -65.0f, 90.0f,
                                                                                                  10.0f } };

TaskFunc g_bomber_warship_bob_states[] = {
    bomber_warship_bob_hold,
    bomber_warship_bob_swing,
    bomber_warship_spin,
};

TaskFunc g_bomber_warship_circle_states[] = {
    bomber_warship_circle_init,
    bomber_warship_widen,
    bomber_warship_narrow,
};

TaskFunc g_bomber_warship_states[] = {
    bomber_warship_charge,
    bomber_warship_rush,
    bomber_warship_brake,
    bomber_warship_idle,
};
// clang-format on

void bomber_warship_init(Task *task, ObjSolid *obj)
{
    obj->AModel = ANIME_MODEL(g_bomber_enemy2_warship_dl);
    obj->init_glist = g_bomber_dl_model;
    obj->cull = 0;

    BOMBER_WORK(task)->state = 1;
    BOMBER_WARSHIP_WORK(task)->bob_speed = 0;
    BOMBER_WARSHIP_WORK(task)->bob_accel = 40;
    BOMBER_WARSHIP_WORK(task)->timer = 0;
    BOMBER_WARSHIP_WORK(task)->radius = 0;
    BOMBER_WARSHIP_WORK(task)->circle_angle = 0;
    BOMBER_WARSHIP_WORK(task)->roll = 0;
    BOMBER_WARSHIP_WORK(task)->sparks = NULL;
    BOMBER_WARSHIP_WORK(task)->smoke = NULL;
    BOMBER_WORK(task)->y = 200.0f;

    bomber_hit_set_shape(task, BOMBER_HIT_BY_PL | BOMBER_HIT_BY_ATK, 70.0f, -180.0f, 0.0f, 0.0f,
                         0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    tsk_chg_run(bomber_warship_main);
}

void bomber_warship_main(Task *task, ObjSolid *obj)
{
    BomberGame *game;
    int turn;
    Vec3f dir;

    if (BOMBER_WORK(task)->hit.flags < 0) {
        if (BOMBER_WORK(task)->flags & 1) {
            BOMBER_WORK(task)->state = 0;
            BOMBER_WORK(task)->step = 0;
            tsk_chg_run(bomber_warship_defeat);
            return;
        }

        if (BOMBER_WORK(task)->state != 2) {
            BOMBER_WORK(task)->step = BOMBER_WORK(task)->state;
            BOMBER_WORK(task)->state = 2;
            BOMBER_WARSHIP_WORK(task)->circle_state = 0;
            BOMBER_WARSHIP_WORK(task)->charge_state = 0;
            SdSet(0x24F);
        }
    }

    g_bomber_warship_bob_states[BOMBER_WORK(task)->state](task, obj);
    BOMBER_WORK(task)->z += 10.0;

    if (bomber_util_is_out(task)) {
        game = BOMBER_WORK(task)->game;
        if (BOMBER_WORK(task)->z < game->scroll_z * 10.0) {
            bomber_spark_release(BOMBER_WARSHIP_WORK(task)->sparks);
            bomber_spark_release(BOMBER_WARSHIP_WORK(task)->smoke);
            bomber_enes_remove(task);
            return;
        }
    }

    bomber_util_place_models(task);
    dir.x = BOMBER_WARSHIP_WORK(task)->radius;
    dir.x *= __sinf(BOMBER_WARSHIP_WORK(task)->circle_angle * M_PI / 512);
    dir.y = BOMBER_WARSHIP_WORK(task)->radius;
    dir.y *= __cosf(BOMBER_WARSHIP_WORK(task)->circle_angle * M_PI / 512);
    dir.z = 1600.0f;

    math_normalize(&dir);
    turn = math_angle_to_point(obj, &dir, obj->tx, obj->ty - 1600.0f, obj->tz);
    math_tilt_rotation(&obj->rx, &dir, 0, (BOMBER_WARSHIP_WORK(task)->roll + turn) & 0x3FF, 0);
    bomber_util_set_depth_pri(BOMBER_WORK(task)->z, task);

    if (BOMBER_WORK(task)->flags & 2) {
        bomber_warship_blasts(task, obj);
    }
}

void bomber_warship_bob_hold(Task *task, ObjSolid *obj)
{
    int speed = BOMBER_WARSHIP_WORK(task)->bob_speed;
    short timer;

    BOMBER_WORK(task)->y += speed / 1000.0f;
    timer = BOMBER_WARSHIP_WORK(task)->timer - 1;
    BOMBER_WARSHIP_WORK(task)->timer = timer;

    if (timer == 0) {
        BOMBER_WORK(task)->state = 1;
        BOMBER_WARSHIP_WORK(task)->bob_accel = -BOMBER_WARSHIP_WORK(task)->bob_accel;
    }
}

void bomber_warship_bob_swing(Task *task, ObjSolid *obj)
{
    int speed = BOMBER_WARSHIP_WORK(task)->bob_speed;

    BOMBER_WORK(task)->y += speed / 1000.0f;
    speed += BOMBER_WARSHIP_WORK(task)->bob_accel;

    if (ABS(speed) >= 800.0) {
        BOMBER_WORK(task)->state = 0;
        BOMBER_WARSHIP_WORK(task)->timer = 30;
    }

    BOMBER_WARSHIP_WORK(task)->bob_speed = speed;
}

void bomber_warship_spin(Task *task, ObjSolid *obj)
{
    g_bomber_warship_circle_states[BOMBER_WARSHIP_WORK(task)->circle_state](task, obj);
    g_bomber_warship_states[BOMBER_WARSHIP_WORK(task)->charge_state](task, obj);

    if (BOMBER_WORK(task)->hit.flags >= 0) {
        BOMBER_WORK(task)->flags |= 1;
    }

    BOMBER_WORK(task)->hit.flags = BOMBER_HIT_BY_PL | BOMBER_HIT_BY_ATK;
}

void bomber_warship_circle_init(Task *task, ObjSolid *obj)
{
    BOMBER_WARSHIP_WORK(task)->circle_state = 1;
    BOMBER_WARSHIP_WORK(task)->radius = 0;
    BOMBER_WARSHIP_WORK(task)->radius_step = 8;
    BOMBER_WARSHIP_WORK(task)->circle_angle = 0;
    BOMBER_WARSHIP_WORK(task)->circle_step = ((okutani_rand(2) << 1) - 1) * 160;
    BOMBER_WARSHIP_WORK(task)->roll = 0;
    BOMBER_WARSHIP_WORK(task)->roll_step = ((okutani_rand(2) << 1) - 1) * 16;
    bomber_warship_widen(task, obj);
}

void bomber_warship_widen(Task *task, ObjSolid *obj)
{
    short radius = BOMBER_WARSHIP_WORK(task)->radius_step + BOMBER_WARSHIP_WORK(task)->radius;

    BOMBER_WARSHIP_WORK(task)->radius = radius;

    if (radius >= 0x80) {
        BOMBER_WARSHIP_WORK(task)->circle_state = 2;
    }

    bomber_warship_circle_main(task, obj);
}

void bomber_warship_narrow(Task *task, ObjSolid *obj)
{
    short radius = BOMBER_WARSHIP_WORK(task)->radius - BOMBER_WARSHIP_WORK(task)->radius_step;

    BOMBER_WARSHIP_WORK(task)->radius = radius;

    if (radius == 0) {
        BOMBER_WORK(task)->state = BOMBER_WORK(task)->step;
        BOMBER_WARSHIP_WORK(task)->roll = 0;
        BOMBER_WARSHIP_WORK(task)->circle_angle = 0;
        BOMBER_WORK(task)->flags |= 1;
    } else {
        bomber_warship_circle_main(task, obj);
    }
}

void bomber_warship_charge(Task *task, ObjSolid *obj)
{
    BomberGame *game = BOMBER_WORK(task)->game;
    Task *player;
    int side;

    BOMBER_WARSHIP_WORK(task)->charge_state = 1;
    player = game->pl;
    BOMBER_WARSHIP_WORK(task)->speed_x = 0;
    BOMBER_WARSHIP_WORK(task)->speed_z = 0;
    side = BOMBER_WORK(task)->z >= BOMBER_WORK(player)->z;
    side = side * 2 - 1;
    BOMBER_WARSHIP_WORK(task)->accel_z = side * 24000.0;

    if (bomber_util_get_pl_dist(task, 1) <= 210.0) {
        side = BOMBER_WORK(task)->x >= BOMBER_WORK(player)->x;
        side = side * 2 - 1;
        BOMBER_WARSHIP_WORK(task)->speed_x = side * 4000;
    }

    bomber_warship_rush(task, obj);
}

void bomber_warship_rush(Task *task, ObjSolid *obj)
{
    int speed;
    int accel = BOMBER_WARSHIP_WORK(task)->accel_z;

    speed = BOMBER_WARSHIP_WORK(task)->speed_z + accel;
    BOMBER_WARSHIP_WORK(task)->speed_z = speed;
    speed += 120000.0;

    // clang-format off
    if (accel < 0 || accel > 0) {}
    // clang-format on

    if (speed == 0 || (unsigned int)speed >= 240000.0) {
        BOMBER_WARSHIP_WORK(task)->charge_state = 2;
        accel /= 4;
        BOMBER_WARSHIP_WORK(task)->accel_z = -accel;
        BOMBER_WORK(task)->flags |= 2;
        BOMBER_WARSHIP_WORK(task)->blast_timers[0][0] = 0;
        BOMBER_WARSHIP_WORK(task)->blast_timers[0][1] = 30;
        BOMBER_WARSHIP_WORK(task)->blast_timers[1][0] = 80;
        BOMBER_WARSHIP_WORK(task)->blast_timers[1][1] = 110;
    }

    bomber_warship_move(task, obj);
}

void bomber_warship_brake(Task *task, ObjSolid *obj)
{
    int accel = BOMBER_WARSHIP_WORK(task)->accel_z;
    int speed = BOMBER_WARSHIP_WORK(task)->speed_z + accel;

    if (speed == 0 || (speed ^ accel) >= 0) {
        BOMBER_WARSHIP_WORK(task)->charge_state = 3;
        speed = 0;
    }

    BOMBER_WARSHIP_WORK(task)->speed_z = speed;
    bomber_warship_move(task, obj);
}

void bomber_warship_idle(Task *task, ObjSolid *obj) {}

void bomber_warship_defeat(Task *task, ObjSolid *obj)
{
    Task *burst;
    Task *puffs;
    float pos[3];
    float off[3];
    float across;
    float size;

    float rise;
    unsigned short yaw;
    unsigned int spread;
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

    pos[0] = scale[0] * -35.0f;
    pos[1] = scale[1] * 202.5;
    pos[2] = scale[2] * 0;
    solid_atari_rotate(rot[0], rot[1], rot[2], &pos[0], &pos[1], &pos[2]);

    pos[0] += BOMBER_WORK(task)->x;
    pos[1] += BOMBER_WORK(task)->y;
    pos[2] += BOMBER_WORK(task)->z;

    dir[0] = 0;
    dir[1] = 1.0f;
    dir[2] = 0;
    solid_atari_rotate(rot[0], rot[1], rot[2], &dir[0], &dir[1], &dir[2]);
    yaw = trig_atan2(dir[0], dir[2]) + 0x380;
    across = -(scale[0] * 35.0f);
    rise = scale[1] * 135.0;
    i = 8;
    burst = NULL;
    puffs = bomber_spark_attach(task, NULL, 0);

    do {
        spread = 0x80;

        if ((i & 3) == 0) {
            spread = 0x100;
            across = -across;
            rise = -rise;

            off[0] = across;
            off[1] = 0;
            off[2] = 0;
            solid_atari_rotate(rot[0], rot[1], rot[2], &off[0], &off[1], &off[2]);

            pos[0] += off[0];
            pos[1] += off[1];
            pos[2] += off[2];
        }

        burst = bomber_util_create_burst(task, burst, 50.0f, 4, 0x27, 0x15, 0x0A, 0x80, pos[0],
                                         pos[1], pos[2], 32.0f, spread, yaw, 0x180, 0x300);
        size = 100.0f;
        size += ((okutani_rand(20) + 1) & ~1) - 10;
        size = size / 100.0 * 210.0;
        bomber_spark_add(puffs, size, 1, 0xC0, pos[0], pos[1], pos[2], 0, 0, 0);

        if ((i & 3) == 0) {
            i--;
            pos[0] += off[0];
            pos[1] += off[1];
            pos[2] += off[2];

            off[0] = 0;
            off[1] = rise;
            off[2] = 0;
            solid_atari_rotate(rot[0], rot[1], rot[2], &off[0], &off[1], &off[2]);
        }

        pos[0] += off[0];
        pos[1] += off[1];
        pos[2] += off[2];
        yaw = (yaw + spread) & 0x3FF;
        i--;
    } while (i);

    off[0] = 0;
    off[1] = 0;
    off[2] = 140.0f;
    solid_atari_rotate(rot[0], rot[1], rot[2], &off[0], &off[1], &off[2]);
    rise = 120.0f;
    i = 2;

    do {
        pos[0] = scale[0] * 0;
        pos[1] = scale[1] * rise;
        pos[2] = scale[2] * -70.0f;
        solid_atari_rotate(rot[0], rot[1], rot[2], &pos[0], &pos[1], &pos[2]);

        pos[0] += BOMBER_WORK(task)->x;
        pos[1] += BOMBER_WORK(task)->y;
        pos[2] += BOMBER_WORK(task)->z;
        j = 2;

        do {
            size = 100.0f;
            size += ((okutani_rand(20) + 1) & ~1) - 10;
            size = size / 100.0 * 210.0;
            bomber_spark_add(puffs, size, 1, 0xC0, pos[0], pos[1], pos[2], 0, 0, 0);

            pos[0] += off[0];
            pos[1] += off[1];
            pos[2] += off[2];
            j--;
        } while (j != 0);

        rise = -rise;
        i--;
    } while (i != 0);

    size = 100.0f;
    size += ((okutani_rand(20) + 1) & ~1) - 10;
    size = size / 100.0 * 210.0;
    bomber_spark_add(puffs, size, 1, 0xC0, off[0] / 2 + BOMBER_WORK(task)->x,
                     off[1] / 2 + BOMBER_WORK(task)->y, off[2] / 2 + BOMBER_WORK(task)->z, 0, 0, 0);

    if (!(BOMBER_WORK(task)->game->se_flags & BOMBER_SE_WARSHIP)) {
        SdSet(0x14D);
        BOMBER_WORK(task)->game->se_flags |= BOMBER_SE_WARSHIP;
    }

    bomber_gauge_add_ryo(task, 10);
    bomber_spark_release(BOMBER_WARSHIP_WORK(task)->sparks);
    bomber_spark_release(BOMBER_WARSHIP_WORK(task)->smoke);
    bomber_enes_remove(task);
}

void bomber_warship_circle_main(Task *task, ObjSolid *obj)
{
    unsigned int angle;
    short spin_step;

    angle =
        (BOMBER_WARSHIP_WORK(task)->circle_step + BOMBER_WARSHIP_WORK(task)->circle_angle) & 0x3FF;
    BOMBER_WARSHIP_WORK(task)->circle_angle = angle;
    spin_step = BOMBER_WARSHIP_WORK(task)->roll_step;
    angle = (BOMBER_WARSHIP_WORK(task)->roll + spin_step) & 0x3FF;
    BOMBER_WARSHIP_WORK(task)->roll = angle;

    angle = ((angle + 0x200) & 0x3FF) - 0x1C0;
    if (angle == 0 || angle >= 0x80) {
        BOMBER_WARSHIP_WORK(task)->roll_step = -spin_step;
    }
}

void bomber_warship_move(Task *task, ObjSolid *obj)
{
    int speed;

    speed = BOMBER_WARSHIP_WORK(task)->speed_x;
    BOMBER_WORK(task)->x += speed / 1000.0f;
    speed = BOMBER_WARSHIP_WORK(task)->speed_z;
    BOMBER_WORK(task)->z += speed / 1000.0f;
}

void bomber_warship_blasts(Task *task, ObjSolid *obj)
{
    unsigned char i;
    unsigned char count;
    short time;
    unsigned short angle;
    float scale;
    int lane;
    float pos[3];
    Task *effect;

    i = 4;

    do {
        i--;
        time = BOMBER_WARSHIP_WORK(task)->blast_timers[i >> 1][i & 1];
        if (time == 0) {
            scale = ((okutani_rand(40) + 1) & ~1) + 80;
            scale /= 100.0;

            if (!i) {
                effect = BOMBER_WARSHIP_WORK(task)->sparks;
                BOMBER_WARSHIP_WORK(task)->sparks = effect = bomber_spark_hold(task, effect, 1);
                count = okutani_rand(4) + 1;

                do {
                    pos[0] = 70.0f;
                    lane = okutani_rand(8) - 1;
                    if ((unsigned int)lane >= 6) {
                        lane = (lane < 0) ? 0 : 5;
                        pos[0] = 35.0f;
                    }

                    pos[1] = lane * 72;
                    pos[1] += -180.0f;
                    pos[2] = pos[0];

                    angle = okutani_rand(8) * 0x80;
                    angle += 0x40;
                    pos[0] *= __sinf(angle * M_PI / 512);
                    pos[2] *= __cosf(angle * M_PI / 512);
                    bomber_spark_add(effect, 70.0f * scale, 1, 0xC0, BOMBER_WORK(task)->x,
                                     BOMBER_WORK(task)->y, BOMBER_WORK(task)->z, pos[0], pos[1],
                                     pos[2]);

                    count--;
                    if (count != 0) {
                        scale = ((okutani_rand(40) + 1) & ~1) + 80;
                        scale /= 100.0;
                    }
                } while (count);

                time = ((okutani_rand(16) + 1) & ~1) + 2;
            } else {
                pos[0] = g_bomber_warship_blast_offsets[i - 1].x;
                pos[1] = g_bomber_warship_blast_offsets[i - 1].y;
                pos[2] = g_bomber_warship_blast_offsets[i - 1].z;

                if (BOMBER_WORK(task)->flags & (1 << (i + 1))) {
                    BOMBER_WORK(task)->flags |= 1 << (i + 1);
                    effect = BOMBER_WARSHIP_WORK(task)->sparks;
                    BOMBER_WARSHIP_WORK(task)->sparks = bomber_spark_hold(task, effect, 1);
                    bomber_spark_add(BOMBER_WARSHIP_WORK(task)->sparks, 140.0f, 1, 0xC0,
                                     BOMBER_WORK(task)->x, BOMBER_WORK(task)->y,
                                     BOMBER_WORK(task)->z, pos[0], pos[1], pos[2]);
                } else {
                    solid_atari_rotate(obj->rx, obj->ry, obj->rz, &pos[0], &pos[1], &pos[2]);
                    effect = BOMBER_WARSHIP_WORK(task)->smoke;
                    BOMBER_WARSHIP_WORK(task)->smoke = bomber_smoke_hold(task, effect, 0);
                    bomber_smoke_add(BOMBER_WARSHIP_WORK(task)->smoke, scale * 105.0, 2, 0x40, 0x20,
                                     0x18, 0xC0, pos[0] + BOMBER_WORK(task)->x,
                                     pos[1] + BOMBER_WORK(task)->y, pos[2] + BOMBER_WORK(task)->z,
                                     0.0f, 0.0f, 0.0f);
                }

                time = 5;
            }
        }

        BOMBER_WARSHIP_WORK(task)->blast_timers[i >> 1][i & 1] = time - 1;
    } while (i);
}
