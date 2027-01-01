/*
 * Author: Koichi Yagi
 */

#include "douchu/pl_goe.h"
#include "douchu/atk_main.h"
#include "douchu/pl_act.h"
#include "douchu/pl_input.h"
#include "douchu/pl_interact.h"
#include "douchu/pl_se.h"
#include "enemy/ene_spawn.h"
#include "stage_object_types.h"
#include "sys/anime.h"
#include "sys/sd_main.h"
#include "sys/solid_atari.h"
#include "sys/sys.h"
#include "sys/vram.h"

void pl_goe_chain_pipe_start(Task *task, ObjSolid *obj)
{
    if (pl_goe_chain_pipe_aim(task, PL_STATE_CHAIN_PIPE_REEL_OUT) != 0) {
        pl_input_slow_down(task, -0.6f);
        pl_input_turn_to_target(task, 0x10);
    }
}

void pl_goe_chain_pipe_reel_out(Task *task, ObjSolid *obj)
{
    pl_goe_chain_pipe_hold(task, PL_STATE_CHAIN_PIPE_END, PL_STATE_CHAIN_PIPE_PULL_IN);
}

void pl_goe_chain_pipe_end(Task *task, ObjSolid *obj)
{
    pl_goe_wait_anim_or_btn(task, ATK_POSE_STAND, PL_STATE_IDLE);
}

void pl_goe_chain_pipe_pull_in(Task *task, ObjSolid *obj)
{
    pl_goe_chain_pipe_pull(task, PL_STATE_CHAIN_PIPE_STAND_UP);
}

void pl_goe_chain_pipe_stand_up(Task *task, ObjSolid *obj)
{
    pl_goe_land_step(task, PL_STATE_IDLE);
}

void pl_goe_chain_pipe_start_prone(Task *task, ObjSolid *obj)
{
    pl_goe_chain_pipe_aim(task, PL_STATE_CHAIN_PIPE_REEL_OUT_PRONE);
}

void pl_goe_chain_pipe_reel_out_prone(Task *task, ObjSolid *obj)
{
    pl_goe_chain_pipe_hold(task, PL_STATE_CHAIN_PIPE_END_PRONE, PL_STATE_CHAIN_PIPE_PULL_IN_PRONE);
}

void pl_goe_chain_pipe_end_prone(Task *task, ObjSolid *obj)
{
    pl_goe_wait_anim_or_btn(task, ATK_POSE_PRONE, PL_STATE_PRONE_IDLE);
}

void pl_goe_chain_pipe_pull_in_prone(Task *task, ObjSolid *obj)
{
    pl_goe_chain_pipe_pull(task, PL_STATE_CHAIN_PIPE_STAND_UP_PRONE);
}

void pl_goe_chain_pipe_stand_up_prone(Task *task, ObjSolid *obj)
{
    pl_interact_raise_height(task);
    pl_goe_land_step(task, PL_STATE_IDLE);
}

void pl_goe_chain_pipe_start_air(Task *task, ObjSolid *obj)
{
    pl_input_walk_state_for_stick(task);

    if ((*anime_get_frame_count)(obj)-1.0f <= obj->time) {
        if (task->Pground_kind != 0) {
            task->Pmax_speed = 0.0f;
            task->Pmove_accel = 0.0f;
            task->Pvel_z = 0.0f;
            task->Pvel_y = 0.0f;
            task->Pvel_x = 0.0f;
            pl_act_set(task, PL_STATE_CHAIN_PIPE_REEL_OUT);
        } else {
            task->Pcontrol->aim_angle = task->Pcontrol->angle;
            pl_act_set(task, PL_STATE_CHAIN_PIPE_REEL_OUT_AIR);
        }

        atk_main_start(task, ATK_KIND_CHAIN_PIPE);
        SdSet2(0x205);
        SdSet2(0x20B);
    }
}

