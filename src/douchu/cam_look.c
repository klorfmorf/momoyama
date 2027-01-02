/*
 * Author: Makoto Yamaguchi
 */

#include "douchu/cam_look.h"
#include "math_types.h"
#include "memory_map.h"
#include "douchu/cam_main.h"
#include "douchu/cam_mode.h"
#include "douchu/cam_update.h"
#include "douchu/pl_act.h"
#include "douchu/pl_init.h"
#include "douchu/pl_interact.h"
#include "douchu/pl_move.h"
#include "enemy/ene_talk.h"
#include "sys/anime.h"
#include "sys/gfx_data.h"
#include "sys/math.h"
#include "sys/scenario.h"
#include "sys/sys.h"
#include "sys/trig.h"
#include "gfx/ebisumaru/ebisumaru.h"
#include "gfx/goemon/goemon.h"
#include "gfx/sasuke/sasuke.h"
#include "gfx/yae/yae.h"

// clang-format off

// <<<<< data >>>>>
unsigned int g_cam_look_joy_cam_parts_1[] = {
    (unsigned int) g_goemon_head_dl,
    0,
};

unsigned int g_cam_look_joy_cam_parts_2[] = {
    (unsigned int) g_ebisumaru_head_dl,
    (unsigned int) g_ebisumaru_head_2_dl,
    0,
};

unsigned int g_cam_look_joy_cam_parts_3[] = {
    (unsigned int) g_sasuke_head_dl,
    (unsigned int) g_sasuke_head_2_dl,
    (unsigned int) g_sasuke_head_3_dl,
    0,
};

unsigned int g_cam_look_joy_cam_parts_4[] = {
    (unsigned int) g_yae_head_dl,
    (unsigned int) g_yae_head_2_dl,
    (unsigned int) g_yae_head_3_dl,
    (unsigned int) g_yae_head_4_dl,
    (unsigned int) g_yae_head_5_dl,
    (unsigned int) g_yae_head_6_dl,
    (unsigned int) g_yae_head_7_dl,
    0,
};

unsigned int g_cam_look_joy_cam_parts_5[] = {
    (unsigned int) g_goemon_isshoku_head_dl,
    0,
};

unsigned int *g_cam_look_joy_cam_part_lists[] = {
    g_cam_look_joy_cam_parts_1,
    g_cam_look_joy_cam_parts_2,
    g_cam_look_joy_cam_parts_3,
    g_cam_look_joy_cam_parts_4,
    g_cam_look_joy_cam_parts_5,
};

unsigned int g_cam_look_joy_cam_model_ids[] = {
    (unsigned int) g_goemon_joy_cam_head,
    (unsigned int) g_ebisumaru_joy_cam_head,
    (unsigned int) g_sasuke_joy_cam_head,
    (unsigned int) g_yae_joy_cam_head,
    (unsigned int) g_goemon_isshoku_head_dl,
};

LookLimits g_cam_look_limits[4] = {
    { 0xEC00, 0x0800, 0x3000, 0xF000, 0xD000, 0, 0x3000 }, { 0xEC00, 0x0800, 0x3000, 0xF000, 0xD000, 0, 0x3000 },
    { 0xEC00, 0x0200, 0x3000, 0xF000, 0xD000, 0, 0x3000 }, { 0xEC00, 0x0800, 0x3000, 0xF000, 0xD000, 0, 0x3000 },
};

// <<<<< bss >>>>>
unsigned char g_cam_look_joy_cam_saved_draw;

// clang-format on

void cam_look_after(Task *task, ObjSolid *obj)
{
    AnimeCamera *key = (AnimeCamera *)(obj->AModel & ANIME_REF_MASK);

    cam_look_turn_pl_objs(task, key);

    if (obj->hidden == 0) {
        cam_look_check_btns(task, key);

        if (task->Cactive) {
            task->Crequested_mode = task->Cmode = g_cam_update_mode_req;
            // clang-format off
            if (g_cam_update_mode_req) {}
            // clang-format on
            cam_look_joy_cam_show_model();
        }
    }
}

