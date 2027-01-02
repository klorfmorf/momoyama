/*
 * Author: Osamu Maruyama
 */

#include "enemy/ocs_record.h"
#include "math_types.h"
#include "douchu/pl_init.h"
#include "enemy/ene_move.h"
#include "enemy/ene_spawn.h"
#include "enemy/ene_util.h"
#include "enemy/ocs_data.h"
#include "enemy/ocs_obj.h"
#include "enemy/ocs_player.h"
#include "sys/amem.h"
#include "sys/sd_main.h"
#include "sys/string.h"
#include "sys/sys.h"
#include "sys/tsk.h"
#include "sys/wave_uty.h"
#include "waves/enums.h"

// clang-format off

// <<<<< data >>>>>
unsigned short g_ocs_record_walk_speed = 55;

// <<<<< bss >>>>>
int  g_ocs_record_btn_mode;
int  g_ocs_record_walk_end;
int  g_ocs_record_walk_record_mode;
char g_ocs_record_btn_text[0x20];
// clang-format on

void Eocs_record_button(Task *task)
{
    OCS_BUTTON_W *input;
    int i;

    if (g_ocs_record_btn_mode == OCS_BTN_OFF) {
        return;
    }

    if (g_ene_mgr.rec_inputs == NULL) {
        PRINTF(("Eocs_record_button malloc\n"));
        g_ene_mgr.rec_inputs = task->Eocs_inputs = amem_alloc(g_sys->memory_blocks, 0x1000);
    } else {
        PRINTF(("Eocs_record_button malloc skipped\n"));
        task->Eocs_inputs = g_ene_mgr.rec_inputs;
    }

    if (g_ocs_record_btn_mode == OCS_BTN_RECORD) {
        input = task->Eocs_inputs;

        for (i = 0; i < 0x400; i++) {
            input[i].time = 0;
            input[i].held = 0;
        }

        task->Eocs_time = 0;
        task->Eocs_held = 0;
    } else {
        task->Eocs_held = ((OCS_BUTTON_W *)task->Eocs_inputs)->held;
        task->Eocs_time = ((OCS_BUTTON_W *)task->Eocs_inputs)->time;
    }
}

unsigned short button_act_save(Task *task)
{
    OCS_BUTTON_W *input;

    task->Eocs_time++;
    input = task->Eocs_inputs;

    if ((g_sys_real.controller[0].btn_held_down & (Z_TRIG | U_CBUTTONS)) == (Z_TRIG | U_CBUTTONS)
        && (g_sys_real.controller[0].btn_pressed & A_BUTTON)) {
        input->held = 0;
        input->time = 0;
        task->Eocs_held = 0;
    }

    if (g_ene_mgr.rec_inputs == task->Eocs_inputs && task->Eocs_time < 20) {
        return 0;
    }

    if (!((g_ene_mgr.rec_inputs == task->Eocs_inputs && (task->Eocs_time = 20) != 0)
          || task->Eocs_held != g_sys->controller[0].btn_held_down)) {
        return 0;
    }

    PRINTF(("button_act_save changed\n"));
    input->held = task->Eocs_held;
    input->time = task->Eocs_time;

    task->Eocs_held = g_sys->controller[0].btn_held_down;
    input++;
    task->Eocs_time = 0;
    task->Eocs_inputs = input;

    return g_sys->controller[0].btn_pressed;
}

unsigned short ocs_record_btn_play(Task *task)
{
    OCS_BUTTON_W *input;
    unsigned short last;
    unsigned short pressed;

    if (task->Eocs_time == 0) {
        return 0;
    }
    if (--task->Eocs_time != 0) {
        return 0;
    }

    input = task->Eocs_inputs;
    last = input->held;
    task->Eocs_inputs = ++input;
    pressed = (last ^ input->held) & input->held;
    task->Eocs_held = input->held;
    task->Eocs_time = input->time & 0x1FFF;

    return pressed;
}

