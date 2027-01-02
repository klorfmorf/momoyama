/*
 * Author: Osamu Maruyama (possible)
 */

#include "enemy_tlb/ene_wact31.h"
#include "math_types.h"
#include "save_flags.h"
#include "enemy_tlb/door.h"
#include "douchu/cam_main.h"
#include "douchu/pl_init.h"
#include "enemy/ene_common.h"
#include "enemy/ene_move.h"
#include "enemy/ene_util.h"
#include "enemy/ene_util_2.h"
#include "enemy/ocs_player.h"
#include "sys/amem.h"
#include "sys/anime.h"
#include "sys/dracam.h"
#include "sys/flag.h"
#include "sys/math.h"
#include "sys/sd_location.h"
#include "sys/sd_main.h"
#include "sys/sys.h"
#include "sys/trig.h"
#include "sys/tsk.h"
#include "sys/vram.h"
#include "sys/wave_uty.h"
#include "waves/enums.h"
#include "gfx/birriyard_ball/birriyard_ball.h"

// clang-format off

// <<<<< data >>>>>
short g_ene_wact31_birriyard_pockets[] = {
    -70, 250,
    -70, 0,
    -70, -250,
    260, 250,
    260, 0,
    260, -250,
    POCKET_END, POCKET_END,
};
// clang-format on

void birriyard_main(Task *task, ObjSolid *obj)
{
    Task **parts;
    Task **others;
    Task *part;
    ObjSolid *part_model;
    ObjSolid *other_model;
    int angle;
    int i;
    int j;

    if (RYU_NEXT_BALL >= 8) {
        task->Eflags_04 = 0;
    }

    parts = task->Ebilliard_balls;

    for (i = 0; i < 8; i++) {
        part = *parts;
        part_model = (ObjSolid *)part->obj_head;

        if (i == RYU_NEXT_BALL) {
            obj->tx = part_model->tx;
            obj->ty = part_model->ty + 15.0f + 10.0f;
            obj->tz = part_model->tz;
            angle = (*ene_move_atan2)(part->Evx, part->Evz);
            part->Evx = (*trig_sin)(angle) * ((float)RYU_BALL_SPEED / 10.0);
            part->Evz = (*trig_cos)(angle) * ((float)RYU_BALL_SPEED / 10.0);
            PRINTF(("kakikae %x eD->Evx %f eD->Evz %f \n", angle, part->Evx, part->Evz));
        }

        others = task->Ebilliard_balls;

        for (j = 0; j < 8; j++) {
            Task *other = *others;

            if (i == j || other->Etimer != 0) {
                others++;
                continue;
            }

            other_model = (ObjSolid *)other->obj_head;
            if (SQ(part_model->tx - other_model->tx) + SQ(part_model->tz - other_model->tz)
                < 900.0f) {
                angle = (*ene_move_atan2)(other_model->tx - part_model->tx,
                                          other_model->tz - part_model->tz);
                other->Evx = (*trig_sin)(angle) * ((float)RYU_BALL_SPEED / 10.0);
                other->Evz = (*trig_cos)(angle) * ((float)RYU_BALL_SPEED / 10.0);

                PRINTF(("kakikae2 %x eD->Evx %f eD->Evz %f \n", angle, other->Evx, other->Evz));
                other->Etimer = 3;
                (*sd_location_play_solid_yaw_range)(0x225, g_cam_main_cam, other_model, 400.0f);
            }

            others++;
        }

        parts++;
    }
}

void birriyard_init(Task *task, ObjSolid *obj)
{
    Task **parts;
    Task *part;
    int i;

    parts = task->Ebilliard_balls = (*amem_alloc)(g_sys->memory_blocks, 0x24);

    for (i = 0; i < 8; i++) {
        part = (*apper_set)(task, 0x1BE, ENE_CATEGORY_ENEMY);
        if (part != NULL) {
            part->Eball_index = i;
            *parts++ = part;
        }
    }

    PRINTF(("Set [birriyard]\n"));
    PRINTF(("sld %x %x\n", part, i));
    PRINTF(("ball mr_p %x size %x\n", task->Ebilliard_balls, 0x24));
    RYU_NEXT_BALL = 0;
    RYU_BALL_SPEED = 10;

    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE;
    task->Etype2 = 446;
    (*ene_util_set_anim)(task, 2, 0.2f, 1);
    (*tsk_chg)(birriyard_main);
}

void birriyard_pocket_idle(Task *task, ObjSolid *obj) {}

void birriyard_pocket_fall(Task *task, ObjSolid *obj)
{
    obj->rx = (task->Etumble_spin_x + obj->rx) & 0x3FF;
    obj->ry = (task->Etumble_spin_y + obj->ry) & 0x3FF;
    obj->rz = (task->Etumble_spin_z + obj->rz) & 0x3FF;
    task->Evy -= 0.28;

    if (obj->ty < -150.0f) {
        task->Eflags_04 = 0;
        obj->tx = obj->tz = 5000.0f;
        g_ene_mgr.dead_count++;
        (*tsk_chg)(birriyard_pocket_idle);
    }
}

void birriyard_pocket_head(Task *task, ObjSolid *obj)
{
    Task *child;

    obj->rx = (task->Etumble_spin_x + obj->rx) & 0x3FF;
    obj->ry = (task->Etumble_spin_y + obj->ry) & 0x3FF;
    obj->rz = (task->Etumble_spin_z + obj->rz) & 0x3FF;

    if ((task->Etimer++ & 3) == 3) {
        child = (*ene_util_create_child)(task, ene_common_sparkle_init, ENE_CATEGORY_EFFECT);
        if (child != NULL) {
            (*ene_util_scale_by)(child, (float)(*ene_util_rand)(10) / 10.0 + 1.5);
        }
    }

    if (!(*ene_move_to_point_xz)(task, task->Etumble_target_x, task->Etumble_target_z, 4.0f)) {
        task->Evx = task->Evy = task->Evz = 0.0f;
        (*sd_location_play_solid_yaw_range)(0x226, g_cam_main_cam, obj, 400.0f);
        (*tsk_chg)(birriyard_pocket_fall);
    }
}

void birriyard_pocket_drop(Task *task, ObjSolid *obj)
{
    Task *child;

    obj->rx = (task->Etumble_spin_x + obj->rx) & 0x3FF;
    obj->ry = (task->Etumble_spin_y + obj->ry) & 0x3FF;
    obj->rz = (task->Etumble_spin_z + obj->rz) & 0x3FF;

    if ((task->Etimer++ & 3) == 3) {
        child = (*ene_util_create_child)(task, ene_common_sparkle_init, ENE_CATEGORY_EFFECT);
        if (child != NULL) {
            (*ene_util_scale_by)(child, (float)(*ene_util_rand)(10) / 10.0 + 1.5);
        }
    }

    task->Evy -= 0.28;

    if (obj->ty < -85.0f) {
        obj->ty = -85.0f;
        task->Evy = 0.0f;
        (*tsk_chg)(birriyard_pocket_head);
    }
}

