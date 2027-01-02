/*
 * Author: Koichi Yagi
 */

#include "douchu/pl_sas.h"
#include "douchu/atk_effect.h"
#include "douchu/atk_main.h"
#include "douchu/pl_act.h"
#include "douchu/pl_goe.h"
#include "douchu/pl_input.h"
#include "douchu/pl_interact.h"
#include "douchu/pl_se.h"
#include "sys/anime.h"
#include "sys/sd_main.h"
#include "sys/sys.h"
#include "gfx/sasuke/sasuke.h"
#include "gfx/sasuke_motion/sasuke_motion.h"

// clang-format off

// <<<<< data >>>>>
unsigned int g_pl_sas_atk_obj_ids[6] = {
    (unsigned int) g_sasuke_attack_object_1_dl,
    (unsigned int) g_sasuke_attack_object_2_dl,
    (unsigned int) g_sasuke_attack_object_3_dl,
    (unsigned int) g_sasuke_attack_object_4_dl,
    (unsigned int) g_sasuke_attack_object_5_dl,
    (unsigned int) g_sasuke_attack_object_6_dl,
};

unsigned int g_pl_sas_atk_obj_poses[8][6] = {
    {
        (unsigned int) g_sasuke_motion_level_2_whack_1_object_1,
        (unsigned int) g_sasuke_motion_level_2_whack_1_object_2,
        (unsigned int) g_sasuke_motion_level_2_whack_1_object_3,
        (unsigned int) g_sasuke_motion_level_2_whack_1_object_4,
        (unsigned int) g_sasuke_motion_level_2_whack_1_object_5,
        (unsigned int) g_sasuke_motion_level_2_whack_1_object_6,
    },
    {
        (unsigned int) g_sasuke_motion_level_2_whack_2_object_1,
        (unsigned int) g_sasuke_motion_level_2_whack_2_object_2,
        (unsigned int) g_sasuke_motion_level_2_whack_2_object_3,
        (unsigned int) g_sasuke_motion_level_2_whack_2_object_4,
        (unsigned int) g_sasuke_motion_level_2_whack_2_object_5,
        (unsigned int) g_sasuke_motion_level_2_whack_2_object_6,
    },
    {
        (unsigned int) g_sasuke_motion_level_2_whack_3_object_1,
        (unsigned int) g_sasuke_motion_level_2_whack_3_object_2,
        (unsigned int) g_sasuke_motion_level_2_whack_3_object_3,
        (unsigned int) g_sasuke_motion_level_2_whack_3_object_4,
        (unsigned int) g_sasuke_motion_level_2_whack_3_object_5,
        (unsigned int) g_sasuke_motion_level_2_whack_3_object_6,
    },
    {
        (unsigned int) g_sasuke_motion_level_2_whack_air_object_1,
        (unsigned int) g_sasuke_motion_level_2_whack_air_object_2,
        (unsigned int) g_sasuke_motion_level_2_whack_air_object_3,
        (unsigned int) g_sasuke_motion_level_2_whack_air_object_4,
        (unsigned int) g_sasuke_motion_level_2_whack_air_object_5,
        (unsigned int) g_sasuke_motion_level_2_whack_air_object_6,
    },
    {
        (unsigned int) g_sasuke_motion_level_3_whack_1_object_1,
        (unsigned int) g_sasuke_motion_level_3_whack_1_object_2,
        (unsigned int) g_sasuke_motion_level_3_whack_1_object_3,
        (unsigned int) g_sasuke_motion_level_3_whack_1_object_4,
        (unsigned int) g_sasuke_motion_level_3_whack_1_object_5,
        (unsigned int) g_sasuke_motion_level_3_whack_1_object_6,
    },
    {
        (unsigned int) g_sasuke_motion_level_3_whack_2_object_1,
        (unsigned int) g_sasuke_motion_level_3_whack_2_object_2,
        (unsigned int) g_sasuke_motion_level_3_whack_2_object_3,
        (unsigned int) g_sasuke_motion_level_3_whack_2_object_4,
        (unsigned int) g_sasuke_motion_level_3_whack_2_object_5,
        (unsigned int) g_sasuke_motion_level_3_whack_2_object_6,
    },
    {
        (unsigned int) g_sasuke_motion_level_3_whack_3_object_1,
        (unsigned int) g_sasuke_motion_level_3_whack_3_object_2,
        (unsigned int) g_sasuke_motion_level_3_whack_3_object_3,
        (unsigned int) g_sasuke_motion_level_3_whack_3_object_4,
        (unsigned int) g_sasuke_motion_level_3_whack_3_object_5,
        (unsigned int) g_sasuke_motion_level_3_whack_3_object_6,
    },
    {
        (unsigned int) g_sasuke_motion_level_3_whack_air_object_1,
        (unsigned int) g_sasuke_motion_level_3_whack_air_object_2,
        (unsigned int) g_sasuke_motion_level_3_whack_air_object_3,
        (unsigned int) g_sasuke_motion_level_3_whack_air_object_4,
        (unsigned int) g_sasuke_motion_level_3_whack_air_object_5,
        (unsigned int) g_sasuke_motion_level_3_whack_air_object_6,
    },
};
// clang-format on