void pl_goe_chain_pipe_reel_out_air(Task *task, ObjSolid *obj)
{
    int result = atk_main_get_state(task, ATK_KIND_CHAIN_PIPE);
    Task *target;
    ObjSolid *target_solid;

    if (result < 0) {
        PRINTF(("NO CHAIN. QUIT 00\n"));
        pl_act_set(task, PL_STATE_IDLE);
        return;
    }

    if (result == 3) {
        task->Pcontrol->aim_angle = 0;
        task->Pfacing_override = 0;
        SdSet2(0x206);

        if (task->Pground_kind != 0) {
            pl_act_set(task, PL_STATE_CHAIN_PIPE_END);
            return;
        }

        if (task->Pvertical_speed <= 0.0f) {
            pl_input_fall_setup(task);
            pl_act_set_hold(task, PL_STATE_FALL, 0.0f, task->Panim_mode);
            return;
        }

        pl_act_set(task, PL_STATE_JUMP_START);
        return;
    }

    task->Pcontrol->ene_D =
        pl_act_find_aim_target(task, g_ene_mgr.col_root, OBJECT_manji_block, 0x80, 115.0f);
    target = task->Pcontrol->ene_D;
    target_solid = target != NULL ? (ObjSolid *)target->obj_head : NULL;
    PRINTF(("00:pl_ty[%f]\n", obj->ty));

    if (target_solid != NULL && obj->ty - target_solid->ty <= 8.0f) {
        task->Pmax_speed = 0.0f;
        task->Pmove_accel = 0.0f;
        task->Pvel_z = 0.0f;
        task->Pvel_y = 0.0f;
        task->Pvel_x = 0.0f;

        pl_act_turn_to_point(task, target_solid->tx, target_solid->ty, target_solid->tz, 0x80);
        atk_main_chain_pipe_latch(atk_main_find(task, ATK_KIND_CHAIN_PIPE), task,
                                  task->Pcontrol->ene_D);
        PRINTF(("**** JOINT-00 :ene_D[%x]****\n", task->Pcontrol->ene_D));
        SdSet2(0x21C);

        task->Pcontrol->gravity = 0;
        task->Pvertical_speed = 0.0f;
        task->hit_flags &= ~HIT_FLAG_HITTABLE;
        task->Pcontrol->aim_angle = 0;
        task->Pfacing_override = 0;

        pl_act_set(task, PL_STATE_CHAIN_PIPE_PULL_IN);
        return;
    }

    if (task->Pground_kind != 0) {
        task->Pfacing_override = 0;
        task->Pmax_speed = 0.0f;
        task->Pmove_accel = 0.0f;
        task->Pvel_z = 0.0f;
        task->Pvel_y = 0.0f;
        task->Pvel_x = 0.0f;
    } else {
        pl_input_walk_state_for_stick(task);

#ifdef JAPAN_0
        task->Pfacing_override = task->Pcontrol->aim_angle;
#else
        task->Pfacing_override = task->Pcontrol->aim_angle | 0x8000;
#endif
    }
}

int pl_goe_chain_pipe_aim(Task *task, unsigned char state)
{
    ObjSolid *solid = (ObjSolid *)task->obj_head;
    Task *target = task->Pcontrol->ene_D;
    ObjSolid *target_solid;

    if (target != NULL) {
        target_solid = (ObjSolid *)target->obj_head;
        pl_act_turn_to_point(task, target_solid->tx, target_solid->ty, target_solid->tz, 0x20);

        if ((*anime_get_frame_count)(solid)-1.0f <= solid->time) {
            atk_main_start(task, ATK_KIND_CHAIN_PIPE);
            SdSet2(0x205);
            SdSet2(0x20B);
            task->Pcontrol->state_timer = 0;
            pl_act_set(task, state);
        }

        return 0;
    }

    if ((*anime_get_frame_count)(solid)-1.0f <= solid->time) {
        atk_main_start(task, ATK_KIND_CHAIN_PIPE);
        SdSet2(0x205);
        SdSet2(0x20B);
        pl_act_set(task, state);
    }

    return 1;
}

void pl_goe_chain_pipe_hold(Task *task, unsigned char state_a, unsigned char state_b)
{
    int result = atk_main_get_state(task, ATK_KIND_CHAIN_PIPE);

    if (result < 0) {
        PRINTF(("NO CHAIN. QUIT 01\n"));
        task->Pcontrol->forced_speed = 0.0f;
        task->Pvel_x = 0.0f;
        task->Pvel_y = 0.0f;
        task->Pvel_z = 0.0f;
        task->Pground_normal.x = 0.0f;
        task->Pground_normal.z = 0.0f;
        task->Pground_normal.y = 1.0f;
        pl_act_set(task, state_a);
    } else if (result == 3) {
        pl_act_set(task, state_a);
        SdSet2(0x206);
    } else if (task->Pcontrol->ene_D != NULL) {
        task->Pcontrol->state_timer = 0;
        task->hit_flags &= ~HIT_FLAG_HITTABLE;
        task->Pcontrol->gravity = 0;
        pl_act_set(task, state_b);
    }
}

