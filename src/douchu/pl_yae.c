/*
 * Author: Koichi Yagi
 */

#include "douchu/pl_yae.h"
#include "douchu/atk_main.h"
#include "douchu/pl_act.h"
#include "douchu/pl_input.h"
#include "douchu/pl_interact.h"
#include "douchu/pl_se.h"
#include "sys/anime.h"
#include "sys/save.h"
#include "sys/sd_main.h"
#include "sys/sys.h"
#include "sys/warp.h"

void pl_yae_flute(Task *task, ObjSolid *obj)
{
    task->hit_flags &= ~HIT_FLAG_HITTABLE;

    if ((*anime_get_frame_count)(obj)-1.0f <= obj->time) {
        if (task->Pcontrol->state_timer++ == 0) {
            SdSet2(0x170);
            SdSet2(SD_BGM_VOLUME_DOWN);
        } else if (task->Pcontrol->state_timer < 151
                   && (g_sys_real.pl_controller[task->Pjoypad].btn_pressed & B_BUTTON)) {
            pl_act_set(task, PL_STATE_FLUTE_END);
            SdSet2(0x170 | SD_SE_FADE_OUT);
            SdSet2(SD_BGM_VOLUME_UP);
        } else if (task->Pcontrol->state_timer >= 150) {
            pl_act_set(task, PL_STATE_FLUTE_END);
            warp_try_to_world_map();
        }
    }
}

void pl_yae_flute_end(Task *task, ObjSolid *obj)
{
    task->hit_flags &= ~HIT_FLAG_HITTABLE;

    if ((*anime_get_frame_count)(obj)-1.0f <= obj->time) {
        pl_act_set(task, PL_STATE_IDLE);
        task->hit_flags |= HIT_FLAG_HITTABLE;
        SdSet2(SD_BGM_VOLUME_UP);
        pl_interact_script_release();
    }
}

void pl_yae_level_2_sword_shield_start(Task *task, Obj *obj)
{
    pl_yae_sword_shield_raise(task, PL_STATE_LEVEL_2_SWORD_SHIELD_HOLD, 20);
}

void pl_yae_level_2_sword_shield_hold(Task *task, Obj *obj)
{
    pl_yae_sword_shield_hold(task, PL_STATE_LEVEL_2_SWORD_SHIELD_END);
}

void pl_yae_level_2_sword_shield_end(Task *task, Obj *obj)
{
    pl_yae_sword_shield_lower(task);
}

void pl_yae_level_3_sword_shield_start(Task *task, Obj *obj)
{
    pl_yae_sword_shield_raise(task, PL_STATE_LEVEL_3_SWORD_SHIELD_HOLD, 21);
}

void pl_yae_level_3_sword_shield_hold(Task *task, Obj *obj)
{
    pl_yae_sword_shield_hold(task, PL_STATE_LEVEL_3_SWORD_SHIELD_END);
}

void pl_yae_level_3_sword_shield_end(Task *task, Obj *obj)
{
    pl_yae_sword_shield_lower(task);
}

void pl_yae_sword_shield_raise(Task *task, unsigned char act, unsigned char kind)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

#ifndef JAPAN_0
    task->Pcontrol->forced_move = 1;
#endif

    if ((*anime_get_frame_count)(model)-1.0f <= model->time) {
        pl_act_set(task, act);
        atk_main_start(task, kind);
    }

#ifndef JAPAN_0
    pl_interact_attach_parts(task,
                             g_wpn_parts[task->Pcharacter][g_save.wpn_level[task->Pcharacter]]);
#endif
}

