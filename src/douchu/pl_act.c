/*
 * Author: Koichi Yagi
 */

#include "douchu/pl_act.h"
#include "douchu/atk_main.h"
#include "douchu/pl_change.h"
#include "douchu/pl_col.h"
#include "douchu/pl_ebi.h"
#include "douchu/pl_ebi_data.h"
#include "douchu/pl_goe.h"
#include "douchu/pl_goe_data.h"
#include "douchu/pl_init.h"
#include "douchu/pl_input.h"
#include "douchu/pl_interact.h"
#include "douchu/pl_move.h"
#include "douchu/pl_sas.h"
#include "douchu/pl_sas_data.h"
#include "douchu/pl_se.h"
#include "douchu/pl_state.h"
#include "douchu/pl_yae.h"
#include "douchu/pl_yae_data.h"
#include "enemy/ene_spawn.h"
#include "enemy/ene_talk.h"
#include "stage_object_types.h"
#include "sys/anime.h"
#include "sys/gfx_data.h"
#include "sys/math.h"
#include "sys/save.h"
#include "sys/scenario.h"
#include "sys/sd_main.h"
#include "sys/solid_atari.h"
#include "sys/sys.h"
#include "sys/tsk.h"
#include "sys/vram.h"
#include "sys/wave_uty.h"
#include "waves/enums.h"

// clang-format off

// <<<<< data >>>>>
TaskFunc g_pl_act_state_funcs[233] = {
    pl_state_idle,
    pl_state_low_health_idle,
    pl_state_hot_idle,
    pl_state_cold_idle,
    pl_state_impatient_idle_start,
    pl_state_impatient_idle_loop,
    pl_state_impatient_idle_end,
    pl_state_impatient_idle_end_2,
    pl_state_impatient_idle_start_cancel,
    pl_state_impatient_idle_loop_cancel,
    pl_state_impatient_idle_end_cancel,
    pl_state_impatient_idle_end_2_cancel,
    pl_state_tiptoe,
    pl_state_stroll,
    pl_state_walk,
    pl_state_run,
    pl_state_stop_start,
    pl_state_stop_end,
    pl_state_stop_turn_around,
    pl_state_lie_down,
    pl_state_prone_idle,
    pl_state_crawl,
    pl_state_prone_stand_up,
    pl_state_jump_start,
    pl_state_jump,
    pl_state_jump_apex,
    pl_state_fall,
    pl_state_hard_landing,
    pl_state_soft_landing,
    pl_state_hurt_start,
    pl_state_hurt_loop,
    pl_state_hurt_end,
    pl_state_burnt,
    pl_state_burnt_bounce,
    pl_state_burnt_bounce_2,
    pl_state_hurt_swimming,
    pl_state_knockback_start,
    pl_state_die,
    pl_state_knocked_forward,
    pl_state_knocked_back,
    pl_state_knocked_forward_stand_up,
    pl_state_knocked_forward_jump_up,
    pl_state_knockback_stand_up,
    pl_state_knockback_jump_up,
    pl_state_faint,
    pl_state_faint_vanish,
    pl_state_faint_end,
    pl_state_faint_swimming_start,
    pl_state_faint_swimming,
    pl_state_slide_kung_fu,
    pl_state_slide_kung_fu_stand_up,
    pl_state_slide,
    pl_state_slide_stand_up,
    pl_state_ladder_climb_up,
    pl_state_ladder_climb_off_top,
    pl_state_ladder_climb_down,
    pl_state_ladder_idle,
    pl_state_ladder_climb_onto_top_start,
    pl_state_ladder_climb_onto_top,
    pl_state_hang_idle,
    pl_state_hang_climb_up,
    pl_state_hang_climb_down,
    pl_state_teeter_front,
    pl_state_teeter_right,
    pl_state_teeter_back,
    pl_state_teeter_left,
    pl_state_swim_idle,
    pl_state_swim,
    pl_state_swim_start,
    pl_state_swim_end,
    pl_state_push_start,
    pl_state_push,
    push_to_stand,
    pl_state_pull_start,
    pl_state_pull,
    pull_to_stand,
    pl_state_push_to_pull,
    pl_state_pull_to_push,
    pl_state_pick_up,
    pl_state_pick_up_idle,
    pl_state_throw_start,
    pl_state_throw_end,
    pl_state_carry,
    pl_state_talk_approach,
    pl_state_interact,
    pl_state_look_up,
    pl_state_look_ahead,
    pl_state_look_down,
    pl_state_whack_1,
    pl_state_whack_2,
    pl_state_whack_3,
    pl_state_whack_1_stop,
    pl_state_whack_2_stop,
    pl_state_whack_3_stop,
    pl_state_whack_air,
    pl_state_whack_prone,
    pl_state_level_2_whack_1,
    pl_state_level_2_whack_2,
    pl_state_level_2_whack_3,
    pl_state_level_2_whack_1_stop,
    pl_state_level_2_whack_2_stop,
    pl_state_level_2_whack_3_stop,
    pl_state_level_2_whack_air,
    pl_state_level_2_whack_prone,
    pl_state_level_3_whack_1,
    pl_state_level_3_whack_2,
    pl_state_level_3_whack_3,
    pl_state_level_3_whack_1_stop,
    pl_state_level_3_whack_2_stop,
    pl_state_level_3_whack_3_stop,
    pl_state_level_3_whack_air,
    pl_state_level_3_whack_prone,
    pl_goe_chain_pipe_start,
    pl_goe_chain_pipe_reel_out,
    pl_goe_chain_pipe_end,
    pl_goe_chain_pipe_pull_in,
    pl_goe_chain_pipe_stand_up,
    pl_goe_chain_pipe_start_air,
    pl_goe_chain_pipe_reel_out_air,
    pl_goe_chain_pipe_start_prone,
    pl_goe_chain_pipe_reel_out_prone,
    pl_goe_chain_pipe_end_prone,
    pl_goe_chain_pipe_pull_in_prone,
    pl_goe_chain_pipe_stand_up_prone,
    pl_goe_throw_koban,
    pl_goe_throw_koban_air,
    pl_goe_throw_koban_prone,
    pl_goe_throw_flame_koban,
    pl_goe_throw_flame_koban_air,
    pl_goe_throw_flame_koban_prone,
    pl_goe_sudden_impact_start,
    pl_goe_sudden_impact_end,
    pl_ebi_meat_hammer_1,
    pl_ebi_meat_hammer_2,
    pl_ebi_meat_hammer_3,
    pl_ebi_meat_hammer_1_stop,
    pl_ebi_meat_hammer_2_stop,
    pl_ebi_meat_hammer_3_stop,
    pl_ebi_meat_hammer_air,
    pl_ebi_meat_hammer_prone,
    pl_ebi_windup_cam,
    pl_ebi_windup_cam_prone,
    pl_ebi_mini_ebisu_start,
    pl_ebi_mini_ebisu_end,
    pl_sas_throw_firecracker_bomb,
    pl_sas_throw_firecracker_bomb_air,
    pl_sas_throw_firecracker_bomb_prone,
    pl_sas_throw_ice_kunai,
    pl_sas_throw_ice_kunai_end,
    pl_sas_throw_ice_kunai_air,
    pl_sas_throw_ice_kunai_prone,
    pl_sas_throw_ice_kunai_spread,
    pl_sas_throw_ice_kunai_spread_air,
    pl_sas_throw_ice_kunai_spread_prone,
    pl_sas_topknot_atk,
    pl_sas_flight,
    pl_yae_level_2_sword_shield_start,
    pl_yae_level_2_sword_shield_hold,
    pl_yae_level_2_sword_shield_end,
    pl_yae_level_3_sword_shield_start,
    pl_yae_level_3_sword_shield_hold,
    pl_yae_level_3_sword_shield_end,
    pl_yae_flute,
    pl_yae_flute_end,
    pl_yae_bazooka,
    pl_yae_bazooka_air,
    pl_yae_bazooka_prone,
    pl_yae_bazooka_spread,
    pl_yae_bazooka_spread_air,
    pl_yae_bazooka_spread_prone,
    pl_yae_mermaid_change_start,
    pl_yae_mermaid_change_end,
    pl_yae_mermaid_change_revert_start,
    pl_yae_mermaid_change_revert_end,
    pl_yae_mermaid_idle,
    pl_yae_mermaid_swim_start,
    pl_yae_mermaid_swim,
    pl_yae_mermaid_swim_end,
    pl_yae_mermaid_atk_start,
    pl_yae_mermaid_atk,
    pl_yae_mermaid_atk_glide,
    pl_yae_mermaid_atk_end,
    pl_yae_mermaid_atk_repeat_1,
    pl_yae_mermaid_atk_repeat_2,
    pl_yae_mermaid_hurt,
    pl_yae_mermaid_faint,
    pl_state_change_chr,
    pl_state_start_as_chr,
    pl_state_demo_idle,
    pl_state_demo_run,
    pl_state_demo_stop,
    pl_state_demo_low_health_idle,
    pl_state_look_left_slowly,
    pl_state_demo_look_up,
    pl_state_talk_angrily,
    pl_state_demo_look_up_loop,
    pl_state_demo_stand,
    pl_state_demo_pick_up,
    pl_state_demo_pick_up_idle,
    pl_state_demo_throw_start,
    pl_state_demo_throw_end,
    pl_state_demo_mermaid_idle,
    pl_state_demo_mermaid_swim_start,
    pl_state_demo_mermaid_swim,
    pl_state_demo_mermaid_hurt,
    pl_state_demo_mermaid_faint,
    pl_state_item_get,
    pl_state_item_get_2,
    pl_state_item_get_2_loop,
    pl_state_item_get_2_end,
    pl_state_call_impact,
    pl_state_weird_idle,
    pl_state_pump_muscles,
    pl_state_gasp,
    pl_state_sad,
    pl_state_demo_pick_up_hold,
    pl_state_demo_jump_start,
    pl_state_demo_jump,
    pl_state_demo_fall,
    pl_state_sit,
    pl_state_demo_faint,
    pl_state_demo_run_fast,
    pl_state_demo_burnt,
    pl_state_talk_slowly,
    pl_state_yes,
    pl_state_look_behind,
    pl_state_demo_run_slow,
    pl_state_demo_stop_slow,
    pl_state_talk_proudly,
    pl_state_panic_run_start,
    pl_state_panic_run,
    pl_state_demo_gasp,
    NULL,
};