int ocs_record_btn_act(Task *task)
{
    unsigned short pressed;

    if (g_ocs_record_btn_mode == OCS_BTN_OFF) {
        return 0;
    }

    if (g_ocs_record_btn_mode == OCS_BTN_RECORD) {
        pressed = button_act_save(task);
        sprintf(g_ocs_record_btn_text, " %04X", task->Eocs_held);
        string_set_text(5, g_ocs_record_btn_text, 0x30, 0x30);
        return ocs_obj_btns(task, task->Eocs_held, pressed);
    }

    if (g_ocs_record_btn_mode == OCS_BTN_PLAY) {
        pressed = ocs_record_btn_play(task);
        sprintf(g_ocs_record_btn_text, " %04X", task->Eocs_held);
        string_set_text(5, g_ocs_record_btn_text, 0x30, 0x30);
        return ocs_obj_btns(task, task->Eocs_held, pressed);
    }

    return 0;
}

int button_player_act_sub(Task *task)
{
    unsigned short pressed;

    if (g_ocs_record_btn_mode == OCS_BTN_OFF) {
        return 0;
    }

    if (g_ocs_record_btn_mode == OCS_BTN_RECORD) {
        pressed = button_act_save(task);
        sprintf(g_ocs_record_btn_text, " %04X", task->Eocs_held);
        string_set_text(5, g_ocs_record_btn_text, 0x30, 0x30);
        return ocs_obj_steered_btns(task, task->Eocs_held, pressed);
    }

    if (g_ocs_record_btn_mode == OCS_BTN_PLAY) {
        pressed = ocs_record_btn_play(task);
        sprintf(g_ocs_record_btn_text, " %04X", task->Eocs_held);
        string_set_text(5, g_ocs_record_btn_text, 0x30, 0x30);
        return ocs_obj_steered_btns(task, task->Eocs_held, pressed);
    }

    PRINTF(("button_player_act_sub %d\n", g_ocs_record_btn_mode));
    return 0;
}

int ocs_record_btn_controller(Task *task)
{
    if (g_ocs_record_btn_mode == OCS_BTN_OFF) {
        return 0;
    }

    if (g_ocs_record_btn_mode == OCS_BTN_RECORD) {
        button_act_save(task);
        sprintf(g_ocs_record_btn_text, " %04X", task->Eocs_held);
        string_set_text(5, g_ocs_record_btn_text, 0x30, 0x30);
        g_sys->pl_controller[0].btn_held_down =
            g_sys->controller[0].btn_held_down | g_sys->controller[2].btn_held_down;
        g_sys->pl_controller[0].btn_pressed =
            g_sys->controller[0].btn_pressed | g_sys->controller[2].btn_pressed;
    }

    if (g_ocs_record_btn_mode == OCS_BTN_PLAY) {
        g_sys->pl_controller[task->Eocs_player_id].btn_pressed = ocs_record_btn_play(task);
        g_sys->pl_controller[task->Eocs_player_id].btn_held_down = task->Eocs_held;
        sprintf(g_ocs_record_btn_text, " %04X", task->Eocs_held);
        string_set_text(5, g_ocs_record_btn_text, 0x30, 0x30);
    }
}

int ocs_record_play_init(Task *task)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;
    OCS_W *step;

    if (g_ene_mgr.rec_steps == NULL) {
        PRINTF(("データがないので再生できません\n"));
        return 0;
    }

    Eocs_record_button(task);
    task->Eflags_04 |= ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_MOVE;
    task->Etype2 = 251;

    if (wave_uty_get_addr(WAVE_OTUKITAI) == -1) {
        wave_uty_load(WAVE_OTUKITAI);
    }
    if (wave_uty_get_addr(WAVE_OTUKITAI_UNI_TEX) == -1) {
        wave_uty_load(WAVE_OTUKITAI_UNI_TEX);
    }

    step = g_ene_mgr.rec_steps;
    model->tx = step->x;
    model->ty = step->y;
    model->tz = step->z;
    model->ry = step->speed;

    task->Eocs_pos_x = step->x;
    task->Eocs_pos_y = step->y;
    task->Eocs_pos_z = step->z;
    task->Eocs_angle = step->speed >> 2;
    task->Eocs_steps = ++step;
    task->Eocs_step = 0;

    ene_util_set_anim(task, 0, 1.0f, 1);
    PRINTF(("ocs_record_play_init end\n"));
    return 1;
}

