/*
 * Author: Koichi Yagi
 */

#include "douchu/pl_ebi.h"
#include "douchu/pl_act.h"
#include "douchu/pl_input.h"
#include "douchu/pl_interact.h"
#include "douchu/pl_se.h"
#include "sys/anime.h"

void pl_ebi_meat_hammer_1(Task *task, ObjSolid *obj)
{
    pl_input_combo_atk_step(task, 0x10, PL_STATE_MEAT_HAMMER_2, PL_STATE_MEAT_HAMMER_1_STOP);
}

void pl_ebi_meat_hammer_2(Task *task, ObjSolid *obj)
{
    pl_input_combo_atk_step(task, 0x11, PL_STATE_MEAT_HAMMER_3, PL_STATE_MEAT_HAMMER_2_STOP);
}

void pl_ebi_meat_hammer_3(Task *task, ObjSolid *obj)
{
    pl_input_finisher_atk_step(task, PL_STATE_MEAT_HAMMER_3_STOP);
}

void pl_ebi_meat_hammer_1_stop(Task *task, ObjSolid *obj)
{
    pl_input_atk_wait_end(task);
}

void pl_ebi_meat_hammer_2_stop(Task *task, ObjSolid *obj)
{
    pl_input_atk_wait_end(task);
}

void pl_ebi_meat_hammer_3_stop(Task *task, ObjSolid *obj)
{
    pl_input_atk_wait_end(task);
}

void pl_ebi_meat_hammer_air(Task *task, ObjSolid *obj)
{
    pl_input_air_atk_step(task);
}

void pl_ebi_meat_hammer_prone(Task *task, ObjSolid *obj)
{
    pl_input_prone_atk_step(task);
}

void pl_ebi_windup_cam(Task *task, ObjSolid *obj)
{
    pl_ebi_cam_anim_step(task, PL_STATE_IDLE);
}

void pl_ebi_windup_cam_prone(Task *task, ObjSolid *obj)
{
    pl_ebi_cam_anim_step(task, PL_STATE_PRONE_IDLE);
}

void pl_ebi_cam_anim_step(Task *task, unsigned char action)
{
    ObjSolid *head = (ObjSolid *)task->obj_head;

    task->hit_flags &= ~HIT_FLAG_HITTABLE;

    if ((*anime_get_frame_count)(head)-1.0f <= head->time) {
        task->hit_flags |= HIT_FLAG_HITTABLE;
        task->Pcontrol->forced_move = 0;
        task->hit_kind = HIT_KIND_PL_NONE;
        pl_act_set(task, action);
    }
}

// clang-format off
void pl_ebi_mini_ebisu_start(Task *task, Obj *obj) { pl_ebi_mini_ebisu_grow_step(task, 0.075f / 64, 20.0f, 0.025f); }

// clang-format on

void pl_ebi_mini_ebisu_end(Task *task, Obj *obj)
{
    if (pl_ebi_mini_ebisu_grow_step(task, 0.075f / 64, 12.0f, 0.1f)) {
        task->Pcontrol->jyutu_time = 0;
    }
}

int pl_ebi_mini_ebisu_grow_step(Task *task, float rate, float start, float scale)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

#ifndef JAPAN_0
    if (task->Pcontrol->water_kind == 0) {
        task->Pcontrol->buoyancy = 0.0f;
        task->Pvertical_speed = 0.0f;
        task->Pvel_y = 0.0f;
    }
#endif

    task->hit_flags &= ~HIT_FLAG_HITTABLE;
    pl_se_play_anim_sounds(task, 0xD);

    switch (task->Pcontrol->state_timer) {
        case 0:
            if (12.0f <= model->time) {
                task->Pcontrol->state_timer++;
            }
            break;

        case 1:
            if (20.0f <= model->time) {
                task->Pcontrol->state_timer++;
            } else {
                model->sy = model->sz = model->sx =
                    pl_interact_parabola(model->time, rate, start, 0.025f);
            }
            break;

        case 2:
            break;
    }

    if ((*anime_get_frame_count)(model)-1.0f <= model->time) {
        model->sx = model->sy = model->sz = scale;
        task->hit_flags |= HIT_FLAG_HITTABLE;
        pl_act_set(task, PL_STATE_IDLE);
        task->Pcontrol->gravity = -PL_GRAVITY;
        task->Pcontrol->forced_move = 0;
        pl_interact_script_release();

        return 1;
    }

    return 0;
}