void pl_goe_wait_anim_or_btn(Task *task, unsigned short pose, unsigned char state)
{
    ObjSolid *solid = (ObjSolid *)task->obj_head;

    if (g_sys_real.pl_controller[task->Pjoypad].btn_pressed & B_BUTTON) {
        pl_input_atk_start(task, pose);
    }

    if ((*anime_get_frame_count)(solid)-1.0f <= solid->time) {
        task->Pcontrol->forced_move = 0;
        pl_act_set(task, state);
    }
}

void pl_goe_chain_pipe_pull(Task *task, unsigned char state)
{
    ObjSolid *solid = (ObjSolid *)task->obj_head;
    int result = atk_main_get_state(task, ATK_KIND_CHAIN_PIPE);
    Task *effect;

    PRINTF(("===jimen[%d],hit=[%d]\n", task->Pground_kind, pl_goe_is_wall_ahead(solid)));
    task->hit_flags &= ~HIT_FLAG_HITTABLE;

    if (result < 0) {
        PRINTF(("NO CHAIN. QUIT 02\n"));
        task->Pcontrol->forced_speed = 0.0f;
        task->Pvel_x = 0.0f;
        task->Pvel_y = 0.0f;
        task->Pvel_z = 0.0f;
        task->Pground_normal.x = 0.0f;
        task->Pground_normal.z = 0.0f;
        task->Pground_normal.y = 1.0f;

        pl_act_set(task, state);
        return;
    }

    if (result == 3 || task->Pwall_group != 0 || pl_goe_is_wall_ahead(solid) != 0) {
        effect = atk_main_find(task, ATK_KIND_CHAIN_PIPE);
        if (effect != NULL) {
            effect->PAquit = 1;
        }

        PRINTF(("chain killed!!\n"));
        SdSet2(0x206);
        task->Pcontrol->state_timer = 0;
        task->Pcontrol->forced_speed = 0.0f;
        task->Pvel_x = 0.0f;
        task->Pvel_y = 0.0f;
        task->Pvel_z = 0.0f;
        task->Pground_normal.x = 0.0f;
        task->Pground_normal.z = 0.0f;
        task->Pground_normal.y = 1.0f;

        pl_act_set(task, state);
        return;
    }

    if (task->Pcontrol->state_timer++ == 0) {
        task->Pvertical_speed = 0.0f;
        task->Pcontrol->gravity = 0.0f;
        atk_main_chain_pipe_latch(atk_main_find(task, ATK_KIND_CHAIN_PIPE), task,
                                  task->Pcontrol->ene_D);
        PRINTF(("**** JOINT-11 :ene_D[%x]****\n", task->Pcontrol->ene_D));
        SdSet2(0x21C);
    }
}

int pl_goe_is_wall_ahead(ObjSolid *solid)
{
    float z;
    float y;
    float x;

    x = 0.0f;
    y = 4.0f;
    z = 14.0f;
    solid_atari_rotate(solid->rx, solid->ry, solid->rz, &x, &y, &z);
    x += solid->tx;
    y += solid->ty;
    z += solid->tz;

    return vram_is_inside(x, y, z) == COL_HIT;
}

void pl_goe_land_step(Task *task, unsigned char state)
{
    ObjSolid *solid = (ObjSolid *)task->obj_head;

    task->hit_flags &= ~HIT_FLAG_HITTABLE;

    if (task->Pcontrol->state_timer++ == 0) {
        task->Pvertical_speed = 0.0f;
        task->Pcontrol->gravity = -PL_GRAVITY;
    }

    if (task->Pground_kind == 0) {
        if ((int)(solid->time / task->Ptm_inc)
            >= (int)((*anime_get_frame_count)(solid) / task->Ptm_inc / 2)) {
            task->hit_flags |= HIT_FLAG_HITTABLE;
            task->Pcontrol->forced_move = 0;
            pl_input_fall_setup(task);
            pl_act_set_hold(task, PL_STATE_FALL, 0, task->Panim_mode);

            return;
        }
    }

    if ((*anime_get_frame_count)(solid)-1.0f <= solid->time) {
        task->hit_flags |= HIT_FLAG_HITTABLE;
        task->Pcontrol->forced_move = 0;
        task->Pmove_accel = 0.0f;
        task->Pmax_speed = 0.0f;
        task->Pcontrol->up_mode = PL_UP_STRAIGHT;
        pl_act_set(task, state);
    }
}

void pl_goe_throw_koban(Task *task, ObjSolid *obj)
{
    pl_goe_atk_at_frame(task, ATK_KIND_KOBAN, PL_STATE_IDLE, 4.5f);
}

