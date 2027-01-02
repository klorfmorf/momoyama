/*
 * Author: unknown
 */

#include "sys/sd_location.h"
#include "math_types.h"
#include "sys/math.h"
#include "sys/okutani.h"
#include "sys/sd_main.h"
#include "sys/trig.h"
#include "sys/tsk.h"

void sd_location_play_solid(unsigned short id, AnimeCamera *camera, ObjSolid *obj)
{
    sd_location_play_pos(id, camera, obj->tx, obj->ty, obj->tz);
}

void sd_location_play_pos(unsigned short id, AnimeCamera *camera, float x, float y, float z)
{
    float screen_x;
    float screen_y;

    if (math_project_to_screen(camera, x, y, z, &screen_x, &screen_y) >= 0.0f) {
        sd_location_play_screen_x(id, screen_x);
    }
}

void sd_location_play_screen_x(unsigned short id, float screen_x)
{
    unsigned short pan = screen_x / 320.0f * 128.0f;

    if (pan <= 0) {
        pan = 1;
    }
    if (pan >= 128) {
        pan = 127;
    }

    SdSetPos(id, pan);
}

void sd_location_play_solid_range(unsigned short id, AnimeCamera *camera, ObjSolid *obj,
                                  float range)
{
    sd_location_play_pos_range(id, camera, obj->tx, obj->ty, obj->tz, range);
}

void sd_location_play_solid_yaw_range(unsigned short id, AnimeCamera *camera, ObjSolid *obj,
                                      float range)
{
    sd_location_play_pos_yaw_range(id, camera, obj->tx, obj->ty, obj->tz, range);
}

void sd_location_play_solid_on_screen(unsigned short id, AnimeCamera *camera, ObjSolid *obj,
                                      float range)
{
    float screen_x;
    float screen_y;

    if (math_project_to_screen(camera, obj->tx, obj->ty, obj->tz, &screen_x, &screen_y) >= 0.0f) {
        if (!(screen_x < 0.0f) && !(320.0f < screen_x) && !(screen_y < 0.0f)
            && !(240.0f < screen_y)) {
            sd_location_play_solid_yaw_range(id, camera, obj, range);
        }
    }
}

void sd_location_play_solid_near_screen(unsigned short id, AnimeCamera *camera, ObjSolid *obj,
                                        float range)
{
    float screen_x;
    float screen_y;

    if (math_project_to_screen(camera, obj->tx, obj->ty, obj->tz, &screen_x, &screen_y) >= 0.0f) {
        if (!(screen_x < -100.0f) && !(420.0f < screen_x) && !(screen_y < -100.0f)
            && !(340.0f < screen_y)) {
            sd_location_play_solid_yaw_range(id, camera, obj, range);
        }
    }
}

void sd_location_play_pos_range(unsigned short id, AnimeCamera *camera, float x, float y, float z,
                                float range)
{
    float dx = x - camera->eye.x;
    float dy = y - camera->eye.y;
    float dz = z - camera->eye.z;
    float distance = _nsqrtf(dx * dx + dy * dy + dz * dz) / range;
    float screen_x;
    float screen_y;

    if (math_project_to_screen(camera, x, y, z, &screen_x, &screen_y) >= 0.0f) {
        if (screen_x < 0.0f) {
            screen_x = 0.0f;
        }
        if (320.0f < screen_x) {
            screen_x = 320.0f;
        }

        sd_location_play_screen_x_range(id, screen_x, distance);
    }
}

void sd_location_play_pos_yaw_range(unsigned short id, AnimeCamera *camera, float x, float y,
                                    float z, float range)
{
    sd_location_play_pos_yaw_range_2(id, camera, x, y, z, range);
}

void sd_location_play_screen_x_range(unsigned short id, float screen_x, float distance)
{
    unsigned char volume;
    float pan;

    if (distance < 0.0f) {
        distance = 0.0f;
    }
    if (distance > 1.0) {
        distance = 1.0f;
    }

    volume = 255.0f - distance * 159.0f;
    if (volume >= 0x30) {
        pan = screen_x / 320.0f * 128.0f;
        if (pan < 1.0f) {
            pan = 1.0f;
        }
        if (127.0f < pan) {
            pan = 127.0f;
        }

        SdSetPosVol(id, pan, volume);
    }
}

