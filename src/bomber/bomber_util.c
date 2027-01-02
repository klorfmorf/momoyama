/*
 * Author: Takayuki Inoue
 */

#include "bomber/bomber_util.h"
#include "math_types.h"
#include "bomber/bomber.h"
#include "bomber/bomber_backdrop.h"
#include "bomber/bomber_ball_list.h"
#include "bomber/bomber_bigs.h"
#include "bomber/bomber_cam.h"
#include "bomber/bomber_course.h"
#include "bomber/bomber_course_data.h"
#include "bomber/bomber_dl.h"
#include "bomber/bomber_effects.h"
#include "bomber/bomber_enes.h"
#include "bomber/bomber_gauge.h"
#include "bomber/bomber_hit.h"
#include "bomber/bomber_lights.h"
#include "bomber/bomber_props.h"
#include "bomber/bomber_rock.h"
#include "bomber/bomber_shot_list.h"
#include "bomber/bomber_spray.h"
#include "sys/anime.h"
#include "sys/obj_alloc.h"
#include "sys/okutani.h"
#include "sys/sd_main.h"
#include "sys/sys.h"
#include "sys/trig.h"
#include "sys/tsk.h"
#include "sys/wave_uty.h"
#include "waves/enums.h"

// clang-format off

// <<<<< data >>>>>
unsigned short g_bomber_util_waves_1[13] = { 
    WAVE_IMPACT, WAVE_BOMBER_GAUGE, WAVE_BOMBER_HILL, WAVE_HAIKEI_SUNSET, WAVE_BOMBER_ENEMY, WAVE_BOMBER_PROP, WAVE_BOMBER_BIG, WAVE_MARBLE, WAVE_ROCK, WAVE_BURST, WAVE_BSPARK, WAVE_KSMOKE, 0
};

unsigned short g_bomber_util_waves_2[14] = {
    WAVE_IMPACT, WAVE_BOMBER_GAUGE, WAVE_BOMBER_WATER, WAVE_HAIKEI_SKY, WAVE_BOMBER_ENEMY2, WAVE_BOMBER_PROP2, WAVE_BOMBER_BIG2, WAVE_MARBLE, WAVE_ROCK, WAVE_BURST, WAVE_BSPARK, WAVE_KSMOKE, WAVE_SPRAY, 0,
};

unsigned short g_bomber_util_waves_3[13] = { 
    WAVE_IMPACT, WAVE_BOMBER_GAUGE, WAVE_HAIKEI_HANGAR, WAVE_HAIKEI_SPACE, WAVE_BOMBER_ENEMY3, WAVE_BOMBER_PROP3, WAVE_BOMBER_BIG3, WAVE_MARBLE, WAVE_ROCK, WAVE_BURST, WAVE_BSPARK, WAVE_KSMOKE, 0 };

unsigned short *g_bomber_util_waves[4] = { g_bomber_util_waves_1, g_bomber_util_waves_2, g_bomber_util_waves_3, g_bomber_util_waves_1 };
// clang-format on

void bomber_util_create_course(BomberGame *game)
{
    unsigned char room;
    float z;
    unsigned int *models;
    signed char *kinds;
    unsigned char tile;
    Task *course;
    unsigned short wave;

    room = g_sys->stage_nai_no;
    z = game->scroll_z;
    models = g_bomber_course_data_tiles[room];
    kinds = g_bomber_course_data_kinds[room];
    game->tile_models = models;
    game->tile_kinds = kinds;
    tile = z / 50.0;
    z = tile * 50.0;
    models += kinds[tile];
    wave = g_bomber_util_waves[room][2];
    course =
        tsk_create_model_last(bomber_course_init, *models + ANIME_KIND_MODEL, g_bomber_dl_model,
                              0.0f, 0.0f, z, 0, 0, 0, 0.1f, 0.1f, 0.1f, wave, 0);
    BOMBER_COURSE_WORK(course)->game = game;
}

