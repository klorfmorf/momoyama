/*
 * Author: Takayuki Inoue
 */

#include "bomber/bomber_shot.h"
#include "math_types.h"
#include "bomber/bomber.h"
#include "bomber/bomber_dl.h"
#include "bomber/bomber_hit.h"
#include "bomber/bomber_shot_list.h"
#include "bomber/bomber_util.h"
#include "sys/anime.h"
#include "sys/math.h"
#include "sys/sd_main.h"
#include "sys/solid_atari.h"
#include "sys/tsk.h"
#include "sys/wave_uty.h"
#include "waves/enums.h"
#include "gfx/bomber_gauge/bomber_gauge.h"
#include "gfx/burst/burst.h"
#include "gfx/impact/impact.h"

int trig_atan2(float y, float x);

// clang-format off

// <<<<< data >>>>>
TaskFunc g_bomber_shot_hit_states[] = {
    bomber_shot_burst_init,
    bomber_shot_burst,
    NULL,
    NULL,
};
// clang-format on

void bomber_shot_init(Task *task, ObjSolid *obj)
{
    BOMBER_SHOT_WORK(task)->spin = 0;
    bomber_hit_set_shape(task, 0, 20.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    tsk_chg_run(bomber_shot_main);
}

void bomber_shot_main(Task *task, ObjSolid *obj)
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
    Vec3f dir;
    BomberGame *game;

    unsigned short angle;

    if (BOMBER_WORK(actor)->hit.flags) {
        bomber_shot_list_remove(actor);
        return;
    }

    old_x = BOMBER_WORK(actor)->x;
    x = BOMBER_SHOT_WORK(actor)->vel_x + old_x;
    old_y = BOMBER_WORK(actor)->y;
    y = BOMBER_SHOT_WORK(actor)->vel_y + old_y;
    old_z = BOMBER_WORK(actor)->z;
    z = BOMBER_SHOT_WORK(actor)->vel_z + old_z;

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
                    hit_z /= ground_slope - slope;
                    ground = (hit_z - old_z) * slope + old_y;
                }

                BOMBER_WORK(actor)->x = (x - old_x) * (hit_z - old_z) / (z - old_z) + old_x;
                BOMBER_WORK(actor)->y = ground;
                BOMBER_WORK(actor)->z = hit_z;
            }
        }

        BOMBER_WORK(actor)->state = 0;
        tsk_chg_run(bomber_shot_hit_main);
        return;
    }

    if (bomber_util_is_out(actor)) {
        bomber_shot_list_remove(actor);
        return;
    }

    bomber_util_place_models(actor);
    game = BOMBER_WORK(actor)->game;
    dir.x = game->camera.eye.x - obj->tx;
    dir.y = game->camera.eye.y - obj->ty;
    dir.z = game->camera.eye.z - obj->tz;

    math_normalize(&dir);
    angle = BOMBER_SHOT_WORK(actor)->spin;
    angle += 0x80;
    angle &= 0x3FF;

    BOMBER_SHOT_WORK(actor)->spin = angle;
    angle += math_angle_to_point(obj, &dir, obj->tx, obj->ty + 100.0f, obj->tz);
    math_tilt_rotation(&obj->rx, &dir, 0, angle, 0);
    bomber_util_set_depth_pri(BOMBER_WORK(actor)->z, actor);
}

void bomber_shot_hit_main(Task *task, ObjSolid *obj)
{
    if (bomber_util_is_out(task)) {
        bomber_shot_list_remove(task);
    } else {
        g_bomber_shot_hit_states[BOMBER_WORK(task)->state](task, obj);
    }
}

void bomber_shot_burst_init(Task *task, ObjSolid *obj)
{
    BOMBER_WORK(task)->state = 1;
    BOMBER_WORK(task)->hit.flags = 0;
    obj->AModel = (unsigned int)g_burst_anim_224 + ANIME_KIND_ANIME;
    obj->init_glist = g_bomber_dl_lit;
    obj->rx = ANGLE_BILLBOARD;
    obj->ry = ANGLE_BILLBOARD;
    obj->rz = ANGLE_BILLBOARD;
    obj->SegWave[0].wave_no = WAVE_BURST;
    obj->sx = obj->sy = obj->sz = 0.4f;
    obj->time = 0.0f;
    wave_uty_set_solid_segments(obj);
}

void bomber_shot_burst(Task *task, ObjSolid *obj)
{
    float frame = obj->time + 1.0;

    obj->time = frame;

    if (frame >= 11.0f) {
        bomber_shot_list_remove(task);
    }
}

int bomber_shot_create(Task *task, ObjSolid *obj)
{
    BomberGame *game = BOMBER_WORK(task)->game;
    Task *shot;
    ObjSolid *shot_model;
    unsigned short aim;
    unsigned short angle;
    unsigned short ryo = game->ryo;
    Vec3f pos;
    Vec3f vec;
    unsigned short rot[3];

    if (!ryo || bomber_shot_list_is_full(game)) {
        return 0;
    }

    shot = tsk_create_model_last_from(game->shots, bomber_shot_init,
                                      ANIME_MODEL(g_bomber_gauge_shot_dl), g_bomber_dl_model, 0.0f,
                                      0.0f, 0.0f, 0, 0, 0, 0.1f, 0.1f, 0.1f, WAVE_BOMBER_GAUGE, 0);
    if (shot != NULL) {
        shot_model = (ObjSolid *)shot->obj_head;
        BOMBER_WORK(shot)->game = game;
        anime_locate_joint(shot_model, obj, (unsigned int)g_impact_dl_9278);
        aim = trig_atan2(1000.0f, -200.0f);
        angle = (aim - 0x100) & 0x3FF;
        rot[1] = 0;
        rot[2] = 0;
        vec.x = 0.0f;
        rot[0] = angle;
        vec.y = -(__sinf(rot[0] * M_PI / 512) * 40.0f);
        vec.z = __cosf(rot[0] * M_PI / 512) * 40.0f;
        rot[0] = shot_model->rx;
        rot[1] = shot_model->ry;
        rot[2] = shot_model->rz;
        solid_atari_rotate(rot[0], rot[1], rot[2], &vec.x, &vec.y, &vec.z);

        BOMBER_SHOT_WORK(shot)->vel_x = vec.x;
        BOMBER_SHOT_WORK(shot)->vel_y = vec.y;
        BOMBER_SHOT_WORK(shot)->vel_z = vec.z;

        pos.x = obj->tx * 10.0;
        pos.y = obj->ty * 10.0;
        pos.z = obj->tz * 10.0;

        vec.x = 0.0f;
        vec.y = 30.0f;
        vec.z = 20.0f;
        solid_atari_rotate(rot[0], rot[1], rot[2], &vec.x, &vec.y, &vec.z);

        BOMBER_WORK(shot)->x = vec.x + pos.x;
        BOMBER_WORK(shot)->y = vec.y + pos.y;
        BOMBER_WORK(shot)->z = vec.z + pos.z;

        bomber_shot_list_add(shot);
        game->ryo = ryo - 1;
        SdSet(0x22D);
    }
}
