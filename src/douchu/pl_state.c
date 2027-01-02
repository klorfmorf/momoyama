/*
 * Author: Koichi Yagi
 */

#include "douchu/pl_state.h"
#include "math_types.h"
#include "douchu/atk_main.h"
#include "douchu/pl_act.h"
#include "douchu/pl_change.h"
#include "douchu/pl_col.h"
#include "douchu/pl_init.h"
#include "douchu/pl_input.h"
#include "douchu/pl_interact.h"
#include "douchu/pl_move.h"
#include "douchu/pl_sas.h"
#include "douchu/pl_se.h"
#include "enemy/ene_spawn.h"
#include "stage_object_types.h"
#include "sys/anime.h"
#include "sys/sys.h"
#include "sys/tsk.h"
#include "gfx/ebisumaru/ebisumaru.h"
#include "gfx/ebisumaru_motion/ebisumaru_motion.h"
#include "gfx/goemon/goemon.h"
#include "gfx/goemon_motion/goemon_motion.h"
#include "gfx/sasuke/sasuke.h"
#include "gfx/sasuke_motion/sasuke_motion.h"
#include "gfx/yae/yae.h"
#include "gfx/yae_motion/yae_motion.h"

// clang-format off

// <<<<< data >>>>>
unsigned int g_pl_state_lift_pose_objs[] = {
    (unsigned int) g_goemon_held_object_dl,
    (unsigned int) g_ebisumaru_held_object_dl,
    (unsigned int) g_sasuke_held_object_dl,
    (unsigned int) g_yae_held_object_dl,
};

unsigned int g_pl_state_lift_poses_pickup[] = {
    (unsigned int) g_goemon_motion_pick_up_held_object,
    (unsigned int) g_ebisumaru_motion_pick_up_held_object,
    (unsigned int) g_sasuke_motion_pick_up_held_object,
    (unsigned int) g_yae_motion_pick_up_held_object,
};

unsigned int g_pl_state_lift_poses_stand[] = {
    (unsigned int) g_goemon_motion_pick_up_idle_held_object,
    (unsigned int) g_ebisumaru_motion_pick_up_idle_held_object,
    (unsigned int) g_sasuke_motion_pick_up_idle_held_object,
    (unsigned int) g_yae_motion_pick_up_idle_held_object,
};

unsigned int g_pl_state_lift_poses_throw[] = {
    (unsigned int) g_goemon_motion_throw_start_held_object,
    (unsigned int) g_ebisumaru_motion_throw_start_held_object,
    (unsigned int) g_sasuke_motion_throw_start_held_object,
    (unsigned int) g_yae_motion_throw_start_held_object,
};

unsigned int g_pl_state_lift_poses_walk[] = {
    (unsigned int) g_goemon_motion_carry_held_object,
    (unsigned int) g_ebisumaru_motion_carry_held_object,
    (unsigned int) g_sasuke_motion_carry_held_object,
    (unsigned int) g_yae_motion_carry_held_object,
};

unsigned int g_pl_state_lift_poses_none[] = { 0, 0, 0, 0 };

unsigned char g_pl_state_idle_anim_types[4][4] = {
    { PL_STATE_IDLE, PL_STATE_IDLE, PL_STATE_IDLE, PL_STATE_IDLE },
    { PL_STATE_IMPATIENT_IDLE_START_CANCEL, PL_STATE_IMPATIENT_IDLE_LOOP_CANCEL,
      PL_STATE_IMPATIENT_IDLE_END_CANCEL, PL_STATE_IMPATIENT_IDLE_END_2_CANCEL },
    { PL_STATE_IDLE, PL_STATE_IMPATIENT_IDLE_LOOP_CANCEL,
      PL_STATE_IMPATIENT_IDLE_END_CANCEL, PL_STATE_IMPATIENT_IDLE_END_2_CANCEL },
    { PL_STATE_IDLE, PL_STATE_IDLE, PL_STATE_IDLE, PL_STATE_IDLE },
};

// <<<<< bss >>>>>
unsigned char g_pl_state_res_load_entry[2];
short         g_pl_state_hide_frame[1];

// clang-format on

void pl_state_talk_approach(Task *task, ObjSolid *obj)
{
    Task *target;
    ObjSolid *head;
    float size;
    unsigned char act = PL_STATE_IDLE;

    PRINTF(("ride:Ptalk_D[%x], Ptalk_fg[%d]\n", task->Ptalk_D, task->Ptalk_fg));

    if (task->Ptalk_D == NULL) {
        task->hit = task->Ptalk_D = NULL;
        task->Ptalk_fg = 0;
        g_sys_real.pl_input_locked = 0;
        pl_act_set(task, act);
    } else {
        target = task->Ptalk_D;
        head = (ObjSolid *)target->obj_head;
        if (pl_act_turn_to_point(task, head->tx, head->ty, head->tz, 16)) {
            task->hit = task->Ptalk_D = NULL;
            task->Ptalk_fg = 3;

            size = target->Ecol_height;
            if (size <= 5.0f) {
                act = PL_STATE_LOOK_DOWN;
            } else if (15.0f <= size) {
                act = PL_STATE_LOOK_UP;
            } else {
                act = PL_STATE_LOOK_AHEAD;
            }

            pl_act_set(task, act);
        }
    }
}

void pl_state_interact(Task *task, ObjSolid *obj)
{
    ObjSolid *target = task->Pcontrol->interact_solid;

    if (target == NULL) {
        task->Ptalk_fg = 0;
        g_sys_real.pl_input_locked = 0;
        pl_act_set(task, PL_STATE_IDLE);
    } else if (pl_act_turn_toward(task, (target->ry + ANGLE_HALF) & ANGLE_MASK, 16)) {
        task->hit = task->hit_by = NULL;
        task->Ptalk_fg = 3;
        pl_act_set(task, PL_STATE_LOOK_AHEAD);
    }
}

void pl_state_look_up(Task *task, ObjSolid *obj)
{
    pl_input_talk_wait_end(task);
}

void pl_state_look_ahead(Task *task, ObjSolid *obj)
{
    pl_input_talk_wait_end(task);
}

void pl_state_look_down(Task *task, ObjSolid *obj)
{
    pl_input_talk_wait_end(task);
}

void pl_state_idle(Task *task, ObjSolid *obj)
{
    pl_interact_stand(task);
}

void pl_state_low_health_idle(Task *task, ObjSolid *obj)
{
    pl_interact_stand(task);
}

void pl_state_teeter_front(Task *task, ObjSolid *obj)
{
    pl_input_teeter(task);
}

void pl_state_teeter_back(Task *task, ObjSolid *obj)
{
    pl_input_teeter(task);
}

void pl_state_teeter_left(Task *task, ObjSolid *obj)
{
    pl_input_teeter(task);
}

void pl_state_teeter_right(Task *task, ObjSolid *obj)
{
    pl_input_teeter(task);
}

void pl_state_hang_climb_down(Task *task, ObjSolid *obj)
{
    task->hit_flags &= ~HIT_FLAG_HITTABLE;
    g_pl_shadow_obj->hidden = 1;

    if ((*anime_get_frame_count)(obj)-1.0f <= obj->time) {
        pl_input_hang_start(task);
        pl_act_set(task, PL_STATE_HANG_IDLE);
    }
}

void pl_state_hang_climb_up(Task *task, ObjSolid *obj)
{
    task->hit_flags &= ~HIT_FLAG_HITTABLE;
    g_pl_shadow_obj->hidden = 1;

    if ((*anime_get_frame_count)(obj)-1.0f <= obj->time) {
        pl_init_set_col(task);
        pl_act_set(task, PL_STATE_IDLE);
    }
}