void bomber_util_add_tile(Task *task, unsigned int addr, float z, unsigned short wave)
{
    ObjSolid *model = (ObjSolid *)obj_alloc_back(task, 2, 1);

    if (model != NULL) {
        model->header.pri = 7;
        model->AModel = addr + ANIME_KIND_MODEL;
        model->init_glist = g_bomber_dl_model;
        model->cull = 0;
        model->tx = 0.0f;
        model->ty = 0.0f;
        model->tz = z;
        model->rx = 0;
        model->ry = 0;
        model->rz = 0;
        model->sx = 0.1f;
        model->sy = 0.1f;
        model->sz = 0.1f;
        model->SegWave[0].wave_no = wave;
        model->SegWave[1].wave_no = 0;
        model->SegWave[3].wave_no = 0;
        model->SegWave[4].wave_no = 0;
        model->SegWave[5].wave_no = 0;
        wave_uty_set_solid_segments(model);
    }
}

float bomber_util_get_ground_y(float z, float margin)
{
    BomberGroundPoint *point;
    int tile;
    unsigned char kind;
    float last_y;
    float last_z;
    float next_z;
    float start_y;
    float end_y;
    float rise;
    float next_y;

    if (z < 0.0f) {
        return 0.0f;
    }

    last_y = 0.0f;
    tile = (int)(z / 500.0f) - 1;
    if (tile >= 0) {
        kind = 0;

        if (tile < g_bomber_course_data_lengths[g_sys->stage_nai_no]) {
            kind = g_bomber_course_data_kinds[g_sys->stage_nai_no][tile];
        }

        point = g_bomber_course_data_ground[g_sys->stage_nai_no][kind];
        while (point->z < 500.0f) {
            point++;
        }

        last_y = point->end_y;
    }

    tile++;
    z -= tile * 500;
    kind = 0;

    if (tile < g_bomber_course_data_lengths[g_sys->stage_nai_no]) {
        kind = g_bomber_course_data_kinds[g_sys->stage_nai_no][tile];
    }

    point = g_bomber_course_data_ground[g_sys->stage_nai_no][kind];
    last_z = 0.0f;

    next_z = point->z;
    while (next_z <= z) {
        last_z = next_z;
        last_y = point->end_y;
        point++;
        next_z = point->z;
    }

    start_y = point->start_y;
    end_y = point->end_y;
    rise = end_y - start_y;

    if (start_y < last_y && z - last_z <= margin) {
        return last_y;
    }

    tile++;
    point++;

    if (next_z >= 500.0f) {
        kind = 0;

        if (tile < g_bomber_course_data_lengths[g_sys->stage_nai_no]) {
            kind = g_bomber_course_data_kinds[g_sys->stage_nai_no][tile];
        }

        point = g_bomber_course_data_ground[g_sys->stage_nai_no][kind];
    }

    next_y = point->start_y;
    if (start_y < next_y && next_z - z < margin) {
        return next_y;
    }

    return (z - last_z) * rise / (next_z - last_z) + start_y;
}

float bomber_util_get_ground_y_scaled(float z, float margin)
{
    return bomber_util_get_ground_y(z * 10.0, margin * 10.0) * 0.1;
}

void bomber_util_create_cam(BomberGame *game)
{
    Gfx *list;
    Task *view;

    game->camera.at.x = 148.0f;
    game->camera.at.y = 10.0f;
    game->camera.at.z = 284.0f;

    if (g_sys->stage_nai_no == BOMBER_ROOM_DEMO) {
        game->camera.at.z += 2660.0;
    }

    game->camera.roll = 0;
    game->camera.fovy = 0x1000;
    game->camera.tex_w = 0x20;
    game->camera.tex_h = 0x20;
    game->camera.flags = 0;
    game->camera.light[0] = 0.0f;
    game->camera.light[1] = 1.0f;
    game->camera.light[2] = 0.0f;
    game->camera.light[3] = 0.0f;
    game->camera.light[4] = 1.0f;
    game->camera.light[5] = 0.0f;
    game->camera.left = 0.0f;
    game->camera.top = 0.0f;
    game->camera.right = 0.0f;
    game->camera.bottom = 0.0f;
    game->camera.near = 5.0f;
    game->camera.far = 300.0f;

    switch (g_sys->stage_nai_no) {
        case BOMBER_ROOM_WATER:
            list = (Gfx *)((unsigned int)g_bomber_dl_clear_1 | ANIME_GLIST_RELOAD);
            game->camera.scissor0 = 0;
            game->camera.scissor1 = 16;
            game->camera.scissor2 = 320;
            game->camera.scissor3 = 120;
            break;

        case BOMBER_ROOM_HANGAR:
            list = (Gfx *)((unsigned int)g_bomber_dl_clear_2 | ANIME_GLIST_RELOAD);
            game->camera.scissor0 = 0;
            game->camera.scissor1 = 16;
            game->camera.scissor2 = 320;
            game->camera.scissor3 = 224;
            break;

        default:
            list = (Gfx *)((unsigned int)g_bomber_dl_clear | ANIME_GLIST_RELOAD);
            game->camera.scissor0 = 0;
            game->camera.scissor1 = 16;
            game->camera.scissor2 = 320;
            game->camera.scissor3 = 224;
    }

    view = tsk_create_model_last(bomber_cam_init, (unsigned int)&game->camera + ANIME_KIND_CAMERA,
                                 list, 0.0f, 0.0f, 0.0f, 0, 0, 0, 1.0f, 1.0f, 1.0f, 0, 0);
    BOMBER_WORK(view)->game = game;
}