void birriyard_ball_aim(Task *task, ObjSolid *obj)
{
    Vec3f dir;
    unsigned short rot[3];
    int angle;
    Task **parts;
    Task **others;
    Task *part;
    ObjSolid *part_model;
    ObjSolid *other_model;
    int i;
    int j;
    int best_x;
    int best_z;
    int best;
    int x;
    int z;
    short *pockets;

    pockets = g_ene_wact31_birriyard_pockets;
    best_x = 0;
    best_z = 0;
    best = 99999;

    i = 0;
    while (pockets[i] != 9999) {
        x = pockets[i++];
        z = pockets[i++];
        angle = (*ene_move_atan2)(x - obj->tx, z - obj->tz);
        if (g_pl_1_sld->ry < angle) {
            angle -= g_pl_1_sld->ry;
        } else {
            angle = g_pl_1_sld->ry - angle;
        }

        if (angle > 0x200) {
            angle = 0x400 - angle;
        }

        if (angle < best) {
            best_x = x;
            best_z = z;
            best = angle;
        }
    }

    PRINTF(("Set [birriyard]1 \n"));
    PRINTF(("ball 8 %d %d  \n", best_x, best_z));
    dir.x = best_x - obj->tx;
    dir.y = 0.0f;
    dir.z = best_z - obj->tz;

    (*math_normalize)(&dir);
    task->Etumble_target_x = best_x;
    task->Etumble_target_z = best_z;
    task->Evx = dir.x * 5.0;
    task->Evy = (*sqrtf)(SQ(obj->tx - best_x) + SQ(obj->tz - best_z)) / 200.0;
    task->Evz = dir.z * 5.0;
    PRINTF(("ball 10 vx %f vy %f vz %f \n", task->Evx, task->Evy, task->Evz));
    task->Etumble_spin_x = (*ene_util_rand)(40) & 0x3FF;
    task->Etumble_spin_y = (*ene_util_rand)(40) & 0x3FF;
    task->Etumble_spin_z = (*ene_util_rand)(40) & 0x3FF;
    (*tsk_chg)(birriyard_pocket_drop);
}

void birriyard_ball_roll(Task *task, ObjSolid *obj)
{
    Vec3f dir;
    unsigned short rot[3];
    unsigned short angle;
    Task **parts;
    Task **others;
    Task *part;
    ObjSolid *part_model;
    ObjSolid *other_model;
    int i;
    int j;

    if (task->Etimer != 0) {
        task->Etimer--;
    }

    if (task->Eflags_0c & ENE_STATE_HIT) {
        PRINTF(("ball 4 \n"));

        if (task->Eball_index == RYU_NEXT_BALL) {
            PRINTF(("ball 5 \n"));
            RYU_NEXT_BALL++;
            RYU_BALL_SPEED += 4;
            (*sd_location_play_solid_yaw_range)(0x24F, g_cam_main_cam, obj, 400.0f);

            if (RYU_NEXT_BALL >= 9) {
                PRINTF(("ball 1 \n"));
                (*flag_set)(SAVE_FLAG_GOT_SUPER_PASS);
            }

            (*tsk_chg)(birriyard_ball_aim);
            return;
        }

        task->Eflags_0c &= ~ENE_STATE_HIT;
    }

    angle = ((*ene_move_atan2)(task->Evx, task->Evz) + 0x100) & 0x3FF;
    dir.x = (*trig_sin)(angle);
    dir.y = 0.0f;
    dir.z = (*trig_cos)(angle);

    (*math_normalize)(&dir);
    (*math_tilt_rotation)(rot, &dir.x, 0, task->Eball_roll, 0);
    obj->rx = rot[0];
    obj->ry = rot[1];
    obj->rz = rot[2];
    task->Eball_roll += 16;

    if (obj->tz < -235.0f) {
        obj->tz = -235.0f;
        task->Evz = -task->Evz;
    }

    if (obj->tz > 235.0f) {
        obj->tz = 235.0f;
        task->Evz = -task->Evz;
    }

    if (obj->tx < -65.0f) {
        obj->tx = -65.0f;
        task->Evx = -task->Evx;
    }

    if (obj->tx > 255.0f) {
        obj->tx = 255.0f;
        task->Evx = -task->Evx;
    }
}

void birriyard_ball_init(Task *task, ObjSolid *obj)
{
    int angle;

    (*ene_util_shadow_create)(task, 30, 0);
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_MOVE | ENE_FLAG_HITTABLE
                    | ENE_FLAG_NO_DMG | ENE_FLAG_SHADOW;
    (*ene_util_set_col_size)(task, 20, 7, 7, 0);
    (*ene_util_set_hit_cylinder)(task, 200, 200, 0);
    (*ene_util_set_atk_sphere)(task, 200, 20, 0);

    task->hit_kind = HIT_KIND_BODY;
    (*ene_move_ground_set)(task);
    task->Etype2 = 446;

    switch (task->Eball_index) {
        case 0:
            (*ene_util_set_anim)(task, 0, 0.0f, 2);
            (*ene_util_set_tex)(task, (unsigned int)g_birriyard_ball_tex_1, 3, 2);
            (*ene_util_set_tex)(task, (unsigned int)g_birriyard_ball_tex_5, 4, 2);
            break;

        case 1:
            (*ene_util_set_anim)(task, 1, 0.0f, 2);
            (*ene_util_set_tex)(task, (unsigned int)g_birriyard_ball_tex_1, 3, 2);
            (*ene_util_set_tex)(task, (unsigned int)g_birriyard_ball_tex_5, 4, 2);
            break;

        case 2:
            (*ene_util_set_anim)(task, 0, 0.0f, 2);
            (*ene_util_set_tex)(task, (unsigned int)g_birriyard_ball_tex_2, 3, 2);
            (*ene_util_set_tex)(task, (unsigned int)g_birriyard_ball_tex_6, 4, 2);
            break;

        case 3:
            (*ene_util_set_anim)(task, 1, 0.0f, 2);
            (*ene_util_set_tex)(task, (unsigned int)g_birriyard_ball_tex_2, 3, 2);
            (*ene_util_set_tex)(task, (unsigned int)g_birriyard_ball_tex_6, 4, 2);
            break;

        case 4:
            (*ene_util_set_anim)(task, 0, 0.0f, 2);
            (*ene_util_set_tex)(task, (unsigned int)g_birriyard_ball_tex_3, 3, 2);
            (*ene_util_set_tex)(task, (unsigned int)g_birriyard_ball_tex_7, 4, 2);
            break;

        case 5:
            (*ene_util_set_anim)(task, 1, 0.0f, 2);
            (*ene_util_set_tex)(task, (unsigned int)g_birriyard_ball_tex_3, 3, 2);
            (*ene_util_set_tex)(task, (unsigned int)g_birriyard_ball_tex_7, 4, 2);
            break;

        case 6:
            (*ene_util_set_anim)(task, 0, 0.0f, 2);
            (*ene_util_set_tex)(task, (unsigned int)g_birriyard_ball_tex_4, 3, 2);
            (*ene_util_set_tex)(task, (unsigned int)g_birriyard_ball_tex_8, 4, 2);
            break;

        case 7:
            (*ene_util_set_anim)(task, 1, 0.0f, 2);
            (*ene_util_set_tex)(task, (unsigned int)g_birriyard_ball_tex_4, 3, 2);
            (*ene_util_set_tex)(task, (unsigned int)g_birriyard_ball_tex_8, 4, 2);
            break;

        default:
            (*ene_util_set_anim)(task, 1, 0.0f, 2);
            (*ene_util_set_tex)(task, (unsigned int)g_birriyard_ball_tex_4, 3, 2);
            (*ene_util_set_tex)(task, (unsigned int)g_birriyard_ball_tex_8, 4, 2);
            break;
    }

    angle = task->Eball_index << 7;
    task->Evx = (*trig_sin)(angle) * ((float)RYU_BALL_SPEED / 10.0);
    task->Evz = (*trig_cos)(angle) * ((float)RYU_BALL_SPEED / 10.0);

    obj->tx = task->Evx * 50.0f;
    obj->ty += 15.0f;
    obj->tz = task->Evz * 50.0f;

    PRINTF(("ball speed  D->Evx %f D->Evz %f \n", task->Evx, task->Evz));
    (*tsk_chg)(birriyard_ball_roll);
}