PlAct *g_pl_act_chr_actions[] = {
    g_pl_goe_data_actions,
    g_pl_ebi_data_actions,
    g_pl_sas_data_actions,
    g_pl_yae_data_actions,
    NULL,
};

Gfx g_pl_act_shadow_dl_0[8] = { 0 };

Gfx g_pl_act_shadow_dl_1[8] = { 0 };

PlFaceFrame g_pl_act_unused_face_frames[] = {
    { TEX_goemon_face12_Gtex, 1 },
    { 0, 0 },
    { TEX_goemon_face15_Gtex, 1 },
    { 0, 0 },
    { 0, 0 },
};

// <<<<< bss >>>>>
unsigned char g_pl_act_face_anim_started[4][2];

// clang-format on

unsigned short pl_act_get_edge_side(Task *task)
{
    PlCtrl *work = task->Pcontrol;
    unsigned short kind = work->floor_task != NULL ? work->floor_task->Etype : 0;

    if (kind == 0x1B2 || task->Pground_kind == GROUND_NO_SLIDE_NO_EDGE) {
        return 0;
    }
    if (task->Pground_normal.y < 0.9 && !(work->contact_flags & 0x10)) {
        return 0;
    }
    if (!(work->contact_flags & 1)) {
        return 1;
    }
    if (!(work->contact_flags & 2)) {
        return 2;
    }
    if (!(work->contact_flags & 8)) {
        return 4;
    }
    if (!(work->contact_flags & 4)) {
        return 3;
    }

    PRINTF(("No Ottoto\n"));
    return 0;
}

void pl_act_init_shadow(ObjSolid *obj)
{
    Gfx *gfx;

    obj->SegWave[1].wave_no = WAVE_EFFECT_UNI;
    obj->SegWave[2].wave_no = g_sys->common_wave_no;
    obj->SegWave[3].wave_no = obj->SegWave[4].wave_no = obj->SegWave[5].wave_no = 0;
    wave_uty_set_solid_segments(obj);
    obj->Oshadow_dlist = 0;
    obj->header.pri = 3;
    obj->Oshade_alpha = 0x68;

    if (obj == g_pl_shadow_obj) {
        gfx = g_pl_act_shadow_dl_0;
    }
    if (obj == g_pl_shadow_obj_2) {
        gfx = g_pl_act_shadow_dl_1;
    }

    obj->Oshade_glist = gfx;
    gDPSetPrimColor(gfx++, 0, 0, 0, 0, 0, obj->Oshade_alpha);
    gSPDisplayList(gfx++, g_gfx_data_xlu_decal_dl);
    gSPEndDisplayList(gfx++);
    obj->init_glist = obj->Oshade_glist;
}

void pl_act_sync_shadow(Task *task)
{
    ObjSolid *head;
    ObjSolid *second;
    ObjSolid *third;

    if (task != NULL && (head = (ObjSolid *)task->obj_head) != NULL
        && (second = (ObjSolid *)head->header.next) != NULL
        && (third = (ObjSolid *)second->header.next) != NULL && task->Pcontrol->changing_chr == 0) {
        third->SegWave[0] = head->SegWave[0];
        wave_uty_set_solid_segments(third);
        third->AModel = head->AModel + ANIME_SHADOW;
        third->time = head->time;
        third->blend = head->blend;
    }
}