void pl_goe_throw_koban_prone(Task *task, ObjSolid *obj)
{
    pl_goe_atk_at_frame(task, ATK_KIND_KOBAN, PL_STATE_PRONE_IDLE, 4.5f);
}

void pl_goe_throw_koban_air(Task *task, ObjSolid *obj)
{
    pl_goe_atk_then_fall(task, ATK_KIND_KOBAN, 4.5f);
}

void pl_goe_throw_flame_koban(Task *task, ObjSolid *obj)
{
    pl_goe_atk_at_frame(task, ATK_KIND_FLAME_KOBAN, PL_STATE_IDLE, 4.5f);
}

void pl_goe_throw_flame_koban_prone(Task *task, ObjSolid *obj)
{
    pl_goe_atk_at_frame(task, ATK_KIND_FLAME_KOBAN, PL_STATE_PRONE_IDLE, 4.5f);
}

void pl_goe_throw_flame_koban_air(Task *task, ObjSolid *obj)
{
    pl_goe_atk_then_fall(task, ATK_KIND_FLAME_KOBAN, 4.5f);
}

void pl_goe_atk_at_frame(Task *task, unsigned char kind, unsigned char state, float time)
{
    ObjSolid *solid = (ObjSolid *)task->obj_head;

    if (time <= solid->time) {
        if (task->Pcontrol->state_step == 0) {
            task->Pcontrol->state_step++;
            atk_main_start(task, kind);
            pl_se_play_rand_sd(task, 6);

            if (kind == ATK_KIND_FLAME_KOBAN) {
                SdSet2(0x15A);
            } else if (kind == ATK_KIND_ICE_KUNAI || kind == ATK_KIND_ICE_KUNAI_SPREAD) {
                SdSet2(0x103);
            }
        }
    }

    if ((*anime_get_frame_count)(solid)-1.0f <= solid->time) {
        task->Pcontrol->forced_move = 0;
        pl_act_set(task, state);
    }
}

void pl_goe_atk_then_fall(Task *task, unsigned char kind, float time)
{
    ObjSolid *solid = (ObjSolid *)task->obj_head;

    pl_input_walk_state_for_stick(task);

    if (time <= solid->time) {
        if (task->Pcontrol->state_step == 0) {
            task->Pcontrol->state_step++;
            atk_main_start(task, kind);
            pl_se_play_rand_sd(task, 6);

            if (kind == ATK_KIND_FLAME_KOBAN) {
                SdSet2(0x15A);
            } else if (kind == ATK_KIND_ICE_KUNAI || kind == ATK_KIND_ICE_KUNAI_SPREAD) {
                SdSet2(0x103);
            }
        }
    }

    if (task->Pground_kind != 0) {
        if (task->Pvel_y > -7.0f) {
            pl_input_land_soft(task);
            pl_act_set(task, PL_STATE_SOFT_LANDING);
            return;
        }

        pl_input_land_hard(task);
        pl_act_set(task, PL_STATE_HARD_LANDING);
        return;
    }

    if ((*anime_get_frame_count)(solid)-1.0f <= solid->time) {
        task->Pvel_y = 0.0f;
        task->Pvertical_speed = 0.0f;
        pl_input_fall_setup(task);
        pl_act_set_hold(task, PL_STATE_FALL, 0, task->Panim_mode);
    }
}

void pl_goe_sudden_impact_start(Task *task, ObjSolid *obj)
{
    task->hit_flags &= ~HIT_FLAG_HITTABLE;

    if (obj->time >= 4.0f) {
        atk_main_start(task, ATK_KIND_MAGIC_AURA);
    }

    if (obj->time >= 10.0f) {
        if (task->Pcontrol->state_timer == 0) {
            task->Pcontrol->model_swap = 1;
            task->Pcontrol->state_timer++;
        }
    }

    if ((*anime_get_frame_count)(obj)-1.0f <= obj->time) {
        pl_act_set(task, PL_STATE_SUDDEN_IMPACT_END);
    }
}

void pl_goe_sudden_impact_end(Task *task, ObjSolid *obj)
{
    pl_goe_end_anim_to_idle(task);
}

void pl_goe_end_anim_to_idle(Task *task)
{
    ObjSolid *solid = (ObjSolid *)task->obj_head;

    task->hit_flags &= ~HIT_FLAG_HITTABLE;

    if ((*anime_get_frame_count)(solid)-1.0f <= solid->time) {
        task->hit_flags |= HIT_FLAG_HITTABLE;
        pl_act_set(task, PL_STATE_IDLE);
        pl_interact_script_release();
        task->Pcontrol->gravity = -PL_GRAVITY;
    }
}