void ryu_part_idle(Task *task, ObjSolid *obj) {}

void ryu_part_place(Task *task, int n)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    model->sx = model->sy = model->sz = 1.0f;
    model->tz -= n * 2400;
    task->Etype2 = 432;
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_RIDEABLE;
}

void ryu_part_carry_pl(Task *task)
{
    float m[4][4];
    float turned[3];
    float offset[3];
    unsigned short turn_x;
    unsigned short turn_y;
    unsigned short turn_z;
    ObjSolid *model = (ObjSolid *)task->obj_head;

    if (model == g_pl_1->Pfloor_solid) {
        turn_x = (model->rx - task->Edragon_part_rot_x) & 0x3FF;
        turn_y = (model->ry - task->Edragon_part_rot_y) & 0x3FF;
        turn_z = (model->rz - task->Edragon_part_rot_z) & 0x3FF;

        task->Evx = model->tx - task->Evx;
        task->Evy = model->ty - task->Evy;
        task->Evz = model->tz - task->Evz;

        (*math_mtx_rotate)(m, turn_x, turn_y, turn_z);
        turned[0] = offset[0] = g_pl_1_sld->tx - model->tx;
        turned[1] = offset[1] = g_pl_1_sld->ty - model->ty;
        turned[2] = offset[2] = g_pl_1_sld->tz - model->tz;

        (*ene_util_mtx_rotate_vec)(m, turned);
        g_pl_1->Ppush_x = (turned[0] - offset[0]) + task->Evx;
        g_pl_1->Ppush_y = (turned[1] - offset[1]) + task->Evy;
        g_pl_1->Ppush_z = (turned[2] - offset[2]) + task->Evz;
    }
}

void ryu_part_keep_pose(Task *task)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    task->Evx = model->tx;
    task->Evy = model->ty;
    task->Evz = model->tz;
    task->Edragon_part_rot_x = model->rx & ANGLE_MASK;
    task->Edragon_part_rot_y = model->ry & ANGLE_MASK;
    task->Edragon_part_rot_z = model->rz & ANGLE_MASK;
}

void ryu_check_roll(Task *task)
{
    if (RYU_PHASE == 3) {
        task->Etimer = 0x200;
        (*flag_set_temp)(0);
        (*tsk_chg)(ryu_roll_start);
    }
}

void ryu_sway_body(Task *task)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;
    Task **parts;
    Task *prev;
    Task *part;
    ObjSolid *part_model;
    ObjSolid *prev_model;
    int i;
    int angle;
    float tilt[4][4];
    float turn[4][4];
    Vec3f pos;
    unsigned short rot[3];
    Vec3f scale;

    task->Edragon_phase += 0x180;
    model->rz = task->Edragon_angle / 64;
    parts = task->Edragon_parts;
    prev = *parts;
    part = *++parts;

    for (i = 0; i < 11; i++) {
        ryu_part_keep_pose(part);
        part_model = (ObjSolid *)part->obj_head;
        prev_model = (ObjSolid *)prev->obj_head;
        angle = task->Edragon_sway * (*trig_sinf)(task->Edragon_phase + i * 0x2000);
        part_model->tx = prev_model->tx - (*trig_sinf)(angle) * 240.0f;
        part_model->tz = prev_model->tz - (*trig_cosf)(angle) * 240.0f;
        part_model->ry =
            (*trig_atan2)(part_model->tx - prev_model->tx, prev_model->tz - part_model->tz);

        parts++;
        prev = part;
        part = *parts;
    }

    parts = task->Edragon_parts;
    part = *++parts;

    for (i = 0; i < 11; i++) {
        part_model = (ObjSolid *)part->obj_head;
        part_model->ty =
            (*trig_sinf)(task->Edragon_angle) * (model->tx - part_model->tx) + model->ty;
        part_model->tx =
            (*trig_cosf)(task->Edragon_angle) * (model->tx - part_model->tx) + model->tx;

        (*math_mtx_rotate)(turn, 0, part_model->ry, 0);
        (*math_mtx_rotate)(tilt, 0, 0, task->Edragon_angle / 64);
        (*math_mtx_multiply)(tilt, turn);
        (*math_mtx_decompose)(&pos.x, &pos.y, &pos.z, &rot[0], &rot[1], &rot[2], &scale.x, &scale.y,
                              &scale.z, turn);

        part_model->rx = rot[0];
        part_model->ry = rot[1];
        part_model->rz = rot[2];
        ryu_part_carry_pl(part);

        if (part->Ecol_entry == 5) {
            RYU_PLAYER_X = part_model->tx;
            RYU_PLAYER_Z = part_model->tz;
        }

        part = *++parts;
    }
}

void ryu_roll(Task *task, ObjSolid *obj)
{
    task->Edragon_angle += task->Edragon_angle_speed;
    (*ryu_sway_body)(task);

    if (task->Etimer-- == 0) {
        (*flag_set)(SAVE_FLAG_DRAGON_BEATEN);
    }
}

void ryu_roll_start(Task *task, ObjSolid *obj)
{
    task->Edragon_angle_speed += 4;
    task->Edragon_angle += task->Edragon_angle_speed;
    task->Edragon_sway += 2;
    (*ryu_sway_body)(task);

    if (task->Etimer-- == 0) {
        RYU_PHASE = 4;
        task->Etimer = 0x100;
        (*tsk_chg)(ryu_roll);
    }
}

void ryu_swing_wide(Task *task, ObjSolid *obj)
{
    task->Edragon_angle = (short)((*trig_sin)(task->Edragon_wave) * 7168.0f) & 0xFFFF;
    task->Edragon_wave += 3;
    (*ryu_sway_body)(task);
    (*ryu_check_roll)(task);
}

void ryu_swing(Task *task, ObjSolid *obj)
{
    task->Edragon_angle = (short)((*trig_sin)(task->Edragon_wave++) * 2048.0f) & 0xFFFF;
    (*ryu_sway_body)(task);
    (*ryu_check_roll)(task);

    if ((task->Edragon_wave & 0x1FF) == 0 && RYU_STARTED != 0) {
        task->Etimer = 0;
        (*ene_util_set_anim)(task, 0, 0.25f, 1);
        (*tsk_chg)(ryu_swing_wide);
    }
}

void ryu_rise(Task *task, ObjSolid *obj)
{
    task->Edragon_angle = RYU_RISE;

    if ((task->Edragon_sway += 2) >= 0x400) {
        (*tsk_chg)(ryu_swing);
    } else {
        (*ryu_sway_body)(task);
        (*ryu_check_roll)(task);
    }
}