void Eocs_record_pos(Task *task, ObjSolid *obj)
{
    OCS_W *step;

    if (g_ene_mgr.rec_steps == NULL) {
        g_ene_mgr.rec_steps = task->Eocs_steps = amem_alloc(g_sys->memory_blocks, 0x400);
        PRINTF(("Eocs_record_pos malloc\n"));
    } else {
        task->Eocs_steps = g_ene_mgr.rec_steps;
        PRINTF(("Eocs_record_pos malloc skipped\n"));
    }

    step = task->Eocs_steps;
    task->Eocs_pos_x = g_pl_1_sld->tx;
    task->Eocs_pos_y = g_pl_1_sld->ty;
    task->Eocs_pos_z = g_pl_1_sld->tz;
    task->Eocs_record_speed = 100;

    step->x = g_pl_1_sld->tx;
    step->y = g_pl_1_sld->ty;
    step->z = g_pl_1_sld->tz;

    if (g_ocs_record_walk_record_mode == 2) {
        step->speed = task->Eocs_record_speed = g_ocs_record_walk_speed;
    } else {
        step->speed = g_pl_1_sld->ry;
    }

    task->Eocs_steps = ++step;
    g_ocs_record_walk_end = 0;
    tsk_chg(ocs_record_pos);
    PRINTF(("player rec\n"));
}

void ocs_record_pos(Task *task, ObjSolid *obj)
{
    OCS_W *step = task->Eocs_steps;
    unsigned short mode;

    if (g_ocs_record_walk_end) {
        step--;

        if (g_ocs_record_walk_record_mode == 1) {
            step->speed |= OCS_NEXT;
        } else {
            step->speed |= OCS_END;
        }

        PRINTF(("OCS 記録終了。データ個数 %d\n", step - g_ene_mgr.rec_steps));
        PRINTF(("%08x\n", step->speed));
        tsk_kill_self();
        return;
    }

    if ((g_sys_real.controller[0].btn_held_down & (Z_TRIG | U_CBUTTONS)) == (Z_TRIG | U_CBUTTONS)) {
        if (g_sys_real.controller[0].btn_pressed & A_BUTTON) {
            step->x = (short)g_pl_1_sld->tx - task->Eocs_pos_x;
            step->y = (short)g_pl_1_sld->ty - task->Eocs_pos_y;
            step->z = (short)g_pl_1_sld->tz - task->Eocs_pos_z;
            step->speed = task->Eocs_record_speed;
            PRINTF(("データ %d %d %d %d \n", step->x, step->y, step->z, step->speed));
            step++;
            PRINTF(("ocs record %d\n", step - g_ene_mgr.rec_steps));
        }

        if (g_sys_real.controller[0].btn_held_down & D_JPAD) {
            step->speed = task->Eocs_record_speed;
            mode = step->speed & 0xF000;
            g_ocs_record_walk_speed = task->Eocs_record_speed = step->speed =
                ((step->speed & OCS_SPEED) - 1) | mode;
            PRINTF(("ocs speed: %d\n", g_ocs_record_walk_speed));
        }

        if (g_sys_real.controller[0].btn_held_down & U_JPAD) {
            step->speed = task->Eocs_record_speed;
            mode = step->speed & 0xF000;
            g_ocs_record_walk_speed = task->Eocs_record_speed = step->speed =
                ((step->speed & OCS_SPEED) + 1) | mode;
            PRINTF(("ocs speed: %d\n", g_ocs_record_walk_speed));
        }

        task->Eocs_steps = step;
    }
}

