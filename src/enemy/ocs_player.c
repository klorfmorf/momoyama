/*
 * Author: Osamu Maruyama
 */

#include "enemy/ocs_player.h"
#include "math_types.h"
#include "douchu/pl_init.h"
#include "douchu/pl_move.h"
#include "enemy/ene_common.h"
#include "enemy/ene_spawn.h"
#include "enemy/ene_util.h"
#include "enemy/ocs_record.h"
#include "sys/gfx_data.h"
#include "sys/scenario.h"
#include "sys/sys.h"
#include "sys/tsk.h"
#include "sys/wave_uty.h"

void ocs_player_sc_set(void)
{
    ocs_player_set(g_pl_1, g_scenario_arg_1, NULL);
}

void ocs_player_sc_set_abs(void)
{
    ocs_player_set_abs(g_pl_1, g_scenario_arg_1, NULL);
}

Task *ocs_player_set(Task *task, int recording, unsigned char *done)
{
    Task *walk;
    ObjSolid *from;
    ObjSolid *to;

    if (g_scenario_task == NULL) {
        return NULL;
    }

    walk =
        tsk_create_model_wave_from(g_scenario_task, ocs_player_main, 0, g_gfx_data_lit_tex_edge_dl,
                                   0.0f, 0.0f, 0.0f, 0, 0, 0, 0.1f, 0.1f, 0.1f, 0, 0, 0);
    if (walk == NULL) {
        PRINTF(("ocs_player_set failed\n"));
        return NULL;
    }

    g_sys->pl_input_locked = 1;
    g_pl_1->Pmax_speed = 2.8f;
    g_pl_1->Pmove_accel = 0.7f;
    task->Pcontrol->forced_move = 0;
    walk->Eocs_done = done;

    if (task == g_pl_1) {
        walk->Eocs_player_id = 0;
    } else {
        walk->Eocs_player_id = 1;
    }

    from = (ObjSolid *)task->obj_head;
    to = (ObjSolid *)walk->obj_head;
    to->tx = from->tx;
    to->ty = from->ty;
    to->tz = from->tz;

    tsk_chg_before_for(walk, NULL);
    tsk_chg_after_for(walk, NULL);
    ocs_set_no_pos(walk, recording);
    return walk;
}

Task *ocs_player_set_abs(Task *task, int recording, unsigned char *done)
{
    Task *walk;
    ObjSolid *from;
    ObjSolid *to;
    OCS_W *step;

    if (g_scenario_task == NULL) {
        return NULL;
    }

    walk = tsk_create_model_wave_from(g_scenario_task, ocs_player_go_to_start, 0,
                                      g_gfx_data_lit_tex_edge_dl, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0.1f,
                                      0.1f, 0.1f, 0, 0, 0);
    if (walk == NULL) {
        PRINTF(("ocs_player_set_abs failed\n"));
        return NULL;
    }

    walk->Eflags_08 = ENE_ATTR_KEEP_RUNNING;
    g_sys->pl_input_locked = 1;
    g_pl_1->Pmax_speed = 2.8f;
    g_pl_1->Pmove_accel = 0.7f;
    walk->Eocs_done = done;

    if (task == g_pl_1) {
        walk->Eocs_player_id = 0;
    } else {
        walk->Eocs_player_id = 1;
    }

    ocs_set(walk, recording);
    step = walk->Eocs_steps;
    step--;
    walk->Eocs_steps = step;
    from = (ObjSolid *)task->obj_head;

    to = (ObjSolid *)walk->obj_head;
    to->tx = from->tx;
    to->ty = from->ty;
    to->tz = from->tz;

    tsk_chg_before_for(walk, NULL);
    tsk_chg_after_for(walk, NULL);
    walk->Eocs_record_play = 0;
    return walk;
}

int ocs_player_step(Task *task)
{
    int done = ocs_player_walk(task);

    ocs_player_btns(task);
    return done;
}