void ryu_init(Task *task, ObjSolid *obj)
{
    Task **parts;
    Task *child;
    ObjSolid *child_model;
    int i;

    RYU_DRAGON = task;
    PRINTF(("Set [ryu]\n"));
    parts = task->Edragon_parts = (*amem_alloc)(g_sys->memory_blocks, 0x2C);

    for (i = 0; i < 11; i++) {
        *parts++ = NULL;
    }

    parts = task->Edragon_parts;
    *parts++ = task;
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_RIDEABLE;
    task->Ecol_entry = 0;
    (*ene_util_set_anim)(task, 0, 0.1f, 2);
    obj->sx = obj->sy = obj->sz = 1.0f;

    child = (*apper_set)(task, 0x1B4, ENE_CATEGORY_COL);
    if (child != NULL) {
        ryu_part_place(child, 1);
        child->Ecol_entry = 2;
        (*ene_util_set_model)(child, 3);
        *parts++ = child;
    }

    child = (*apper_set)(task, 0x1B4, ENE_CATEGORY_COL);
    if (child != NULL) {
        ryu_part_place(child, 2);
        child->Ecol_entry = 2;
        (*ene_util_set_model)(child, 3);
        *parts++ = child;
    }

    child = (*apper_set)(task, 0x1B4, ENE_CATEGORY_COL);
    if (child != NULL) {
        ryu_part_place(child, 3);
        child->Ecol_entry = 2;
        (*ene_util_set_model)(child, 3);
        *parts++ = child;
    }

    child = (*apper_set)(task, 0x1B4, ENE_CATEGORY_COL);
    if (child != NULL) {
        ryu_part_place(child, 4);
        child->Ecol_entry = 2;
        (*ene_util_set_model)(child, 3);
        *parts++ = child;
    }

    child = (*apper_set)(task, 0x1B4, ENE_CATEGORY_COL);
    if (child != NULL) {
        child->Etype2 = 432;
        (*ene_util_set_anim)(child, 2, 0.25f, 1);
        ryu_part_place(child, 5);
        child->Ecol_entry = 1;
        *parts++ = child;
    }

    child = (*apper_set)(task, 0x1B4, ENE_CATEGORY_COL);
    if (child != NULL) {
        ryu_part_place(child, 6);
        child->Ecol_entry = 2;
        (*ene_util_set_model)(child, 3);
        *parts++ = child;
    }

    child = (*apper_set)(task, 0x1B4, ENE_CATEGORY_COL);
    if (child != NULL) {
        ryu_part_place(child, 7);
        child->Ecol_entry = 2;
        (*ene_util_set_model)(child, 3);
        *parts++ = child;
    }

    child = (*apper_set)(task, 0x1B4, ENE_CATEGORY_COL);
    if (child != NULL) {
        ryu_part_place(child, 8);
        child->Ecol_entry = 3;
        (*ene_util_set_model)(child, 4);
        *parts++ = child;
    }

    child = (*apper_set)(task, 0x1B4, ENE_CATEGORY_COL);
    if (child != NULL) {
        ryu_part_place(child, 9);
        child->Ecol_entry = 4;
        (*ene_util_set_model)(child, 5);
        *parts++ = child;
    }

    child = (*apper_set)(task, 0x1B4, ENE_CATEGORY_COL);
    if (child != NULL) {
        ryu_part_place(child, 10);
        child->Ecol_entry = 5;
        (*ene_util_set_model)(child, 6);
        *parts++ = child;
    }

    child = (*apper_set)(task, 0x1B4, ENE_CATEGORY_COL);
    if (child != NULL) {
        ryu_part_place(child, 11);
        child->Ecol_entry = 6;
        (*ene_util_set_model)(child, 7);
        *parts++ = child;
    }

    task->Edragon_sway = 0x100;
    child = (*ene_util_create_child)(task, kumo_body, ENE_CATEGORY_MAIN);
    if (child != NULL) {
        child->wave.wave_no = WAVE_ENE_WACT31_TLB;
        child->wave.data = (*wave_uty_get_addr)(WAVE_ENE_WACT31_TLB);
        child_model = (ObjSolid *)child->obj_head;
        child_model->tx = obj->tx;
        child_model->ty = obj->ty;
        child_model->tz = obj->tz;
    }

    child = (*ene_util_create_child)(task, ryuteki_init, ENE_CATEGORY_ENEMY);
    if (child != NULL) {
        child->wave.wave_no = WAVE_ENE_WACT31_TLB;
        child->wave.data = (*wave_uty_get_addr)(WAVE_ENE_WACT31_TLB);
        child->Eryuteki_dragon = task;
    }

    child = (*ene_util_create_child)(task, ryu_gene_init, ENE_CATEGORY_MAIN);
    if (child != NULL) {
        child->wave.wave_no = WAVE_ENE_WACT31_TLB;
        child->wave.data = (*wave_uty_get_addr)(WAVE_ENE_WACT31_TLB);
    }

    task->Edragon_sway = 0x100;
    RYU_HEAD->obj_head->pri = 3;
    (*tsk_chg)(ryu_rise);
}

void kumo_body(Task *task, ObjSolid *obj)
{
    int i;
    ObjSolid *cloud;
    float size;
    EneWact31Cloud *clouds;
    float fade;

    PRINTF(("Set [kumo]\n"));
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE;
    task->Eflags_08 = ENE_ATTR_KEEP_RUNNING;
    (*SdSet2)(0x11D);
    clouds = task->Ecloud_clouds = (*amem_alloc)(g_sys->memory_blocks, 20 * sizeof(EneWact31Cloud));
    task->Etype2 = 432;

    for (i = 0; i < 20; i++) {
        cloud = (*ene_util_add_model)(task, 8);
        if (cloud != NULL) {
#ifdef JAPAN_0
            cloud->tx = g_pl_1_sld->tx + 150.0f - (*ene_util_rand)(300);
            cloud->ty = g_pl_1_sld->ty + 150.0f - (*ene_util_rand)(300);
            cloud->tz = g_pl_1_sld->tz + 800.0f;
#else
            cloud->tx = g_pl_1_sld->tx + 150.0f - (*ene_util_rand)(1200);
            cloud->ty = g_pl_1_sld->ty + 150.0f - (*ene_util_rand)(1200);
            cloud->tz = g_pl_1_sld->tz + 800.0f + i * 80;
#endif
            fade = ABS_DIFF(g_pl_1_sld->tz, cloud->tz) / 800.0f;

            size = (float)(*ene_util_rand)(10) * 0.5 + 0.1;
            cloud->rx = ANGLE_BILLBOARD;
            cloud->ry = ANGLE_BILLBOARD;
            cloud->rz = ANGLE_BILLBOARD;

            cloud->sx = cloud->sy = cloud->sz = size;
#ifdef JAPAN_0
            cloud->init_glist =
                (Gfx *)((unsigned int)(*ene_util_obj_env_color_dl)(cloud, 0x80, 0xFF, 0xFF, 0xFF)
                        | ANIME_GLIST_RELOAD);
#else
            cloud->init_glist =
                (Gfx *)((unsigned int)(*ene_util_obj_env_color_dl)(cloud, 0x78, 0xFF, 0xFF, 0xFF)
                        | ANIME_GLIST_RELOAD);
#endif
            clouds[i].speed = (float)(*ene_util_rand)(100) / 5.0 + 10.0;
        }
    }

    (*tsk_chg)(kumo_main);
}

void kumo_main(Task *task, ObjSolid *obj)
{
    ObjSolid *cloud = obj;
    EneWact31Cloud *clouds = task->Ecloud_clouds;
    int i;
    float fade;

    for (i = 0; i < 20; i++) {
        cloud = (ObjSolid *)cloud->header.next;
        cloud->tz -= clouds[i].speed;

        if (ABS_DIFF(g_pl_1_sld->tz, cloud->tz) < 800.0f) {
            fade = ABS_DIFF(g_pl_1_sld->tz, cloud->tz) / 800.0f;
        } else {
            fade = 0;
        }

        if (cloud->tz < g_pl_1_sld->tz - 800.0f) {
            cloud->tx = g_pl_1_sld->tx + 150.0f - (*ene_util_rand)(300);
            cloud->ty = g_pl_1_sld->ty + 150.0f - (*ene_util_rand)(300);
            if (ABS(cloud->tx - obj->tx) < 80.0f && ABS(cloud->ty - obj->ty) < 80.0f) {
                continue;
            }

            cloud->tz = g_pl_1_sld->tz + 800.0f;

            if (RYU_PHASE == 4) {
                cloud->sx = cloud->sy = cloud->sz = (*ene_util_rand)(10) * 0.4 + 0.4;
            } else {
                cloud->sx = cloud->sy = cloud->sz = (*ene_util_rand)(10) * 0.1 + 0.1;
            }

            cloud->rx = ANGLE_BILLBOARD;
            cloud->ry = ANGLE_BILLBOARD;
            cloud->rz = ANGLE_BILLBOARD;
            clouds[i].speed = (float)(*ene_util_rand)(100) / 5.0 + 10.0;
        }
    }
}