int pl_act_blink_invincible(Task *task)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    if (task->Pinvincible_frames != 0) {
        task->hit_flags &= ~HIT_FLAG_HITTABLE;
        task->hit_flags |= HIT_FLAG_ITEMS;

        if (!(g_sys_real.frames_elapsed & 1)) {
            model->hidden = 0;
        } else {
            model->hidden = 1;
        }

        if (--task->Pinvincible_frames <= 0) {
            task->Pinvincible_frames = 0;
            task->hit_flags &= ~HIT_FLAG_ITEMS;
            task->hit_flags |= HIT_FLAG_HITTABLE;
            model->hidden = 0;
        }

        return 1;
    }

    return 0;
}

int pl_act_dmg_hazard(Task *task)
{
    if ((task->Pwall_group == GROUND_BURNS_2 || task->Pground_kind == GROUND_BURNS_2
         || task->Pwall_group == GROUND_BURNS || task->Pground_kind == GROUND_BURNS)
        && !pl_interact_is_in_hurt_state(task) &&
#ifdef JAPAN_0
        !pl_interact_is_ebi_magic_on(task) &&
#elif !defined(JAPAN_1)
        task->Pstate != PL_STATE_MINI_EBISU_START && task->Pstate != PL_STATE_MINI_EBISU_END &&
#endif
        (!task->Pinvincible_frames || (task->hit_flags & HIT_FLAG_HITTABLE))) {
        PL_TAKE_HIT(task, NULL);
        pl_act_burnt_start(task, task->Pangle);
        SdSet2(0x2B3);
        return 1;
    }

    return 0;
}

int pl_act_dmg_kill_req(Task *task)
{
    if (task->Pkill_req) {
        PRINTF(("**** DAMAGE RIDE !!! ****\n"));
        task->Pkill_req = 0;
        g_stats.health = 0;
        SdSet2(0x168);
        break_init(task);
        task->Pstate = PL_STATE_FAINT_VANISH;
        task->Panim_mode |= 0x80;
        tsk_chg_for((Task *)&task->next, pl_state_faint_vanish);

        return 1;
    }

    return 0;
}