void bomber_util_cam_save_dist(BomberGame *game)
{
    game->cam_dist = game->camera.at.z - game->scroll_z;
    game->cam_height = 10.0f;
}

void bomber_util_cam_follow(BomberGame *game)
{
    float ground;

    game->camera.at.z = game->scroll_z + game->cam_dist;
    ground = bomber_util_get_ground_y_scaled(game->camera.at.z, 0.0f);
    if (ground < 0.0f) {
        ground = 0.0f;
    }

    game->camera.at.y = game->cam_height + ground;
    game->camera.at.x = 148.0f;
}

void bomber_util_cam_shake(BomberGame *game)
{
    unsigned short timer = game->shake_timer;
    unsigned short count;
    unsigned short length;
    unsigned short period;
    unsigned short elapsed;
    unsigned short swing;

    float size;
    unsigned short phase;
    unsigned short shaking;

    if (timer) {
        count = game->shake_count;
        length = game->shake_length;
        game->shake_timer = --timer;
        period = length / count;
        elapsed = length - timer;
        swing = elapsed / period;
        phase = elapsed % period;
        size = game->shake_size * (count - swing);
        size /= count;

        period = period >> 1;
        if (period < phase) {
            phase = period - phase + period;
        }

        size = phase * size / period;
        game->camera.at.y += size;
    }

    game->flags &= ~BOMBER_GAME_SHAKING;
    shaking = (timer > 0) << 3;
    game->flags |= shaking;
}

void bomber_util_set_pl_pitch(Task *task, BomberGame *game)
{
    float ground;
    float height;
    float z = BOMBER_WORK(task)->z * 0.1;
    float y = BOMBER_WORK(task)->y * 0.1;

    ground = bomber_util_get_ground_y_scaled(z, 0.0f);
    if (ground < 0.0f) {
        ground = 0.0f;
    }
    if (y < 0.0f) {
        y = ground;
    }

    height = ground - y;
    game->pl_pitch = (trig_atan2f(height, sqrtf(160000.0 - height * height)) + 8) >> 4;
}

void bomber_util_cam_update(BomberGame *game)
{
    float range;
    float z;
    float y;
    float length;
    float cosine;
    unsigned short pitch;
    float angle;
    unsigned short slope;

    pitch = bomber_util_cam_get_slope(game);
    slope = game->slope_pitch;
    if (((short)(pitch - slope + 8) & 0xFFF) > 16) {
        pitch += 0x800 - slope;
        pitch &= 0xFFF;
        pitch = slope + (((pitch - 0x800 >= 0) << 1) - 1) * 8;
        pitch &= 0xFFF;
    }

    game->slope_pitch = pitch;
    range = game->cam_range;
    angle = pitch * M_PI / 2048;
    y = __sinf(angle) * range;
    cosine = __cosf(angle);
    game->camera.at.y = game->cam_ground_y + y + game->cam_height;
    game->camera.at.z = game->cam_ground_z + cosine * range;
    bomber_util_cam_set_eye_offset(game);

    if (pitch) {
        z = game->eye_offset_z;
        y = game->eye_offset_y;
        pitch += (trig_atan2f(y, z) + 8) >> 4;
        length = sqrtf(y * y + z * z);
        angle = pitch * M_PI / 2048;
        game->eye_offset_z = __cosf(angle) * length;
        game->eye_offset_y = __sinf(angle) * length;
    }
}