void ryuteki_hits(Task *task)
{
    ObjSolid *model;
    int i;
    Task *object;
    ObjSolid *object_model;
    TaskFunc debris_step;

    model = (ObjSolid *)task->obj_head;

    if (task->Eryuteki_hit_timer != 0) {
        task->Eflags_0c &= ~ENE_STATE_HIT;

        if (task->Eryuteki_hit_timer & 2) {
            (*ene_move_tint_dl)(task, 0xC0, 0xFF, 0, 0);
        } else {
            (*ene_move_tint_dl)(task, 0, 0xFF, 0, 0);
        }

        if (task->Eryuteki_hit_timer & 8) {
            model->sx += 0.004;
            model->sy += 0.004;
            model->sz += 0.004;
        } else {
            model->sx -= 0.004;
            model->sy -= 0.004;
            model->sz -= 0.004;
        }

        if (--task->Eryuteki_hit_timer == 0) {
            (*ene_move_tint_dl)(task, 0, 0xFF, 0, 0);
            model->sx = 0.2f;
            model->sy = 0.2f;
            model->sz = 0.2f;
        }
    }

    if (task->Eflags_0c & ENE_STATE_HIT) {
        task->Eflags_0c &= ~ENE_STATE_HIT;

        if (task->Eryuteki_spin == 0) {
            PRINTF(("F341_ryu_bom_start \n"));
            debris_step = (*ene_util_rand)(10) > 5 ? ene_common_explosion_air_init
                                                   : ene_common_explosion_init;
            object = (*ene_util_create_child)(task, debris_step, ENE_CATEGORY_EFFECT);
            if (object != NULL) {
                (*ene_util_scale_by)(object, (float)(*ene_util_rand)(10) / 10.0 + 3.0);
                object->Evz = -0.5f;
                object_model = (ObjSolid *)object->obj_head;
                object_model->tx += (*ene_util_rand)(10) * 10 / 10 - 5;
                object_model->ty += (*ene_util_rand)(10) * 20 / 10 + 10;
                object_model->tz += (*ene_util_rand)(10) * 10 / 10 - 5;
            }

            for (i = 0; i < 5; i++) {
                object = (*ene_util_debris_create)(task);
                if (object != NULL) {
                    object->Ebuf03B[1] = 1;
                }
            }

            if (task->Ehealth-- == 0) {
                RYU_PHASE = 2;
                task->Etimer = 0x80;
                (*ene_move_tint_dl)(task, 0, 0xFF, 0, 0);
                (*flag_set_temp)(0);
                (*SdSet2)(SD_FADE_OUT);
                (*tsk_chg)(ryuteki_dead);
            } else {
                RYU_HEALTH = task->Ehealth;
                RYU_PHASE = 1;
                model->rx += 8;
                task->Eryuteki_hit_timer = 80;
            }
        } else {
            (*sd_location_play_solid_yaw_range)(0x23B, g_cam_main_cam, model, 800.0f);
        }
    }
}

void ryuteki_hang(Task *task)
{
    float m[4][4];
    float offset[3];
    float side_x;
    float side_z;
    Task *object;
    ObjSolid *drop_head;
    ObjSolid *dragon_head;
    ObjSolid *model;

    object = &(*(task->Eryuteki_dragon));
    dragon_head = (ObjSolid *)object->obj_head;
    model = (ObjSolid *)task->obj_head;
    task->Eryuteki_bob_angle += task->Eryuteki_spin / 4;
    model->rz = dragon_head->rz;
    task->Eryuteki_rot_y = model->ry += task->Eryuteki_spin * 2;
    (*math_mtx_rotate)(m, 0, 0, dragon_head->rz);

    offset[0] = (*trig_sin)(task->Eryuteki_bob_angle) * 10.0f;
    offset[1] = 40.0f;
    offset[2] = (*trig_cos)(task->Eryuteki_bob_angle) * 50.0f;

    (*ene_util_mtx_rotate_vec)(m, offset);
    model->tx = offset[0] + dragon_head->tx;
    model->ty = offset[1] + dragon_head->ty;
    model->tz = offset[2] + dragon_head->tz;

    if (model->ry > 0x140 && model->ry < 0x2C0 && ABS(task->Eryuteki_spin) >= 64
        && g_ene_mgr.frame % 3 == 0) {
        object = (*ene_util_create_child)(task, ryuteki_bullet_init, ENE_CATEGORY_BULLET);
        if (object != NULL) {
            object->wave.wave_no = WAVE_ENE_WACT31_TLB;
            object->wave.data = (*wave_uty_get_addr)(WAVE_ENE_WACT31_TLB);
            drop_head = (ObjSolid *)object->obj_head;

            offset[0] = (*trig_sin)(task->Eryuteki_bob_angle) * 10.0f;
            offset[1] = 50.0f;
            offset[2] = (*trig_cos)(task->Eryuteki_bob_angle) * 100.0f;

            (*ene_util_mtx_rotate_vec)(m, offset);
            drop_head->tx = offset[0] + dragon_head->tx;
            drop_head->ty = offset[1] + dragon_head->ty;
            drop_head->tz = offset[2] + dragon_head->tz;

            side_x = (*trig_sin)(model->ry) * -100.0f;
            side_z = (*trig_cos)(model->ry) * 100.0f;
            offset[0] = (*trig_sin)(task->Eryuteki_bob_angle) * 10.0f + side_x;
            offset[1] = 50.0f;
            offset[2] = (*trig_cos)(task->Eryuteki_bob_angle) * 100.0f + side_z;

            (*ene_util_mtx_rotate_vec)(m, offset);
            (*ene_move_to_point)(object, offset[0] + dragon_head->tx, offset[1] + dragon_head->ty,
                                 offset[2] + dragon_head->tz, 2.0f);
        }
    }
}

void ryuteki_init(Task *task, ObjSolid *obj)
{
    Gfx *dl;
    Task *child;

    PRINTF(("カメラセットします\n"));
    PRINTF(("Set [ryuteki]\n"));
    g_ene_mgr.limits[0] = 20;
    g_ene_mgr.limits[1] = 6;
    g_ene_mgr.limits[4] = 5;
    RYU_STARTED = 0;

    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80 | ENE_FLAG_MOVE
                    | ENE_FLAG_BREAK_BY_PLACE | ENE_FLAG_HITTABLE | ENE_FLAG_NO_DMG;
    task->Eryuteki_rot_y = obj->ry;
    RYU_RYUTEKI = task;

    child = (*ene_util_create_child)(task, ryu_cam_init, ENE_CATEGORY_ITEM);
    if (child != NULL) {
        child->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
        child->wave.wave_no = WAVE_ENE_WACT31_TLB;
        child->wave.data = (*wave_uty_get_addr)(WAVE_ENE_WACT31_TLB);
    }

    (*ene_util_set_hit_cylinder)(task, 200, 200, 0);
    task->Etype2 = 432;
    RYU_HEALTH = task->Ehealth = 5;

    task->Eryuteki_bob_angle = 0;
    task->Eryuteki_spin = 0;
    task->Eryuteki_spin_add = 1;

    (*ene_util_set_anim)(task, 9, 0.0f, 2);
    obj->ry = 0x200;
    obj->sx = obj->sy = obj->sz = 0.2f;
    dl = (*ene_move_tint_dl)(task, 0, 0xFF, 0, 0);
    obj->init_glist = (Gfx *)((unsigned int)dl | ANIME_GLIST_RELOAD);
    task->hit_kind = HIT_KIND_BODY;
    (*ene_util_set_atk_sphere)(task, 1000, 100, 0);
    (*tsk_chg)(ryuteki1);
}

