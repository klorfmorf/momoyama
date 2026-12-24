/*
 * Author: Osamu Maruyama
 */

#include "enemy/ocs_obj.h"
#include "math_types.h"
#include "enemy/ene_move.h"
#include "enemy/ene_spawn.h"
#include "enemy/ene_util.h"
#include "enemy/ocs_data.h"
#include "enemy/ocs_player.h"
#include "enemy/ocs_record.h"
#include "sys/wave_uty.h"

int ocs_obj_turn_and_walk(Task *task)
{
    unsigned short file_id;
    OCS_W *step = task->Eocs_steps;
    ObjSolid *model = (ObjSolid *)task->obj_head;

    switch (task->Eocs_step) {
        case 0:
            ene_util_stop(task);
            task->Eflags_0c &= ~ENE_STATE_CAN_TALK;

            if (ene_move_turn_to_angle(
                    task,
                    ene_move_atan2((float)(task->Eocs_pos_x + step->x) - model->tx,
                                   (float)(task->Eocs_pos_z + step->z) - model->tz),
                    10)) {
                task->Eocs_step++;
            }

            return 3;

        case 1:
            task->Eflags_0c |= ENE_STATE_CAN_TALK;

            if (ABS(model->ry
                    - ene_move_atan2((float)(task->Eocs_pos_x + step->x) - model->tx,
                                     (float)(task->Eocs_pos_z + step->z) - model->tz))
                >= 6) {
                task->Eocs_step--;
                return 3;
            }

            if (ene_move_to_point_xz(task, task->Eocs_pos_x + step->x, task->Eocs_pos_z + step->z,
                                     (float)(step->speed & OCS_SPEED) / 200.0)
                == 0) {
                task->Eflags_0c &= ~ENE_STATE_CAN_TALK;

                if (step->speed & OCS_END) {
                    return 0;
                }

                if (step->speed & OCS_NEXT) {
                    file_id = g_ocs_data_files[task->Eocs_record_id];
                    if (wave_uty_get_addr(file_id) != -1) {
                        task->Eocs_steps =
                            ocs_record_get_data(g_ocs_data_steps[task->Eocs_record_id], file_id);
                        task->Eocs_inputs =
                            ocs_record_get_data(g_ocs_data_btns[task->Eocs_record_id], file_id);
                        step = task->Eocs_steps;
                        task->Eocs_steps = ++step;
                        task->Eocs_time = ((OCS_BUTTON_W *)task->Eocs_inputs)->time;
                        task->Eocs_step--;
                    }

                    return 1;
                }

                task->Eocs_steps = ++step;
                task->Eocs_step--;
                return 2;
            }

            return 2;
    }
}

int ocs_obj_steer(Task *task)
{
    OCS_W *step = task->Eocs_steps;
    float speed;
    ObjSolid *model = (ObjSolid *)task->obj_head;
    float x = task->Eocs_pos_x + step->x;
    float z = task->Eocs_pos_z + step->z;
    float dx;
    float dz;
    unsigned int file_id;

    speed = (float)(step->speed & OCS_SPEED) / 200.0;
    ene_move_steer_to_point(task, speed, 5, x, z);
    dx = model->tx - x;

    dz = model->tz - z;
    if (sqrtf(dx * dx + dz * dz) >= 10.0) {
        return 2;
    }
    if (step->speed & OCS_END) {
        return 0;
    }

    if (step->speed & OCS_NEXT) {
        file_id = g_ocs_data_files[task->Eocs_record_id];
        if (wave_uty_get_addr(file_id) != -1) {
            task->Eocs_steps = ocs_record_get_data(g_ocs_data_steps[task->Eocs_record_id], file_id);
            task->Eocs_inputs = ocs_record_get_data(g_ocs_data_btns[task->Eocs_record_id], file_id);
            step = task->Eocs_steps;
            task->Eocs_steps = ++step;
            task->Eocs_time = ((OCS_BUTTON_W *)task->Eocs_inputs)->time;
        }

        return 1;
    }

    task->Eocs_steps = ++step;
    return 2;
}