int pl_act_dmg_react(Task *task)
{
    Task *hit;
    float speed_sq;
    short angle;
    ObjSolid *model;

    if (g_stats.health <= 0) {
        if (pl_input_use_heal_item(task)) {
            return 0;
        }

        if (task->Pstate != PL_STATE_FAINT && task->Pstate != PL_STATE_FAINT_SWIMMING_START
            && task->Pstate != PL_STATE_FAINT_SWIMMING && task->Pstate != PL_STATE_FAINT_VANISH
            && task->Pstate != PL_STATE_FAINT_END && task->Pstate != PL_STATE_MERMAID_FAINT) {
            PRINTF(("**** DAMAGE FATAL ****\n"));
            pl_input_die_start(task);

            if (pl_interact_is_in_mermaid_state(task)) {
                pl_act_set(task, PL_STATE_MERMAID_FAINT);
                return 1;
            }

            if (task->Pcontrol->water_kind) {
                pl_act_set(task, PL_STATE_FAINT_SWIMMING_START);
                return 1;
            }

            pl_act_set(task, PL_STATE_FAINT);
            return 1;
        }

        return 0;
    }

    if (pl_act_dmg_hazard(task)) {
        return 1;
    }
    if (pl_act_dmg_kill_req(task)) {
        return 1;
    }

    hit = (Task *)task->hit_by;
    if (hit != NULL) {
        model = (ObjSolid *)hit->obj_head;

        if (pl_interact_is_in_mermaid_state(task)) {
            if (hit->hit_kind == HIT_KIND_TALK || hit->hit_kind == HIT_KIND_PICKUP
                || hit->hit_kind == HIT_KIND_TREASURE) {
                return 0;
            }

            if (pl_act_dmg_armor_block(task, hit->hit_kind)) {
                PL_TAKE_HIT(task, hit);
            }

            MUTEKI_init(task);
            pl_input_stop_vel(task);
            pl_act_set(task, PL_STATE_MERMAID_HURT);
            return 1;
        }

        if (task->Pstate >= PL_STATE_SWIM_IDLE && task->Pstate < PL_STATE_PUSH_START
            && hit->hit_kind != HIT_KIND_TALK && hit->hit_kind != HIT_KIND_PICKUP
            && hit->hit_kind != HIT_KIND_TREASURE) {
            if (pl_act_dmg_armor_block(task, hit->hit_kind)) {
                PL_TAKE_HIT(task, hit);
            }

            MUTEKI_init(task);
            pl_input_stop_vel(task);
            pl_act_set(task, PL_STATE_HURT_SWIMMING);
            return 1;
        }

        if (task->Pstate >= PL_STATE_LADDER_CLIMB_UP && task->Pstate < PL_STATE_HANG_IDLE
            && hit->hit_kind != HIT_KIND_TALK && hit->hit_kind != HIT_KIND_PICKUP
            && hit->hit_kind != HIT_KIND_TREASURE) {
            if (pl_act_dmg_armor_block(task, hit->hit_kind)) {
                pl_act_dmg_apply(task, hit);
            }

            pl_input_set_invincible(task);
            return 1;
        }

        if (task->Pstate == PL_STATE_HANG_IDLE && hit->hit_kind != HIT_KIND_TALK
            && hit->hit_kind != HIT_KIND_PICKUP && hit->hit_kind != HIT_KIND_TREASURE) {
            if (pl_act_dmg_armor_block(task, hit->hit_kind)) {
                PL_TAKE_HIT(task, hit);
            }

            MUTEKI_init(task);
            g_pl_col_ledge_check_on = 0;
            pl_interact_hang_drop_back(task);
            pl_input_fall_setup(task);
            pl_act_set_hold(task, PL_STATE_FALL, 0.0f, task->Panim_mode);
            pl_init_set_col(task);

            return 1;
        }

        if (task->Pstate >= PL_STATE_PICK_UP && task->Pstate < PL_STATE_TALK_APPROACH
            && hit->hit_kind != HIT_KIND_TALK && hit->hit_kind != HIT_KIND_PICKUP
            && hit->hit_kind != HIT_KIND_TREASURE) {
            if (pl_act_dmg_armor_block(task, hit->hit_kind)) {
                PL_TAKE_HIT(task, hit);
            }

            MUTEKI_init(task);

            if (task->Pstate != PL_STATE_THROW_START && task->Pstate != PL_STATE_THROW_END) {
                pl_input_stop_vel(task);
                task->Pmove_accel = 0;
                pl_act_set(task, PL_STATE_THROW_START);
            }

            return 1;
        }

        PRINTF(("DMG_KIND[%d]\n", hit->hit_kind));

        switch (hit->hit_kind) {
            case HIT_KIND_NONE:
                break;

            case HIT_KIND_BODY:
                if (pl_act_dmg_armor_block(task, HIT_KIND_BODY)) {
                    PL_TAKE_HIT(task, hit);
                    pl_act_hurt_start(
                        task, pl_move_get_dir_to_point(task, ((ObjSolid *)hit->obj_head)->tx,
                                                       ((ObjSolid *)hit->obj_head)->ty,
                                                       ((ObjSolid *)hit->obj_head)->tz));
                    return 1;
                }

                MUTEKI_init(task);
                return 0;

            case HIT_KIND_TALK:
                if (task->Ptalk_fg == 0
                    && pl_act_is_facing_point(task, model->tx, model->ty, model->tz, 0x100)) {
                    if (g_scenario_delay[0] == 0 && (hit->Eflags_0c & ENE_STATE_CAN_TALK)
                        && task->Pground_kind != 0
                        && (g_sys_real.pl_controller[task->Pjoypad].btn_pressed & A_BUTTON)) {
                        task->Pinteract_task = hit;
                        task->Ptalk_fg = 1;
                        g_sys_real.pl_input_locked = 1;
                        pl_act_set(task, PL_STATE_TALK_APPROACH);
                        task->Pmove_accel = task->Pmax_speed = 0.0f;
                        task->Pvel_x = task->Pvel_y = task->Pvel_z = 0.0f;
                        hit->Eflags_0c |= ENE_STATE_TALKING;
                        ene_talk_stop_enemies();

#if !defined(JAPAN_0) && !defined(JAPAN_1)
                        pl_interact_clear_pad(task);
#endif

                        return 1;
                    }
                } else if (task->Ptalk_fg == 1) {
                    task->Ptalk_fg = 2;
                } else if (task->Ptalk_fg == 2) {
                } else if (task->Ptalk_fg == 3) {
                } else if (task->Ptalk_fg == 4) {
                }
                break;

            case HIT_KIND_S_ITEM:
                PRINTF(("**** DAMAGE S_ITEM ****\n"));
                pl_act_dmg_armor_block(task, HIT_KIND_S_ITEM);
                PL_TAKE_HIT(task, hit);
                pl_act_knock_back(task,
                                  pl_move_get_dir_to_point(task, ((ObjSolid *)hit->obj_head)->tx,
                                                           ((ObjSolid *)hit->obj_head)->ty,
                                                           ((ObjSolid *)hit->obj_head)->tz));
                return 1;

            case HIT_KIND_M_ITEM:
                PRINTF(("**** DAMAGE M_ITEM ****\n"));
                pl_act_dmg_armor_block(task, HIT_KIND_S_ITEM);
                PL_TAKE_HIT(task, hit);
                angle = pl_move_get_dir_to_point(task, ((ObjSolid *)hit->obj_head)->tx,
                                                 ((ObjSolid *)hit->obj_head)->ty,
                                                 ((ObjSolid *)hit->obj_head)->tz);
                speed_sq = SQ(hit->Evx) + SQ(hit->Evy) + SQ(hit->Evz);
                pl_act_knock_by_speed(task, angle, speed_sq);
                return 1;

            case HIT_KIND_SHOT:
                if (pl_act_dmg_armor_block(task, HIT_KIND_SHOT)) {
                    PL_TAKE_HIT(task, hit);
                    pl_act_hurt_start(
                        task, pl_move_get_dir_to_point(task, ((ObjSolid *)hit->obj_head)->tx,
                                                       ((ObjSolid *)hit->obj_head)->ty,
                                                       ((ObjSolid *)hit->obj_head)->tz));
                    return 1;
                }

                MUTEKI_init(task);
                return 0;

            case HIT_KIND_PICKUP:
                task->hit_ref = 0;
                break;

            case HIT_KIND_TREASURE:
                pl_act_reset(task);

                if (task->Pcharacter == CHR_EBI) {
                    pl_act_set(task, math_rand(2) ? PL_STATE_ITEM_GET : PL_STATE_ITEM_GET_2);
                    return 0;
                }

                pl_act_set(task, PL_STATE_ITEM_GET);
                return 0;

            case HIT_KIND_FATAL:
                if (task->Pground_kind != 0) {
                    if (pl_input_use_heal_item(task)) {
                        PRINTF(("**** REVIVE FROM FATAL ****\n"));
                        MUTEKI_init(task);
                        pl_act_hurt_start(
                            task, pl_move_get_dir_to_point(task, ((ObjSolid *)hit->obj_head)->tx,
                                                           ((ObjSolid *)hit->obj_head)->ty,
                                                           ((ObjSolid *)hit->obj_head)->tz));
                        return 0;
                    }

                    g_stats.health = 0;
                    PRINTF(("**** DAMAGE FATAL ****\n"));
                    SdSet2(0x168);
                    break_init(task);
                    task->Pstate = PL_STATE_FAINT_VANISH;
                    task->Panim_mode |= 0x80;
                    tsk_chg_for(task, pl_state_faint_vanish);

                    return 1;
                }

                if (task->Pinvincible_frames != 0) {
                    PRINTF(("**** FATAL 01 ,but muteki ****\n"));
                    return 0;
                }

                if (pl_act_dmg_armor_block(task, HIT_KIND_BODY)) {
                    PRINTF(("**** DAMAGE FATAL 01 ****\n"));
                    PL_TAKE_HIT(task, hit);
                    pl_act_hurt_start(
                        task, pl_move_get_dir_to_point(task, ((ObjSolid *)hit->obj_head)->tx,
                                                       ((ObjSolid *)hit->obj_head)->ty,
                                                       ((ObjSolid *)hit->obj_head)->tz));
                    return 1;
                }

                MUTEKI_init(task);
                break;
        }
    }

    return 0;
}

int pl_act_dmg_armor_block(Task *task, unsigned char kind)
{
    if (kind == HIT_KIND_SHOT) {
        if (g_stats.helmet == 0) {
            return 1;
        }

        if (--g_stats.helmet_hits <= 0) {
            g_stats.helmet = 0;
            g_stats.helmet_hits = 0;
        }
    } else {
        if (g_stats.armor == 0) {
            return 1;
        }

        if (--g_stats.armor_hits <= 0) {
            g_stats.armor = 0;
            g_stats.armor_hits = 0;
        }
    }

    return 0;
}

#ifndef JAPAN_0
void pl_act_dmg_take_hit(Task *task, Task *hit)
{
    pl_act_dmg_apply(task, hit);
    task->Pcontrol->gravity = -PL_GRAVITY;
    task->Pcontrol->forced_move = 0;
    task->Pfacing_override = 0;
    task->Pcontrol->aim_angle = 0;
    task->Pcontrol->forced_angle = 0;
}
#endif