void pl_sas_level_2_whack_1(Task *task, Obj *obj)
{
    pl_sas_combo_atk_step(task, 6, PL_STATE_LEVEL_2_WHACK_2, PL_STATE_LEVEL_2_WHACK_1_STOP, 0,
                          ATK_KIND_LEVEL_2_KUNAI_2);
}

void pl_sas_level_2_whack_2(Task *task, Obj *obj)
{
    pl_sas_combo_atk_step(task, 7, PL_STATE_LEVEL_2_WHACK_3, PL_STATE_LEVEL_2_WHACK_2_STOP, 1,
                          ATK_KIND_LEVEL_2_KUNAI_3);
}

void pl_sas_level_2_whack_3(Task *task, ObjSolid *obj)
{
    pl_sas_finisher_atk_step(task, PL_STATE_LEVEL_2_WHACK_3_STOP, 2);
}

void pl_sas_level_3_whack_1(Task *task, Obj *obj)
{
    pl_sas_combo_atk_step(task, 0xB, PL_STATE_LEVEL_3_WHACK_2, PL_STATE_LEVEL_3_WHACK_1_STOP, 4,
                          ATK_KIND_LEVEL_3_KUNAI_2);
}

void pl_sas_level_3_whack_2(Task *task, Obj *obj)
{
    pl_sas_combo_atk_step(task, 0xC, PL_STATE_LEVEL_3_WHACK_3, PL_STATE_LEVEL_3_WHACK_2_STOP, 5,
                          ATK_KIND_LEVEL_3_KUNAI_3);
}

void pl_sas_level_3_whack_3(Task *task, ObjSolid *obj)
{
    pl_sas_finisher_atk_step(task, PL_STATE_LEVEL_3_WHACK_3_STOP, 6);
}

void pl_sas_level_2_whack_1_stop(Task *task, ObjSolid *obj)
{
    pl_input_atk_wait_end(task);
}

void pl_sas_level_2_whack_2_stop(Task *task, ObjSolid *obj)
{
    pl_input_atk_wait_end(task);
}

void pl_sas_level_2_whack_3_stop(Task *task, ObjSolid *obj)
{
    pl_input_atk_wait_end(task);
}

void pl_sas_level_3_whack_1_stop(Task *task, ObjSolid *obj)
{
    pl_input_atk_wait_end(task);
}

void pl_sas_level_3_whack_2_stop(Task *task, ObjSolid *obj)
{
    pl_input_atk_wait_end(task);
}

void pl_sas_level_3_whack_3_stop(Task *task, ObjSolid *obj)
{
    pl_input_atk_wait_end(task);
}

void pl_sas_level_2_whack_air(Task *task, ObjSolid *obj)
{
    pl_sas_air_atk_step(task, 3);
}

void pl_sas_level_3_whack_air(Task *task, ObjSolid *obj)
{
    pl_sas_air_atk_step(task, 7);
}

void pl_sas_combo_atk_step(Task *task, unsigned short kind, unsigned char first,
                           unsigned char second, int action, unsigned char weapon)
{
    switch (pl_input_combo_atk_step(task, kind, first, second)) {
        case 0:
            pl_sas_pose_atk_objs(task, action);
            break;
        case 1:
            atk_effect_kunai_slash_end(task, action);
            break;
        case 2:
            atk_effect_kunai_slash_end(task, action);
            atk_main_start(task, weapon);
            break;
    }
}

void pl_sas_finisher_atk_step(Task *task, unsigned char state, int action)
{
    if (pl_input_finisher_atk_step(task, state)) {
        atk_effect_kunai_slash_end(task, action);
    } else {
        pl_sas_pose_atk_objs(task, action);
    }
}

void pl_sas_air_atk_step(Task *task, int action)
{
    switch (pl_input_air_atk_step(task)) {
        case 0:
            pl_sas_pose_atk_objs(task, action);
            break;
        case 1:
            atk_effect_kunai_slash_end(task, action);
            break;
    }
}

void pl_sas_pose_atk_objs(Task *task, int action)
{
    Task *attack;
    ObjSolid *head = (ObjSolid *)task->obj_head;
    ObjSolid pose = *head;
    ObjSolid *obj;
    int slot = action & 3;
    int i;

    if (slot == 0 || slot == 3) {
        attack = task->Pcontrol->effect_tasks[0];
    }
    if (slot == 1) {
        attack = task->Pcontrol->effect_tasks[1];
    }
    if (slot == 2) {
        attack = task->Pcontrol->effect_tasks[2];
    }

    if (attack != NULL) {
        obj = (ObjSolid *)attack->obj_head;
        obj = (ObjSolid *)obj->header.next;

        for (i = 0; i < 6; i++) {
            pl_interact_pose_obj_copy(&pose, obj, g_pl_sas_atk_obj_ids[i],
                                      g_pl_sas_atk_obj_poses[action][i]);
            obj = (ObjSolid *)obj->header.next;
            if (obj == NULL) {
                break;
            }
        }
    }
}

