/*
 * Author: Katsuma Kashiwagi (likely)
 */

#include "enemy_tlb/hanataba_otukitai.h"
#include "douchu/cam_main.h"
#include "douchu/pl_init.h"
#include "enemy/ene_move.h"
#include "enemy/ene_util.h"
#include "sys/sd_location.h"
#include "sys/trig.h"
#include "sys/tsk.h"
#include "gfx/hanataba_otukitai/hanataba_otukitai.h"

// clang-format off

// <<<<< data >>>>>
EneRange g_hanataba_otukitai_ranges[ENE_RANGE_COUNT] = {
    { hanataba_otukitai_turn_init, 150 },
    { hanataba_otukitai_turn_init, 150 },
    { hanataba_otukitai_ellipse_init, 300 },
    { hanataba_otukitai_ellipse_init, 2 },
};
// clang-format on

void hanataba_otukitai_init(Task *task, ObjSolid *obj)
{
    PRINTF(("花束お付き隊をセットします。\n"));
    (*ene_util_spawn_smoke)(task);
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                    | ENE_FLAG_BREAK_BIG_GROUND | ENE_FLAG_FLAMMABLE | ENE_FLAG_CUTTABLE
                    | ENE_FLAG_FREEZABLE | ENE_FLAG_HITTABLE | ENE_FLAG_GRAVITY
                    | ENE_FLAG_STAGE_PUSH;
    task->Ehealth = 2;
    task->Ecol_mask = ENE_COL_GROUND | ENE_COL_WALL_FRONT | ENE_COL_WALL_LEFT | ENE_COL_WALL_RIGHT;
    task->Ecut_top_model = 4;
    task->Ecut_bottom_model = 5;
    task->Eatk_power = 2;
    task->Ehit_exec = hanataba_otukitai_dmg;
    task->Ehanataba_setting = task->Earg00U;

    (*ene_util_set_pl)(task);
    (*ene_util_set_hit_cylinder)(task, 180, 270, 0);
    (*ene_util_set_col_size)(task, 20, 10, 10, 0);
    (*ene_util_set_atk_sphere)(task, 120, 120, 0);
    (*ene_util_set_anim)(task, 0, 0.25f, 1);
    (*ene_move_ground_set)(task);
    (*ene_util_shadow_create)(task, 25, 0);
    (*ene_util_set_tex)(task, (unsigned int)g_hanataba_otukitai_tex_1, 3, 2);
    (*ene_util_set_tex)(task, (unsigned int)g_hanataba_otukitai_tex_1, 4, 2);
    (*ene_move_range_init)(task, g_hanataba_otukitai_ranges, 0);
    (*ene_move_range_check)(task, 0, 1);
}

void hanataba_otukitai_turn_init(Task *task, ObjSolid *obj)
{
    task->Evx = task->Evz = 0.0f;
    (*ene_util_set_anim)(task, 0, 0.25f, 1);
    (*tsk_chg)(hanataba_otukitai_turn);
}

void hanataba_otukitai_turn(Task *task, ObjSolid *obj)
{
    if (!(*ene_util_turn_to_pl)(task, 8)) {
        task->Etimer = 40;
        (*tsk_chg)(hanataba_otukitai_dash_ready);
    }
}

void hanataba_otukitai_dash_ready(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    (*ene_util_set_anim)(task, 1, 2.0f / 3, 1);
    task->Etimer = 40;
    (*ene_move_at_angle)(task, obj->ry, 1.5f);
    (*tsk_chg)(hanataba_otukitai_dash);
}

void hanataba_otukitai_dash(Task *task, ObjSolid *obj)
{
    if ((task->Etimer & 0xF) == 0xF) {
        (*sd_location_play_solid_yaw_range)(0x261, g_cam_main_cam, obj, 400.0f);
    }
    if (task->Etimer--) {
        return;
    }

    task->Etimer = 60;
    (*tsk_chg)(hanataba_otukitai_dash_end);
}