unsigned short bomber_util_cam_get_slope(BomberGame *game)
{
    float behind = game->cam_range;
    float z = game->camera.at.z - behind;
    float ahead_z;
    float dy;
    float dz;
    float y;
    float ahead_y;

    game->cam_ground_z = z;
    z += -2.5;

    y = bomber_util_get_ground_y_scaled(z, 0.0f);
    if (y < 0.0f) {
        y = 0.0f;
    }

    game->cam_ground_y = y;
    ahead_z = z + 100.0;
    ahead_y = bomber_util_get_ground_y_scaled(ahead_z, 0.0f);
    if (ahead_y < 0.0f) {
        ahead_y = 0.0f;
    }

    dy = ahead_y - y;
    dz = ahead_z - z;
    return (trig_atan2f(dy, dz) + 8) >> 4;
}

void bomber_util_cam_set_eye_offset(BomberGame *game)
{
    float dist = game->cam_range;
    unsigned int pitch = game->cam_pitch;
    float sine;
    float cosine;

    pitch += game->pl_pitch;
    sine = __sinf((pitch & 0xFFF) * M_PI / 2048);
    game->eye_offset_y = dist * sine;
    dist *= __cosf((pitch & 0xFFF) * M_PI / 2048);
    sine = __sinf(game->cam_yaw * M_PI / 2048);
    game->eye_offset_x = dist * sine;
    cosine = __cosf(game->cam_yaw * M_PI / 2048);
    game->eye_offset_z = dist * cosine;
}

void bomber_util_cam_set_eye(BomberGame *game)
{
    game->camera.eye.x = game->camera.at.x - game->eye_offset_x;
    game->camera.eye.y = game->camera.at.y - game->eye_offset_y;
    game->camera.eye.z = game->camera.at.z - game->eye_offset_z;
}

void bomber_util_create_backdrop(BomberGame *game)
{
    Task *actor = tsk_create_last(bomber_backdrop_init, 0);

    BOMBER_WORK(actor)->game = game;
}

void bomber_util_create_lights(BomberGame *game)
{
    Task *actor = tsk_create_last(bomber_lights_init, 0);

    BOMBER_WORK(actor)->game = game;
}

void bomber_util_add_light(Task *task, BomberLight *light)
{
    BomberGame *game = BOMBER_WORK(task)->game;
    ObjSolid *node;
    unsigned char i;
    int bit;

    i = 0;

    do {
        bit = 1 << i;
        if (!(game->light_bits & bit)) {
            node = (ObjSolid *)obj_alloc_back(task, 2, 1);
            if (node != NULL) {
                game->lights[i] = *light;
                node->AModel = (unsigned int)&game->lights[i] + ANIME_KIND_LIGHT;
                node->init_glist = NULL;
                node->header.pri = 0;
                game->light_bits |= bit;
            }

            return;
        }

        i++;
    } while (i != 4);
}

unsigned char bomber_util_get_faded(unsigned char value, short level, short length,
                                    unsigned char mode)
{
    unsigned char result;

    if (mode) {
    }
    result = (unsigned int)(value * 4 - value * 3 * level / length) >> 2;
    return result;
}

void bomber_util_create_shots(BomberGame *game)
{
    Task *actor = tsk_create_last(bomber_shot_list_init, 0);

    BOMBER_WORK(actor)->game = game;
    game->shots = actor;
}

void bomber_util_create_enemies(BomberGame *game)
{
    Task *actor = tsk_create_last(bomber_enes_init, 0);

    BOMBER_WORK(actor)->game = game;
}

void bomber_util_create_balls(BomberGame *game)
{
    Task *actor = tsk_create_last(bomber_ball_list_init, 0);

    BOMBER_WORK(actor)->game = game;
    game->balls = actor;
}

void bomber_util_create_props(BomberGame *game)
{
    Task *spawner = tsk_create_last(bomber_props_init, 0);

    BOMBER_SPAWNER_WORK(spawner)->game = game;
}

void bomber_util_create_bigs(BomberGame *game)
{
    Task *spawner = tsk_create_last(bomber_bigs_init, 0);

    BOMBER_SPAWNER_WORK(spawner)->game = game;
}

void bomber_util_create_effects(BomberGame *game)
{
    Task *actor = tsk_create_last(bomber_effects_idle, 0);

    BOMBER_WORK(actor)->game = game;
    game->effects = actor;
}

void bomber_util_create_hit(BomberGame *game)
{
    Task *actor = tsk_create_last(bomber_hit_main, 0);

    BOMBER_WORK(actor)->game = game;
}

