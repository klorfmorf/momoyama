/*
 * Author: Koichi Yagi
 */

#include "douchu/pl_main.h"
#include "math_types.h"
#include "douchu/atk_main.h"
#include "douchu/cam_look.h"
#include "douchu/cam_main.h"
#include "douchu/pl_act.h"
#include "douchu/pl_change.h"
#include "douchu/pl_init.h"
#include "douchu/pl_input.h"
#include "douchu/pl_interact.h"
#include "douchu/pl_move.h"
#include "douchu/stage_setup.h"
#include "enemy/ene_spawn.h"
#include "stage_object_types.h"
#include "sys/anime.h"
#include "sys/game_step.h"
#include "sys/math.h"
#include "sys/obj.h"
#include "sys/obj_alloc.h"
#include "sys/string.h"
#include "sys/sys.h"
#include "sys/tsk.h"

// clang-format off

// <<<<< bss >>>>>
PlCtrl g_pl_main_controls[2];
unsigned char g_pl_main_unused[56];

// clang-format on

void pl_main_field_main(void)
{
    void (*modes[])(void) = {
        pl_main_field_init,
        pl_main_field_run,
        pl_main_field_end,
    };

    modes[g_sys->mode]();
}

void pl_main_field_init(void)
{
    string_clear_all();
    g_sys->mode_frame_count = 0;
    game_step_next_mode();
    obj_init_all();
    tsk_init(pl_main_root_idle);
    obj_alloc_init();
}

void pl_main_field_run(void)
{
    dispatcher();

    if (g_sys->pl_controller[0].btn_pressed & START_BUTTON) {
        game_step_next_mode();
    }

    g_sys->mode_frame_count++;
}

void pl_main_field_end(void)
{
    string_clear_all();
    g_sys->mode_end = 1;
}

void pl_main_root_idle(Task *task, ObjSolid *obj) {}

void pl_main_starter_init(Task *parent, ObjSolid *obj)
{
    unsigned int *clear;
    int i;

    g_pl_1 = tsk_create_model_last_from(parent, pl_main_setup, 0, 0, g_sys->next_pos.x,
                                        g_sys->next_pos.y, g_sys->next_pos.z, 0,
                                        g_sys->next_pos.direction, 0, 0.1f, 0.1f, 0.1f, 0, 0);
    g_pl_1->Pcontrol = &g_pl_main_controls[0];

    for (i = 0; i < sizeof(PlCtrl) / sizeof(unsigned int); i++) {
        clear = (unsigned int *)&g_pl_main_controls[0];
        *clear++ = 0;
    }

    g_pl_1_sld = (ObjSolid *)g_pl_1->obj_head;
    g_pl_follow_obj = obj_alloc_back(g_pl_1, 2, 1);
    g_pl_shadow_obj = obj_alloc_back(g_pl_1, 2, 1);
    math_copy_pos(g_pl_follow_obj, g_pl_1_sld);
    math_copy_pos(g_pl_shadow_obj, g_pl_1_sld);
    g_pl_1->Pcharacter = g_stats.character;
    pl_act_init_shadow(g_pl_shadow_obj);
    g_pl_1->contact = g_pl_init_hit_vector;
    pl_init_rebind_files();
    cam_main_create();
    g_pl_1->Pcamera = g_cam_task;
    g_pl_1->Pjoypad = 0;
    g_atk_holder = tsk_create_last_from(parent, atk_main_holder_main, 0);
    g_pl_1->Pattack = g_atk_holder;
    g_atk_holder->PAplayer = g_pl_1;
    tsk_chg(pl_main_starter_main);
}

void pl_main_to_setup(Task *task, ObjSolid *obj)
{
    tsk_chg(pl_main_setup);
}

void pl_main_setup(Task *task, ObjSolid *obj)
{
    pl_init_setup_task(task);
}

void pl_main_idle(Task *task, ObjSolid *obj) {}

void pl_main_starter_main(Task *task, ObjSolid *obj)
{
    cam_look_joy_cam_hide_model();
}