void cam_look_key_orbit(Task *task, unsigned short angle, float offset, float depth)
{
    ObjSolid *obj = (ObjSolid *)task->obj_head;
    AnimeCamera *key = (AnimeCamera *)(obj->AModel & ANIME_REF_MASK);
    float limit;
    float step[3];
    float move[3];
    float height;
    float length;
    float side;

    step[0] = step[1] = 0.0f;
    step[2] = g_cam_mode_eye_dist;

    limit = trig_sinf(0x800) * g_cam_mode_eye_dist;
    if (limit < 0.1) {
        limit = 0.1f;
    }

    height = g_cam_mode_eye_dist - ABS(g_cam_mode_eye_offset.y);
    length = sqrtf(g_cam_mode_eye_ground_dist * g_cam_mode_eye_ground_dist + height * height);
    step[2] += depth;

    if (offset != 0.0f) {
        float square;
        float width;

        if (length - offset < limit
            && ((g_cam_mode_view_dir.y >= 0.0f) ? 0x8000 : 0) == ((angle - 0x4000) & 0x8000)) {
            if (length < limit) {
                angle = (g_cam_mode_view_dir.y >= 0.0f) ? 0x8000 : 0;
                offset = limit - length;
            } else {
                offset = limit - length;
            }
        }

        square = offset * offset;
        width = sqrtf(g_cam_mode_eye_dist * g_cam_mode_eye_dist - square / 4);
        side = offset * width / g_cam_mode_eye_dist;
        step[2] = g_cam_mode_eye_dist - square / (2 * g_cam_mode_eye_dist);
        step[0] = trig_sinf(angle) * -side;
        step[1] = trig_cosf(angle) * side;
    }

    if (step[2] <= 1.0f) {
        step[2] = 1.0f;
    }
    if (step[2] >= 20000.0f) {
        step[2] = 20000.0f;
    }

    math_dir_to_world((Vec3f *)step, (Vec3f *)move, &g_cam_mode_view_dir);
    move[0] -= g_cam_mode_eye_offset.x;
    move[1] -= g_cam_mode_eye_offset.y;
    move[2] -= g_cam_mode_eye_offset.z;
    g_cam_mode_no_wall_probe = 1;
    cam_mode_key_shift_view(task, key, (Vec3f *)move, NULL, 0x3F00);

    if ((TaskFunc)((unsigned int)task->exec[1] & ~TASK_EXEC_OFF) != cam_mode_update_kotei) {
        if (!(ABS(offset) < 1e-05)) {
            task->Cyaw = g_cam_mode_eye_yaw;
            task->Cpitch = g_cam_mode_eye_pitch;
        }

        task->Cpitch_kept = 1;
    }

    task->Crequested_mode = task->Cmode = g_cam_update_mode_req;
}