void bomber_util_create_gauge(BomberGame *game)
{
    Task *actor = (Task *)tsk_create_model_last(bomber_gauge_init, 0, NULL, 0.0f, 0.0f, 0.0f, 0, 0,
                                                0, 0.0f, 0.0f, 0.0f, 0, 0);

    BOMBER_WORK(actor)->game = game;
}

short bomber_util_stick_to_step(short value, unsigned short dead, unsigned short max,
                                unsigned short steps)
{
    unsigned char positive = value > 0;

    if (positive == 0) {
        value = -value;
    }

    value -= dead;

    if (value < 0) {
        return 0;
    }

    if (--steps) {
        steps = max / steps;

        if (value > max) {
            value = max;
        }

        value = value / steps + 1;
        return value * (positive * 2 - 1);
    }

    return positive * 2 - 1;
}

int bomber_util_get_scroll_speed(BomberGame *game, float z)
{
    int base = game->distance - 3180000;

    base -= 80000;
    return ((int)(z * 1000.0f) - base + 4000) / 8000 * 800.0 + 16000.0;
}

float bomber_util_stick_to_pos(BomberGame *game, short value)
{
    return bomber_util_step_to_pos(game, bomber_util_stick_to_step(value, 6, 63, 10));
}

float bomber_util_step_to_pos(BomberGame *game, int step)
{
    int position = game->distance + game->speed - 3180000;

    position += step * 8000;
    return position / 1000.0f;
}

void bomber_util_steer(Task *task, BomberGame *game)
{
    unsigned char controller = game->controller;

    bomber_util_steer_by_stick(task, game, g_sys->controller[controller].stick_raw_x,
                               g_sys->controller[controller].stick_raw_y);
}

void bomber_util_steer_by_stick(Task *task, BomberGame *game, short stick_x, short stick_y)
{
    int speed;
    int move;
    float target;
    int pos;
    int dir;
    int lane;
    int target_z;
    int size;

    move = bomber_util_stick_to_speed(stick_y);
    speed = bomber_util_get_scroll_speed(game, BOMBER_WORK(task)->z);
    game->speed = speed;
    move -= speed;
    target = bomber_util_stick_to_pos(game, stick_y);
    pos = BOMBER_WORK(task)->z * 1000.0f;
    pos += speed;

    if (move == 0) {
        move = (((int)(target * 1000.0f) >= pos) * 2 - 1) * 800.0;
    }

    target_z = target * 1000.0f;
    size = move;

    if (move < 0) {
        size = -move;
    }

    if ((unsigned int)(target_z - pos + size) <= (unsigned int)(size * 2)) {
        pos = target_z;
    } else {
        pos += move;
    }

    BOMBER_WORK(task)->z = pos / 1000.0f;
    pos = (int)BOMBER_WORK(task)->x - 100;
    if (pos % 100 != 0) {
        dir = BOMBER_PL_WORK(task)->speed;
        lane = (pos / 100 + (dir >= 0)) * 100;
        if ((unsigned int)(lane - pos + 10) < 20) {
            dir = bomber_util_stick_to_lane_dir(lane, stick_x);
            if (dir != BOMBER_PL_WORK(task)->speed) {
                BOMBER_PL_WORK(task)->speed = 0;
                BOMBER_WORK(task)->x = lane + 100;
                return;
            }
        }

        BOMBER_WORK(task)->x = pos + dir + 100;
    } else {
        dir = bomber_util_stick_to_lane_dir(pos, stick_x);
        BOMBER_PL_WORK(task)->speed = dir;
        BOMBER_WORK(task)->x = pos + dir + 100;
    }
}

int bomber_util_stick_to_speed(short value)
{
    return bomber_util_step_to_speed(bomber_util_stick_to_step(value, 6, 63, 10));
}

int bomber_util_step_to_speed(int step)
{
    return step * 800.0 + 24000.0;
}

int bomber_util_stick_to_lane_dir(int current, short value)
{
    return bomber_util_step_to_lane_dir(current, bomber_util_stick_to_step(value, 50, 40, 1));
}

int bomber_util_step_to_lane_dir(int current, int step)
{
    short level = current / 100 - 1;

    if (level + step == 0) {
        return 0;
    }
    if (level == 0) {
        return -step * 10;
    }

    return -level * 10;
}