void pl_act_dmg_apply(Task *player, Task *hit)
{
    int scale;
    int damage;
    signed char loss;

    if (player->Pcharacter == CHR_GOE && player->Pcontrol->jyutu_time != 0
        && player->Pcontrol->jyutu_time != PL_MAGIC_UNTIMED) {
        scale = 2;
    } else {
        scale = 1;
    }

    if (hit == NULL) {
        damage = -1;
    } else {
        damage = hit->Eatk_power * -1.0f;
    }

    if (damage == 0) {
        PRINTF(("**** Eatk_power = 0 !! ****\n"));
        damage = -1;
    }

    loss = damage * scale;
    pl_change_add_health(loss);
    player->hit_flags &= ~HIT_FLAG_HITTABLE;
    player->hit_ref = 0;
    player->Pcontrol->charge_frames = 0;
    player->Pcontrol->charge_level = 0;
    player->Pcontrol->slide_flags = 0;
    pl_se_play_rand_sd(player, 2);

#ifdef JAPAN_0
    player->Pcontrol->gravity = -PL_GRAVITY;
    player->Pcontrol->forced_move = 0;
    player->Pfacing_override = 0;
    player->Pcontrol->aim_angle = 0;
    player->Pcontrol->forced_angle = 0;
#endif
}

void pl_act_hurt_start(Task *task, short angle)
{
    task->Pcontrol->forced_move = 0;
    task->Pvel_z = task->Pvel_y = task->Pvel_x = 0.0f;
    task->Pcontrol->forced_speed = 1.0f;
    task->Pmove_accel = task->Pmax_speed = 1.0f;

    if (pl_interact_is_ebi_magic_on(task)) {
        task->Pvertical_speed = 1.2f;
    } else {
        task->Pvertical_speed = 3.0f;
    }

    task->Pcontrol->forced_angle = ((angle + ANGLE_HALF) & ANGLE_MASK) | ANGLE_NONE;
    pl_act_set(task, PL_STATE_HURT_START);
    task->Pcontrol->jump_start_y = g_pl_sld[task->Pjoypad]->ty;
    task->Pcontrol->state_timer = 0;
}

void pl_act_burnt_start(Task *task, short angle)
{
    task->Pcontrol->forced_move = 0;
    task->Pvel_z = task->Pvel_y = task->Pvel_x = 0.0f;
    task->Pcontrol->forced_speed = task->Pmax_speed = task->Pmove_accel =
        pl_interact_is_ebi_magic_on(task) ? 2.4f * 0.4f : 2.4f;

    if (pl_interact_is_ebi_magic_on(task)) {
        task->Pvertical_speed = 7.0f * 0.4f;
    } else {
        task->Pvertical_speed = 7.0f;
    }

    task->Pcontrol->forced_angle = (angle | ANGLE_NONE) & ANGLE_MASK;
    pl_act_set(task, PL_STATE_BURNT);
    task->Pcontrol->jump_start_y = g_pl_sld[task->Pjoypad]->ty;
    task->Pcontrol->state_timer = 0;
}

void pl_act_knock_back(Task *task, short angle)
{
    short diff;

    task->Pcontrol->forced_move = 1;
    task->Pvel_z = task->Pvel_y = task->Pvel_x = 0.0f;
    task->Pcontrol->forced_speed = 4.0f;
    task->Pmove_accel = task->Pmax_speed = 4.0f;

    diff = task->Pangle - angle;
    if (ABS(diff) >= 0x100) {
        task->Pcontrol->forced_angle = (angle + ANGLE_HALF) & ANGLE_MASK;
        pl_act_set(task, PL_STATE_KNOCKED_FORWARD);
    } else {
        task->Pcontrol->forced_angle = ((angle + ANGLE_HALF) & ANGLE_MASK) | ANGLE_NONE;
        task->Pangle = angle;
        pl_act_set(task, PL_STATE_KNOCKBACK_START);
    }
}

void pl_act_knock_by_speed(Task *task, short angle, float other_speed)
{
    PRINTF(("other_speed[%f]\n", other_speed));

    if (other_speed > 8.0f) {
        pl_act_knock_back(task, angle);
    } else {
        pl_act_hurt_start(task, angle);
    }
}

void pl_act_reset(Task *task)
{
    ObjSolid *head = (ObjSolid *)task->obj_head;
    float x = head->tx;
    float y = head->ty;
    float z = head->tz;
    unsigned short heading;

    task->Pcontrol->forced_move = 0;
    task->Pcontrol->forced_angle = task->Pcontrol->aim_angle = task->Pfacing_override = 0;
    task->Pcontrol->effect_tasks[0] = task->Pcontrol->effect_tasks[0] =
        task->Pcontrol->effect_tasks[0] = NULL;

    atk_main_end_marked(task, 1);
    task->hit_ref = 0;
    task->hit_flags &= ~HIT_FLAG_HITTABLE;
    task->Pmax_speed = 0.0f;
    task->Pmove_accel = 0.0f;

    heading = atk_main_get_cam_angle(task, &x, &y, &z);
    task->Pangle = heading;
}

void pl_act_face_anim_run(Task *task)
{
    pl_act_face_anim_step(task);
}

unsigned char pl_act_set_keep_frame(Task *task, unsigned char state)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;
    float frame = model->time;
    float length = (*anime_get_frame_count)(model);
    float new_len;
    unsigned char result = pl_act_set(task, state);

    new_len = (*anime_get_frame_count)(model);
    model->time = frame / length * new_len;
    return result;
}

unsigned char pl_act_set_hold(Task *task, unsigned char state, float blend, int flags)
{
    unsigned char result = pl_act_begin(task, state, blend);

    if (flags & 0x81) {
        task->Panim_mode = 1;
    } else {
        task->Panim_mode = 0;
    }

    return result;
}

unsigned char pl_act_set(Task *task, unsigned char state)
{
    return pl_act_begin(task, state, 0.0f);
}

unsigned char pl_act_set_last_frame(Task *task, unsigned char act)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    act = pl_act_begin(task, act, 0.0f);
    model->time = (*anime_get_frame_count)(model)-1.0f;
    return act;
}