void pl_yae_sword_shield_hold(Task *task, unsigned char act)
{
#ifndef JAPAN_0
    task->Pcontrol->forced_move = 1;
#endif

    pl_input_turn_to_target(task, 16);

#if defined(JAPAN_0) || defined(JAPAN_1)
    if (!(g_sys_real.pl_controller[task->Pjoypad].btn_held_down & B_BUTTON)) {
#else
    if (!(g_sys_real.pl_controller[task->Pjoypad].btn_held_down & B_BUTTON)
        || g_stats.weapon != WPN_MAIN) {
#endif

        pl_act_set(task, act);
    }

#ifndef JAPAN_0
    pl_interact_attach_parts(task,
                             g_wpn_parts[task->Pcharacter][g_save.wpn_level[task->Pcharacter]]);
#endif
}

void pl_yae_sword_shield_lower(Task *task)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

#ifndef JAPAN_0
    task->Pcontrol->forced_move = 1;
#endif

    if ((*anime_get_frame_count)(model)-1.0f <= model->time) {
        pl_input_clear_forced_move(task);
        pl_act_set(task, PL_STATE_IDLE);

#ifndef JAPAN_0
        return;
#endif
    }

#ifndef JAPAN_0
    pl_interact_attach_parts(task,
                             g_wpn_parts[task->Pcharacter][g_save.wpn_level[task->Pcharacter]]);
#endif
}

void pl_yae_bazooka(Task *task, Obj *obj)
{
    pl_yae_bazooka_fire(task, PL_STATE_IDLE, 9.0f, ATK_KIND_BAZOOKA);
}

void pl_yae_bazooka_air(Task *task, Obj *obj)
{
    pl_yae_bazooka_fire(task, PL_STATE_FALL, 1.0f, ATK_KIND_BAZOOKA_AIR);
}

void pl_yae_bazooka_prone(Task *task, Obj *obj)
{
    pl_yae_bazooka_fire(task, PL_STATE_PRONE_IDLE, 11.0f, ATK_KIND_BAZOOKA_PRONE);
}

void pl_yae_bazooka_spread(Task *task, Obj *obj)
{
    pl_yae_bazooka_fire(task, PL_STATE_IDLE, 9.0f, ATK_KIND_BAZOOKA_SPREAD);
}

void pl_yae_bazooka_spread_air(Task *task, Obj *obj)
{
    pl_yae_bazooka_fire(task, PL_STATE_FALL, 1.0f, ATK_KIND_BAZOOKA_SPREAD_AIR);
}

void pl_yae_bazooka_spread_prone(Task *task, Obj *obj)
{
    pl_yae_bazooka_fire(task, PL_STATE_PRONE_IDLE, 11.0f, ATK_KIND_BAZOOKA_SPREAD_PRONE);
}

void pl_yae_bazooka_fire(Task *task, unsigned char act, float frame, unsigned char kind)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    if (frame <= model->time && task->Pcontrol->state_step == 0) {
        atk_main_start(task, kind);
        task->Pcontrol->state_step++;
        pl_se_play_rand_sd(task, 6);
        SdSet2(0x102);
    }

    if ((*anime_get_frame_count)(model)-1.0f <= model->time) {
        pl_act_set(task, act);
    }
}

void pl_yae_mermaid_change_start(Task *task, ObjSolid *obj)
{
    task->hit_flags &= ~HIT_FLAG_HITTABLE;
    pl_se_play_anim_sounds(task, 13);

    if ((*anime_get_frame_count)(obj)-1.0f <= obj->time) {
        pl_act_set(task, PL_STATE_MERMAID_CHANGE_END);
    }
}

void pl_yae_mermaid_change_end(Task *task, ObjSolid *obj)
{
    task->hit_flags &= ~HIT_FLAG_HITTABLE;

    if ((*anime_get_frame_count)(obj)-1.0f <= obj->time) {
        pl_yae_mermaid_enter(task);
        pl_act_set(task, PL_STATE_MERMAID_IDLE);
    }
}

void pl_yae_mermaid_change_revert_start(Task *task, ObjSolid *obj)
{
    task->hit_flags &= ~HIT_FLAG_HITTABLE;

    if (obj->time <= 0.0f) {
        pl_act_set_last_frame(task, PL_STATE_MERMAID_CHANGE_REVERT_END);
    }
}