void bomber_util_splash(Task *task, BomberGame *game)
{
    Task *effect;
    unsigned char under;
    unsigned char was_under;
    float level;
    float x = BOMBER_WORK(task)->x;
    float z = BOMBER_WORK(task)->z;
    float speed;
    float last_z = BOMBER_WORK(task)->last.z;
    float dist;
    float dx = x - BOMBER_PL_WORK(task)->spray_x;
    float dz = z - BOMBER_PL_WORK(task)->BOMBER_PL_SPRAY_Z;
    double grow;

    dist = sqrtf(dx * dx + dz * dz);

    if (g_sys->stage_nai_no == BOMBER_ROOM_WATER) {
        level = game->water_y;
        under = BOMBER_WORK(task)->y <= level;

        was_under = BOMBER_WORK(task)->last.y <= level;
        if (under | was_under) {
            effect = BOMBER_PL_WORK(task)->spray;
            effect = bomber_spray_hold(task, effect, 0);
            BOMBER_PL_WORK(task)->spray = effect;

            if (under & was_under) {
                if (dist < 50.0f) {
                    return;
                }

                speed = (double)(z - last_z) / 16;
                grow = speed * 0.5;
                bomber_spray_add(effect,
                                 (((okutani_rand(40) + 2) & ~3) + 20) * ((speed - 1.0f) / 2 + 1.0f),
                                 grow, 0xEF, 0xFF, 0xFF, 0, 0xA, 0x50, 0x93, 0x20, x, level, z,
                                 0.0f, 0.0f, 0.0f);
            } else {
                bomber_spray_add(effect, 120.0f, 1.0f, 0xEF, 0xFF, 0xFF, 0, 0xA, 0x50, 0x93, 0x20,
                                 x, level, z, 0.0f, 0.0f, 0.0f);

                if (under) {
                    SdSet(0x29E);
                } else {
                    SdSet(0x29F);
                }
            }
        }

        BOMBER_PL_WORK(task)->spray_x = x;
        BOMBER_PL_WORK(task)->BOMBER_PL_SPRAY_Z = z;
    }
}

unsigned short bomber_util_get_slope_angle(float from, float to)
{
    float from_y = bomber_util_get_ground_y(from, 0.0f);
    float to_y;

    if (from_y < 0.0f) {
        from_y = 0.0f;
    }

    to_y = bomber_util_get_ground_y(to, 0.0f);
    if (to_y < 0.0f) {
        to_y = 0.0f;
    }

    return trig_atan2f(to_y - from_y, to - from);
}

int bomber_util_is_out(Task *task)
{
    BomberGame *game = BOMBER_WORK(task)->game;
    float x = BOMBER_WORK(task)->x + 128.0f;
    int z;
    int back;
    unsigned char out;

    if ((unsigned int)(32767.0f - x) >= 0x8000) {
        return 1;
    }
    if (BOMBER_WORK(task)->y < -32767.0f) {
        return 1;
    }

    z = BOMBER_WORK(task)->z * 1000.0f;
    back = game->distance - 4000000;
    z -= back;
    out = (unsigned int)z > 4000000;
    return out;
}

void bomber_util_place_models(Task *task)
{
    float x = BOMBER_WORK(task)->x * 0.1;
    float y = BOMBER_WORK(task)->y * 0.1;
    float z = BOMBER_WORK(task)->z * 0.1;
    ObjSolid *model = (ObjSolid *)task->obj_head;

    do {
        model->tx = x;
        model->ty = y;
        model->tz = z;
        model = (ObjSolid *)model->header.next;
    } while (model != NULL);
}

unsigned char bomber_util_get_depth_pri(float z, Task *task)
{
    BomberGame *game = BOMBER_WORK(task)->game;
    float base = game->scroll_z - 3250.0;
    unsigned char depth;

    z -= base;

    if (z < 0.0f) {
        z = 0.0f;
    }

    depth = z / 500.0f + 1.0f;
    if (depth >= 7) {
        depth = 6;
    }

    return depth;
}

void bomber_util_set_depth_pri(float z, Task *task)
{
    unsigned char depth = bomber_util_get_depth_pri(z, task);
    Obj *node;

    for (node = task->obj_head; node != NULL; node = node->next) {
        node->pri = depth;
    }
}