unsigned char pl_act_begin(Task *task, unsigned char act_kind, float blend)
{
    ObjSolid *head = (ObjSolid *)task->obj_head;
    PlAct *action;
    unsigned char hold;

    if (act_kind < 0 || act_kind >= PL_STATE_COUNT) {
        PRINTF(("act_kind fault!![%x] no change.\n", act_kind));
        return 0;
    }

    if (act_kind == PL_STATE_IDLE && !g_sys_real.pl_input_locked
        && !g_sys_real.event_input_locked) {
        task->Pidle_frames = 0;

        if (g_stats.max_health >= g_stats.health * 4 && !g_sys_real.pl_input_locked
            && !g_sys_real.event_input_locked && !g_sys_real.pl_event_mode) {
            act_kind = PL_STATE_LOW_HEALTH_IDLE;
        }
    }

    g_pl_col_ledge_check_on = 1;
    action = &g_pl_act_chr_actions[task->Pcharacter][act_kind];

    if (!task->Pcontrol->changing_chr) {
        task->Ptm_inc = (float)action->speed / 100.0;
        task->Pcontrol->tm_axc = 0.0f;
        task->Panim_mode = action->mode & 0x81;
        head->blend = blend;
        head->time = 0.0f;
    }

    task->anim_se = action->se;
    head->AModel = action->anim + ANIME_KIND_JCHAR;

    if (task->Pstate != act_kind) {
        task->Pstate = act_kind;
        hold = task->Pcontrol->changing_chr;
        if (!hold) {
            PRINTF(("DPmdl_exchg=[%d]\n", act_kind));
            pl_change_load_act_data(task, act_kind);
            pl_change_replace_models(task);
            hold = task->Pcontrol->changing_chr;
        }
    } else {
        PRINTF(("SAME-ANIME DATA. NO TRANS\n"));
        hold = task->Pcontrol->changing_chr;
    }

    if (!hold) {
        pl_act_face_anim_start(task);
    }

    tsk_chg_for(task, g_pl_act_state_funcs[act_kind]);
    pl_act_sync_shadow(task);
    return act_kind;
}

void pl_act_face_anim_start(Task *task)
{
    PlAct *action = &g_pl_act_chr_actions[task->Pcharacter][task->Pstate];
    PlFaceFrame *faces = action->face_frames;
    unsigned short slots[3] = { 3, 4, 5 };
    int i;
    int row;
    unsigned int wave;

    for (i = 0; i < 2; i++) {
        row = pl_act_get_face_row(task, i);
        wave = (faces + row)->texture;
        pl_change_load_act_wave(task, wave, slots[i]);
        g_pl_act_face_anim_started[task->Pjoypad][i] = 1;
        task->Pface_anim[i] = 0;
        task->Pface_anim[3 + i] = 0;
    }
}

void pl_act_face_anim_step(Task *task)
{
    PlAct *action = &g_pl_act_chr_actions[task->Pcharacter][task->Pstate];
    PlFaceFrame *faces = action->face_frames;
    unsigned short slots[3] = { 3, 4, 5 };
    int i;
    int row;
    unsigned char *step;
    unsigned char *start;

    for (i = 0; i < 2; i++) {
        row = pl_act_get_face_row(task, i);
        step = &task->Pface_anim[i];

        if (g_pl_act_face_anim_started[task->Pjoypad][i]) {
            g_pl_act_face_anim_started[task->Pjoypad][i] = 0;
        } else {
            start = &task->Pface_anim[3 + i];
            pl_act_face_anim_advance(task, (faces + *step + row)->end_frame, step, start, row,
                                     faces, slots[i]);
        }
    }
}

unsigned char pl_act_get_face_row(Task *task, int part)
{
    PlAct *action = &g_pl_act_chr_actions[task->Pcharacter][task->Pstate];

    if (part == 0) {
        return 0;
    }
    if (part == 1) {
        return action->face_row_1;
    }

    return action->face_row_2;
}

void pl_act_face_anim_advance(Task *task, unsigned char frames, unsigned char *step,
                              unsigned char *start, unsigned char row, PlFaceFrame *faces,
                              unsigned char slot)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;
    int end;
    unsigned int wave;

    if (model->time == 0.0) {
        *step = 0;
        *start = 0;
        frames = (faces + *step + row)->end_frame;
    }

    end = *start + frames;
    if (end <= model->time || model->time < task->Pcontrol->tm_axc + task->Ptm_inc
        || model->time == 0.0f) {
        if (model->time != 0.0f && end != 0) {
            (*step)++;
        }

        wave = (faces + *step + row)->texture;
        if (wave == 0) {
            return;
        }

        if (wave == 0xFF) {
            *step = 0;
            *start = 0;
            wave = (faces + *step + row)->texture;
        }

        pl_change_load_act_wave(task, wave, slot);
    }
}

int pl_act_is_facing_point(Task *task, float x, float y, float z, unsigned short range)
{
    short diff;

    diff = (pl_move_get_dir_to_point(task, x, y, z) & ANGLE_MASK) - (task->Pangle & ANGLE_MASK);
    diff &= ANGLE_MASK;

    if (diff > ANGLE_HALF) {
        diff = ANGLE_FULL - diff;
    }

    return diff <= range;
}

int pl_act_turn_to_point(Task *task, float x, float y, float z, unsigned short step)
{
    return pl_act_turn_to_yaw(task, pl_move_get_dir_to_point(task, x, y, z), step);
}

int pl_act_turn_toward(Task *task, unsigned short target, unsigned short step)
{
    return pl_act_turn_to_yaw(task, target, step);
}

int pl_act_turn_to_yaw(Task *task, unsigned short target, unsigned short step)
{
    short diff;
    short turn;

    diff = (target & ANGLE_MASK) - (task->Pangle & ANGLE_MASK);
    diff &= ANGLE_MASK;
    turn = diff > ANGLE_HALF ? -step : step;

    if (diff < step) {
        task->Pangle = target;
        return 1;
    }

    task->Pangle += turn;
    return 0;
}

Task *pl_act_find_aim_target(Task *task, Task *list, unsigned short kind, unsigned short arc,
                             float range)
{
    Task *found;
    ObjSolid *model;
    ObjSolid *other;
    float best;
    Task *hit;
    float dx;
    float dy;
    float dz;
    float dist;
    unsigned short depth;
    short turn;
    int angle;

    hit = (Task *)list->next;
    best = 0.0f;
    depth = list->level;
    model = (ObjSolid *)task->obj_head;
    found = NULL;

    for (; hit != NULL; hit = (Task *)hit->next) {
        if (depth >= hit->level) {
            break;
        }
        if (hit->Etype != kind) {
            continue;
        }

        other = (ObjSolid *)hit->obj_head;
        dx = ABS(other->tx - model->tx);
        dy = ABS(other->ty - model->ty);

        dz = ABS(other->tz - model->tz);
        if (range < dx || range < dy || range < dz) {
            continue;
        }
        if (kind == OBJECT_manji_block && dx * dx + dz * dz <= SQ(5 * ROOT3 + 11.5)) {
            continue;
        }

        dist = dx * dx + dy * dy + dz * dz;
        if (!(range * range < dist) && (best == 0 || dist < best)) {
            angle = pl_move_get_dir_to_point(task, other->tx, other->ty, other->tz);

            if (task->Pcontrol->aim_angle == 0) {
                turn = ABS((short)((short)(task->Pangle & ANGLE_MASK) - angle));
            } else {
                turn = ABS((short)((short)(task->Pcontrol->aim_angle & ANGLE_MASK) - angle));
            }

            if (turn > ANGLE_HALF) {
                turn = ANGLE_FULL - turn;
            }

            if (!(arc < turn)
                && !pl_act_is_path_blocked((Vec3f *)&model->tx, (Vec3f *)&other->tx, 10.0f)) {
                best = dist;
                found = hit;
            }
        }
    }

    return found;
}