int ocs_obj_steered_btns(Task *task, unsigned short held, unsigned short pressed)
{
    int flags = 0;
    ObjSolid *model = (ObjSolid *)task->obj_head;

    if (held & R_CBUTTONS) {
        flags |= 0x20;
    }
    if (held & L_CBUTTONS) {
        flags |= 0x40;
    }

    if (pressed & U_CBUTTONS) {
        PRINTF(("ani 1\n"));
        ene_util_set_anim(task, 0, 1.0f, 1);
        flags |= 1;
    }

    if (pressed & D_CBUTTONS) {
        PRINTF(("ani 2  %x\n", pressed));
        ene_util_set_anim(task, 1, 1.0f, 1);
        flags |= 1;
    }

    if (held & A_BUTTON) {
        ene_util_set_anim(task, 0, 1.0f, 1);
        ene_util_stop(task);
        flags |= 2;
    }

    if (pressed & B_BUTTON) {
        task->Evy = 4.0f;
        task->Eocs_jumping = 1;
        flags |= 8;
    }

    if (task->Evy > 0.0f && task->Eocs_jumping && !(held & B_BUTTON)) {
        task->Evy = 0.8f;
        task->Eocs_jumping = 0;
        flags |= 0x10;
    }

    if (held & R_TRIG) {
        model->ry -= 10;
        flags |= 4;
    }

    if (held & L_TRIG) {
        model->ry += 10;
        flags |= 4;
    }

    if (task->Eocs_ground_y < model->ty) {
        task->Evy -= 0.5;
    }

    if (model->ty < task->Eocs_ground_y) {
        task->Evy = 0.0f;
        model->ty = task->Eocs_ground_y;
    }

    return flags;
}

int ocs_obj_btns(Task *task, unsigned short held, unsigned short pressed)
{
    int flags = 0;
    ObjSolid *model = (ObjSolid *)task->obj_head;

    task->Eflags_04 |= ENE_FLAG_ANIMATE;

    if (held & R_CBUTTONS) {
        task->Eflags_04 &= ~ENE_FLAG_ANIMATE;
        flags |= 8;
    }

    if (pressed & U_CBUTTONS) {
        PRINTF(("ani 1\n"));
        ene_util_set_anim(task, 0, 1.0f, 1);
        flags |= 1;
    }

    if (pressed & D_CBUTTONS) {
        PRINTF(("ani 2  %x\n", pressed));
        ene_util_set_anim(task, 1, 1.0f, 1);
        flags |= 1;
    }

    if (held & A_BUTTON) {
        task->Eflags_04 &= ~ENE_FLAG_ANIMATE;
        ene_util_stop(task);
        flags |= 2;
    }

    if (held & B_BUTTON) {
        flags |= 0x10;
        task->Evy = 3.0f;
    }

    if (held & R_TRIG) {
        model->ry -= 10;
        flags |= 4;
    }

    if (held & L_TRIG) {
        model->ry += 10;
        flags |= 4;
    }

    return flags;
}

void ocs_obj_set(Task *task, int recording)
{
    ocs_set(task, recording);
}

int ocs_obj_run(Task *task)
{
    unsigned short pressed;
    int result = ocs_obj_turn_and_walk(task);

    pressed = ocs_record_btn_play(task);
    ocs_obj_btns(task, task->Eocs_held, pressed);
    return result;
}

void ocs_obj_set_steered(Task *task, int recording)
{
    ObjSolid *head;

    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_MOVE;
    task->Eflags_08 = ENE_ATTR_SHADOW_ON_FLOOR;
    head = (ObjSolid *)task->obj_head;
    ocs_set(task, recording);
    task->Eocs_ground_y = head->ty;
    ene_util_shadow_create(task, 5, 0);
}

int ocs_obj_run_steered(Task *task)
{
    int flags;
    int result = 1;

    flags = ocs_obj_steered_btns(task, task->Eocs_held, ocs_record_btn_play(task));
    if (!(flags & 2) && !(flags & 0x40)) {
        if (!(flags & 0x20)) {
            result = ocs_obj_steer(task);
        } else {
            result = ocs_obj_turn_and_walk(task);
        }
    }

    return result;
}