void bomber_util_seg_anim_start(ObjSolid *obj, unsigned int *images, unsigned char index,
                                unsigned char count, unsigned char delay,
                                unsigned char *default_delay, unsigned short wave_no,
                                unsigned char seg)
{
    unsigned char timer;

    BOMBER_SEG_STEP_COUNT(obj, index) = count;
    BOMBER_SEG_STEP_FRAME(obj, index) = 0;
    BOMBER_SEG_STEP_DELAY(obj, index) = delay;

    timer = delay;
    if (timer == 0) {
        timer = *default_delay;
    }

    BOMBER_SEG_STEP_TIMER(obj, index) = timer;
    bomber_util_seg_anim_load(obj, images[0], index, wave_no, seg);
}

unsigned char bomber_util_seg_anim_step(ObjSolid *obj, unsigned int *images, short index,
                                        unsigned char *delay, unsigned char seg)
{
    unsigned char anim = index;
    unsigned char timer;
    unsigned char frame;
    unsigned char looped;
    unsigned int image;
    unsigned int base;
    unsigned int offset;

    timer = BOMBER_SEG_STEP_SOLID_WORK(obj)->step[anim].timer - 1;
    looped = 0;

    if (timer == 0) {
        frame = BOMBER_SEG_STEP_SOLID_WORK(obj)->step[anim].frame + 1;
        looped = frame >= BOMBER_SEG_STEP_SOLID_WORK(obj)->step[anim].count;
        if (looped) {
            frame = 0;
        }

        BOMBER_SEG_STEP_SOLID_WORK(obj)->step[anim].frame = frame;
        image = images[frame];
        base = BOMBER_SEG_STEP_SOLID_WORK(obj)->step[anim].base;
        offset = image - ((seg << 24) << 1);
        base += offset;
        obj->SegWave[3 + anim].data = base;

        timer = BOMBER_SEG_STEP_SOLID_WORK(obj)->step[anim].delay;
        if (timer == 0) {
            timer = *delay;
        }
    }

    BOMBER_SEG_STEP_SOLID_WORK(obj)->step[anim].timer = timer;
    return looped;
}

void bomber_util_seg_anim_load(ObjSolid *obj, unsigned int image, unsigned char index,
                               unsigned short wave_no, unsigned char seg)
{
    unsigned int base;

    obj->SegWave[3 + index].wave_no = wave_no;
    base = wave_uty_get_addr(wave_no) & 0xBFFFFFFF;
    BOMBER_SEG_STEP_BASE(obj, index) = base;
    obj->SegWave[3 + index].data = (int)base + (int)(image - ((seg << 24) << 1));
}

float bomber_util_get_pl_dist(Task *task, unsigned char along_z)
{
    BomberGame *game = BOMBER_WORK(task)->game;
    Task *player = game->pl;
    float dz = BOMBER_WORK(task)->z;
    float dx;

    dz -= BOMBER_WORK(player)->z;

    if (along_z) {
        return dz < 0.0f ? -dz : dz;
    }

    dx = BOMBER_WORK(task)->x;
    dx -= BOMBER_WORK(player)->x;
    return sqrtf(dx * dx + dz * dz);
}

unsigned char bomber_util_get_pl_lane(Task *task)
{
    BomberGame *game = BOMBER_WORK(task)->game;
    Task *player = game->pl;
    int x = (int)BOMBER_WORK(player)->x - 100;
    unsigned char lane = x / 100;

    if (x % 100 != 0) {
        lane += (BOMBER_PL_WORK(player)->speed >= 0);
    }

    return lane;
}

float bomber_util_get_dist_to_front(Task *task)
{
    BomberGame *game = BOMBER_WORK(task)->game;
    float value = game->distance / 1000.0f;

    return value - BOMBER_WORK(task)->z;
}