void ryuteki1(Task *task, ObjSolid *obj)
{
    if (ABS_DIFF(g_pl_1_sld->tz, obj->tz) < 200.0f) {
        PRINTF(("Set [ryuteki1]\n"));
        (*flag_set)(SAVE_FLAG_DRAGON_FLUTE_REACHED);
        RYU_STARTED = 1;
        (*tsk_chg)(ryuteki_next);
    }

    ryuteki_hang(task);
    task->Eryuteki_hit_timer = 0;
    task->Eryuteki_alpha = 0;
}

void ryuteki_next(Task *task, ObjSolid *obj)
{
    (*tsk_chg)(ryuteki_spin_up);
}

void ryuteki_spin_up(Task *task, ObjSolid *obj)
{
    task->Eryuteki_hit_timer = 0;
    task->Eflags_0c &= ~ENE_STATE_HIT;

    if (task->Eryuteki_alpha < 0xFF) {
        task->Eryuteki_alpha += 3;
    } else {
        task->Eryuteki_alpha = 0xFF;
    }

    (*ene_move_tint_dl)(task, task->Eryuteki_alpha, 0xFF, 0xFF, 0);
    task->Eryuteki_spin += task->Eryuteki_spin_add;

    if (task->Eryuteki_spin > 64 || task->Eryuteki_spin < -64) {
        task->Etimer = 128;
        (*tsk_chg)(ryuteki_spin);
    }

    ryuteki_hang(task);
}

void ryuteki_spin(Task *task, ObjSolid *obj)
{
    if (task->Etimer-- == 0) {
        (*tsk_chg)(ryuteki_spin_down);
    }

    ryuteki_hang(task);
}

void ryuteki_spin_down(Task *task, ObjSolid *obj)
{
    task->Eryuteki_spin -= task->Eryuteki_spin_add;

    if (task->Eryuteki_alpha > 0) {
        task->Eryuteki_alpha -= 3;
    } else {
        task->Eryuteki_alpha = 0;
    }

    (*ene_move_tint_dl)(task, task->Eryuteki_alpha, 0xFF, 0xFF, 0);

    if (task->Eryuteki_spin == 0) {
        task->Eryuteki_spin_add = -task->Eryuteki_spin_add;
        task->Etimer = 80;
        task->Eflags_0c &= ~ENE_STATE_HIT;
        task->Eryuteki_hit_timer = 0;
        (*tsk_chg)(ryuteki_rest);
    }

    ryuteki_hang(task);
}

void ryuteki_rest(Task *task, ObjSolid *obj)
{
    if (task->Etimer-- == 0) {
        task->Eryuteki_alpha = 0;
        (*tsk_chg)(ryuteki_spin_up);
    }

    ryuteki_hang(task);
    ryuteki_hits(task);
}

void ryuteki_dead(Task *task, ObjSolid *obj)
{
    float m[4][4];
    float offset[3];
    ObjSolid *head;
    Task *object;
    float speed;

    obj->sx += 0.0005;
    obj->sy += 0.0005;
    obj->sz += 0.0005;

    object = &(*(task->Eryuteki_dragon));
    head = (ObjSolid *)object->obj_head;
    task->Eryuteki_spin += 4;
    obj->ry += task->Eryuteki_spin;
    obj->rz = head->rz;
    task->Eryuteki_rot_y = obj->ry;
    (*math_mtx_rotate)(m, 0, 0, head->rz);

    offset[0] = 0.0f;
    offset[1] = (task->Etimer & 8) + 36;
    offset[2] = 100.0f;

    (*ene_util_mtx_rotate_vec)(m, offset);
    obj->tx = offset[0] + head->tx;
    obj->ty = offset[1] + head->ty;
    obj->tz = offset[2] + head->tz;

    if (task->Etimer) {
        if (task->Etimer-- % 10 == 0) {
            if ((*ene_util_rand)(100) > 50) {
                object =
                    (*ene_util_create_child)(task, ene_common_explosion_init, ENE_CATEGORY_EFFECT);
                object->Ebuf01H[0] = 1;
            } else {
                object = (*ene_util_create_child)(task, ene_common_explosion_air_init,
                                                  ENE_CATEGORY_EFFECT);
                object->Ebuf01H[0] = 1;
            }

            if ((task->Etimer / 10) & 1) {
                (*SdSet)(0x106);
            } else {
                (*SdSet)(0x10B);
            }

            if (object) {
                (*ene_util_scale_by)(object,
                                     (float)(*ene_util_rand)(10) / 10.0 + (obj->sx * 3 + 2.0));
                speed = -2.0 - (float)(*ene_util_rand)(10) / 10.0;
                object->Evz = speed;

                head = (ObjSolid *)object->obj_head;
                head->tx += (*ene_util_rand)(10) * 10 / 10 - 5;
                head->ty += (*ene_util_rand)(10) * 20 / 10 + 10;
                head->tz += (*ene_util_rand)(10) * 10 / 10 - 5;
            }

            object = (*ene_util_debris_create)(task);
            if (object != NULL) {
                object->Ebuf03B[1] = 2;
            }
        }
    } else {
        object = (*ene_util_explosion_create)(task, EXPLOSION_BIG_GROUND);
        if (object != NULL) {
            (*ene_util_scale_by)(object, 5.0f);
        }

        RYU_PHASE = 3;
        task->Eflags_04 = 0;
        (*SdSet)(0x181);
        (*ene_util_2_fade_create)(task, 0xFF, 0xFF, 0xFF);
        (*tsk_chg)(ryuteki_dead_fade_out);
    }
}

void ryuteki_dead_fade_out(Task *task, ObjSolid *obj)
{
    if (!(*ene_util_2_fade_out_by)(task, 40)) {
        (*tsk_chg)(ryuteki_dead_fade_in);
    }
}

void ryuteki_dead_fade_in(Task *task, ObjSolid *obj)
{
    if (!(*ene_util_2_fade_in_by)(task, 80)) {
        task->Etimer = 5;
        (*tsk_chg)(ryuteki_dead_end);
    }
}

void ryuteki_dead_end(Task *task, ObjSolid *obj)
{
    if (task->Etimer-- == 0) {
        (*tsk_kill_self_and_children)();
    }
}

void ryu_gene_init(Task *task, ObjSolid *obj)
{
    PRINTF(("ryu当たりセットします\n"));

    if ((*flag_test_temp_2)(0)) {
        task->Etimer = 1;
    } else {
        task->Etimer = 0x200;
    }

    (*tsk_chg)(ryu_gene_wait);
}

void ryu_gene_wait(Task *task, ObjSolid *obj)
{
    if (task->Etimer-- == 0) {
        (*tsk_chg)(ryu_gene_main);
    }
}