void pl_state_hang_idle(Task *task, ObjSolid *obj)
{
    g_pl_shadow_obj->hidden = 1;

#ifdef JAPAN_0
    if (g_sys_real.pl_controller[task->Pjoypad].btn_pressed & Z_TRIG) {
#else
    if ((g_sys_real.pl_controller[task->Pjoypad].btn_pressed & Z_TRIG) || task->Pground_kind == 0) {
#endif

        g_pl_col_ledge_check_on = 0;
        pl_interact_hang_drop_back(task);
        pl_input_fall_setup(task);
        pl_act_set_hold(task, PL_STATE_FALL, 0.0f, task->Panim_mode);
        pl_init_set_col(task);
        return;
    }

    if (pl_input_check_angle_range(task->Pcontrol->input_angle, task->Pangle, ANGLE_WITHIN | 0x80)
        || (g_sys_real.pl_controller[task->Pjoypad].btn_pressed & A_BUTTON)) {
        task->Pcontrol->forced_move = 0;
        task->Pmove_accel = task->Pmax_speed = 0.0f;
        pl_act_set(task, PL_STATE_HANG_CLIMB_UP);
        pl_se_play_voice(task, 0x16);
        task->hit_flags &= ~HIT_FLAG_HITTABLE;
    }
}

void pl_state_tiptoe(Task *task, ObjSolid *obj)
{
    pl_input_walk(task);
}

void pl_state_stroll(Task *task, ObjSolid *obj)
{
    pl_input_walk(task);
}

void pl_state_walk(Task *task, ObjSolid *obj)
{
    pl_input_walk(task);
}

void pl_state_run(Task *task, ObjSolid *obj)
{
    pl_input_walk(task);
    atk_main_start(task, ATK_KIND_SMOKE_RUN);
}

void pl_state_stop_start(Task *task, ObjSolid *obj)
{
    int pad;

    task->Pcontrol->input_frames += pl_input_is_turning_back(task);

    if ((g_sys_real.pl_controller[task->Pjoypad].btn_pressed & B_BUTTON)
        || task->Pcontrol->charge_level == 3) {
        pl_input_atk_start(task, ATK_POSE_STAND);
    } else if (!pl_interact_check_topknot_atk(task)) {
        if (pl_input_can_jump(task)) {
            task->Pcontrol->forced_move = 0;
            pl_input_jump_start(task);
            pl_act_set(task, PL_STATE_JUMP_START);
#ifndef JAPAN_0
        } else if (task->Pground_kind == 0) {
            pl_input_fall_setup(task);
            pl_act_set_hold(task, PL_STATE_FALL, 0, task->Panim_mode);
#endif
        } else if ((*anime_get_frame_count)(obj)-1.0f <= obj->time) {
            if (task->Pcontrol->input_frames
                >= (int)((*anime_get_frame_count)(obj) / task->Ptm_inc) / 2) {
                pl_act_set(task, PL_STATE_STOP_TURN_AROUND);
            } else {
                task->Pmove_accel = 0.0f;
                pl_act_set(task, PL_STATE_STOP_END);
            }
        }
    }

    pl_input_slow_down(task, -0.6f);
    atk_main_start(task, ATK_KIND_SMOKE_SKID);
}

void pl_state_stop_end(Task *task, ObjSolid *obj)
{
    unsigned char act;

    if ((g_sys_real.pl_controller[task->Pjoypad].btn_pressed & B_BUTTON)
        || task->Pcontrol->charge_level == 3) {
        pl_input_atk_start(task, ATK_POSE_STAND);
    } else if (!pl_interact_check_topknot_atk(task)) {
        if (pl_input_can_jump(task)) {
            task->Pcontrol->forced_move = 0;
            pl_input_jump_start(task);
            pl_act_set(task, PL_STATE_JUMP_START);
        } else if ((act = pl_input_walk_state_for_stick(task)) != 0) {
            task->Pcontrol->forced_move = 0;
            pl_act_set(task, act);
#ifndef JAPAN_0
        } else if (task->Pground_kind == 0) {
            pl_input_fall_setup(task);
            pl_act_set_hold(task, PL_STATE_FALL, 0, task->Panim_mode);
#endif
        } else if ((*anime_get_frame_count)(obj)-1.0f <= obj->time) {
            task->Pcontrol->forced_move = 0;
            pl_act_set(task, PL_STATE_IDLE);
        }
    }
}

void pl_state_stop_turn_around(Task *task, ObjSolid *obj)
{
    if (pl_input_can_jump(task)) {
        task->Pcontrol->forced_move = 0;
        pl_input_jump_start(task);
        pl_act_set(task, PL_STATE_JUMP_START);
#ifndef JAPAN_0
    } else if (task->Pground_kind == 0) {
        pl_input_fall_setup(task);
        pl_act_set_hold(task, PL_STATE_FALL, 0, task->Panim_mode);
#endif
    } else if ((*anime_get_frame_count)(obj)-1.0f <= obj->time) {
        task->Pcontrol->forced_move = 0;
        task->Pangle = (task->Pangle + ANGLE_HALF) & ANGLE_MASK;
        pl_act_set(task, PL_STATE_IDLE);
    }

    pl_input_slow_down(task, -0.6f);
}

void pl_state_whack_1(Task *task, ObjSolid *obj)
{
    pl_input_combo_atk_step(task, 1, PL_STATE_WHACK_2, PL_STATE_WHACK_1_STOP);
}

void pl_state_whack_2(Task *task, ObjSolid *obj)
{
    pl_input_combo_atk_step(task, 2, PL_STATE_WHACK_3, PL_STATE_WHACK_2_STOP);
}

void pl_state_whack_3(Task *task, ObjSolid *obj)
{
    pl_input_finisher_atk_step(task, PL_STATE_WHACK_3_STOP);
}

void pl_state_level_2_whack_1(Task *task, ObjSolid *obj)
{
    if (task->Pcharacter == CHR_SAS) {
        pl_sas_combo_atk_step(task, 6, PL_STATE_LEVEL_2_WHACK_2, PL_STATE_LEVEL_2_WHACK_1_STOP, 0,
                              ATK_KIND_LEVEL_2_KUNAI_2);
    } else {
        pl_input_combo_atk_step(task, 6, PL_STATE_LEVEL_2_WHACK_2, PL_STATE_LEVEL_2_WHACK_1_STOP);
    }
}

void pl_state_level_2_whack_2(Task *task, ObjSolid *obj)
{
    if (task->Pcharacter == CHR_SAS) {
        pl_sas_combo_atk_step(task, 7, PL_STATE_LEVEL_2_WHACK_3, PL_STATE_LEVEL_2_WHACK_2_STOP, 1,
                              ATK_KIND_LEVEL_2_KUNAI_3);
    } else {
        pl_input_combo_atk_step(task, 7, PL_STATE_LEVEL_2_WHACK_3, PL_STATE_LEVEL_2_WHACK_2_STOP);
    }
}

void pl_state_level_2_whack_3(Task *task, ObjSolid *obj)
{
    if (task->Pcharacter == CHR_SAS) {
        pl_sas_finisher_atk_step(task, PL_STATE_LEVEL_2_WHACK_3_STOP, 2);
    } else {
        pl_input_finisher_atk_step(task, PL_STATE_LEVEL_2_WHACK_3_STOP);
    }
}

void pl_state_level_3_whack_1(Task *task, ObjSolid *obj)
{
    if (task->Pcharacter == CHR_SAS) {
        pl_sas_combo_atk_step(task, 11, PL_STATE_LEVEL_3_WHACK_2, PL_STATE_LEVEL_3_WHACK_1_STOP, 4,
                              ATK_KIND_LEVEL_3_KUNAI_2);
    } else {
        pl_input_combo_atk_step(task, 11, PL_STATE_LEVEL_3_WHACK_2, PL_STATE_LEVEL_3_WHACK_1_STOP);
    }
}

void pl_state_level_3_whack_2(Task *task, ObjSolid *obj)
{
    if (task->Pcharacter == CHR_SAS) {
        pl_sas_combo_atk_step(task, 12, PL_STATE_LEVEL_3_WHACK_3, PL_STATE_LEVEL_3_WHACK_2_STOP, 5,
                              ATK_KIND_LEVEL_3_KUNAI_3);
    } else {
        pl_input_combo_atk_step(task, 12, PL_STATE_LEVEL_3_WHACK_3, PL_STATE_LEVEL_3_WHACK_2_STOP);
    }
}

void pl_state_level_3_whack_3(Task *task, ObjSolid *obj)
{
    if (task->Pcharacter == CHR_SAS) {
        pl_sas_finisher_atk_step(task, PL_STATE_LEVEL_3_WHACK_3_STOP, 6);
    } else {
        pl_input_finisher_atk_step(task, PL_STATE_LEVEL_3_WHACK_3_STOP);
    }
}

void pl_state_whack_1_stop(Task *task, ObjSolid *obj)
{
    pl_input_atk_wait_end(task);
}

void pl_state_whack_2_stop(Task *task, ObjSolid *obj)
{
    pl_input_atk_wait_end(task);
}

void pl_state_whack_3_stop(Task *task, ObjSolid *obj)
{
    pl_input_atk_wait_end(task);
}

void pl_state_level_2_whack_1_stop(Task *task, ObjSolid *obj)
{
    pl_input_atk_wait_end(task);
}

void pl_state_level_2_whack_2_stop(Task *task, ObjSolid *obj)
{
    pl_input_atk_wait_end(task);
}

void pl_state_level_2_whack_3_stop(Task *task, ObjSolid *obj)
{
    pl_input_atk_wait_end(task);
}

void pl_state_level_3_whack_1_stop(Task *task, ObjSolid *obj)
{
    pl_input_atk_wait_end(task);
}

void pl_state_level_3_whack_2_stop(Task *task, ObjSolid *obj)
{
    pl_input_atk_wait_end(task);
}

void pl_state_level_3_whack_3_stop(Task *task, ObjSolid *obj)
{
    pl_input_atk_wait_end(task);
}

void pl_state_whack_air(Task *task, ObjSolid *obj)
{
    pl_input_air_atk_step(task);
}

void pl_state_level_2_whack_air(Task *task, ObjSolid *obj)
{
    if (task->Pcharacter == CHR_SAS) {
        pl_sas_air_atk_step(task, 3);
    } else {
        pl_input_air_atk_step(task);
    }
}

void pl_state_level_3_whack_air(Task *task, ObjSolid *obj)
{
    if (task->Pcharacter == CHR_SAS) {
        pl_sas_air_atk_step(task, 7);
    } else {
        pl_input_air_atk_step(task);
    }
}

void pl_state_hurt_start(Task *task, ObjSolid *obj)
{
    pl_input_hurt_bounce_step(task, PL_STATE_HURT_LOOP,
                              pl_interact_is_ebi_magic_on(task) ? 0.8f : 2.0f);
}

void pl_state_hurt_loop(Task *task, ObjSolid *obj)
{
    pl_input_hurt_bounce_step(task, PL_STATE_HURT_END,
                              pl_interact_is_ebi_magic_on(task) ? 0.4f : 1.0f);
}

void pl_state_hurt_end(Task *task, ObjSolid *obj)
{
    pl_input_hurt_bounce_step(task, PL_STATE_IDLE, 0.0f);
}

void pl_state_burnt(Task *task, ObjSolid *obj)
{
    pl_input_hurt_bounce_step(task, PL_STATE_BURNT_BOUNCE,
                              pl_interact_is_ebi_magic_on(task) ? 1.6f : 4.0f);
}

void pl_state_burnt_bounce(Task *task, ObjSolid *obj)
{
    pl_input_hurt_bounce_step(task, PL_STATE_BURNT_BOUNCE_2,
                              pl_interact_is_ebi_magic_on(task) ? 0.8f : 2.0f);
}

void pl_state_burnt_bounce_2(Task *task, ObjSolid *obj)
{
    pl_input_hurt_bounce_step(task, PL_STATE_IDLE, 0.0f);
}

void pl_state_hurt_swimming(Task *task, ObjSolid *obj)
{
    if ((*anime_get_frame_count)(obj)-1.0f <= obj->time) {
        PRINTF(("**** water damage end ****\n"));
        task->hit_ref = 0;
        task->Pcontrol->buoyancy = task->Pcontrol->gravity * -1.3f;
        pl_act_set(task, PL_STATE_SWIM_IDLE);
    }
}

void pl_state_knockback_start(Task *task, ObjSolid *obj)
{
    if ((*anime_get_frame_count)(obj)-1.0f <= obj->time) {
        if (g_stats.health <= 0) {
            pl_input_die_start(task);
            pl_act_set(task, PL_STATE_FAINT);
        } else {
            MUTEKI_init(task);
            pl_act_set(task, PL_STATE_KNOCKBACK_STAND_UP);
        }
    } else if ((*anime_get_frame_count)(obj) / 4 <= obj->time) {
        pl_input_slow_down(task, -0.4f);
    }
}

void pl_state_knocked_forward(Task *task, ObjSolid *obj)
{
    if ((*anime_get_frame_count)(obj)-1.0f <= obj->time) {
        if (g_stats.health <= 0) {
            pl_input_die_start(task);
            pl_act_set(task, PL_STATE_FAINT);
        } else {
            MUTEKI_init(task);
            pl_act_set(task, PL_STATE_KNOCKED_FORWARD_STAND_UP);
        }
    } else if ((*anime_get_frame_count)(obj) / 4 <= obj->time) {
        pl_input_slow_down(task, -0.4f);
    }
}

void pl_state_knocked_forward_stand_up(Task *task, ObjSolid *obj)
{
    PL_STOP(task);

    if ((*anime_get_frame_count)(obj)-1.0f <= obj->time) {
        task->Pcontrol->forced_move = 0;
        pl_act_set(task, PL_STATE_IDLE);
    }

    pl_interact_raise_height(task);
}

void pl_state_knockback_stand_up(Task *task, ObjSolid *obj)
{
    PL_STOP(task);

    if ((*anime_get_frame_count)(obj)-1.0f <= obj->time) {
        task->Pcontrol->forced_move = 0;
        pl_act_set(task, PL_STATE_IDLE);
    }

    pl_interact_raise_height(task);
}

void pl_state_faint(Task *task, ObjSolid *obj)
{
    pl_se_play_anim_sounds(task, 12);
    pl_input_freeze_then_die(task);
}

void pl_state_faint_vanish(Task *task, ObjSolid *obj)
{
    pl_input_shrink_away(task);
}

void pl_state_faint_end(Task *task, ObjSolid *obj)
{
    pl_input_wait_then_die(task);
}

void pl_state_faint_swimming_start(Task *task, ObjSolid *obj)
{
    pl_input_freeze(task);

    if ((*anime_get_frame_count)(obj)-1.0f <= obj->time) {
        pl_act_set(task, PL_STATE_FAINT_SWIMMING);
    }
}

void pl_state_faint_swimming(Task *task, ObjSolid *obj)
{
    pl_input_freeze_then_die(task);
}

void pl_state_lie_down(Task *task, ObjSolid *obj)
{
    if (task->Pground_kind == 0) {
        pl_input_fall_setup(task);
        pl_act_set_hold(task, PL_STATE_FALL, 0.0f, task->Panim_mode);
    } else if ((*anime_get_frame_count)(obj)-1.0f <= obj->time) {
        pl_act_set(task, PL_STATE_PRONE_IDLE);
    }

    pl_interact_lower_height(task);
}

void pl_state_prone_idle(Task *task, ObjSolid *obj)
{
    if (task->Pground_kind == 0) {
        pl_input_fall_setup(task);
        pl_act_set_hold(task, PL_STATE_FALL, 0, task->Panim_mode);
    } else if (!(g_sys_real.pl_controller[task->Pjoypad].btn_held_down & Z_TRIG)) {
        pl_input_stand_up_start(task);
        pl_act_set(task, PL_STATE_PRONE_STAND_UP);
    } else if ((g_sys_real.pl_controller[task->Pjoypad].btn_pressed & B_BUTTON)
               || task->Pcontrol->charge_level == 3) {
        pl_input_atk_start(task, ATK_POSE_PRONE);
    } else if (!((g_sys_real.pl_controller[task->Pjoypad].stick_magnitude < 0.0f
                      ? -g_sys_real.pl_controller[task->Pjoypad].stick_magnitude
                      : g_sys_real.pl_controller[task->Pjoypad].stick_magnitude)
                 < 1e-5)) {
        pl_input_crawl_start(task);
        pl_act_set(task, PL_STATE_CRAWL);
    }
}

void pl_state_crawl(Task *task, ObjSolid *obj)
{
#ifndef JAPAN_0
    if (g_pl_move_water_hit != 0) {
        pl_se_play_anim_sounds(task, 0xE);
    }
#endif

    if (task->Pground_kind == 0) {
        pl_input_fall_setup(task);
        pl_act_set_hold(task, PL_STATE_FALL, 0.0f, task->Panim_mode);
    } else if (!(g_sys_real.pl_controller[task->Pjoypad].btn_held_down & Z_TRIG)) {
        pl_input_stand_up_start(task);
        pl_act_set(task, PL_STATE_PRONE_STAND_UP);
    } else if ((g_sys_real.pl_controller[task->Pjoypad].btn_pressed & B_BUTTON)
               || task->Pcontrol->charge_level == 3) {
        pl_input_atk_start(task, ATK_POSE_PRONE);
    } else if (!pl_input_crawl(task)) {
        pl_act_set(task, PL_STATE_PRONE_IDLE);
    }
}

void pl_state_prone_stand_up(Task *task, ObjSolid *obj)
{
    if (task->Pground_kind == 0) {
        pl_input_fall_setup(task);
        pl_act_set_hold(task, PL_STATE_FALL, 0.0f, task->Panim_mode);
    } else {
        if ((*anime_get_frame_count)(obj)-1.0f <= obj->time) {
            task->Pcontrol->forced_move = 0;
            pl_act_set(task, PL_STATE_IDLE);
        }

        pl_input_turn_to_target(task, 0x20);
    }

    pl_interact_raise_height(task);
}

void pl_state_whack_prone(Task *task, ObjSolid *obj)
{
    pl_input_prone_atk_step(task);
}

void pl_state_level_2_whack_prone(Task *task, ObjSolid *obj)
{
    pl_input_prone_atk_step(task);
}

void pl_state_level_3_whack_prone(Task *task, ObjSolid *obj)
{
    pl_input_prone_atk_step(task);
}

void pl_state_jump_start(Task *task, ObjSolid *obj)
{
    float first = pl_interact_is_ebi_magic_on(task) ? 4.0f : 10.0f;
    float second = pl_interact_is_ebi_magic_on(task) ? 1.0f : 3.0f;

    pl_interact_air_step(task, first, second, 0);
}

void pl_state_jump(Task *task, ObjSolid *obj)
{
    float jump_b = sqrtf(pl_interact_is_ebi_magic_on(task) ? 2.0f * PL_GRAVITY * 14.4f
                                                           : 2.0f * PL_GRAVITY * 90.0f);

    PRINTF(("**** jump_b[%f] \n", jump_b));
    pl_interact_air_step(task, -1.0f * jump_b / -PL_GRAVITY, 0.0f, 1);
}

void pl_state_fall(Task *task, ObjSolid *obj)
{
#ifndef JAPAN_0
    task->Pcontrol->state_timer++;
#endif

    pl_input_walk_state_for_stick(task);

    if (task->Pledge_kind != 0) {
        pl_input_hang_start(task);
        pl_act_set(task, PL_STATE_HANG_IDLE);
    } else if ((g_sys_real.pl_controller[task->Pjoypad].btn_pressed & B_BUTTON)
               || task->Pcontrol->charge_level == 3) {
        pl_input_atk_start(task, ATK_POSE_AIR);
    } else if (task->Pground_kind != 0) {
#ifdef JAPAN_0
        if (-7.0f < task->Pvel_y) {
            pl_input_land_soft(task);
            pl_act_set(task, PL_STATE_SOFT_LANDING);
        } else {
            pl_input_land_hard(task);
            pl_act_set(task, PL_STATE_HARD_LANDING);
        }
#else
        if (!pl_interact_check_drum(task)) {
            if (task->Pcontrol->state_timer < 15) {
                pl_input_land_soft(task);
                pl_act_set(task, PL_STATE_SOFT_LANDING);
            } else {
                pl_input_land_hard(task);
                pl_act_set(task, PL_STATE_HARD_LANDING);
            }
        }
#endif
    }
}

void pl_state_jump_apex(Task *task, ObjSolid *obj)
{
    float wait = pl_interact_is_ebi_magic_on(task) ? 1.0f : 3.0f;

    pl_input_walk_state_for_stick(task);

    if (task->Pledge_kind != 0) {
        pl_input_hang_start(task);
        pl_act_set(task, PL_STATE_HANG_IDLE);
        return;
    }

    if ((g_sys_real.pl_controller[task->Pjoypad].btn_pressed & B_BUTTON)
        || task->Pcontrol->charge_level == 3) {
        pl_input_atk_start(task, ATK_POSE_AIR);
        return;
    }

    if (task->Pground_kind != 0) {
#ifdef JAPAN_0
        if (-7.0f < task->Pvel_y) {
            pl_input_land_soft(task);
            pl_act_set(task, PL_STATE_SOFT_LANDING);
        } else {
            pl_input_land_hard(task);
            pl_act_set(task, PL_STATE_HARD_LANDING);
        }
#else
        if (!pl_interact_check_drum(task)) {
            if (task->Pcontrol->state_timer < 15) {
                pl_input_land_soft(task);
                pl_act_set(task, PL_STATE_SOFT_LANDING);
            } else {
                pl_input_land_hard(task);
                pl_act_set(task, PL_STATE_HARD_LANDING);
            }
        }
#endif

        return;
    }

    task->Pcontrol->state_timer++;
    if (wait * 2 < task->Pcontrol->state_timer) {
        pl_input_fall_setup(task);
        pl_act_set_hold(task, PL_STATE_FALL, 0.0f, task->Panim_mode);
    }
}

void pl_state_soft_landing(Task *task, ObjSolid *obj)
{
    if (pl_interact_check_drum(task)) {
        return;
    }

    if (pl_input_can_jump(task)) {
        pl_input_jump_start(task);
        pl_act_set(task, PL_STATE_JUMP_START);
    } else if ((g_sys_real.pl_controller[task->Pjoypad].btn_pressed & B_BUTTON)
               || task->Pcontrol->charge_level == 3) {
        pl_input_atk_start(task, ATK_POSE_STAND);
    } else if (!pl_interact_check_topknot_atk(task)) {
        if (!(ABS(g_sys_real.pl_controller[task->Pjoypad].stick_magnitude) < 0.00001)) {
            task->Pmove_accel = 0.7f;
            pl_act_set(task, PL_STATE_STROLL);
        } else if ((g_sys_real.pl_controller[task->Pjoypad].btn_pressed & Z_TRIG)
                   || (g_sys_real.pl_controller[task->Pjoypad].btn_held_down & Z_TRIG)) {
            task->Pmove_accel = 0;
            pl_act_set(task, PL_STATE_LIE_DOWN);
        } else if ((*anime_get_frame_count)(obj)-1.0f <= obj->time) {
            pl_act_set(task, PL_STATE_IDLE);
        } else {
            task->Pmove_accel = 0;
        }
    }
}

void pl_state_hard_landing(Task *task, ObjSolid *obj)
{
    task->Pmove_accel = 0.0f;

#ifndef JAPAN_0
    pl_input_stop_vel(task);
#endif

    if ((*anime_get_frame_count)(obj)-1.0f <= obj->time) {
        pl_act_set(task, PL_STATE_IDLE);
    }
}

void pl_state_swim_idle(Task *task, ObjSolid *obj)
{
    float magnitude;

    task->Pcontrol->buoyancy = 1.3f * PL_GRAVITY;
    pl_interact_water_dmg(task);

    if (!pl_state_try_ground_stop(task) && !pl_state_try_jump(task)) {
        magnitude = g_sys_real.pl_controller[task->Pjoypad].stick_magnitude;
        if (!(ABSF(magnitude) < 1e-05)) {
            pl_act_set(task, PL_STATE_SWIM_START);
        }
    }
}

void pl_state_swim(Task *task, ObjSolid *obj)
{
    pl_interact_water_dmg(task);
    pl_se_play_anim_sounds(task, 15);
    pl_input_swim_start(task);

    if (!pl_state_try_ground_stop(task) && !pl_state_try_jump(task) && !pl_input_swim(task)) {
        pl_act_set_last_frame(task, PL_STATE_SWIM_END);
    }
}

void pl_state_swim_start(Task *task, ObjSolid *obj)
{
    pl_interact_water_dmg(task);
    pl_input_swim_start(task);
    pl_input_swim(task);

    if (!pl_state_try_ground_stop(task)) {
        if ((*anime_get_frame_count)(obj)-1.0f <= obj->time) {
            pl_act_set(task, PL_STATE_SWIM);
        } else {
            pl_state_try_jump(task);
        }
    }
}

void pl_state_swim_end(Task *task, ObjSolid *obj)
{
    pl_interact_water_dmg(task);
    pl_input_swim(task);

    if (!pl_state_try_ground_stop(task)) {
        if (obj->time <= 0.0f) {
            pl_act_set(task, PL_STATE_SWIM_IDLE);
        } else {
            pl_state_try_jump(task);
        }
    }
}

int pl_state_try_ground_stop(Task *task)
{
    if (task->Pcontrol->water_kind == 0 && task->Pground_kind != 0) {
        task->Pcontrol->buoyancy = 0.0f;
        task->Pcontrol->forced_move = 0;
        task->Pmax_speed = 0.0f;
        task->Pmove_accel = 0.0f;
        PRINTF(("DEBUG water sw 1\n"));
        pl_act_set(task, PL_STATE_IDLE);

        return 1;
    }

    return 0;
}

int pl_state_try_jump(Task *task)
{
    if ((g_sys_real.pl_controller[task->Pjoypad].btn_pressed & A_BUTTON)
        && (task->Pcontrol->water_kind & 0x80) && !(task->Pcontrol->slide_flags & 1)) {
        task->Pcontrol->buoyancy = 0.0f;
        task->Pcontrol->forced_move = 0;
        PRINTF(("DEBUG water sw 2\n"));
        pl_input_jump_start(task);
        pl_act_set(task, PL_STATE_JUMP_START);

        return 1;
    }

    return 0;
}

void pl_state_pick_up(Task *task, ObjSolid *obj)
{
    if ((*anime_get_frame_count)(obj)-1.0f <= obj->time) {
        pl_act_set(task, PL_STATE_PICK_UP_IDLE);
        pl_interact_lift_pose_held(task, g_pl_state_lift_pose_objs[task->Pcharacter],
                                   g_pl_state_lift_poses_stand[task->Pcharacter]);
    } else {
        pl_interact_lift_pose_held(task, g_pl_state_lift_pose_objs[task->Pcharacter],
                                   g_pl_state_lift_poses_pickup[task->Pcharacter]);
    }
}

void pl_state_pick_up_idle(Task *task, ObjSolid *obj)
{
    if (task->Pground_kind == 0) {
        pl_interact_lift_throw(task, 0.0f, 2.0f, 0.0f);
        pl_input_fall_setup(task);
        pl_act_set_hold(task, PL_STATE_FALL, 0, task->Panim_mode);
    } else if (g_sys_real.pl_controller[task->Pjoypad].btn_pressed & B_BUTTON) {
        pl_input_stop_vel(task);
        task->Pmove_accel = 0.0f;
        pl_act_set(task, PL_STATE_THROW_START);
        pl_interact_lift_pose_held(task, g_pl_state_lift_pose_objs[task->Pcharacter],
                                   g_pl_state_lift_poses_throw[task->Pcharacter]);
    } else if (!(ABS(g_sys_real.pl_controller[task->Pjoypad].stick_magnitude) < 0.00001)) {
        pl_input_carry_start(task);
        pl_act_set(task, PL_STATE_CARRY);
        pl_interact_lift_pose_held(task, g_pl_state_lift_pose_objs[task->Pcharacter],
                                   g_pl_state_lift_poses_walk[task->Pcharacter]);
    } else {
        pl_interact_lift_pose_held(task, g_pl_state_lift_pose_objs[task->Pcharacter],
                                   g_pl_state_lift_poses_stand[task->Pcharacter]);
    }
}

void pl_state_throw_start(Task *task, ObjSolid *obj)
{
    if ((*anime_get_frame_count)(obj)-1.0f <= obj->time) {
        pl_interact_lift_throw(task, 0.0f, 2.0f, 0.0f);
        pl_act_set(task, PL_STATE_THROW_END);
    } else {
        pl_interact_lift_pose_held(task, g_pl_state_lift_pose_objs[task->Pcharacter],
                                   g_pl_state_lift_poses_throw[task->Pcharacter]);
    }
}

void pl_state_throw_end(Task *task, ObjSolid *obj)
{
    if ((*anime_get_frame_count)(obj)-1.0f <= obj->time) {
        task->Pcontrol->forced_move = 0;
        pl_act_set(task, PL_STATE_IDLE);
    }
}

void pl_state_carry(Task *task, ObjSolid *obj)
{
#ifndef JAPAN_0
    pl_se_play_anim_sounds(task, 1);
#endif

    if (task->Pground_kind == 0) {
        pl_interact_lift_throw(task, 0.0f, 2.0f, 0.0f);
        pl_input_fall_setup(task);
        pl_act_set_hold(task, PL_STATE_FALL, 0, task->Panim_mode);
        return;
    }

    if (g_sys_real.pl_controller[task->Pjoypad].btn_pressed & B_BUTTON) {
        pl_input_stop_vel(task);
        task->Pmove_accel = 0.0f;
        pl_act_set(task, PL_STATE_THROW_START);
        pl_interact_lift_pose_held(task, g_pl_state_lift_pose_objs[task->Pcharacter],
                                   g_pl_state_lift_poses_throw[task->Pcharacter]);

        return;
    }

    if (!pl_input_carry(task)) {
        pl_act_set(task, PL_STATE_PICK_UP_IDLE);
        pl_interact_lift_pose_held(task, g_pl_state_lift_pose_objs[task->Pcharacter],
                                   g_pl_state_lift_poses_stand[task->Pcharacter]);
        return;
    }

    pl_interact_lift_pose_held(task, g_pl_state_lift_pose_objs[task->Pcharacter],
                               g_pl_state_lift_poses_walk[task->Pcharacter]);
}

void pl_state_push_start(Task *task, ObjSolid *obj)
{
    if (task->Pcontrol->state_timer++ == 0) {
        task->Pmax_speed = 2.8f;
        task->Pmove_accel = 0.7f;
        return;
    }

    PL_STOP(task);

    if ((*anime_get_frame_count)(obj)-1.0f <= obj->time) {
        pl_se_play_voice(task, 0x16);
        task->Pcontrol->state_timer = 0;

        if (pl_input_check_angle_range(task->Pcontrol->input_angle, task->Pangle, ANGLE_QUARTER)
            && (g_sys_real.pl_controller[task->Pjoypad].btn_held_down & B_BUTTON)) {
            task->Pcontrol->forced_angle = (task->Pcontrol->forced_angle + ANGLE_HALF) & ANGLE_MASK;
            pl_act_set(task, PL_STATE_PULL);
        } else {
            pl_act_set(task, PL_STATE_PUSH);
        }
    }
}

void pl_state_push(Task *task, ObjSolid *obj)
{
#ifndef JAPAN_0
    if (pl_state_is_too_weak_to_push(task)) {
        pl_act_set_last_frame(task, PL_STATE_PUSH_END);
        return;
    }
#endif

    switch (task->Pcontrol->state_timer) {
        case 0:
            if (pl_input_check_angle_range(task->Pcontrol->input_angle, task->Pangle, ANGLE_QUARTER)
                && (g_sys_real.pl_controller[task->Pjoypad].btn_held_down & B_BUTTON)) {
                PL_STOP(task);
                task->Pcontrol->state_timer = 0;
                pl_act_set(task, PL_STATE_PUSH_TO_PULL);
            } else if (task->Pground_kind == 0) {
                pl_interact_push_release(task);
                pl_input_fall_setup(task);
                pl_act_set_hold(task, PL_STATE_FALL, 0, task->Panim_mode);
            } else if (!pl_interact_push_block(task, task->Pcontrol->push_task, 0)) {
                task->Pact_timer = 0;
                PL_STOP(task);
                task->Pcontrol->state_timer++;
            }
            break;

        case 1:
            if (++task->Pact_timer >= 6) {
                if (pl_input_check_angle_range(task->Pcontrol->input_angle, task->Pangle,
                                               ANGLE_QUARTER)
                    && (g_sys_real.pl_controller[task->Pjoypad].btn_held_down & B_BUTTON)) {
                    PL_STOP(task);
                    task->Pcontrol->state_timer = 0;
                    pl_act_set(task, PL_STATE_PUSH_TO_PULL);
                } else {
                    pl_act_set_last_frame(task, PL_STATE_PUSH_END);
                }
            }
            break;
    }
}

#ifndef JAPAN_0
int pl_state_is_too_weak_to_push(Task *task)
{
    if (task->Pcharacter == CHR_GOE) {
        if (task->Pcontrol->push_task != NULL) {
            if (task->Pcontrol->push_task->Etype == OBJECT_iron_box) {
                return task->Pcontrol->jyutu_time == 0;
            }
        }
    }

    return 0;
}
#endif

void push_to_stand(Task *task, ObjSolid *obj)
{
    if (obj->time <= 0.0) {
#ifndef JAPAN_0
        PRINTF(("**** push_to_stand\n"));
#endif

        pl_interact_push_release(task);
        pl_act_set(task, PL_STATE_IDLE);
    }
}

void pl_state_pull_start(Task *task, ObjSolid *obj)
{
    PL_STOP(task);

    if ((*anime_get_frame_count)(obj)-1.0f <= obj->time) {
        pl_act_set(task, PL_STATE_PULL);
    }
}

void pl_state_pull(Task *task, ObjSolid *obj)
{
#ifndef JAPAN_0
    if (pl_state_is_too_weak_to_push(task)) {
        pl_act_set_last_frame(task, PL_STATE_PULL_END);
        return;
    }
#endif

    switch (task->Pcontrol->state_timer) {
        case 0:
            if (pl_input_check_angle_range(task->Pcontrol->input_angle, task->Pangle, ANGLE_QUARTER)
                && (g_sys_real.pl_controller[task->Pjoypad].btn_held_down & B_BUTTON)) {
                PL_STOP(task);
                task->Pcontrol->state_timer = 0;
                task->Pcontrol->forced_angle =
                    (task->Pcontrol->forced_angle + ANGLE_HALF) & ANGLE_MASK;
                pl_act_set_last_frame(task, PL_STATE_PULL_TO_PUSH);
            } else if (task->Pground_kind == 0) {
                pl_interact_push_release(task);
                pl_input_fall_setup(task);
                pl_act_set_hold(task, PL_STATE_FALL, 0, task->Panim_mode);
            } else if (!pl_interact_push_block(task, task->Pcontrol->push_task, 1)) {
                PL_STOP(task);
                task->Pcontrol->state_timer++;
                task->Pact_timer = 0;
            } else if (!(g_sys_real.pl_controller[task->Pjoypad].btn_held_down & B_BUTTON)) {
                PL_STOP(task);
                task->Pcontrol->state_timer++;
                task->Pact_timer = 0;
            }
            break;

        case 1:
            if (++task->Pact_timer >= 6) {
                if (pl_input_check_angle_range(task->Pcontrol->input_angle, task->Pangle,
                                               ANGLE_QUARTER)
                    && (g_sys_real.pl_controller[task->Pjoypad].btn_held_down & B_BUTTON)) {
                    PL_STOP(task);
                    task->Pcontrol->state_timer = 0;
                    task->Pcontrol->forced_angle =
                        (task->Pcontrol->forced_angle + ANGLE_HALF) & ANGLE_MASK;
                    pl_act_set_last_frame(task, PL_STATE_PULL_TO_PUSH);
                } else {
                    pl_act_set_last_frame(task, PL_STATE_PULL_END);
                }
            }
            break;
    }
}

void pull_to_stand(Task *task, ObjSolid *obj)
{
    PL_STOP(task);

    if (obj->time <= 0.0) {
#ifndef JAPAN_0
        PRINTF(("**** pull_to_stand\n"));
#endif

        task->Pangle = (task->Pcontrol->forced_angle + ANGLE_HALF) & ANGLE_MASK;
        pl_interact_push_release(task);
        pl_act_set(task, PL_STATE_IDLE);
    }
}

void pl_state_push_to_pull(Task *task, ObjSolid *obj)
{
    PL_STOP(task);

    if ((*anime_get_frame_count)(obj)-1.0f <= obj->time) {
        task->Pcontrol->forced_angle = (task->Pcontrol->forced_angle + ANGLE_HALF) & ANGLE_MASK;
        pl_act_set(task, PL_STATE_PULL);
    }
}

void pl_state_pull_to_push(Task *task, ObjSolid *obj)
{
    PL_STOP(task);

    if (obj->time <= 0.0) {
        pl_act_set(task, PL_STATE_PUSH);
    }
}

void pl_state_ladder_climb_onto_top_start(Task *task, ObjSolid *obj)
{
    g_pl_col_ledge_check_on = 0;

    if (pl_interact_ladder_turn(task)) {
        pl_act_set_last_frame(task, PL_STATE_LADDER_CLIMB_ONTO_TOP);
    }
}

void pl_state_ladder_idle(Task *task, ObjSolid *obj)
{
    g_pl_col_ledge_check_on = 0;
    pl_interact_ladder_step(task, 0);
}

void pl_state_ladder_climb_up(Task *task, ObjSolid *obj)
{
    g_pl_col_ledge_check_on = 0;
    pl_se_play_anim_sounds(task, 5);
    pl_interact_ladder_step(task, 1);
}

void pl_state_ladder_climb_down(Task *task, ObjSolid *obj)
{
    g_pl_col_ledge_check_on = 0;
    pl_se_play_anim_sounds(task, 5);
    pl_interact_ladder_step(task, 2);
}

void pl_state_ladder_climb_off_top(Task *task, ObjSolid *obj)
{
#ifndef JAPAN_0
    g_pl_shadow_obj->hidden = 1;
#endif

    g_pl_col_ledge_check_on = 0;
    pl_se_play_anim_sounds(task, 5);

    if ((*anime_get_frame_count)(obj)-1.0f <= obj->time) {
        pl_interact_ladder_release(task);
        pl_act_set(task, PL_STATE_IDLE);
    }
}

void pl_state_ladder_climb_onto_top(Task *task, ObjSolid *obj)
{
#ifndef JAPAN_0
    g_pl_shadow_obj->hidden = 1;
#endif

    g_pl_col_ledge_check_on = 0;
    pl_se_play_anim_sounds(task, 5);

    if (obj->time <= 0.0) {
        pl_interact_ladder_restore_pos(task);
        pl_act_set(task, PL_STATE_LADDER_IDLE);
    }
}

void pl_state_slide_kung_fu(Task *task, ObjSolid *obj) {}

void pl_state_slide(Task *task, ObjSolid *obj)
{
    pl_interact_slide_enter(task);

    if (
#ifndef JAPAN_0
        task->Pcontrol->slide_flags == 0 ||
#endif
        (task->Pcontrol->slide_flags & 8)
        || ((task->Pcontrol->slide_flags & 4)
            && (g_sys_real.pl_controller[task->Pjoypad].btn_pressed & A_BUTTON))) {
        pl_interact_slide_stop(task);
        pl_act_set(task, PL_STATE_SLIDE_STAND_UP);
    }

    atk_main_start(task, ATK_KIND_SMOKE_SLIDE);
}

void pl_state_slide_kung_fu_stand_up(Task *task, ObjSolid *obj) {}

void pl_state_slide_stand_up(Task *task, ObjSolid *obj)
{
    if (task->Pcontrol->slide_flags & 1) {
        task->Pcontrol->slide_flags |= 8;
    }

    if ((*anime_get_frame_count)(obj)-1.0f <= obj->time) {
        SLIDE_end(task);
        pl_act_set(task, PL_STATE_IDLE);
    }

    pl_interact_raise_height(task);
}

void pl_state_change_chr(Task *task, ObjSolid *obj)
{
    task->hit_flags &= ~HIT_FLAG_HITTABLE;

    switch (task->Pcontrol->state_timer) {
        case 0:
            if (++task->Pact_timer >= 5) {
                obj->AModel = 0;
                g_pl_shadow_obj->AModel = 0;
                g_pl_state_hide_frame[task->Pjoypad] = g_sys_real.cur_graphics_pool;
                task->Pact_timer = 0;
                task->Pcontrol->state_timer++;
            }
            break;

        case 1:
            if (g_pl_state_hide_frame[task->Pjoypad] != g_sys_real.cur_graphics_pool) {
                task->Pact_timer++;
                task->Pcontrol->state_timer++;
            }
            break;

        case 2:
            pl_change_load_chr_model(task, task->Pcharacter);
            PRINTF(("---<DEMO>MODEL TRANS END\n"));
            g_pl_state_res_load_entry[task->Pjoypad] = 0;
            task->Pact_timer++;
            task->Pcontrol->state_timer++;
            break;

        case 3:
            task->Pact_timer++;

            if (pl_change_load_model_resources(task, 2,
                                               &g_pl_state_res_load_entry[task->Pjoypad])) {
                PRINTF(("---<DEMO>TEXTURE TRANS END\n"));
                task->Pcontrol->state_timer++;
            }
            break;

        case 4:
            task->Pcontrol->changing_chr = 0;
            task->Pcontrol->model_swap = 2;

            if (task->Pcontrol->water_kind) {
                pl_act_set(task, PL_STATE_SWIM_IDLE);
            } else {
                pl_act_set(task, PL_STATE_IDLE);
            }

            task->Pstate = PL_STATE_CHANGE_CHR;
            tsk_chg(pl_state_change_chr);
            task->Pcontrol->model_swap = 0;
            task->Pact_timer++;
            task->Pcontrol->state_timer++;

            if (!g_sys_real.event_input_locked) {
                pl_se_play_rand_sd(task, 3);
            }

            pl_init_set_body_height(task);
            break;

        case 5:
            if (++task->Pact_timer >= 24) {
                PRINTF(("---<DEMO>CHR CHANGE END\n"));
                pl_init_set_col(task);
                task->Pcontrol->forced_move = 0;

                if (task->Pcontrol->water_kind) {
                    PL_SET_ACT(task, PL_STATE_SWIM_IDLE, pl_state_swim_idle);
                } else if (g_stats.max_health >= g_stats.health * 4) {
                    PL_SET_ACT(task, PL_STATE_LOW_HEALTH_IDLE, pl_state_low_health_idle);
                } else {
                    PL_SET_ACT(task, PL_STATE_IDLE, pl_state_idle);
                }
            }
            break;
    }
}

void pl_state_start_as_chr(Task *task, ObjSolid *obj)
{
    switch (task->Pcontrol->state_timer) {
        case 0:
            pl_change_load_chr_model(task, task->Pcharacter);
            g_pl_state_res_load_entry[task->Pjoypad] = 0;
            task->Pcontrol->state_timer++;
            break;

        case 1:
            pl_change_load_model_resources(task, 0, &g_pl_state_res_load_entry[task->Pjoypad]);
            task->Pcontrol->state_timer++;
            break;

        case 2:
            task->Pcontrol->changing_chr = 0;
            task->Pcontrol->model_swap = 2;
            task->hit_flags |= HIT_FLAG_HITTABLE;
            task->Pcontrol->forced_move = 0;
            pl_act_set(task, PL_STATE_IDLE);
            task->Pcontrol->model_swap = 0;
            break;
    }
}

void pl_state_item_get(Task *task, ObjSolid *obj)
{
    pl_se_play_anim_sounds(task, 6);

    if ((*anime_get_frame_count)(obj)-1.0f <= obj->time) {
        task->hit_flags |= HIT_FLAG_HITTABLE;
        pl_act_set(task, PL_STATE_IDLE);
    }
}

void pl_state_item_get_2(Task *task, ObjSolid *obj)
{
    pl_se_play_anim_sounds(task, 7);

    if ((*anime_get_frame_count)(obj)-1.0f <= obj->time) {
        if (task->Pcharacter == CHR_EBI) {
            pl_act_set(task, PL_STATE_ITEM_GET_2_LOOP);
        } else {
            task->hit_flags |= HIT_FLAG_HITTABLE;
            pl_act_set(task, PL_STATE_IDLE);
        }
    }
}

void pl_state_item_get_2_loop(Task *task, ObjSolid *obj)
{
    pl_se_play_anim_sounds(task, 8);

    if ((*anime_get_frame_count)(obj)-1.0f <= obj->time) {
        pl_act_set(task, PL_STATE_ITEM_GET_2_END);
    }
}

void pl_state_item_get_2_end(Task *task, ObjSolid *obj)
{
    pl_se_play_anim_sounds(task, 9);

    if ((*anime_get_frame_count)(obj)-1.0f <= obj->time) {
        task->hit_flags |= HIT_FLAG_HITTABLE;
        pl_act_set(task, PL_STATE_IDLE);
    }
}

void pl_state_hot_idle(Task *task, ObjSolid *obj)
{
    pl_interact_idle_anim_list(task, 0, PL_STATE_IDLE);
}

void pl_state_cold_idle(Task *task, ObjSolid *obj)
{
    pl_interact_idle_anim_list(task, 1, PL_STATE_IDLE);
}

void pl_state_impatient_idle_start(Task *task, ObjSolid *obj)
{
    pl_interact_idle_anim_list(task, 2, g_pl_state_idle_anim_types[task->Pcharacter][0]);

    if (task->Pcharacter == CHR_EBI || task->Pcharacter == CHR_SAS) {
        pl_interact_lower_height(task);
    }
}

void pl_state_impatient_idle_loop(Task *task, ObjSolid *obj)
{
    pl_interact_idle_anim_list(task, 2, g_pl_state_idle_anim_types[task->Pcharacter][1]);
}

void pl_state_impatient_idle_end(Task *task, ObjSolid *obj)
{
    pl_interact_idle_anim_list(task, 2, g_pl_state_idle_anim_types[task->Pcharacter][2]);
}

void pl_state_impatient_idle_end_2(Task *task, ObjSolid *obj)
{
    pl_interact_idle_anim_list(task, 2, g_pl_state_idle_anim_types[task->Pcharacter][3]);
}

void pl_state_impatient_idle_start_cancel(Task *task, ObjSolid *obj)
{
    pl_state_reset_at_anim_end(task);

    if (task->Pcharacter == CHR_EBI || task->Pcharacter == CHR_SAS) {
        pl_interact_raise_height(task);
    }
}

void pl_state_impatient_idle_loop_cancel(Task *task, ObjSolid *obj)
{
    pl_state_reset_at_anim_end(task);

    if (task->Pcharacter == CHR_EBI || task->Pcharacter == CHR_SAS) {
        pl_interact_raise_height(task);
    }
}

void pl_state_impatient_idle_end_cancel(Task *task, ObjSolid *obj)
{
    pl_state_reset_at_anim_end(task);

    if (task->Pcharacter == CHR_EBI || task->Pcharacter == CHR_SAS) {
        pl_interact_raise_height(task);
    }
}

void pl_state_impatient_idle_end_2_cancel(Task *task, ObjSolid *obj)
{
    pl_state_reset_at_anim_end(task);

    if (task->Pcharacter == CHR_EBI || task->Pcharacter == CHR_SAS) {
        pl_interact_raise_height(task);
    }
}

void pl_state_reset_at_anim_end(Task *task)
{
    ObjSolid *solid = (ObjSolid *)task->obj_head;

    if ((*anime_get_frame_count)(solid)-1.0f <= solid->time) {
        pl_act_set(task, PL_STATE_IDLE);
    }
}

void pl_state_demo_idle(Task *task, ObjSolid *obj) {}

void pl_state_demo_run(Task *task, ObjSolid *obj) {}

void pl_state_demo_stop(Task *task, ObjSolid *obj) {}

void pl_state_demo_low_health_idle(Task *task, ObjSolid *obj) {}

void pl_state_look_left_slowly(Task *task, ObjSolid *obj) {}

void pl_state_demo_look_up(Task *task, ObjSolid *obj) {}

void pl_state_talk_angrily(Task *task, ObjSolid *obj) {}

void pl_state_demo_look_up_loop(Task *task, ObjSolid *obj) {}

void pl_state_demo_stand(Task *task, ObjSolid *obj) {}

void pl_state_demo_pick_up(Task *task, ObjSolid *obj)
{
    if ((*anime_get_frame_count)(obj)-1.0f <= obj->time) {
        pl_act_set(task, PL_STATE_DEMO_PICK_UP_IDLE);
        pl_interact_lift_pose_held(task, g_pl_state_lift_pose_objs[task->Pcharacter],
                                   g_pl_state_lift_poses_stand[task->Pcharacter]);
    } else {
        pl_interact_lift_pose_held(task, g_pl_state_lift_pose_objs[task->Pcharacter],
                                   g_pl_state_lift_poses_pickup[task->Pcharacter]);
    }
}

void pl_state_demo_pick_up_idle(Task *task, ObjSolid *obj)
{
    pl_interact_lift_pose_held(task, g_pl_state_lift_pose_objs[task->Pcharacter],
                               g_pl_state_lift_poses_stand[task->Pcharacter]);
}

void pl_state_demo_throw_start(Task *task, ObjSolid *obj)
{
    pl_interact_lift_pose_held(task, g_pl_state_lift_pose_objs[task->Pcharacter],
                               g_pl_state_lift_poses_throw[task->Pcharacter]);
}

void pl_state_demo_throw_end(Task *task, ObjSolid *obj)
{
    if ((*anime_get_frame_count)(obj)-1.0f <= obj->time) {
        pl_act_set(task, PL_STATE_DEMO_STAND);
    }
}

void pl_state_demo_pick_up_hold(Task *task, ObjSolid *obj)
{
    pl_interact_lift_pose_held(task, g_pl_state_lift_pose_objs[task->Pcharacter],
                               g_pl_state_lift_poses_pickup[task->Pcharacter]);
}

void pl_state_call_impact(Task *task, ObjSolid *obj)
{
    pl_interact_lift_pose_held(task, g_pl_state_lift_pose_objs[task->Pcharacter],
                               g_pl_state_lift_poses_none[task->Pcharacter]);
}

void pl_state_demo_run_fast(Task *task, ObjSolid *obj)
{
    pl_se_play_anim_sounds(task, 1);
}

void pl_state_die(Task *task, ObjSolid *obj) {}

void pl_state_knocked_back(Task *task, ObjSolid *obj) {}

void pl_state_knocked_forward_jump_up(Task *task, ObjSolid *obj) {}

void pl_state_knockback_jump_up(Task *task, ObjSolid *obj) {}

void pl_state_demo_mermaid_idle(Task *task, ObjSolid *obj) {}

void pl_state_demo_mermaid_swim_start(Task *task, ObjSolid *obj) {}

void pl_state_demo_mermaid_swim(Task *task, ObjSolid *obj) {}

void pl_state_demo_mermaid_hurt(Task *task, ObjSolid *obj) {}

void pl_state_demo_mermaid_faint(Task *task, ObjSolid *obj) {}

void pl_state_weird_idle(Task *task, ObjSolid *obj) {}

void pl_state_pump_muscles(Task *task, ObjSolid *obj) {}

void pl_state_gasp(Task *task, ObjSolid *obj) {}

void pl_state_sad(Task *task, ObjSolid *obj) {}

void pl_state_demo_jump_start(Task *task, ObjSolid *obj) {}

void pl_state_demo_jump(Task *task, ObjSolid *obj) {}

void pl_state_demo_fall(Task *task, ObjSolid *obj) {}

void pl_state_sit(Task *task, ObjSolid *obj) {}

void pl_state_demo_faint(Task *task, ObjSolid *obj) {}

void pl_state_demo_burnt(Task *task, ObjSolid *obj) {}

void pl_state_talk_slowly(Task *task, ObjSolid *obj) {}

void pl_state_yes(Task *task, ObjSolid *obj) {}

void pl_state_look_behind(Task *task, ObjSolid *obj) {}

void pl_state_demo_run_slow(Task *task, ObjSolid *obj) {}

void pl_state_demo_stop_slow(Task *task, ObjSolid *obj) {}

void pl_state_talk_proudly(Task *task, ObjSolid *obj) {}

void pl_state_panic_run_start(Task *task, ObjSolid *obj) {}

void pl_state_panic_run(Task *task, ObjSolid *obj) {}

void pl_state_demo_gasp(Task *task, ObjSolid *obj) {}