void pl_sas_throw_firecracker_bomb(Task *task, ObjSolid *obj)
{
    pl_sas_throw_at_frame(task, PL_STATE_IDLE, 4.0f, ATK_KIND_FIRECRACKER_BOMB);
}

void pl_sas_throw_firecracker_bomb_air(Task *task, ObjSolid *obj)
{
    pl_sas_throw_at_frame(task, PL_STATE_IDLE, 4.0f, ATK_KIND_FIRECRACKER_BOMB_AIR);
}

void pl_sas_throw_firecracker_bomb_prone(Task *task, Obj *obj)
{
    pl_sas_throw_at_frame(task, PL_STATE_PRONE_IDLE, 11.0f, ATK_KIND_FIRECRACKER_BOMB_PRONE);
}

void pl_sas_throw_at_frame(Task *task, unsigned char act, float frame, unsigned char kind)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    if (frame <= model->time && task->Pcontrol->state_step == 0) {
        task->Pcontrol->state_step++;
        pl_se_play_rand_sd(task, 4);
        SdSet2(0x20B);
        atk_main_start(task, kind);
    }

    if ((*anime_get_frame_count)(model)-1.0f <= model->time) {
        task->Pcontrol->forced_move = 0;
        pl_act_set(task, act);
    }
}

void pl_sas_topknot_atk(Task *task, ObjSolid *obj)
{
    if (obj->time >= (*anime_get_frame_count)(obj)-1.0f) {
        task->hit_ref = 0;
        task->Pcontrol->forced_move = 0;
        pl_act_set(task, PL_STATE_IDLE);
    }
}

void pl_sas_flight(Task *task, ObjSolid *obj)
{
    pl_sas_flight_step(task);
}

void pl_sas_flight_step(Task *task)
{
    pl_input_flight(task);

    if (task->Pcontrol->state_timer++ == 0) {
        return;
    }

    if (!(g_sys_real.pl_controller[task->Pjoypad].btn_held_down & U_CBUTTONS)
        || task->Pvertical_speed < 0.0f) {
        task->Pcontrol->jyutu_time = 0;
        task->Pcontrol->gravity = -PL_GRAVITY;
        pl_input_fall_setup(task);
        pl_act_set_hold(task, PL_STATE_FALL, 0.0f, task->Panim_mode);
    } else if (task->Pground_kind != 0) {
        task->Pcontrol->jyutu_time = 0;

#ifndef JAPAN_0
        task->Pcontrol->forced_move = 0;
#endif

        pl_input_land_soft(task);
        pl_act_set(task, PL_STATE_SOFT_LANDING);
    }
}

void pl_sas_throw_ice_kunai(Task *task, ObjSolid *obj)
{
    pl_goe_atk_at_frame(task, ATK_KIND_ICE_KUNAI, PL_STATE_THROW_ICE_KUNAI_END, 8.0f);
}

void pl_sas_throw_ice_kunai_spread(Task *task, ObjSolid *obj)
{
    pl_goe_atk_at_frame(task, ATK_KIND_ICE_KUNAI_SPREAD, PL_STATE_THROW_ICE_KUNAI_END, 9.0f);
}

void pl_sas_throw_ice_kunai_end(Task *task, ObjSolid *obj)
{
    if ((*anime_get_frame_count)(obj)-1.0f <= obj->time) {
        pl_act_set(task, PL_STATE_IDLE);
    }
}

void pl_sas_throw_ice_kunai_air(Task *task, ObjSolid *obj)
{
    pl_goe_atk_then_fall(task, ATK_KIND_ICE_KUNAI, 8.0f);
}

void pl_sas_throw_ice_kunai_spread_air(Task *task, ObjSolid *obj)
{
    pl_goe_atk_then_fall(task, ATK_KIND_ICE_KUNAI_SPREAD, 8.0f);
}

void pl_sas_throw_ice_kunai_prone(Task *task, ObjSolid *obj)
{
    pl_goe_atk_at_frame(task, ATK_KIND_ICE_KUNAI, PL_STATE_PRONE_IDLE, 7.0f);
}

void pl_sas_throw_ice_kunai_spread_prone(Task *task, ObjSolid *obj)
{
    pl_goe_atk_at_frame(task, ATK_KIND_ICE_KUNAI_SPREAD, PL_STATE_PRONE_IDLE, 7.0f);
}