void ryu_gene_main(Task *task, ObjSolid *obj)
{
    ObjSolid *child_model;
    Task *child;

    if (g_ene_mgr.frame % 80 != 0 || RYU_STARTED != 0 || RYU_ENEMY_COUNT >= 8) {
        return;
    }

    if ((*ene_util_rand)(100) > 40) {
        child = (*ene_util_create_child)(task, ryu_sisigasira_init, ENE_CATEGORY_ENEMY);
        if (child == NULL) {
            return;
        }

        child->wave.wave_no = WAVE_ENE_WACT31_TLB;
        child->wave.data = (*wave_uty_get_addr)(WAVE_ENE_WACT31_TLB);
        RYU_ENEMY_COUNT++;
        child_model = (ObjSolid *)child->obj_head;
        child_model->tx = g_pl_1_sld->tx + (*ene_util_rand)(0x80) - 64.0f;
        child_model->ty = g_pl_1_sld->ty + (*ene_util_rand)(0x80) - 64.0f + 96.0f;
        child_model->tz = g_pl_1_sld->tz + (*ene_util_rand)(0x100) - 128.0f + 256.0f;
    } else {
        child = (*ene_util_create_child)(task, ryu_syansyan_init, ENE_CATEGORY_ENEMY);
        if (child == NULL) {
            return;
        }

        child->wave.wave_no = WAVE_ENE_WACT31_TLB;
        child->wave.data = (*wave_uty_get_addr)(WAVE_ENE_WACT31_TLB);
        RYU_ENEMY_COUNT++;
        child_model = (ObjSolid *)child->obj_head;
        child_model->tx = g_pl_1_sld->tx + (*ene_util_rand)(0x100) - 128.0f;
        child_model->ty = g_pl_1_sld->ty + (*ene_util_rand)(0x100) - 128.0f + 128.0f;
        child_model->tz = g_pl_1_sld->tz + (*ene_util_rand)(0x100) - 128.0f + 256.0f;
    }
}

int ryu_enemy_check_hit(Task *task)
{
    Task *child;

    if (RYU_STARTED != 0 || (task->Eflags_0c & ENE_STATE_GOT_HIT)) {
        child = (*ene_util_create_child)(task,
                                         (*ene_util_rand)(10) >= 6 ? ene_common_explosion_air_init
                                                                   : ene_common_explosion_init,
                                         ENE_CATEGORY_EFFECT);
        if (child != NULL) {
            child->Eflags_08 |= ENE_ATTR_SOUND_106;
            (*ene_util_scale_by)(child, 2.0f);
            child->Evz = -4.0 - (float)(*ene_util_rand)(10) / 10.0;
        }

        task->Eflags_0c |= ENE_STATE_DEAD;
        RYU_ENEMY_COUNT--;
        return 1;
    }

    return 0;
}

void ryu_sisigasira_init(Task *task, ObjSolid *obj)
{
    task->Etype2 = 301;
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_TEX_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK
                    | ENE_FLAG_UNK_80 | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                    | ENE_FLAG_HITTABLE | ENE_FLAG_STAGE_PUSH;
    task->Eflags_08 |= ENE_ATTR_NO_DROP;
    task->Ecut_top_model = 1;
    task->Ecut_bottom_model = 2;
    task->Ecol_mask = ENE_COL_GROUND | ENE_COL_WALL_FRONT;
    task->hit_kind = HIT_KIND_BODY;

    (*ene_util_set_anim)(task, 0, 0.5f, 1);
    (*ocs_player_tex_anim_set)(task, 0, 1.0f, 1);
    (*ene_util_set_col_size)(task, 2, 10, 10, 5);
    (*ene_util_set_hit_cylinder)(task, 300, 200, -40);
    (*ene_util_set_atk_sphere)(task, 10, 10, 0);

    task->Etimer = 100;
    obj->tz = g_pl_1_sld->tz + 256.0f;
    (*ene_util_smoke_in_front)(task, 2.0f);
    (*tsk_chg)(ryu_sisigasira_main);
}

void ryu_sisigasira_main(Task *task, ObjSolid *obj)
{
    Task *child;

    if (ryu_enemy_check_hit(task)) {
        return;
    }

    (*ene_move_swarm_to_pl)(task, 4.0f);
    obj->ry = (*ene_move_atan2)(task->Evx, task->Evz);
    task->Evz = -2.2f;

    if (task->Etimer-- == 0) {
        child = (*ene_util_create_child)(task, ene_common_smoke_init, ENE_CATEGORY_EFFECT);
        if (child != NULL) {
            (*ene_util_scale_by)(child, 2.0f);
        }

        RYU_ENEMY_COUNT--;
        task->Eflags_0c |= ENE_STATE_DEAD;
    }
}

void ryu_syansyan_init(Task *task, ObjSolid *obj)
{
    task->Etype2 = 250;
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_TEX_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK
                    | ENE_FLAG_UNK_80 | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                    | ENE_FLAG_HITTABLE | ENE_FLAG_STAGE_PUSH;
    task->Eflags_08 |= ENE_ATTR_NO_DROP;
    task->Ecol_mask = ENE_COL_GROUND | ENE_COL_WALL_FRONT;

    (*ene_util_set_anim)(task, 0, 0.5f, 1);
    (*ene_util_set_col_size)(task, 2, 10, 10, 5);
    (*ene_util_set_hit_cylinder)(task, 300, 200, -40);
    (*ene_util_set_atk_sphere)(task, 10, 10, 0);

    task->hit_kind = HIT_KIND_BODY;
    task->Etimer = 64;
    (*ene_util_smoke_in_front)(task, 2.0f);
    (*tsk_chg)(ryu_syansyan_chase);
}

void ryu_syansyan_chase(Task *task, ObjSolid *obj)
{
    if (ryu_enemy_check_hit(task)) {
        return;
    }

    (*ene_move_hover)(task, 0.5f, 64.0f);
    obj->ry = (*ene_move_atan2)(task->Evx, task->Evz);
    obj->rz = (short)(task->Evy * 64.0f) & 0x3FF;
    (*ene_move_chase_point)(task, g_pl_1_sld->tx, g_pl_1_sld->ty + 50.0f, g_pl_1_sld->tz + 100.0f,
                            2.0f);

    if (task->Etimer--) {
        return;
    }

    task->Etimer = 80;
    (*tsk_chg)(ryu_syansyan_home);
}

void ryu_syansyan_home(Task *task, ObjSolid *obj)
{
    if (ryu_enemy_check_hit(task)) {
        return;
    }

    (*ene_move_hover)(task, 0.5f, 64.0f);
    (*ene_move_swarm_to_pl)(task, 0.8f);
    obj->ry = (*ene_move_atan2)(task->Evx, task->Evz);
    obj->rz = (short)(task->Evy * 64.0f) & 0x3FF;

    if (task->Etimer--) {
        return;
    }

    task->Etimer = 32;
    (*tsk_chg)(ryu_syansyan_chase_fast);
}

void ryu_syansyan_chase_fast(Task *task, ObjSolid *obj)
{
    if (ryu_enemy_check_hit(task)) {
        return;
    }

    (*ene_move_hover)(task, 0.5f, 64.0f);
    obj->ry = (*ene_move_atan2)(task->Evx, task->Evz);
    obj->rz = (short)(task->Evy * 64.0f) & 0x3FF;
    (*ene_move_chase_point)(task, g_pl_1_sld->tx, g_pl_1_sld->ty + 50.0f, g_pl_1_sld->tz + 100.0f,
                            1.5f);

    if (task->Etimer--) {
        return;
    }

    task->Etimer = 64;
    (*tsk_chg)(ryu_syansyan_home);
}