void ocs_record_play_fly(Task *task, ObjSolid *obj)
{
    OCS_W *step = task->Eocs_steps;

    if (!ene_move_to_point(task, task->Eocs_pos_x + step->x, task->Eocs_pos_y + step->y,
                           task->Eocs_pos_z + step->z, (float)(step->speed & OCS_SPEED) / 100.0)) {
        if (step->speed & (OCS_END | OCS_NEXT)) {
            tsk_kill_self();
            return;
        }

        task->Eocs_steps = ++step;
    }

    ocs_record_btn_act(task);
}

void ocs_record_play_fly_init(Task *task, ObjSolid *obj)
{
    if (ocs_record_play_init(task)) {
        tsk_chg(ocs_record_play_fly);
    }
}

void ocs_record_play_walk(Task *task, ObjSolid *obj)
{
    if (ocs_obj_turn_and_walk(task) < 2) {
        tsk_kill_self();
    }

    ocs_record_btn_act(task);
}

void ocs_record_play_walk_init(Task *task, ObjSolid *obj)
{
    if (ocs_record_play_init(task)) {
        task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                        | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                        | ENE_FLAG_HITTABLE | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH;
        ene_move_ground_set(task);
        ene_util_shadow_create(task, 5, 0);
        tsk_chg(ocs_record_play_walk);
    }
}

void ocs_record_play_steered(Task *task, ObjSolid *obj)
{
    int flags = button_player_act_sub(task);

    if (!(flags & 2) && !(flags & 0x40)) {
        if (!(flags & 0x20)) {
            if (ocs_obj_steer(task) < 2) {
                tsk_kill_self();
            }
        } else if (ocs_obj_turn_and_walk(task) < 2) {
            tsk_kill_self();
        }
    }
}

void ocs_record_play_steered_init(Task *task, ObjSolid *obj)
{
    ObjSolid *head = (ObjSolid *)task->obj_head;

    if (ocs_record_play_init(task)) {
        task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK
                        | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                        | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH | ENE_FLAG_SOLID_BODY;
        task->Eflags_08 = ENE_ATTR_SHADOW_ON_FLOOR;
        task->Eocs_ground_y = head->ty;
        ene_util_shadow_create(task, 5, 0);
        tsk_chg(ocs_record_play_steered);
    }
}

void ocs_record_play_pl_main(Task *task, ObjSolid *obj)
{
    Task *player;

    ocs_record_btn_controller(task);

    if (ocs_player_walk(task)) {
        g_sys->pl_input_locked = 0;
        player = g_pl[task->Eocs_player_id];
        player->Pcontrol->forced_move = 0;
        tsk_kill_self();
    }
}

void ocs_record_play_player(Task *task, ObjSolid *obj)
{
    Task *walk = ocs_player_set_abs(g_pl_1, 0, NULL);

    if (walk == NULL) {
        PRINTF(("ocs_record_play_player failed\n"));
        tsk_kill_self_and_children();
        return;
    }

    walk->Eocs_record_play = 1;
    Eocs_record_button(walk);
    walk->Eocs_steps = g_ene_mgr.rec_steps;
    walk->Eocs_pos_x = ((OCS_W *)walk->Eocs_steps)->x;
    walk->Eocs_pos_y = ((OCS_W *)walk->Eocs_steps)->y;
    walk->Eocs_pos_z = ((OCS_W *)walk->Eocs_steps)->z;
    tsk_kill_self();
}