int ocs_player_walk(Task *task)
{
    int x;
    int y;
    int z;
    int speed;
    OCS_W *step = task->Eocs_steps;
    float dist;

    x = (short)((unsigned short)task->Eocs_pos_x + step->x);
    y = (short)((unsigned short)task->Eocs_pos_y + step->y);
    z = (short)((unsigned short)task->Eocs_pos_z + step->z);
    speed = step->speed & OCS_SPEED;
    g_pl_1->Pcontrol->forced_move = 0;

    dist = (*pl_move_walk_to_point)(g_pl[task->Eocs_player_id], x, y, z, (float)speed / 100.0);
    if (ABS(dist) < (float)(step->speed & OCS_SPEED) / 10.0 * 2) {
        if (step->speed & (OCS_END | OCS_NEXT)) {
            return 1;
        }

        step++;
    }

    task->Eocs_steps = step;
    return 0;
}

void ocs_player_btns(Task *task)
{
    OCS_BUTTON_W *input = task->Eocs_inputs;
    unsigned short wait;

    if (task->Eocs_time != 0) {
        ocs_player_press_btns(task);
        wait = (task->Eocs_time & 0x1FFF) - 1;
        if (wait == 0) {
            input++;
            task->Eocs_inputs = input;
            task->Eocs_time = input->time;
        } else {
            task->Eocs_time = (task->Eocs_time & 0xE000) | wait;
        }
    }
}

int ocs_player_walk_to_start(Task *task)
{
    int x;
    int y;
    int z;
    int speed;
    OCS_W *step = task->Eocs_steps;
    float dist;

    x = task->Eocs_pos_x;
    y = task->Eocs_pos_y;
    z = task->Eocs_pos_z;
    speed = step->speed & OCS_SPEED;
    g_pl_1->Pcontrol->forced_move = 0;

    dist = pl_move_walk_to_point(g_pl[task->Eocs_player_id], x, y, z, (float)speed / 100.0);
    if (ABS(dist) < 6.0) {
        step++;
        task->Eocs_steps = step;
        return 1;
    }

    task->Eocs_steps = step;
    return 0;
}

void ocs_player_main(Task *task, ObjSolid *obj)
{
    Task *player;

    g_sys->pl_input_locked = 1;

    if (ocs_player_step(task)) {
        g_sys->pl_input_locked = 0;
        player = g_pl[task->Eocs_player_id];
        player->Pcontrol->forced_move = 0;

        if (task->Eocs_done != NULL) {
            *(unsigned char *)task->Eocs_done = 1;
        }

        tsk_kill_self();
    }
}

void ocs_player_go_to_start(Task *task, ObjSolid *obj)
{
    g_sys->pl_input_locked = 1;

    if (ocs_player_walk_to_start(task)) {
        if (task->Eocs_record_play != 0) {
            tsk_chg(ocs_record_play_pl_main);
            return;
        }

        ocs_player_clear_controller(task->Eocs_player_id);
        tsk_chg(ocs_player_main);
    }

    ocs_player_clear_controller(task->Eocs_player_id);
}

void ocs_player_clear_controller(int player)
{
    g_sys->pl_controller[player].btn_held_down = 0;
    g_sys->pl_controller[player].btn_pressed = 0;
    g_sys->pl_controller[player].stick_raw_x = 0;
    g_sys->pl_controller[player].stick_raw_y = 0;
}

void ocs_player_press_btns(Task *task)
{
    OCS_BUTTON_W *input = task->Eocs_inputs;

    PRINTF(("gjoyw: %04x\n", input->held));
    ocs_player_clear_controller(task->Eocs_player_id);
    task->Eocs_pressed = (task->Eocs_held ^ input->held) & input->held;
    task->Eocs_held_ever |= input->held;
    g_sys->pl_controller[task->Eocs_player_id].btn_pressed =
        task->Eocs_pressed & (A_BUTTON | B_BUTTON | Z_TRIG);
    task->Eocs_held = input->held;
    g_sys->pl_controller[task->Eocs_player_id].btn_held_down =
        task->Eocs_held & (A_BUTTON | B_BUTTON | Z_TRIG);
}

