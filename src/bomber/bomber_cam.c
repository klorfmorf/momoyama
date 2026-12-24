/*
 * Author: Takayuki Inoue
 */

#include "bomber/bomber_cam.h"
#include "bomber/bomber.h"
#include "bomber/bomber_util.h"
#include "sys/math.h"
#include "sys/sys.h"
#include "sys/tsk.h"

void bomber_cam_init(Task *task, ObjSolid *obj)
{
    BomberGame *game = BOMBER_WORK(task)->game;

    obj->header.pri = 0;
    game->cam_yaw = 0x134;
    game->cam_pitch = 0;
    game->cam_range = 320.0f;
    bomber_util_cam_set_eye_offset(game);
    bomber_util_cam_set_eye(game);
    tsk_chg_run(bomber_cam_start);
}

void bomber_cam_start(Task *task, ObjSolid *obj)
{
    BomberGame *game = BOMBER_WORK(task)->game;

    bomber_util_cam_save_dist(game);
    bomber_util_cam_set_eye_offset(game);
    bomber_util_cam_set_eye(game);
    game->pl_pitch = 0;
    game->slope_pitch = bomber_util_cam_get_slope(game);

    if (g_sys->stage_nai_no == BOMBER_ROOM_WATER) {
        tsk_chg_run(bomber_cam_clip_water);
    } else {
        tsk_chg_run(bomber_cam_main);
    }
}

void bomber_cam_main(Task *task, ObjSolid *obj)
{
    BomberGame *game = BOMBER_WORK(task)->game;

    bomber_util_cam_follow(game);
    bomber_util_cam_update(game);
    bomber_util_cam_shake(game);
    bomber_util_cam_set_eye(game);
}

void bomber_cam_clip_water(Task *task, ObjSolid *obj)
{
    BomberGame *game;
    float x;
    float y;
    float z;
    float dx;
    float dz;
    float dist;
    float far;
    float screen_x;
    float screen_y;

    tsk_call(bomber_cam_main);
    game = BOMBER_WORK(task)->game;
    dx = game->camera.at.x - game->camera.eye.x;
    dz = game->camera.at.z - game->camera.eye.z;
    dist = sqrtf(dx * dx + dz * dz);
    far = game->camera.far;
    x = far * dx / dist + game->camera.eye.x;
    z = far * dz / dist + game->camera.eye.z;
    y = game->water_y * 0.1;
    math_project_to_screen(&game->camera, x, y, z, &screen_x, &screen_y);
    game->camera.scissor3 = screen_y;
}