void hanataba_otukitai_dash_end(Task *task, ObjSolid *obj)
{
    if ((task->Etimer & 0xF) == 0xF) {
        (*sd_location_play_solid_yaw_range)(0x261, g_cam_main_cam, obj, 400.0f);
    }

    task->Evx *= 0.95;
    task->Evz *= 0.95;

    if (task->Etimer--) {
        return;
    }

    (*ene_util_set_pl)(task);
    (*ene_move_range_check)(task, 0, 1);
}

void hanataba_otukitai_ellipse_init(Task *task, ObjSolid *obj)
{
    (*ene_util_set_anim)(task, 0, 0.25f, 1);
    (*ene_util_ellipse_init)(task, task->Ehanataba_speed, task->Ehanataba_radius_x,
                             task->Ehanataba_radius_z, task->Ehanataba_turn * 4, obj->ry);
    (*tsk_chg)(hanataba_otukitai_ellipse);
}

void hanataba_otukitai_ellipse(Task *task, ObjSolid *obj)
{
    (*ene_util_ellipse_move)(task);
    obj->ry = (*ene_move_atan2)(task->Evx, task->Evz);
    (*ene_util_set_pl)(task);
    (*ene_move_range_check)(task, 1, 0);
}

void hanataba_otukitai_dmg(Task *task, ObjSolid *obj)
{
    (*ene_util_play_hit_sd)(task);
    (*tsk_chg)(hanataba_otukitai_fall_init);
}

void hanataba_otukitai_fall_init(Task *task, ObjSolid *obj)
{
    float speed = 1.0f;

    (*ene_util_stop)(task);
    (*ene_move_face_pl)(task);
    (*ene_util_set_anim)(task, 2, 0.25f, 0);

    task->Egravity = 25;
    task->Ecol_mask = ENE_COL_GROUND | ENE_COL_WALLS;
    task->Evy = 3.5f;

    obj->ry = (*ene_move_atan2)(g_pl_1_sld->tx - obj->tx, g_pl_1_sld->tz - obj->tz);
    task->Evx = -((*trig_sin)(obj->ry) * speed);
    task->Evz = -((*trig_cos)(obj->ry) * speed);
    (*ene_util_set_tex)(task, (unsigned int)g_hanataba_otukitai_tex_2, 3, 2);
    (*tsk_chg)(hanataba_otukitai_fall);
}

void hanataba_otukitai_fall(Task *task, ObjSolid *obj)
{
    if (obj->rx != 0x300) {
        obj->rx = (obj->rx - 0x20) & 0x3FF;
    } else {
        task->Ecol_offset_y = -task->Ecol_depth;
    }

    if (!(task->Eflags_0c & ENE_STATE_IN_AIR)) {
        (*sd_location_play_solid_yaw_range)(0x262, g_cam_main_cam, obj, 400.0f);
        task->Etimer = 30;
        task->Evx = 0.0f;
        task->Evz = 0.0f;
        (*ene_util_set_anim)(task, 3, 0.25f, 1);
        (*tsk_chg)(hanataba_otukitai_down);
    }
}

void hanataba_otukitai_down(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    (*ene_util_set_tex)(task, (unsigned int)g_hanataba_otukitai_tex_1, 3, 2);
    (*ene_util_set_pl)(task);
    (*ene_move_face_pl)(task);
    task->Evy = task->Ecol_height / 10 + 1.5;
    task->Egravity = 20;
    task->Ecol_mask = ENE_COL_GROUND | ENE_COL_WALL_FRONT | ENE_COL_WALL_LEFT | ENE_COL_WALL_RIGHT;
    (*tsk_chg)(hanataba_otukitai_get_up);
}

void hanataba_otukitai_get_up(Task *task, ObjSolid *obj)
{
    if (obj->rx != 0) {
        obj->rx += 0x20;
    } else {
        task->Ecol_offset_y = 0;
    }

    if (!(task->Eflags_0c & ENE_STATE_IN_AIR)) {
        task->Eflags_0c &= ~ENE_STATE_HIT;
        task->Egravity = 25;
        obj->rx = 0;
        (*ene_move_range_check)(task, 0, 1);
    }
}