unsigned short ocs_player_get_pressed(Task *task)
{
    PRINTF(("GJOYW: %04x,%04x\n", task->Eocs_pressed, task->Eocs_held_ever));
    return task->Eocs_pressed;
}

void ocs_player_tex_anim_start(Task *task, int anim, float speed, int loop, unsigned char *timer,
                               unsigned char *frame, unsigned char *anim_out, int node)
{
    unsigned short kind = task->Etype2;
    ObjSolid *model;
    unsigned int image;
    unsigned char period;

    if (loop == 1) {
        task->Eflags_04 |= ENE_FLAG_TEX_LOOP;
    } else {
        task->Eflags_04 &= ~ENE_FLAG_TEX_LOOP;
    }

    task->Etex_count = speed * 10.0 / 2;
    model = (ObjSolid *)task->obj_head;
    *frame = 0;
    image = (unsigned int)g_ene_common_kinds[kind - 1]->tex_anims[anim][*frame].image;

    period = g_ene_common_kinds[kind - 1]->tex_anims[anim][*frame].time;
    *timer = (float)task->Etex_count * (float)period / 10.0;
    if (*timer == 0) {
        *timer = 1;
    }

    *anim_out = anim + 1;

    if ((task->Eflags_04 & (ENE_FLAG_TEX_WAVE_2 | ENE_FLAG_TEX_WAVE_1))
        == (ENE_FLAG_TEX_WAVE_2 | ENE_FLAG_TEX_WAVE_1)) {
        model->SegWave[node].data = model->SegWave[2].data + image - WAVE_SEGMENT_INDEX_ADDR(2);
    } else if (task->Eflags_04 & ENE_FLAG_TEX_WAVE_2) {
        model->SegWave[node].data = model->SegWave[2].data + image - WAVE_SEGMENT_INDEX_ADDR(2);
    } else if (task->Eflags_04 & ENE_FLAG_TEX_WAVE_1) {
        model->SegWave[node].data = model->SegWave[1].data + image - WAVE_SEGMENT_INDEX_ADDR(1);
    } else {
        model->SegWave[node].data = model->SegWave[0].data + image - WAVE_SEGMENT_INDEX_ADDR(0);
    }
}

void ocs_player_tex_anim_step(Task *task, unsigned char *anim, unsigned char *frame,
                              unsigned char *timer, int node)
{
    unsigned short kind = task->Etype2;
    ObjSolid *model;
    int index;
    unsigned int image;
    unsigned int period;

    if (*anim == 0) {
        return;
    }
    if (--*timer != 0) {
        return;
    }

    ++*frame;
    index = *anim - 1;
    period = g_ene_common_kinds[kind - 1]->tex_anims[index][*frame].time;
    if (period == 0 && !(task->Eflags_04 & ENE_FLAG_TEX_LOOP)) {
        *anim = 0;
        return;
    }

    if (period == 0 || period == 0xFF) {
        *frame = 0;
        period = g_ene_common_kinds[kind - 1]->tex_anims[index][*frame].time;
    }

    *timer = (float)task->Etex_count * (float)period / 10.0;
    if (*timer == 0) {
        *timer = 1;
    }

    image = (unsigned int)g_ene_common_kinds[kind - 1]->tex_anims[index][*frame].image;
    model = (ObjSolid *)task->obj_head;

    if ((task->Eflags_04 & (ENE_FLAG_TEX_WAVE_2 | ENE_FLAG_TEX_WAVE_1))
        == (ENE_FLAG_TEX_WAVE_2 | ENE_FLAG_TEX_WAVE_1)) {
        model->SegWave[node].data = model->SegWave[2].data + image - WAVE_SEGMENT_INDEX_ADDR(2);
    } else if (task->Eflags_04 & ENE_FLAG_TEX_WAVE_2) {
        model->SegWave[node].data = model->SegWave[2].data + image - WAVE_SEGMENT_INDEX_ADDR(2);
    } else if (task->Eflags_04 & ENE_FLAG_TEX_WAVE_1) {
        model->SegWave[node].data = model->SegWave[1].data + image - WAVE_SEGMENT_INDEX_ADDR(1);
    } else {
        model->SegWave[node].data = model->SegWave[0].data + image - WAVE_SEGMENT_INDEX_ADDR(0);
    }
}