void pl_yae_mermaid_change_revert_end(Task *task, ObjSolid *obj)
{
    task->hit_flags &= ~HIT_FLAG_HITTABLE;

    if (obj->time <= 0.0f) {
        if (task->Pcontrol->water_kind) {
            pl_yae_mermaid_clear(task);
            pl_act_set(task, PL_STATE_SWIM_IDLE);
        } else {
            pl_yae_mermaid_stop(task);
            pl_act_set(task, PL_STATE_IDLE);
        }
    }
}

void pl_yae_mermaid_idle(Task *task, ObjSolid *obj)
{
    pl_interact_water_dmg(task);

    if (g_sys_real.pl_controller[task->Pjoypad].btn_held_down & A_BUTTON) {
        pl_act_set(task, PL_STATE_MERMAID_SWIM_START);
    } else if (g_sys_real.pl_controller[task->Pjoypad].btn_held_down & B_BUTTON) {
        pl_act_set(task, PL_STATE_MERMAID_ATK_START);
    }
}

void pl_yae_mermaid_swim_start(Task *task, ObjSolid *obj)
{
    pl_interact_water_dmg(task);

    if ((*anime_get_frame_count)(obj)-1.0f <= obj->time) {
        task->Pcontrol->swim_speed = 3.0f;
        pl_act_set(task, PL_STATE_MERMAID_SWIM);
    }
}

void pl_yae_mermaid_swim_end(Task *task, ObjSolid *obj)
{
    pl_interact_water_dmg(task);

    if ((*anime_get_frame_count)(obj)-1.0f <= obj->time) {
        pl_act_set(task, PL_STATE_MERMAID_IDLE);
    }
}

void pl_yae_mermaid_swim(Task *task, ObjSolid *obj)
{
    pl_interact_water_dmg(task);
    pl_se_play_anim_sounds(task, 0x10);

    if (g_sys_real.pl_controller[task->Pjoypad].btn_pressed & A_BUTTON) {
        task->Pcontrol->swim_speed = 3.0f;
    } else if ((g_sys_real.pl_controller[task->Pjoypad].btn_held_down & A_BUTTON)
               && task->Pcontrol->swim_speed < 1.5f) {
        task->Pcontrol->swim_speed = 1.5f;
    }

    pl_yae_mermaid_anim_speed(task, 10.0f);

    if (g_sys_real.pl_controller[task->Pjoypad].btn_held_down & B_BUTTON) {
        pl_act_set(task, PL_STATE_MERMAID_ATK_START);
    }

    if (pl_yae_mermaid_speed_at_most(task, 0.1f)) {
        task->Pcontrol->swim_speed = 0.0f;
        pl_act_set(task, PL_STATE_MERMAID_SWIM_END);
    }
}

void pl_yae_mermaid_atk_start(Task *task, ObjSolid *obj)
{
    pl_interact_water_dmg(task);

    if ((*anime_get_frame_count)(obj)-1.0f <= obj->time) {
        pl_yae_mermaid_dash_atk_on(task);
        pl_act_set(task, PL_STATE_MERMAID_ATK);
    }
}

void pl_yae_mermaid_atk(Task *task, ObjSolid *obj)
{
    pl_interact_water_dmg(task);
    pl_yae_mermaid_anim_speed(task, 2.0f);

    if (g_sys_real.pl_controller[task->Pjoypad].btn_held_down & B_BUTTON) {
        if (pl_yae_mermaid_speed_at_most(task, 5.0f)) {
            pl_act_set(task, PL_STATE_MERMAID_ATK_REPEAT_1);
        }
    }

    if (pl_yae_mermaid_speed_at_most(task, 1.0f)) {
        pl_yae_mermaid_dash_atk_off(task);
        pl_act_set(task, PL_STATE_MERMAID_ATK_GLIDE);
    }
}

void pl_yae_mermaid_atk_glide(Task *task, ObjSolid *obj)
{
    pl_interact_water_dmg(task);
    pl_yae_mermaid_anim_speed(task, 2.0f);

    if (g_sys_real.pl_controller[task->Pjoypad].btn_held_down & B_BUTTON) {
        pl_act_set(task, PL_STATE_MERMAID_ATK_START);
    }
    if (pl_yae_mermaid_speed_at_most(task, 0.5f)) {
        pl_act_set(task, PL_STATE_MERMAID_ATK_END);
    }
}