Task *pl_act_find_near_kind(Task *player, Task *root, unsigned short kind, unsigned short arc,
                            float range, float height, float tolerance)
{
    unsigned short depth = root->level;
    Task *found = NULL;
    ObjSolid *model = (ObjSolid *)player->obj_head;
    float best = 0.0f;
    Task *task = (Task *)root->next;
    float dist;

    while (task != NULL) {
        if (depth >= task->level) {
            break;
        }

        if (task->Etype == kind
            && !(tolerance < ABS(((ObjSolid *)task->obj_head)->ty + height - model->ty))) {
            dist = ((((ObjSolid *)task->obj_head)->tx - model->tx)
                    * (((ObjSolid *)task->obj_head)->tx - model->tx))
                 + ((((ObjSolid *)task->obj_head)->tz - model->tz)
                    * (((ObjSolid *)task->obj_head)->tz - model->tz));
            if (!(range * range < dist) && (best == 0 || dist < best)) {
                best = dist;
                found = task;
            }
        }

        task = (Task *)task->next;
    }

    return found;
}

int pl_act_is_path_blocked(Vec3f *from, Vec3f *to, float step)
{
    float dx = to->x - from->x;
    float dy = to->y - from->y;
    float dz = to->z - from->z;
    float dist = sqrtf(dx * dx + dy * dy + dz * dz);
    float rest;
    float scale;
    int count = 0;
    int i;

    if (dist <= step) {
        return 0;
    }

    rest = dist - 5 * ROOT3;
    while (step < rest) {
        rest -= step;
        count++;
    }

    scale = step / dist;
    dx *= scale;
    dy *= scale;
    dz *= scale;

    for (i = 1; i <= count; i++) {
        if (vram_is_inside(from->x + dx * i, from->y + dy * i, from->z + dz * i) == COL_HIT) {
            return 1;
        }
    }

    return 0;
}

void pl_act_vec_tilt_up(Vec3f *v, Vec3f *out)
{
    float scale = -(v->y / (v->z * v->z + (v->x * v->x + v->y * v->y)));

    out->x = v->x * scale;
    out->y = v->y * scale + 1.0;
    out->z = v->z * scale;
    math_normalize(out);
}

int pl_act_find_side_ground(ObjSolid *model, float side, float range, float height,
                            unsigned short flags, Vec3f *out, Vec3f *normal)
{
    int pad[3];
    Vec3f from;
    Vec3f to;
    int pad2[22];
    ColHit ray;
    int pad3;

    side *= model->sz;
    range *= model->sz;
    height *= model->sz;

    if (flags & 0x10) {
        from.x = model->tx;
        from.y = model->ty;
        from.z = model->tz;

        if ((flags & 1) && (flags & 4)) {
            if (flags & 8) {
                to.x = -side;
            } else {
                to.x = side;
            }

            to.z = 0.0f;
        } else {
            to.x = 0.0f;

            if (flags & 1) {
                to.z = -side;
            } else {
                to.z = side;
            }
        }

        to.y = 0;
        solid_atari_rotate(model->rx, model->ry, model->rz, &to.x, &to.y, &to.z);
        to.x += model->tx;
        to.y += model->ty;
        to.z += model->tz;
    } else {
        if ((flags & 1) || (flags & 4)) {
            from.x = 0.0f;

            if (flags & 1) {
                from.z = side;
            } else {
                from.z = -side;
            }
        } else {
            if (flags & 8) {
                from.x = side;
            } else {
                from.x = -side;
            }

            from.z = 0.0f;
        }

        from.y = 0;
        solid_atari_rotate(model->rx, model->ry, model->rz, &from.x, &from.y, &from.z);
        from.x += model->tx;
        from.y += model->ty;
        from.z += model->tz;

        to.x = model->tx;
        to.y = model->ty;
        to.z = model->tz;
    }

    if (!pl_act_walk_find_ground(&from, &to, 0, 0, range, height, out, &ray)) {
        return 0;
    }
    if (ray.result == 0 || ABS(ray.normal.y) >= 0.258819045f) {
        return 0;
    }

    normal->x = ray.normal.x;
    normal->y = ray.normal.y;
    normal->z = ray.normal.z;
    return 1;
}

int pl_act_walk_find_ground(Vec3f *from, Vec3f *to, int unused1, int unused2, float range,
                            float height, Vec3f *out, ColHit *ray)
{
    float dx = to->x - from->x;
    float dy = to->y - from->y;
    float dz = to->z - from->z;
    float dist_sq;
    float dist;
    float x;
    float y;
    float z;
    int hit;
    float drop;
    float ground_x;
    float ground_y;
    float ground_z;
    Vec3f *point;
    Vec3f pos = { 0.0f, 0.0f, 0.0f };
    ColHit down;
    int found;

    dist_sq = dx * dx + dy * dy + dz * dz;
    dist = sqrtf(dist_sq);
    if (dist <= range) {
        return 0;
    }

    out->x = out->y = out->z = 0.0f;
    point = &pos;
    found = pl_act_probe_gap(from, to, range, height, point);
    if (found) {
        x = pos.x;
        y = pos.y;

        z = pos.z;
        down = vram_cast(x, y, z, 0.0f, -1.0f, 0.0f);
        hit = down.result;
        if (hit == COL_HIT) {
            ground_x = pos.x;
            out->x = ground_x;
            drop = down.ans_y;
            ground_y = pos.y + drop;
            out->y = ground_y;
            ground_z = pos.z;
            out->z = ground_z;
            *ray = vram_cast(from->x, from->y - height, from->z, -(to->x - from->x), 0.0f,
                             -(to->z - from->z));
        } else {
            found = 0;
        }
    }

    return found;
}

int pl_act_probe_gap(Vec3f *from, Vec3f *to, float range, float height, Vec3f *out)
{
    float dx;
    float dy;
    float dz;
    float dist;
    float rest;
    float step;
    float last_x;
    float last_y;
    float last_z;
    int steps;
    int i;
    float x;
    float y;
    float z;
    ColHit down;
    int found;
    float from_x;
    float from_y;
    float from_z;
    float frac;

    steps = 0;
    from_x = from->x;
    dx = to->x - from_x;
    from_y = from->y;
    dy = to->y - from_y;
    from_z = from->z;
    dz = to->z - from_z;
    found = 0;

    dist = sqrtf(dx * dx + dy * dy + dz * dz);
    rest = dist;
    while (range < rest) {
        rest -= range;
        steps++;
    }

    frac = rest / dist;
    step = range / dist;
    last_x = frac * dx;
    last_y = frac * dy;
    last_z = frac * dz;
    x = from_x;
    y = from_y - height;
    z = from_z;
    dx *= step;
    dy *= step;
    dz *= step;

    for (i = 0; i <= steps + 1; i++) {
        if (vram_is_inside(x, y, z) == COL_HIT) {
            out->x = x;
            out->y = y;
            out->z = z;

            if (i == steps) {
                x += last_x;
                y += last_y;
                z += last_z;
            } else {
                x += dx;
                y += dy;
                z += dz;
            }
        } else {
            found = 1;
            break;
        }
    }

    if (i == 0 || i == steps + 2) {
        found = 0;
    }

    return found;
}