void cam_look_check_btns(Task *task, AnimeCamera *key)
{
    float step[3];
    float move[3];
    float last_dist = task->Ctarget_dist;
    unsigned short held;
    unsigned short pressed;
    unsigned short turn;
    unsigned short eighth = 0x2000;
    int can_look;
    float moved;
    int right;
    int left;
    float accel = 2.0f;
    float min_speed = -10.0f;
    float max_speed = 10.0f;

    moved = 0.0f;
    held = g_sys_real.controller_copy.btn_held_down;
    pressed = g_sys_real.controller_copy.btn_pressed;
    turn = 0;

    can_look = cam_look_joy_cam_is_allowed(g_pl_1);
    if (!can_look && task->Cjoy_cam_on) {
        cam_look_joy_cam_exit(task);
    }

    if (!task->Czoom_changed && (held & R_TRIG)) {
        if (task->Czoom_level == 0) {
#ifdef JAPAN_0
            if (held & U_CBUTTONS) {
#else
            if ((pressed & U_CBUTTONS) && g_sys_real.stage_no != 0x1AF) {
#endif

                g_pl_1->Pjoy_cam_req = 1;
                can_look = cam_look_joy_cam_is_allowed(g_pl_1);
                if (can_look && task->Cmode != CAM_MODE_JOY_CAM) {
                    cam_look_joy_cam_enter(task);
                }
            }
        } else if (pressed & U_CBUTTONS) {
            task->Czoom_level--;
            task->Czoom_changed = 1;
        }

        if (pressed & D_CBUTTONS) {
            if (task->Cjoy_cam_on) {
                cam_look_joy_cam_exit(task);
            } else if (task->Czoom_level + 1 < g_cam_main_modes[task->Cmode].zoom_count) {
                task->Czoom_level++;
                task->Czoom_changed = 1;
            }
        }
    }

    if (task->Czoom_changed) {
        if (task->Ctarget_dist != g_cam_main_modes[task->Cmode].zooms[task->Czoom_level].distance) {
            if (g_cam_main_modes[task->Cmode].zooms[task->Czoom_level].distance
                < task->Ctarget_dist) {
                task->Cdist_speed -= accel;

                if (task->Cdist_speed < min_speed) {
                    task->Cdist_speed = min_speed;
                }

                task->Ctarget_dist += task->Cdist_speed;

                if (task->Ctarget_dist
                    <= g_cam_main_modes[task->Cmode].zooms[task->Czoom_level].distance) {
                    task->Ctarget_dist =
                        g_cam_main_modes[task->Cmode].zooms[task->Czoom_level].distance;
                    task->Cdist_speed = 0.0f;
                }
            } else {
                task->Cdist_speed += accel;

                if (task->Cdist_speed > max_speed) {
                    task->Cdist_speed = max_speed;
                }

                task->Ctarget_dist += task->Cdist_speed;

                if (task->Ctarget_dist
                    >= g_cam_main_modes[task->Cmode].zooms[task->Czoom_level].distance) {
                    task->Ctarget_dist =
                        g_cam_main_modes[task->Cmode].zooms[task->Czoom_level].distance;
                    task->Cdist_speed = 0.0f;
                }
            }
        }

        moved = task->Ctarget_dist - last_dist;
    }

    if (moved != 0.0f) {
        step[0] = step[1] = 0.0f;
        step[2] = moved;
        math_dir_to_world((Vec3f *)step, (Vec3f *)move, &g_cam_mode_view_dir);
        cam_mode_key_shift_view(task, key, (Vec3f *)move, NULL, 0);

        if ((TaskFunc)((unsigned int)task->exec[1] & ~TASK_EXEC_OFF) != cam_mode_update_kotei) {
            task->Cpitch = g_cam_mode_eye_pitch;
            task->Cpitch_kept = 1;
        }
    } else {
        task->Czoom_changed = 0;
    }

    if (task->Cturn_dir
        && (unsigned short)(task->Cturn_target_yaw - g_cam_mode_eye_yaw + 0x20) < 0x40) {
        task->Cturn_dir = 0;
    }

    if (held & R_TRIG) {
        if (pressed & L_CBUTTONS) {
            turn = 1;
        }
        if (pressed & R_CBUTTONS) {
            turn |= 2;
        }

        if ((turn & 3) == 0 && (turn & 3) == 3) {
            turn = 0;
        }

        if (turn) {
            task->Cturn_dir = turn;
            right = (turn & 1) ? eighth : 0;
            left = (turn & 2) ? eighth : 0;
            task->Cturn_target_yaw = task->Clook_angle
                                   + ((g_cam_mode_eye_yaw - task->Clook_angle + 0x1000) & 0xE000)
                                   + right - left;
        }
    }
}

int cam_look_joy_cam_is_allowed(Task *task)
{
#ifdef JAPAN_0
    if (!pl_interact_is_in_idle_state(task)) {
        return 0;
    }
    if (task->Ppushed != 0 || task->Pcontrol->vel_len > 0.08) {
#elif defined(JAPAN_1)
    if (!pl_interact_is_in_idle_state(task)) {
        return 0;
    }
    if (task->Ppushed != 0 || task->Pcontrol->vel_len > 0.08 || g_cam_task->Cstill_frames == 0) {
#else
    if (!pl_interact_is_in_idle_state(task) || scenario_is_running() || task->Ppushed != 0
        || task->Pcontrol->vel_len > 0.08 || g_cam_task->Cstill_frames == 0) {
#endif

        return 0;
    }
    return 1;
}

void cam_look_joy_cam_enter(Task *task)
{
    g_pl_init_head_cam_objs[0]->Olook_yaw = g_pl_init_head_cam_objs[0]->Olook_pitch = 0;
    g_pl_init_head_cam_objs[0]->Ostart_view_x = g_cam_main_cam[0].eye.x - g_cam_main_cam[0].at.x;
    g_pl_init_head_cam_objs[0]->Ostart_view_y = g_cam_main_cam[0].eye.y - g_cam_main_cam[0].at.y;
    g_pl_init_head_cam_objs[0]->Ostart_view_z = g_cam_main_cam[0].eye.z - g_cam_main_cam[0].at.z;

#ifndef JAPAN_0
    g_pl_init_head_cam_objs[0]->Ostart_yaw = trig_atan2f(g_cam_main_cam[0].eye.z - g_pl_1_sld->tz,
                                                         g_cam_main_cam[0].eye.x - g_pl_1_sld->tx);
    g_pl_init_head_cam_objs[0]->Ostart_look_scale = g_cam_task->Clook_scale;
#endif

    task->Cjoy_step = 0;
    task->Cjoy_cam_on = 1;
    task->Ctarget_blend_frames = 4;
    ene_talk_lock_input();
}

void cam_look_joy_cam_exit(Task *task)
{
    if (task->Cjoy_step < 2) {
        task->Cjoy_step = 2;
    }
}

void cam_look_turn_pl_objs(Task *task, AnimeCamera *key)
{
    float sin;
    float cos;
    unsigned short angle;

#ifdef JAPAN_0
    if (g_pl_1->Pstate < PL_STATE_HOT_IDLE || g_pl_1->Pstate >= PL_STATE_TIPTOE) {
#else
    if (g_pl_1->Pstate < PL_STATE_HOT_IDLE || g_pl_1->Pstate >= PL_STATE_TIPTOE
        || (g_sys_real.pl_event_mode & 3)) {
#endif

        task->Cidle_face_angle = g_pl_1->Pangle;
        return;
    }

    if (!(task->Cidle_face_angle & 0x400)) {
        angle = pl_move_get_angle_to_point(g_pl_1, key->eye.x, key->eye.y, key->eye.z, &sin, &cos);
        task->Cidle_face_angle = angle | 0x400;
    }

    math_tilt_rotation(&g_pl_follow_obj->rx, &g_pl_1->Pcontrol->up, 0,
                       task->Cidle_face_angle & ANGLE_MASK, 0);
    math_tilt_rotation(&g_pl_1_sld->rx, &g_pl_1->Pcontrol->up, 0,
                       task->Cidle_face_angle & ANGLE_MASK, 0);
    math_tilt_rotation(&g_pl_shadow_obj->rx, &g_pl_1->Pground_normal, 0,
                       task->Cidle_face_angle & ANGLE_MASK, 0);
    task->Cidle_face_angle |= 0x8000;
}

void cam_look_joy_cam_show_model(void)
{
    unsigned int ids[15];
    unsigned short yaw;
    unsigned short pitch;
    unsigned char i;
    unsigned char j;
    unsigned char index;
    unsigned int *parts;

    ids[1] = (unsigned int)g_gfx_data_joy_cam_part_0_dl;
    ids[3] = (unsigned int)g_gfx_data_joy_cam_part_1_dl;
    ids[5] = (unsigned int)g_gfx_data_joy_cam_part_2_dl;
    ids[7] = (unsigned int)g_gfx_data_joy_cam_part_3_dl;
    ids[9] = (unsigned int)g_gfx_data_joy_cam_part_4_dl;
    ids[11] = (unsigned int)g_gfx_data_joy_cam_part_5_dl;
    ids[13] = (unsigned int)g_gfx_data_joy_cam_part_6_dl;

    if (g_cam_task->Cjoy_cam_on == 0) {
        return;
    }

    index = g_pl_1->Pcharacter;
    if (!index && g_pl_1->Pcontrol->jyutu_time) {
        index = 4;
    }

    g_cam_look_joy_cam_saved_draw = g_pl_1_sld->header.pri;
    *g_pl_init_joy_cam_model = *g_pl_1_sld;
    g_pl_init_joy_cam_model->header.next = NULL;

    if (index != 4) {
        g_pl_init_joy_cam_model->AModel = g_cam_look_joy_cam_model_ids[index] + ANIME_KIND_ANIME;
    } else {
        g_pl_init_joy_cam_model->AModel = g_cam_look_joy_cam_model_ids[index] + ANIME_KIND_MODEL;
    }

    parts = g_cam_look_joy_cam_part_lists[index];
    // clang-format off
    for (j = 0, i = 0; parts[i] != 0; i++, j += 2) { ids[j] = parts[i]; }
    // clang-format on
    ids[j] = 0;
    anime_locate_joint(g_pl_init_joy_cam_model, g_pl_1_sld, parts[0]);
    anime_replace_models(g_pl_1_sld, g_pl_1_sld->AModel, ids);
    g_cam_task->Chead_swap_idx = index + 1;
    yaw = pitch = 0;

    if (g_cam_task->Cjoy_step == 1) {
        cam_look_joy_cam_get_angles(&yaw, &pitch);
    }

    cam_look_joy_cam_ease_angles(yaw, pitch);
    cam_look_joy_cam_turn_head(g_pl_init_head_cam_objs[0]->Olook_yaw,
                               g_pl_init_head_cam_objs[0]->Olook_pitch);
    g_pl_init_head_cam_objs[0]->hidden = g_cam_obj->hidden;
    g_pl_init_head_cam_objs[0]->header.pri = 8;
    g_pl_init_head_cam_objs[0]->init_glist = (Gfx *)((unsigned int)g_gfx_data_clear_depth_branch_dl
                                                     | ANIME_GLIST_COPY | ANIME_GLIST_LOOKAT);

    gDPSetColorImage(&g_gfx_data_clear_depth_branch_dl[1], G_IM_FMT_RGBA,
                     g_sys->frame_buf_bits_per_pixel, SCREEN_WIDTH,
                     (unsigned int)g_frame_bufs[g_sys->cur_frame_buf] + 0x80000000);
    osWritebackDCache(&g_gfx_data_clear_depth_branch_dl[1], sizeof(Gfx));

    g_cam_main_head_cam = g_cam_main_cam[0];
    if (g_cam_main_head_cam.near > 15.0f) {
        g_cam_main_head_cam.near = 15.0f;
        g_cam_main_head_cam.far = 2000.0f;
        g_pl_1_sld->header.pri = 9;
        g_pl_init_joy_cam_model->header.pri = g_pl_1_sld->header.pri;
    } else {
        g_pl_init_head_cam_objs[0]->hidden = 1;
    }
}

void cam_look_joy_cam_get_angles(unsigned short *yaw, unsigned short *pitch)
{
    float dir[3];
    float move[3];
    float sin;
    float cos;
    unsigned short facing;
    unsigned short view_yaw;
    unsigned short view_pitch;
    unsigned char character;
    LookLimits *limits;

    character = g_pl_1->Pcharacter;
    sin = trig_sincos(g_pl_1->Pangle, &cos);
    dir[0] = sin;
    dir[2] = cos;
    dir[1] = 0.0f;

    math_plane_to_world((Vec3f *)dir, (Vec3f *)move, &g_pl_1->Pground_normal);
    facing = trig_atan2f(move[0], move[2]);
    view_yaw = trig_atan2f(-g_cam_mode_eye_offset.x, -g_cam_mode_eye_offset.z);
    *yaw = view_yaw - facing;
    view_pitch = trig_atan2f(g_cam_mode_eye_offset.y, g_cam_mode_eye_ground_dist);
    *pitch = view_pitch - (((unsigned short *)&g_pl_1->Pvel_y)[1] << 6);

    if ((*yaw + 0x4000) & 0x8000) {
        *yaw += 0x8000;
        *pitch = -*pitch;
        limits = &g_cam_look_limits[character];
        *pitch += limits->back_pitch;

        if ((short)*pitch < (short)limits->back_low) {
            *pitch = limits->back_low;
        }
        if ((short)*pitch > (short)limits->back_high) {
            *pitch = limits->back_high;
        }
        if ((short)*yaw > (short)limits->back_yaw) {
            *yaw = limits->back_yaw;
        }
        if ((short)*yaw < -(short)limits->back_yaw) {
            *yaw = -limits->back_yaw;
        }
    } else {
        limits = &g_cam_look_limits[character];
        if ((short)*pitch < (short)limits->pitch_low) {
            *pitch = limits->pitch_low;
        }
        if ((short)*pitch > (short)limits->pitch_high) {
            *pitch = limits->pitch_high;
        }
        if ((short)*yaw > (short)limits->yaw_limit) {
            *yaw = limits->yaw_limit;
        }
        if ((short)*yaw < -(short)limits->yaw_limit) {
            *yaw = -limits->yaw_limit;
        }
    }
}

void cam_look_joy_cam_ease_angles(unsigned short yaw, unsigned short pitch)
{
    unsigned short yaw_step = yaw - g_pl_init_head_cam_objs[0]->Olook_yaw;
    unsigned short pitch_step;

    if ((short)yaw_step > 0x200) {
        yaw_step = 0x200;
    }
    if ((short)yaw_step < -0x200) {
        yaw_step = -0x200;
    }

    pitch_step = pitch - g_pl_init_head_cam_objs[0]->Olook_pitch;
    if ((short)pitch_step > 0x100) {
        pitch_step = 0x100;
    }
    if ((short)pitch_step < -0x100) {
        pitch_step = -0x100;
    }

    g_pl_init_head_cam_objs[0]->Olook_yaw += yaw_step;
    g_pl_init_head_cam_objs[0]->Olook_pitch += pitch_step;
}

void cam_look_joy_cam_turn_head(unsigned short yaw, unsigned short pitch)
{
    float rot[4][4];
    float m[4][4];
    unsigned char index;

    math_solid_to_mtx(m, g_pl_1_sld);
    math_mtx_rotate(rot, (pitch >> 6) & ANGLE_MASK, (yaw >> 6) & ANGLE_MASK, 0);
    math_mtx_multiply(m, rot);
    math_mtx_decompose(NULL, NULL, NULL, &g_pl_init_joy_cam_model->rx, &g_pl_init_joy_cam_model->ry,
                       &g_pl_init_joy_cam_model->rz, NULL, NULL, NULL, rot);
    g_pl_init_joy_cam_model->hidden = 0;

    index = g_cam_task->Chead_swap_idx - 1;
    if (index == 3) {
        if ((short)pitch > 0) {
            g_pl_init_joy_cam_model->time = 0.0f;
        } else {
            g_pl_init_joy_cam_model->time =
                (anime_get_frame_count(g_pl_init_joy_cam_model) - 1.0f)
                * ((float)(short)pitch / (short)g_cam_look_limits[index].back_low);
        }
    }
}

void cam_look_joy_cam_hide_model(void)
{
    unsigned int ids[15];
    unsigned char index;
    unsigned int *parts;
    unsigned char i;
    unsigned char j;

    ids[0] = (unsigned int)g_gfx_data_joy_cam_part_0_dl;
    ids[2] = (unsigned int)g_gfx_data_joy_cam_part_1_dl;
    ids[4] = (unsigned int)g_gfx_data_joy_cam_part_2_dl;
    ids[6] = (unsigned int)g_gfx_data_joy_cam_part_3_dl;
    ids[8] = (unsigned int)g_gfx_data_joy_cam_part_4_dl;
    ids[10] = (unsigned int)g_gfx_data_joy_cam_part_5_dl;
    ids[12] = (unsigned int)g_gfx_data_joy_cam_part_6_dl;

    if (g_cam_task->Chead_swap_idx != 0) {
        index = g_cam_task->Chead_swap_idx - 1;
        parts = g_cam_look_joy_cam_part_lists[index];

        // clang-format off
        for (j = 0, i = 0; parts[i] != 0; i++, j += 2) { ids[j + 1] = parts[i]; }
        // clang-format on

        ids[j] = 0;
        anime_replace_models(g_pl_1_sld, g_pl_1_sld->AModel, ids);
        g_pl_1_sld->header.pri = g_cam_look_joy_cam_saved_draw;
    }

    g_cam_task->Chead_swap_idx = 0;
    g_pl_init_joy_cam_model->hidden = 1;
    g_pl_init_head_cam_objs[0]->hidden = g_pl_init_joy_cam_model->hidden;

    if (g_cam_task->Cidle_face_angle & 0x8000) {
        math_tilt_rotation(&g_pl_follow_obj->rx, &g_pl_1->Pcontrol->up, 0, g_pl_1->Pangle, 0);
        math_tilt_rotation(&g_pl_1_sld->rx, &g_pl_1->Pcontrol->up, 0, g_pl_1->Pangle, 0);
    }

    g_cam_task->Cidle_face_angle &= 0x7FFF;
}