Task *bomber_util_create_burst(Task *task, Task *burst, float size, unsigned char count,
                               unsigned char r, unsigned char g, unsigned char b, unsigned char a,
                               float x, float y, float z, float speed, unsigned short yaw_range,
                               unsigned short yaw, unsigned short pitch_range, unsigned short pitch)
{
    unsigned short yaw_step;
    unsigned short pitch_step;
    int change;
    int last_change;
    unsigned char n;
    unsigned char same_sign;
    unsigned int last;
    int col;
    int row;
    int col_step;
    int row_step;
    float puff_size;
    unsigned int puff_yaw;
    unsigned int puff_pitch;
    int jitter;

    burst = bomber_rock_attach(task, burst, 0, r, g, b, a, x, y, z, 0.0f, 0.0f, 0.0f);
    if (burst != NULL) {
        yaw_step = yaw_range;

        if (yaw_range == 0) {
            yaw = okutani_rand(0x400);
            yaw &= 0x3F0;
            yaw_step = 0x400;
        }

        pitch_step = pitch_range;

        if (pitch_range == 0) {
            pitch = okutani_rand(0x400);
            pitch &= 0x3F0;
            pitch_step = 0x400;
        }

        n = okutani_rand(4);
        if (!n) {
            n += 2;
        }

        n += count;
        n -= 2;

        if (!n) {
            n++;
        }

        size = size * count / n;
        count = n;
        last = n - 1;
        col = 0;
        yaw_step /= n;
        pitch_step /= n;
        yaw += yaw_step / 2;
        pitch += pitch_step / 2;
        row = 0;

        if (last != 0) {
            col = okutani_rand(last);
            row = okutani_rand(last);
        }

        col_step = okutani_rand(4);
        row_step = okutani_rand(4);

        if (last / 2 == 0) {
            col_step = (col_step & 1) + 1;
            row_step = (row_step & 1) + 1;
        }

        col_step -= 2;

        if (col_step >= 0) {
            col_step++;
        }

        row_step -= 2;

        if (row_step >= 0) {
            row_step++;
        }

        same_sign = 2;
        last_change = 0;

        do {
            n--;
            jitter = ((okutani_rand(0x20) + 1) >> 1) - 8;
            puff_yaw = yaw_step * jitter / 16;
            puff_yaw = yaw + puff_yaw / 2 + yaw_step * col;
            puff_yaw &= 0x3FF;

            jitter = ((okutani_rand(0x20) + 1) >> 1) - 8;
            puff_pitch = pitch_step * jitter / 16;
            puff_pitch = pitch + puff_pitch / 2 + yaw_step * row;
            puff_pitch &= 0x3FF;
            puff_size = 100.0f;

            change = ((okutani_rand(20) + 1) & ~1) - 10;
            if (change != 0) {
                if ((change ^ last_change) >= 0) {
                    if (same_sign == 0) {
                        change = -change;
                        same_sign = 2;
                    }
                } else {
                    same_sign = 2;
                }

                last_change = change;
                same_sign--;
                puff_size += change;
            }

            puff_size = size * (puff_size / 100.0);
            bomber_rock_add(burst, puff_size, 0, 2, puff_yaw, puff_pitch, speed);
            col += col_step;
            row += row_step;

            if (n * 2 == count) {
                if (!(col_step & 1)) {
                    col -= col_step / 2;
                }
                if (!(row_step & 1)) {
                    row -= row_step / 2;
                }
            }

            if (last < col) {
                if (col < 0) {
                    col = count + col;
                } else {
                    col -= count;
                }
            }

            if (last < row) {
                if (row < 0) {
                    row = count + row;
                } else {
                    row -= count;
                }
            }
        } while (n);
    }

    return burst;
}

Gfx *bomber_util_alloc_dl(Task *task)
{
    BomberGame *game = BOMBER_WORK(task)->game;
    unsigned char i = 128;
    unsigned char word;
    unsigned char bit;
    int mask;
    unsigned int used;

    do {
        i--;
        word = i >> 5;

        bit = i & 0x1F;
        mask = 1 << bit;
        if (!((used = game->dl_used[word]) & mask)) {
            game->dl_used[word] |= mask;
            return game->dls[i];
        }
    } while (i);

    return NULL;
}

void bomber_util_free_dl(Task *task, ObjSolid *obj)
{
    BomberGame *game = BOMBER_WORK(task)->game;
    Gfx *list = (Gfx *)((unsigned int)obj->init_glist & ANIME_ADDR_MASK);
    unsigned char i = 128;
    unsigned char word;
    unsigned char bit;

    do {
        i--;
        if (list == game->dls[i]) {
            word = i >> 5;
            bit = i & 0x1F;
            game->dl_used[word] &= ~(1 << bit);
            return;
        }
    } while (i);
}

void bomber_util_set_water_pri(Task *task, ObjSolid *obj)
{
    BomberGame *game = BOMBER_WORK(task)->game;

    if (g_sys->stage_nai_no == BOMBER_ROOM_WATER) {
        if (game->water_y <= BOMBER_WORK(task)->y) {
            obj->header.pri = 10;
        } else {
            obj->header.pri = 8;
        }
    } else {
        obj->header.pri = 9;
    }
}
