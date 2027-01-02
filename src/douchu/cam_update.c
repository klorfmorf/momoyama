/*
 * Author: Makoto Yamaguchi
 */

#include "douchu/cam_update.h"
#include "math_types.h"
#include "douchu/cam_look.h"
#include "douchu/cam_main.h"
#include "douchu/cam_mode.h"
#include "douchu/pl_init.h"
#include "sys/math.h"
#include "sys/sys.h"
#include "sys/trig.h"

// clang-format off

// <<<<< data >>>>>
unsigned char g_cam_update_obj_hidden = 0;

// <<<<< bss >>>>>
unsigned short g_cam_update_pitch_target;
unsigned char  g_cam_update_mode_req;

// clang-format on

void cam_update_main(Task *task, ObjSolid *obj)
{
    AnimeCamera *motion = (AnimeCamera *)(obj->AModel & ANIME_REF_MASK);

    if (g_cam_obj->hidden != 0) {
        g_cam_update_obj_hidden = g_cam_obj->hidden;
    }

    g_pl_1->Pjoy_cam_req = 0;
    g_cam_mode_pl_move = g_cam_obj->Opl_dist;
    g_cam_obj->Opl_dist = 0.0f;

    if (g_cam_mode_pl_move < 0.0001
        && (g_sys_real.pl_controller[0].stick_magnitude < 0.1
            || ((g_pl_1->Pcontrol->forced_move & 2) && g_pl_1->Pcontrol->forced_speed < 0.1))) {
        if (task->Cstill_frames != 0xFF) {
            task->Cstill_frames++;
        }
    } else {
        task->Cstill_frames = 0;
        task->Clook_scale_target = 0x100;
    }

    cam_mode_update_view(motion);
    g_cam_mode_key_point_yaw = cam_mode_get_point_angle(task, motion);
    g_cam_mode_key_yaw = trig_atan2f(motion->eye.z - motion->at.z, motion->eye.x - motion->at.x);
    task->exec[1] = (TaskFunc)((unsigned int)task->exec[1] & 0xFF7FFFFF);

    if (obj->hidden != 0 || task->Cactive == 0 || g_pl_1->Ptalk_fg >= 4
        || task->exec[2] != cam_look_after) {
        task->exec[1] = (TaskFunc)((unsigned int)task->exec[1] | TASK_EXEC_OFF);
    }

    if (obj->hidden != 0 || task->Cactive == 0 || g_pl_1->Ptalk_fg >= 4) {
        return;
    }

    cam_main_ease_fov(task, motion);

    if ((task->Crequested_mode != task->Ccur_mode || task->Cmode == task->Ccur_mode)
        && task->Crequested_mode != CAM_MODE_NONE) {
        task->Cmode = task->Crequested_mode;
    }

    g_cam_update_mode_req = task->Cmode;

    if (g_pl_1->Pmermaid != 0) {
        task->Cmode = CAM_MODE_SWIM;
    }
    if (task->Cjoy_cam_on != 0) {
        task->Cmode = CAM_MODE_JOY_CAM;
    }

    if (task->Ccur_mode != task->Cmode) {
        cam_main_set_mode(task, task->Cmode);
        task->Cflags = 0;
        task->Czoom_changed = 1;
    } else {
        cam_main_set_mode(task, task->Cmode);
    }

    task->Cunk_03 = 0;
    cam_mode_update_view(motion);
    cam_update_place_key(task, motion);
    cam_mode_update_view(motion);
    cam_update_ease_look_scale(task, motion);
    cam_update_set_pitch(task, motion);
    cam_update_follow_facing(task);

    if (task->exec[1] == NULL || ((unsigned int)task->exec[1] & TASK_EXEC_OFF)
        || task->Cmode == CAM_MODE_JOY_CAM) {
        return;
    }

    cam_mode_key_move(task, motion);
}

