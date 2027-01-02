/*
 * Author: Takayuki Inoue
 */

#include "bomber/bomber_ball.h"
#include "math_types.h"
#include "bomber/bomber.h"
#include "bomber/bomber_ball_list.h"
#include "bomber/bomber_dl.h"
#include "bomber/bomber_hit.h"
#include "bomber/bomber_spark.h"
#include "bomber/bomber_util.h"
#include "sys/anime.h"
#include "sys/tsk.h"
#include "waves/enums.h"
#include "gfx/marble/marble.h"

// clang-format off

// <<<<< data >>>>>
unsigned int g_bomber_ball_models[] = {
    (unsigned int)g_marble_dl_40,
    (unsigned int)g_marble_dl_120,
    (unsigned int)g_marble_dl_200,
    (unsigned int)g_marble_dl_2E0,
};
// clang-format on

void bomber_ball_init(Task *task, ObjSolid *obj)
{
    bomber_hit_set_shape(task, BOMBER_HIT_BY_PL, 40.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                         0.0f);
    tsk_chg_run(bomber_ball_main);
}

void bomber_ball_main(Task *task, ObjSolid *obj)
{
    Task *actor = task;
    float x;
    float y;
    float z;
    float old_x;
    float old_y;
    float old_z;
    float slope;
    float ground_slope;
    float probe_z;
    float ground_base;

    float ground;

    float hit_z;
    float hit_ground;
    float diff;
    float denom;

    if (BOMBER_WORK(actor)->hit.flags < 0) {
        tsk_chg_run(bomber_ball_burst);
        return;
    }

    old_x = BOMBER_WORK(actor)->x;
    x = BOMBER_BALL_WORK(actor)->vel_x + old_x;
    old_y = BOMBER_WORK(actor)->y;
    y = BOMBER_BALL_WORK(actor)->vel_y + old_y;
    old_z = BOMBER_WORK(actor)->z;
    z = BOMBER_BALL_WORK(actor)->vel_z + old_z;

    BOMBER_WORK(actor)->x = x;
    BOMBER_WORK(actor)->y = y;
    BOMBER_WORK(actor)->z = z;

    ground = bomber_util_get_ground_y(z, 0.0f);
    if (ground >= 0.0f && y <= ground) {
        if (old_y >= 0.0f) {
            hit_z = (z - old_z) * (ground - old_y) / (y - old_y) + old_z;
            hit_ground = bomber_util_get_ground_y(hit_z, 0.0f);
            if (hit_ground >= 0.0f) {
                diff = ABS_DIFF(hit_ground, ground);
                if (diff > 1e-06) {
                    probe_z = hit_z;
                    slope = (y - old_y) / (z - old_z);
                    ground_slope = (ground - hit_ground) / (z - hit_z);
                    hit_z = old_y - slope * old_z;
                    ground_base = hit_ground - ground_slope * probe_z;
                    hit_z -= ground_base;
                    denom = ground_slope - slope;
                    hit_z /= denom;
                    ground = (hit_z - old_z) * slope + old_y;
                }

                BOMBER_WORK(actor)->x = (x - old_x) * (hit_z - old_z) / (z - old_z) + old_x;
                BOMBER_WORK(actor)->y = ground;
                BOMBER_WORK(actor)->z = hit_z;
            }
        }

        tsk_chg_run(bomber_ball_burst);
        return;
    }

    if (bomber_util_is_out(actor)) {
        bomber_ball_list_remove(actor);
        return;
    }

    bomber_util_place_models(actor);
    bomber_util_set_depth_pri(BOMBER_WORK(actor)->z, actor);
}

void bomber_ball_burst(Task *task, ObjSolid *obj)
{
    bomber_spark_create(task, 0, BOMBER_BALL_WORK(task)->size * 1.5, 1, 0xC0, BOMBER_WORK(task)->x,
                        BOMBER_WORK(task)->y, BOMBER_WORK(task)->z, 0.0f, 0.0f, 0.0f);
    bomber_ball_list_remove(task);
}

int bomber_ball_create(Task *task, unsigned char kind, float size, float x, float y, float z,
                       float dx, float dy, float dz)
{
    BomberGame *game = BOMBER_WORK(task)->game;
    Task *ball;
    float scale;

    if (bomber_ball_list_is_full(game)) {
        return 0;
    }

    scale = (float)(size / 80.0) * 0.1;
    ball = tsk_create_model_last_from(game->balls, bomber_ball_init,
                                      g_bomber_ball_models[kind] + ANIME_KIND_MODEL,
                                      g_bomber_dl_lit, 0.0f, 0.0f, 0.0f, 0x8000, 0x8000, 0x8000,
                                      scale, scale, scale, WAVE_MARBLE, 0);
    if (ball != NULL) {
        BOMBER_WORK(ball)->game = game;
        BOMBER_BALL_WORK(ball)->vel_x = dx;
        BOMBER_BALL_WORK(ball)->vel_y = dy;
        BOMBER_BALL_WORK(ball)->vel_z = dz;
        BOMBER_WORK(ball)->x = x;
        BOMBER_WORK(ball)->y = y;
        BOMBER_WORK(ball)->z = z;
        BOMBER_BALL_WORK(ball)->size = size;
        bomber_ball_list_add(ball);
    }
}