void ocs_record_print(void)
{
    OCS_W *step;
    OCS_BUTTON_W *input;
    int i = 0;

    if (g_ene_mgr.rec_steps == NULL) {
        PRINTF(("データがないので表\示できません\n"));
        return;
    }

    step = g_ene_mgr.rec_steps;
    input = g_ene_mgr.rec_inputs;
    PRINTF(("BEGIN---------------------------\n"));
    PRINTF(("OCS_W ocs%d[]={\t\t// コメント\n", 0));

    while (1) {
        if (i == 0) {
            if (step->speed & (OCS_END | OCS_NEXT)) {
                break;
            }

            PRINTF(
                ("    %d, %d, %d,  %d+0x0000,\n", step->x, step->y, step->z, step->speed & 0x3FFF));
        }

        if (step->speed & (OCS_END | OCS_NEXT)) {
            PRINTF(("    0, 0, 0,  %d+0x8000,\n", step->speed & 0x3FFF));
            break;
        }

        PRINTF(("    %d, %d, %d,  %d+0x%04x,\n", step->x, step->y, step->z, step->speed & 0x3FFF,
                step->speed & (OCS_END | OCS_NEXT)));
        step++;
        i++;
    }

    PRINTF(("};\n"));
    PRINTF(("OCS_BUTTON_W ocs%d_b[]={\n", 0));

    if (input == NULL) {
        PRINTF(("    0, 0,\t\t// no data\n"));
    } else {
        while (1) {
            if (input->time == 0 || input->time == 0xFFFF) {
                break;
            }

            PRINTF(("    0x%04x, %d,\n", input->held, input->time));
            input++;
        }
    }

    PRINTF(("};\n"));
    PRINTF(("END---------------------------\n"));
}

void ocs_set(Task *task, int recording)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;
    unsigned short wave_no = g_ocs_data_waves[recording];
    OCS_W *step;
    OCS_BUTTON_W *input;

    if (wave_uty_get_addr(wave_no) == -1) {
        PRINTF(("================ＯＣＳの警告==================\n"));
        PRINTF(("ocs_set: fatal: undecoded wave: %d.\n", wave_no));
        PRINTF(("automatic decode: wave %d\n", wave_no));
        PRINTF(("==============================================\n"));
        PRINTF(("echo \"stage %d  ocs_wave %d\" | mail usr00751\n", g_sys->stage_no, wave_no));
        SdSet2(SD_ALL_OFF);
        wave_uty_load(wave_no);
    }

    step = (OCS_W *)GetAddress((int)g_ocs_data_steps[recording], (unsigned int)wave_no);
    input = (OCS_BUTTON_W *)GetAddress((int)g_ocs_data_btns[recording], (unsigned int)wave_no);
    task->Eocs_inputs = input;
    task->Eocs_time = input->time;

    model->tx = step->x;
    model->ty = step->y;
    model->tz = step->z;
    model->ry = step->speed & ANGLE_MASK;

    task->Eocs_steps = ++step;
    task->Eocs_pos_x = model->tx;
    task->Eocs_pos_y = model->ty;
    task->Eocs_pos_z = model->tz;
    task->Eocs_angle = model->ry >> 2;
    task->Eocs_step = 0;
}

void ocs_set_no_pos(Task *task, int recording)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;
    unsigned short wave_no = g_ocs_data_waves[recording];
    OCS_W *step;
    OCS_BUTTON_W *input;

    if (wave_uty_get_addr(wave_no) == -1) {
        PRINTF(("================ＯＣＳの警告==================\n"));
        PRINTF(("ocs_set_no_pos: fatal: undecoded wave: %d.\n", wave_no));
        PRINTF(("automatic decode: wave %d\n", wave_no));
        PRINTF(("==============================================\n"));
        PRINTF(("echo \"stage %d  ocs_wave %d\" | mail usr00751\n", g_sys->stage_no, wave_no));
        SdSet2(SD_ALL_OFF);
        wave_uty_load(wave_no);
    }

    step = ocs_record_get_data(g_ocs_data_steps[recording], wave_no);
    input = ocs_record_get_data(g_ocs_data_btns[recording], wave_no);
    task->Eocs_inputs = input;
    task->Eocs_time = input->time;
    task->Eocs_steps = ++step;
    task->Eocs_pos_x = model->tx;
    task->Eocs_pos_y = model->ty;
    task->Eocs_pos_z = model->tz;
    task->Eocs_angle = model->ry >> 2;
    task->Eocs_step = 0;
}

void *ocs_record_get_data(void *offset, unsigned int id)
{
    void *addr;

    if (id) {
        addr = (void *)GetAddress((int)offset, id);
    } else {
        addr = offset;
    }

    return addr;
}