int pl_act_get_dir_to_model(ObjSolid *obj, Vec3f *point)
{
    Vec3f dir = { 0.0f, 1.0f, 0.0f };

    return math_angle_to_point(obj, &dir, obj->tx - point->x, obj->ty - point->y,
                               obj->tz - point->z);
}

int WATER_CK(Task *task)
{
    if (g_stats.health <= 0) {
        return 1;
    }

    if (task->Pcontrol->water_kind && task->Pstate != PL_STATE_SWIM_IDLE
        && task->Pstate != PL_STATE_SWIM && task->Pstate != PL_STATE_SWIM_START
        && task->Pstate != PL_STATE_SWIM_END && task->Pstate != PL_STATE_HURT_SWIMMING
        && task->Pstate != PL_STATE_FAINT_SWIMMING_START && task->Pstate != PL_STATE_FAINT_SWIMMING
        && task->Pstate != PL_STATE_CHANGE_CHR && task->Pstate != PL_STATE_MINI_EBISU_START
        && task->Pstate != PL_STATE_MINI_EBISU_END &&
#if !defined(JAPAN_0) && !defined(JAPAN_1)
        task->Pstate != PL_STATE_SUDDEN_IMPACT_START && task->Pstate != PL_STATE_SUDDEN_IMPACT_END
        &&
#endif
        (task->Pcharacter != CHR_YAE || task->Pcontrol->jyutu_time != PL_MAGIC_UNTIMED)) {
        if (task->Pstate != PL_STATE_HURT_SWIMMING && task->Pstate != PL_STATE_MERMAID_HURT
            && pl_interact_is_in_hurt_state(task)) {
            PRINTF((">>>> MUTEKI_init in WATER_CK\n"));
            MUTEKI_init(task);
        }

#ifndef JAPAN_0
        if (task->Pstate >= PL_STATE_SLIDE_KUNG_FU && task->Pstate < PL_STATE_LADDER_CLIMB_UP) {
            PRINTF((">>>> SLIDE_end in WATER_CK\n"));
            SLIDE_end(task);
        }
#endif

        task->hit_ref = 0;
        task->Pcontrol->buoyancy = task->Pcontrol->gravity * -1.3f;
        pl_init_clear_controls(task);

#ifndef JAPAN_0
        task->Pcontrol->charge_frames = 0;
#endif

        pl_act_set(task, PL_STATE_SWIM_IDLE);
        return 1;
    }

    return 0;
}

int pl_act_charge_weapon(Task *task)
{
#if !defined(JAPAN_0) && !defined(JAPAN_1)
    if (g_stats.health <= 0) {
        task->Pcontrol->charge_frames = 0;
        return 0;
    }
#endif

    if (task->Pcharacter == CHR_YAE) {
        if (g_stats.weapon == WEAPON_SUB_1 || pl_interact_is_in_mermaid_state(task)) {
            task->Pcontrol->charge_frames = 0;
            return 0;
        }
    } else if (g_stats.weapon != WEAPON_SUB_2 || g_save.has_charge[task->Pjoypad] == 0) {
        task->Pcontrol->charge_frames = 0;
        return 0;
    }

#if defined(JAPAN_0) || defined(JAPAN_1)
    if (pl_interact_is_ebi_magic_on(task)) {
#else
    if (pl_interact_is_ebi_magic_on(task) || pl_interact_is_in_ladder_state(task)) {
#endif

        return 0;
    }

    if (g_sys_real.pl_controller[task->Pjoypad].btn_held_down & B_BUTTON) {
        task->Pcontrol->charge_frames++;
        pl_act_start_sword_shield(task);

        if ((task->Pcharacter != CHR_YAE || g_stats.weapon != WEAPON_MAIN)
            && task->Pcontrol->charge_frames == 15) {
            PRINTF(("TAMEKIRA REQ\n"));
            SdSet2(0x24C);
            atk_main_start(task, ATK_KIND_CHARGE_SPARKLE);
        }

        if (task->Pcontrol->charge_frames == 60 && task->Pcharacter == CHR_YAE
            && g_stats.weapon == WEAPON_SUB_2) {
            atk_main_start(task, ATK_KIND_LOCK_ON);
        }

        if (task->Pcontrol->charge_frames >= 60) {
            return 2;
        }
        if (task->Pcontrol->charge_frames < 15) {
            return 0;
        }

        return 1;
    }

    if (task->Pcontrol->charge_frames >= 60) {
        task->Pcontrol->charge_frames = 0;
        return 3;
    }

    task->Pcontrol->charge_frames = 0;
    return 0;
}

int pl_act_start_sword_shield(Task *task)
{
    if (task->Pcharacter == CHR_YAE && task->Pcontrol->charge_frames == 20
        && g_stats.weapon == WEAPON_MAIN && g_save.weapon_level[task->Pcharacter] > 0
        && (task->Pstate == PL_STATE_IDLE || task->Pstate == PL_STATE_LOW_HEALTH_IDLE)) {
        if (g_save.weapon_level[task->Pcharacter] == 1) {
            PRINTF(("SHIELD 1\n"));
            pl_act_set(task, PL_STATE_LEVEL_2_SWORD_SHIELD_START);
        } else if (g_save.weapon_level[task->Pcharacter] == 2) {
            PRINTF(("SHIELD 2\n"));
            pl_act_set(task, PL_STATE_LEVEL_3_SWORD_SHIELD_START);
        }

        pl_input_sword_shield_setup(task);
        return 1;
    }

    return 0;
}

Gfx *pl_act_build_tint_dl(int prim, Gfx *gfx, Gfx *dl, int prim_r, int prim_g, int prim_b,
                          int env_r, int env_g, int env_b, int env_a)
{
    Gfx *g = gfx;

    gSPDisplayList(g++, dl);

    if (prim) {
        gDPSetPrimColor(g++, 0, 0, prim_r, prim_g, prim_b, 0);
    }

    gDPSetEnvColor(g++, env_r, env_g, env_b, env_a);
    gSPEndDisplayList(g++);
    osWritebackDCache(gfx, (unsigned int)g - (unsigned int)gfx);
    return gfx;
}