void sd_location_main(Task *task, Obj *obj)
{
    SdTaskWork *L = SD_TASK_WORK(task);
    float dx = L->solid->tx - L->camera->eye.x;
    float dy = L->solid->ty - L->camera->eye.y;
    float dz = L->solid->tz - L->camera->eye.z;
    float distance = _nsqrtf(dx * dx + dy * dy + dz * dz) / L->range;
    float volume;
    float pan;
    unsigned short angle;
    unsigned short view_yaw;

    if (distance < 0.0f) {
        distance = 0.0f;
    }
    if (distance > 1.0) {
        distance = 1.0f;
    }

    view_yaw =
        okutani_angle_to(L->camera->at.x, L->camera->at.z, L->camera->eye.x, L->camera->eye.z);
    angle = (okutani_angle_to(L->solid->tx, L->solid->tz, L->camera->eye.x, L->camera->eye.z)
             - view_yaw)
          & ANGLE_MASK;
    pan = trig_sin(angle) * 64.0f + 64.0f;
    volume = 255.0f - distance * 159.0f;

    if (pan < 1.0f) {
        pan = 1.0f;
    }
    if (127.0f < pan) {
        pan = 127.0f;
    }

    SdParamChange(L->sd_id, volume, pan);
}

int sd_location_stop(Task *task)
{
    SdTaskWork *L = SD_TASK_WORK(task);

    SdSet(L->sd_id | SD_SE_FADE_OUT);
    tsk_kill_with_children(task);
    return 0;
}

Task *sd_location_create(Task *parent, unsigned short id, AnimeCamera *camera, ObjSolid *obj,
                         float range)
{
    Task *task = tsk_create_last_from(parent, sd_location_main, 0);
    SdTaskWork *L;

    if (task == NULL) {
        return NULL;
    }

    L = SD_TASK_WORK(task);
    L->sd_id = id;
    L->camera = camera;
    L->solid = obj;
    L->range = range;
    SdSet(L->sd_id);

    return task;
}

void sd_location_play_solid_yaw(unsigned short id, AnimeCamera *camera, ObjSolid *obj)
{
    sd_location_play_pos_yaw(id, camera, obj->tx, obj->ty, obj->tz);
}

void sd_location_play_pos_yaw(unsigned short id, AnimeCamera *camera, float x, float y, float z)
{
    int yaw;
    int diff;
    float sine;
    float pan;
    unsigned short angle;
    unsigned short view_yaw;

    view_yaw = okutani_angle_to(camera->at.x, camera->at.z, camera->eye.x, camera->eye.z);
    yaw = okutani_angle_to(x, z, camera->eye.x, camera->eye.z);
    diff = yaw - view_yaw;

    angle = diff & ANGLE_MASK;
    sine = trig_sin(angle);
    pan = sine * 64.0f + 64.0f;
    if (pan < 1.0f) {
        pan = 1.0f;
    }
    if (127.0f < pan) {
        pan = 127.0f;
    }

    SdSetPos(id, pan);
}

void sd_location_play_solid_yaw_range_2(unsigned short id, AnimeCamera *camera, ObjSolid *obj,
                                        float range)
{
    sd_location_play_pos_yaw_range_2(id, camera, obj->tx, obj->ty, obj->tz, range);
}

void sd_location_play_pos_yaw_range_2(unsigned short id, AnimeCamera *camera, float x, float y,
                                      float z, float range)
{
    float dx = x - camera->eye.x;
    float dy = y - camera->eye.y;
    float dz = z - camera->eye.z;
    float distance = _nsqrtf(dx * dx + dy * dy + dz * dz) / range;
    float volume;
    float pan;
    unsigned short angle;
    unsigned short view_yaw;

    if (distance < 0.0f) {
        distance = 0.0f;
    }
    if (distance > 1.0) {
        distance = 1.0f;
    }

    volume = 255.0f - distance * 159.0f;
    view_yaw = okutani_angle_to(camera->at.x, camera->at.z, camera->eye.x, camera->eye.z);
    angle = (okutani_angle_to(x, z, camera->eye.x, camera->eye.z) - view_yaw) & ANGLE_MASK;
    pan = trig_sin(angle) * 64.0f + 64.0f;
    if (pan < 1.0f) {
        pan = 1.0f;
    }
    if (127.0f < pan) {
        pan = 127.0f;
    }
    if (angle > ANGLE_QUARTER && angle < ANGLE_FULL - ANGLE_QUARTER) {
        volume = 255 - (unsigned char)(distance * 1.1 * 159.0);
    }

    SdSetPosVol(id, pan, volume);
}