void ocs_player_tex_anim_set(Task *task, int anim, float speed, int loop)
{
    ocs_player_tex_anim_start(task, anim, speed, loop, &task->Etex_timer_0, &task->Etex_frame_0,
                              &task->Etex_anim_0, 3);
}

void ocs_player_tex_anim_set_2(Task *task, int anim, float speed, int loop)
{
    ocs_player_tex_anim_start(task, anim, speed, loop, &task->Etex_timer_1, &task->Etex_frame_1,
                              &task->Etex_anim_1, 4);
}

void ocs_player_tex_anim_set_3(Task *task, int anim, float speed, int loop)
{
    ocs_player_tex_anim_start(task, anim, speed, loop, &task->Etex_timer_2, &task->Etex_frame_2,
                              &task->Etex_anim_2, 5);
}

void ocs_player_tex_anim_update(Task *task)
{
    if (task->Eflags_04 & ENE_FLAG_TEX_ANIMATE) {
        ocs_player_tex_anim_step(task, &task->Etex_anim_0, &task->Etex_frame_0, &task->Etex_timer_0,
                                 3);
        ocs_player_tex_anim_step(task, &task->Etex_anim_1, &task->Etex_frame_1, &task->Etex_timer_1,
                                 4);
        ocs_player_tex_anim_step(task, &task->Etex_anim_2, &task->Etex_frame_2, &task->Etex_timer_2,
                                 5);
    }
}

void ocs_player_tex_set_frame(Task *task, int anim, unsigned char frame, int node)
{
    unsigned short kind = task->Etype2;
    ObjSolid *model = (ObjSolid *)task->obj_head;
    unsigned int image = (unsigned int)g_ene_common_kinds[kind - 1]->tex_anims[anim][frame].image;

    if ((task->Eflags_04 & (ENE_FLAG_TEX_WAVE_2 | ENE_FLAG_TEX_WAVE_1))
        == (ENE_FLAG_TEX_WAVE_2 | ENE_FLAG_TEX_WAVE_1)) {
        model->SegWave[node].data = model->SegWave[2].data + image - WAVE_SEGMENT_INDEX_ADDR(2);
    } else if (task->Eflags_04 & ENE_FLAG_TEX_WAVE_2) {
        model->SegWave[node].data = model->SegWave[2].data + image - WAVE_SEGMENT_INDEX_ADDR(2);
    } else if (task->Eflags_04 & ENE_FLAG_TEX_WAVE_1) {
        model->SegWave[node].data = model->SegWave[1].data + image - WAVE_SEGMENT_INDEX_ADDR(1);
    } else {
        model->SegWave[node].data = model->SegWave[0].data + image - WAVE_SEGMENT_INDEX_ADDR(0);
    }
}

void ocs_player_eyes_set(Task *task, unsigned int eye_open, unsigned int mouth_open,
                         unsigned int eye_closed)
{
    task->Etalk_eye_open = eye_open;
    task->Etalk_mouth_open = mouth_open;
    task->Etalk_eye_closed = eye_closed;
    (*ene_util_set_anim)(task, 0, 0.0f, 0);
    (*ene_util_set_tex)(task, task->Etalk_eye_open, 3, 2);
}

void ocs_player_eyes_blink(Task *task, int segment)
{
    int chance;

    if (task->Erespawn_delay != 0) {
        if (--task->Erespawn_delay == 0) {
            (*ene_util_set_tex)(task, task->Etalk_eye_open, 3, segment);
        }
    } else {
        chance = (*ene_util_rand)(700);
        if (chance > 280 && chance < 300 && (g_ene_mgr.frame & 1)) {
            (*ene_util_set_tex)(task, task->Etalk_eye_closed, 3, segment);
            task->Erespawn_delay = (*ene_util_rand)(10) + 5;
        }
    }
}