void pl_main_before(Task *task, ObjSolid *obj)
{
    PlCtrl *control = task->Pcontrol;

    if (control->changing_chr != 0) {
        return;
    }

    if (obj->blend == 0.0f && (task->Panim_mode & 0x80) != 0x80) {
        obj->time += task->Ptm_inc + control->tm_axc;

        if (task->Panim_mode != 0) {
            if ((*anime_get_frame_count)(obj)-1.0f <= obj->time) {
                obj->time = (*anime_get_frame_count)(obj)-1.0f;
            }
        } else {
            if ((*anime_get_frame_count)(obj)-1.0f <= obj->time) {
                obj->time -= (*anime_get_frame_count)(obj)-1.0f;
            }
        }
    }

    task->Pcontrol->charge_level = pl_act_charge_weapon(task);

    if (g_sys_real.pl_event_mode & 1) {
        return;
    }
    if (g_sys_real.pl_event_mode & 2) {
        return;
    }

    if (pl_change_read_c_btns(task) == 4) {
#ifdef JAPAN_0
        PRINTF(("*** HANG SPECIAL\n ****"));
#else
        PRINTF(("*** HANG SPECIAL[%x]\n ****", task->Pstate));
#endif

        atk_main_end_all(task, 1);
        return;
    }

    if (task->Pcontrol->changing_chr != 0) {
        return;
    }

    pl_act_blink_invincible(task);
    pl_interact_magic_countdown(task);

    if (g_sys_real.pl_input_locked == 0 && g_sys_real.event_input_locked == 0) {
        if (g_sys_real.pl_event_mode == 0 || g_sys_real.pl_event_mode == 4) {
            if (pl_act_dmg_react(task)) {
                atk_main_end_marked(task, 1);
            }
        }
    }

    if (WATER_CK(task)) {
        atk_main_end_marked(task, 1);
    }
    if (pl_interact_check_ladder(task, OBJECT_hasigo)) {
        atk_main_end_marked(task, 1);
    }
    if (pl_interact_check_ladder(task, OBJECT_hasigo_middle)) {
        atk_main_end_marked(task, 1);
    }
    if (pl_interact_check_ladder(task, OBJECT_hasigo_long)) {
        atk_main_end_marked(task, 1);
    }
    if (SLIDE_CK(task)) {
        atk_main_end_marked(task, 1);
    }

    g_pl_shadow_obj->hidden = 0;
}

void pl_main_to_after(Task *task, ObjSolid *obj)
{
    tsk_chg_after(pl_main_after);
}

void pl_main_after(Task *task, ObjSolid *obj)
{
    if (task->Pcontrol->changing_chr == 0) {
        pl_act_face_anim_run(task);
    }

    if ((g_sys_real.pl_event_mode & 3) == 0) {
        pl_move_update(task, task->Pmax_speed, task->Pmove_accel);

#ifdef JAPAN_0
        if (task->Pfacing_override != 0) {
            task->Pangle = task->Pfacing_override;
        }
#else
        if (task->Pfacing_override & 0x8000) {
            task->Pangle = task->Pfacing_override & ANGLE_MASK;
        }
#endif

        pl_move_apply(task);
        pl_main_check_hang(task);
    }

    pl_act_sync_shadow(task);
    OBJ_KIRIKAE_HIT(task->Pwall_group, task->Pcontrol->wall_task);
    task->hit_by = 0;
    task->hit = 0;
    task->Pcontrol->angle = task->Pangle;
    task->Pcontrol->speed_prev2 = task->Pcontrol->speed_prev;
    task->Pcontrol->speed_prev = task->Pcontrol->speed;
    task->Pcontrol->speed = g_sys_real.pl_controller[task->Pjoypad].stick_magnitude;
}

void pl_main_check_hang(Task *task)
{
    if (task->Pledge_kind != 0 && task->Pstate >= PL_STATE_JUMP_START
        && task->Pstate < PL_STATE_HARD_LANDING) {
        pl_input_hang_start(task);
        pl_act_set(task, PL_STATE_HANG_IDLE);
    }
}