void ryuteki_bullet_init(Task *task, ObjSolid *obj)
{
    (*sd_location_play_solid_yaw_range)(0x259, g_cam_main_cam, obj, 400.0f);
    task->Etype2 = 126;
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80 | ENE_FLAG_MOVE
                    | ENE_FLAG_FALL_OUT | ENE_FLAG_NO_DMG;
    (*ene_util_set_model_scaled)(task, 7);
    obj->sx = obj->sy = obj->sz = 0.2f;
    (*ene_util_face_cam)(task);
    task->hit_kind = HIT_KIND_SHOT;
    (*ene_util_set_atk_sphere)(task, 40, 0, 0);
    task->Etimer = 80;
    (*tsk_chg)(ryuteki_bullet_fly);
}

void ryuteki_bullet_fly(Task *task, ObjSolid *obj)
{
    Task *child;

    if (task->Etimer-- == 0 || (*vram_is_inside)(obj->tx, obj->ty, obj->tz)
        || (task->Eflags_0c & ENE_STATE_TOUCHED)) {
        child = (*ene_util_create_child)(task, ene_common_smoke_init, ENE_CATEGORY_EFFECT);
        if (child != NULL) {
            (*ene_util_scale_by)(child, (float)(*ene_util_rand)(10) / 10.0 + 0.5);
        }

        (*tsk_kill_self_and_children)();
    }
}

void syansyan_gene_main(Task *task, ObjSolid *obj)
{
    ObjSolid *child_model;
    Task *child;

    if (!(g_ene_mgr.frame & 0x7F) && RYU_ENEMY_COUNT < 4) {
        child = (*ene_util_create_child)(task, syansyan_2_init, ENE_CATEGORY_ENEMY);
        if (child != NULL) {
            child->wave.wave_no = WAVE_ENE_WACT31_TLB;
            child->wave.data = (*wave_uty_get_addr)(WAVE_ENE_WACT31_TLB);
            RYU_ENEMY_COUNT++;
            child_model = (ObjSolid *)child->obj_head;
            child_model->tx = g_pl_1_sld->tx + (*ene_util_rand)(256) - 128.0f;
            child_model->ty = g_pl_1_sld->ty + (*ene_util_rand)(256) - 128.0f + 128.0f;
            child_model->tz = g_pl_1_sld->tz + (*ene_util_rand)(256) - 128.0f;
        }
    }
}

int syansyan_2_check_hit(Task *task)
{
    if (task->Eflags_0c & ENE_STATE_GOT_HIT) {
        RYU_ENEMY_COUNT--;
        (*ene_util_explosion_create)(task, EXPLOSION_AIR);
        task->Eflags_0c |= ENE_STATE_DEAD;
        return 1;
    }

    return 0;
}

void syansyan_2_init(Task *task, ObjSolid *obj)
{
    task->Etype2 = 250;
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_TEX_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK
                    | ENE_FLAG_UNK_80 | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                    | ENE_FLAG_HITTABLE | ENE_FLAG_STAGE_PUSH;
    task->Ecol_mask = ENE_COL_GROUND | ENE_COL_WALL_FRONT;
    task->hit_kind = HIT_KIND_BODY;
    task->Eatk_power = 1;

    (*ene_util_set_anim)(task, 0, 0.5f, 1);
    (*ene_util_set_col_size)(task, 2, 10, 10, 5);
    (*ene_util_set_hit_cylinder)(task, 300, 200, -40);
    (*ene_util_set_atk_sphere)(task, 200, 0, 0);
    (*ene_util_create_child)(task, ene_common_smoke_init, ENE_CATEGORY_EFFECT);

    task->Etimer = 64;
    (*tsk_chg)(syansyan_2_chase);
}

void syansyan_2_chase(Task *task, ObjSolid *obj)
{
    if (syansyan_2_check_hit(task)) {
        return;
    }

    (*ene_move_hover)(task, 0.5f, 64.0f);
    (*ene_move_swarm_to_pl)(task, 0.5f);
    obj->ry = (*ene_move_atan2)(task->Evx, task->Evz);

    if (task->Etimer-- == 0) {
        task->Etimer = 32;
        (*tsk_chg)(syansyan_2_drift);
    }
}

void syansyan_2_drift(Task *task, ObjSolid *obj)
{
    if (syansyan_2_check_hit(task)) {
        return;
    }

    (*ene_move_hover)(task, 0.5f, 64.0f);
    obj->ry = (*ene_move_atan2)(task->Evx, task->Evz);

    if (task->Etimer-- == 0) {
        task->Etimer = 64;
        (*tsk_chg)(syansyan_2_chase);
    }
}

void ryu_idle(Task *task, ObjSolid *obj) {}

void ryu_cam_init(Task *task, ObjSolid *obj)
{
    Task *child;
    AnimeCamera *key = (AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK);
    Task *cam;
    EneWact31SwingCamWork *L;

    if (RYU_STARTED != 0) {
        PRINTF(("ryu camera start \n"));
        obj->tx = 0.0f;
        obj->ty = 320.0f;
        obj->tz = 430.0f;

        child = (*ene_util_create_child)(task, ryu_atari_init, ENE_CATEGORY_COL);
        if (child != NULL) {
            child->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
            child->wave.wave_no = WAVE_ENE_WACT31_TLB;
            child->wave.data = (*wave_uty_get_addr)(WAVE_ENE_WACT31_TLB);
        }

        L = ENE_WACT31_SWING_CAM_WORK(task);
        cam = (*dracam_create)(task, 0);
        L->cam = cam;
        (*dracam_get_cam)(L->cam);
        (*dracam_set_cam)(L->cam, key);
        RYU_CAM = L->cam;
        (*tsk_chg)(ryu_cam_main);
    }
}

void ryu_cam_main(Task *task, ObjSolid *obj)
{
    EneWact31SwingCamWork *L = ENE_WACT31_SWING_CAM_WORK(task);
    ObjSolid *ryuteki_model;
    float player_z;
    AnimeCamera *key = (AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK);
    Task *ryuteki = RYU_RYUTEKI;

    ryuteki_model = (ObjSolid *)ryuteki->obj_head;
    player_z = (g_pl_1_sld->tz < 500.0) ? 500.0f : g_pl_1_sld->tz;
    (*dracam_set_view)(L->cam, (750.0f - obj->tz) * 1536.0f / (player_z - obj->tz) + 1000.0f);
    (*dracam_move_pos)(L->cam, obj->tx, obj->ty, obj->tz);
    (*dracam_move_ipos)(L->cam, (g_pl_1_sld->tx + ryuteki_model->tx) / 2,
                        (g_pl_1_sld->ty + ryuteki_model->ty) / 2,
                        (g_pl_1_sld->tz + ryuteki_model->tz) / 2);
    (*dracam_copy_cam)(L->cam, key);

    if ((*flag_test_temp)(0)) {
        (*tsk_chg)(ryu_cam_done);
    }
}

void ryu_cam_done(Task *task, ObjSolid *obj) {}

void ryu_atari_idle(Task *task, ObjSolid *obj) {}

void ryu_atari_init(Task *task, ObjSolid *obj)
{
    task->Etype2 = 786;
    task->Eflags_04 = ENE_FLAG_RIDEABLE;
    task->Eflags_08 = ENE_ATTR_KEEP_RUNNING;

    PRINTF(("フラグ門当たりをセットします。[show_atari]\n"));
    (*ene_util_set_model_scaled)(task, 0);
    task->Ecol_entry = 0;

    obj->sx = obj->sy = obj->sz = 1.0f;
    obj->tx = 0.0f;
    obj->ty = 225.0f;
    obj->tz = 340.0f;
    (*tsk_chg)(ryu_atari_idle);
}