int cam_update_place_key(Task *task, AnimeCamera *motion)
{
    float sin;
    float q;
    Vec3f v;
    Vec3f out;
    float scaled;
    float root;
    float target[3];
    float dist;
    float *offset = (float *)((ObjSolid *)task->obj_head)->work;
    unsigned int angle;

    angle = trig_atan2f(240.0f, 289.0f / trig_tanf(motion->fovy));
    scaled = (float)angle * 0.55;
    sin = trig_tanf(scaled);
    dist = task->Clook_scale * (g_cam_mode_eye_dist * sin) / 256;
    v.z = trig_sincosf(task->Clook_angle, &v.x);
    v.y = 0.0f;
    math_normalize(&v);
    math_world_to_dir(&v, &out, &g_cam_mode_view_dir);
    out.z = 0.0f;

    if (task->Cmode != CAM_MODE_JOY_CAM) {
        target[0] = g_pl_follow_obj->tx - motion->eye.x;
        target[1] = (g_pl_follow_obj->ty + g_pl_1_sld->ty) * 0.5 - motion->eye.y + 20.0;
        target[2] = g_pl_follow_obj->tz - motion->eye.z;
    } else {
        target[0] = g_pl_init_joy_cam_model->tx - motion->eye.x;
        target[1] = (g_pl_follow_obj->ty + g_pl_1_sld->ty) * 0.5 - motion->eye.y + 20.0;
        target[2] = g_pl_init_joy_cam_model->tz - motion->eye.z;
    }

    if (task->Clook_angle == task->Csettled_look_angle || task->Clook_blend_frames == 0) {
        offset[0] = out.x;
        offset[1] = out.y;
        task->Clook_blend_frames = 0;
        task->Csettled_look_angle = task->Clook_angle;
    } else {
        offset[0] = offset[0] + (out.x - offset[0]) / (task->Clook_blend_frames + 1.0f);
        offset[1] = offset[1] + (out.y - offset[1]) / (task->Clook_blend_frames + 1.0f);
        task->Clook_blend_frames--;
    }

    root = sqrtf(g_cam_mode_eye_dist * g_cam_mode_eye_dist - dist * dist * 0.25);

    if (ABSF(g_cam_mode_eye_dist) < 0.00001) {
        return 0;
    }

    q = dist * root / g_cam_mode_eye_dist;
    out.x = offset[0] * -q;
    out.y = offset[1] * -q;
    out.z = -dist * dist / (2 * root);

    math_dir_to_world(&out, &v, &g_cam_mode_view_dir);
    target[0] += v.x;
    target[1] += v.y;
    target[2] += v.z;

    if (task->Ctarget_blend_frames != 0) {
        target[0] = (target[0] + g_cam_mode_eye_offset.x) / (task->Ctarget_blend_frames + 1.0f)
                  - g_cam_mode_eye_offset.x;
        target[1] = (target[1] + g_cam_mode_eye_offset.y) / (task->Ctarget_blend_frames + 1.0f)
                  - g_cam_mode_eye_offset.y;
        target[2] = (target[2] + g_cam_mode_eye_offset.z) / (task->Ctarget_blend_frames + 1.0f)
                  - g_cam_mode_eye_offset.z;
        task->Ctarget_blend_frames--;
    }

    v.x = motion->eye.x - motion->at.x;
    v.y = motion->eye.y - motion->at.y;
    v.z = motion->eye.z - motion->at.z;
    g_cam_update_pitch_target = trig_atan2f(v.y, sqrtf(v.z * v.z + v.x * v.x));

    motion->at.x = target[0] + motion->eye.x;
    motion->at.y = target[1] + motion->eye.y;
    motion->at.z = target[2] + motion->eye.z;
    return 0;
}

void cam_update_ease_look_scale(Task *task, AnimeCamera *motion)
{
    if (task->Clook_scale_target < task->Clook_scale) {
        if (task->Clook_scale - task->Clook_scale_target < 16) {
            task->Clook_scale = task->Clook_scale_target;
        } else {
            task->Clook_scale -= 16;
        }
    } else {
        if (task->Clook_scale < task->Clook_scale_target) {
            task->Clook_scale += 2;
        }
        if (task->Clook_scale_target < task->Clook_scale) {
            task->Clook_scale = task->Clook_scale_target;
        }
    }
}

void cam_update_set_pitch(Task *task, AnimeCamera *motion)
{
    Vec3f out;
    Vec3f dir;
    unsigned short angle;

    angle = g_cam_main_modes[task->Cmode].zooms[task->Czoom_level].pitch;

    if (g_pl_1->Pcontrol->water_kind != 0) {
        angle = 0x600;
    }

    task->Cpitch = angle;

    if (task->Cmode != CAM_MODE_JOY_CAM) {
        dir.x = motion->eye.x - g_pl_follow_obj->tx;
        dir.z = motion->eye.z - g_pl_follow_obj->tz;
        dir.y = 0.0f;

        if (math_normalize(&dir)) {
            math_world_to_dir(&g_pl_1->Pfloor_normal, &out, &dir);
            out.x = 0.0f;

#ifdef JAPAN_0
            if (out.z < 0.0f && math_normalize(&out) && task->Pground_kind != 0) {
                angle += trig_atan2f(-out.z, out.y);
            }
#else
            if (out.z < 0.0f) {
                if (math_normalize(&out)) {
                    if (task->Pground_kind != 0) {
                        trig_atan2f(-out.z, out.y);
                    }
                }
            }
#endif
        }
    }

#ifdef JAPAN_0
    if (task->Cpitch_kept == 0 || task->Cpitch < angle) {
        task->Cpitch = angle;
        task->Cpitch_kept = 0;
    }
#else
    cam_update_clamp_pitch(&task->Cpitch);
#endif
}

#ifndef JAPAN_0
void cam_update_clamp_pitch(unsigned short *angle)
{
    if (!(*angle & 0x8000)) {
        if (*angle >= 0x3001) {
            *angle = 0x3000;
        }
    } else if (*angle < 0xDA00) {
        *angle = 0xDA00;
    }
}
#endif

int cam_update_follow_facing(Task *task)
{
    Vec3f vec;
    Vec3f out;
    float speed;
    float abs_speed;
    float cos;
    unsigned short angle;

    trig_sincosf(task->Cpitch, &cos);
    speed = g_cam_mode_eye_dist * cos;
    if (speed < 0.0f) {
        abs_speed = -speed;
    } else {
        abs_speed = speed;
    }

    if (abs_speed < 0.00001) {
        return;
    }

    vec.x = trig_sincos(g_pl_1->Pangle + ANGLE_HALF, &cos);
    vec.z = cos;
    vec.y = 0.0f;
    math_plane_to_world(&vec, &out, &g_pl_1->Pground_normal);

    angle = trig_atan2f(out.z, out.x);
    if ((unsigned short)(angle - task->Clook_angle + 0x800) >= 0x1000
        && (unsigned short)(angle - task->Clast_look_angle + 0x800) < 0x1000) {
        task->Cturn_frames++;
    } else {
        task->Cturn_frames = 0;
    }

    if (task->Cturn_frames >= 5) {
        task->Cturn_frames = 4;
        task->Clook_angle = angle;
        task->Clook_blend_frames = 30;
    }

    task->Clast_look_angle = angle;
}