void pl_yae_mermaid_atk_end(Task *task, ObjSolid *obj)
{
    pl_interact_water_dmg(task);

    if ((*anime_get_frame_count)(obj)-1.0f <= obj->time) {
        task->Pcontrol->swim_speed = 0.0f;
        pl_act_set(task, PL_STATE_MERMAID_IDLE);
    }
}

void pl_yae_mermaid_atk_repeat_1(Task *task, ObjSolid *obj)
{
    pl_interact_water_dmg(task);

    if ((*anime_get_frame_count)(obj)-1.0f <= obj->time) {
        pl_act_set(task, PL_STATE_MERMAID_ATK_REPEAT_2);
    }
}

void pl_yae_mermaid_atk_repeat_2(Task *task, ObjSolid *obj)
{
    pl_interact_water_dmg(task);

    if ((*anime_get_frame_count)(obj)-1.0f <= obj->time) {
        pl_yae_mermaid_dash_atk_on(task);
        pl_act_set(task, PL_STATE_MERMAID_ATK);
    }
}

void pl_yae_mermaid_hurt(Task *task, ObjSolid *obj)
{
    if ((*anime_get_frame_count)(obj)-1.0f <= obj->time) {
        PRINTF(("**** mermaid damage end ****\n"));
        task->hit_ref = 0;
        task->Pcontrol->buoyancy = task->Pcontrol->gravity * -1.0f;
        pl_act_set(task, PL_STATE_MERMAID_IDLE);
    }
}

void pl_yae_mermaid_faint(Task *task, Obj *obj)
{
    pl_input_freeze_then_die(task);
    task->Pcontrol->jyutu_time = PL_MAGIC_UNTIMED;
}

void pl_yae_mermaid_enter(Task *task)
{
    PlCtrl *work = task->Pcontrol;

    task->Pmermaid = 1;
    work->buoyancy = work->gravity * -1.0f;
    task->offset_y = 0;
    task->hit_flags |= HIT_FLAG_HITTABLE;
    pl_interact_script_release();
}

void pl_yae_mermaid_clear(Task *task)
{
    task->Pcontrol->jyutu_time = 0;
    task->Pmermaid = 0;
    task->offset_y = 0;
    task->hit_flags |= HIT_FLAG_HITTABLE;
    pl_interact_script_release();
}

void pl_yae_mermaid_stop(Task *task)
{
    pl_yae_mermaid_clear(task);
    task->Pcontrol->buoyancy = 0.0f;
    task->Pcontrol->forced_move = 0;
    task->Pmax_speed = task->Pmove_accel = 0;
}

int pl_yae_mermaid_speed_at_most(Task *task, float value)
{
    return task->Pcontrol->swim_speed <= value;
}

void pl_yae_mermaid_dash_atk_on(Task *task)
{
    task->hit_ref = -1;
    task->atk_radius = 120;
    task->atk_offset_y = 100;
    task->atk_offset_z = 0;
    task->hit_kind = HIT_KIND_PL_DASH;
    task->Pcontrol->swim_speed = 9.0f;
    SdSet2(0x280);
}

void pl_yae_mermaid_dash_atk_off(Task *task)
{
    task->hit_ref = 0;
}

void pl_yae_nop(void) {}

void pl_yae_mermaid_anim_speed(Task *task, float scale)
{
    PlCtrl *work = task->Pcontrol;
    float factor = work->swim_speed / 3.0f * scale;

    work->tm_axc = task->Ptm_inc * factor;
    PRINTF(("**** DPtm_inc[%f] DPtm_axc[%f]****\n", task->Ptm_inc, work->tm_axc));
}

void pl_yae_anim_end_to_idle(Task *task)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    if ((*anime_get_frame_count)(model)-1.0f <= model->time) {
        pl_act_set(task, PL_STATE_IDLE);
    }
}
