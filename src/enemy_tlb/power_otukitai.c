/*
 * Author: Katsuma Kashiwagi (likely)
 */

#include "enemy_tlb/power_otukitai.h"
#include "douchu/cam_main.h"
#include "douchu/pl_init.h"
#include "enemy/ene_common.h"
#include "enemy/ene_ctrl.h"
#include "enemy/ene_move.h"
#include "enemy/ene_spawn.h"
#include "enemy/ene_talk.h"
#include "enemy/ene_util.h"
#include "stage_object_types.h"
#include "sys/anime.h"
#include "sys/flag.h"
#include "sys/sd_location.h"
#include "sys/sd_main.h"
#include "sys/sys.h"
#include "sys/trig.h"
#include "sys/tsk.h"
#include "sys/wave_uty.h"
#include "waves/enums.h"
#include "gfx/hanataba_otukitai/hanataba_otukitai.h"
#include "gfx/otukitai/otukitai.h"
#include "gfx/otukitai_jump/otukitai_jump.h"
#include "gfx/otukitai_present/otukitai_present.h"

// clang-format off

// <<<<< data >>>>>
EneRange g_power_otukitai_a_ranges[ENE_RANGE_COUNT] = {
    { d_kte_a_ready, 50 },
    { d_kte_a_chase_start, 100 },
    { d_kte_a_far_start, 150 },
    { d_kte_a_return_start, 0 },
};

EneRange g_power_otukitai_b_ranges[ENE_RANGE_COUNT] = {
    { d_kte_b_aim, 300 },
    { d_kte_b_aim, 300 },
    { d_kte_b_far_start, 500 },
    { d_kte_b_next, 0 },
};

EneRange g_power_otukitai_c_ranges[ENE_RANGE_COUNT] = {
    { d_kte_c_near, 100 },
    { d_kte_c_chase_start, 150 },
    { d_kte_c_far_start, 250 },
    { d_kte_c_go_home, 0 },
};

EneRange g_power_otukitai_d_ranges[ENE_RANGE_COUNT] = {
    { d_kte_d_near, 50 },
    { d_kte_d_chase_start, 100 },
    { d_kte_d_far_start, 150 },
    { d_kte_d_turn_home, 0 },
};
// clang-format on

void d_kte(Task *task, ObjSolid *obj)
{
    PRINTF(("パワーアップお付き隊Ａ・零式をセットします。[d_kte]\n"));
    task->Etype2 = 251;
    (*ene_util_spawn_smoke)(task);

    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                    | ENE_FLAG_BREAK_BY_PLACE | ENE_FLAG_FLAMMABLE | ENE_FLAG_CUTTABLE
                    | ENE_FLAG_FREEZABLE | ENE_FLAG_HITTABLE | ENE_FLAG_GRAVITY
                    | ENE_FLAG_STAGE_PUSH;
    task->Ecut_top_model = 3;
    task->Ecut_bottom_model = 5;
    task->Ebuf06U = task->Ebuf00U;
    task->Ecol_mask = ENE_COL_GROUND | ENE_COL_EDGE_FRONT | ENE_COL_EDGE_BACK | ENE_COL_WALL_FRONT
                    | ENE_COL_WALL_LEFT | ENE_COL_WALL_RIGHT;
    task->Ehealth = 1;
    task->Eatk_power = 2;
    task->Ehit_exec = d_kte_on_hit;

    (*ene_util_set_pl)(task);
    (*ene_util_set_hit_cylinder)(task, 0x50, 0xA0, 0);
    (*ene_util_set_col_size)(task, 10, 5, 5, 0);
    (*ene_util_set_atk_sphere)(task, 0x46, 0x46, 0);
    (*ene_util_set_anim)(task, 0, 1.0f / 3, 1);
    (*ene_move_ground_set)(task);
    (*ene_util_shadow_create)(task, 10, 0);
    (*ene_util_set_tex)(task, (unsigned int)g_otukitai_tex_1, 3, 2);
    (*ene_util_set_tex)(task, (unsigned int)g_otukitai_tex_3, 4, 2);
    (*ene_move_range_init)(task, g_power_otukitai_a_ranges, 0);
    (*ene_move_range_check)(task, 0, 1);
}

void d_kte_a_ready(Task *task, ObjSolid *obj)
{
    (*ene_util_set_anim)(task, 0, 1.0f / 3, 1);
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_BREAK_AIR | ENE_FLAG_HITTABLE;
    (*tsk_chg)(d_kte_a_wait_turn);
}

void d_kte_a_wait_turn(Task *task, ObjSolid *obj)
{
    if (!(*ene_util_turn_to_pl)(task, 8)) {
        (*ene_util_shadow_hide)(task);
        (*tsk_chg)(d_kte_a_lift_off);
    }
}

void d_kte_a_lift_off(Task *task, ObjSolid *obj)
{
    task->Evx = task->Evy = task->Evz = 0.0f;
    (*ene_util_turn_to_pl)(task, 4);
    (*d_kte_puff)(task, 0);

    if (g_sys->game_loops_count % 6 == 0) {
        (*sd_location_play_solid_yaw_range)(0x264, g_cam_main_cam, obj, 400.0f);
    }

    obj->ty += 1.0f;

    if (obj->rx < 0x120) {
        obj->rx = (unsigned short)(obj->rx + 6) & 0x3FF;
    } else {
        obj->rx = 0x120;
        (*tsk_chg)(d_kte_a_fly_at_pl);
    }
}

void d_kte_a_fly_at_pl(Task *task, ObjSolid *obj)
{
    if (g_sys->game_loops_count % 6 == 0) {
        (*sd_location_play_solid_yaw_range)(0x264, g_cam_main_cam, obj, 400.0f);
    }

    (*ene_move_chase_point)(task, task->Eplayer->tx, task->Eplayer->ty + 20.0f, task->Eplayer->tz,
                            1.5f);
    obj->ry = (*ene_move_atan2)(task->Evx, task->Evz);
    (*d_kte_puff)(task, 1);

    if ((*ene_move_is_pl_within)(task, 20.0f)) {
        task->Ecol_depth = task->Ecol_height;
        task->Ecol_offset_y = -task->Ecol_depth;
        task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                        | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                        | ENE_FLAG_BREAK_GROUND | ENE_FLAG_HITTABLE | ENE_FLAG_GRAVITY
                        | ENE_FLAG_STAGE_PUSH;
        task->Etimer = 60;
        (*tsk_chg)(d_kte_a_drop);
    }
}

void d_kte_a_drop(Task *task, ObjSolid *obj)
{
    if (task->Eflags_0c & ENE_STATE_IN_AIR) {
        return;
    }

    task->Evx *= 0.95;
    task->Evy = 0.0f;
    task->Evz *= 0.95;

    if (task->Etimer--) {
        return;
    }

    task->Evy = 5.0f;
    task->Egravity = 20;
    (*ene_util_shadow_create)(task, 10, 0);
    (*tsk_chg)(d_kte_a_land);
}

void d_kte_a_land(Task *task, ObjSolid *obj)
{
    obj->rx = (obj->rx - 12) & 0x3FF;
    if (obj->rx < 0) {
        obj->rx = 0;
    }

    (*d_kte_puff)(task, 0);
    (*ene_util_set_col_size)(task, 10, 10, 10, 0);

    if (!(task->Eflags_0c & ENE_STATE_IN_AIR)) {
        obj->rx = 0;
        task->Etimer = 30;
        (*tsk_chg)(d_kte_a_rest);
    }
}

void d_kte_a_rest(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    (*ene_move_range_check)(task, 0, 1);
}

void d_kte_a_chase_start(Task *task, ObjSolid *obj)
{
    task->Evx = task->Evz = 0.0f;
    (*ene_util_set_anim)(task, 0, 1.0f / 3, 1);
    (*tsk_chg)(d_kte_a_chase_turn);
}

void d_kte_a_chase_turn(Task *task, ObjSolid *obj)
{
    if (!(*ene_util_turn_to_pl)(task, 8)) {
        (*tsk_chg)(d_kte_a_chase);
    }
}

void d_kte_a_chase(Task *task, ObjSolid *obj)
{
    (*ene_move_swarm_to_pl_xz)(task, 1.0f);
    obj->ry = (*ene_move_atan2)(task->Evx, task->Evz);
    (*ene_util_set_pl)(task);
    (*ene_move_range_check)(task, 0, 0);
}

void d_kte_a_far_start(Task *task, ObjSolid *obj)
{
    (*ene_move_range_check)(task, 0, 1);
    (*ene_util_set_anim)(task, 0, 1.0f / 3, 1);
    (*ene_util_ellipse_init)(task, task->Ebuf06B[0], task->Ebuf06B[1], task->Ebuf06B[2],
                             task->Ebuf06B[3] * 4, obj->ry);
    (*tsk_chg)(d_kte_a_far_move);
}

void d_kte_a_far_move(Task *task, ObjSolid *obj)
{
    (*ene_util_ellipse_move)(task);
    obj->ry = (*ene_move_atan2)(task->Evx, task->Evz);
    (*ene_util_set_pl)(task);
    (*ene_move_range_check)(task, 0, 0);
}

void d_kte_a_return_start(Task *task, ObjSolid *obj)
{
    (*ene_util_set_anim)(task, 0, 1.0f / 3, 1);
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_BREAK_AIR | ENE_FLAG_HITTABLE;
    (*tsk_chg)(d_kte_a_turn_home);
}

void d_kte_a_turn_home(Task *task, ObjSolid *obj)
{
    if ((*ene_util_turn_to_point)(task, task->Ehome_x, 0.0f, task->Ehome_z, 8)) {
        return;
    }

    (*d_kte_puff)(task, 0);
    obj->ty += 1.0f;

    if (obj->rx < 0x120) {
        obj->rx = (unsigned short)(obj->rx + 6) & 0x3FF;
    } else {
        obj->rx = 0x120;
        task->Ecol_depth = task->Ecol_height;
        task->Ecol_offset_y = -task->Ecol_depth;
        (*tsk_chg)(d_kte_a_fly_home);
    }
}

void d_kte_a_fly_home(Task *task, ObjSolid *obj)
{
    (*d_kte_puff)(task, 1);

    if (!(*ene_move_to_point_xz)(task, task->Ehome_x, task->Ehome_z, 2.0f)) {
        task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                        | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                        | ENE_FLAG_BREAK_GROUND | ENE_FLAG_HITTABLE | ENE_FLAG_GRAVITY
                        | ENE_FLAG_STAGE_PUSH;
        task->Egravity = 20;
        obj->rx = 0;
        (*ene_util_set_col_size)(task, 10, 10, 10, 0);
        (*tsk_chg)(d_kte_a_land_home);
    }
}

void d_kte_a_land_home(Task *task, ObjSolid *obj)
{
    (*d_kte_puff)(task, 0);

    if (!(task->Eflags_0c & ENE_STATE_IN_AIR)) {
        (*d_kte_puff)(task, 0);
        task->Etimer = 30;
        (*tsk_chg)(d_kte_a_rest_home);
    }
}

void d_kte_a_rest_home(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    (*ene_move_range_check)(task, 0, 1);
}

void d_kte_b(Task *task, ObjSolid *obj)
{
    PRINTF(("パワーアップお付き隊Ｂ・壱式をセットします。[d_kte_b][d_kte_b_bomb]\n"));
    task->Etype2 = 253;
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                    | ENE_FLAG_BREAK_BY_PLACE | ENE_FLAG_FLAMMABLE | ENE_FLAG_CUTTABLE
                    | ENE_FLAG_FREEZABLE | ENE_FLAG_HITTABLE | ENE_FLAG_GRAVITY
                    | ENE_FLAG_STAGE_PUSH;
    task->Ecut_top_model = 4;
    task->Ehealth = 2;
    task->Eatk_power = 2;
    task->Ecut_bottom_model = 6;
    task->Ebuf06U = task->Ebuf00U;

    (*ene_util_set_anim)(task, 0, 0.5f, 1);
    task->Ecol_mask = ENE_COL_GROUND | ENE_COL_WALL_FRONT;
    task->Ehit_exec = d_kte_on_hit;

#ifndef JAPAN_0
    (*ene_util_set_hit_cylinder)(task, 80, 160, 0);
    (*ene_util_set_col_size)(task, 10, 5, 5, 0);
    (*ene_util_set_atk_sphere)(task, 120, 120, 0);
#endif

    (*ene_move_ground_set)(task);

    (*ene_util_shadow_create)(task, 10, 0);
    (*ene_util_set_tex)(task, (unsigned int)g_otukitai_present_tex_1, 3, 2);
    (*ene_util_set_tex)(task, (unsigned int)g_otukitai_present_tex_3, 4, 2);
    (*ene_move_range_init)(task, g_power_otukitai_b_ranges, 0);
    (*ene_move_range_check)(task, 0, 1);
}

void d_kte_b_aim(Task *task, ObjSolid *obj)
{
    task->Evx = task->Evz = 0.0f;

    if ((*ene_util_turn_to_pl)(task, 16) == 0) {
        (*ene_util_set_anim)(task, 1, 1.0f / 3, 0);
        task->Etimer = 18;
        (*tsk_chg)(d_kte_b_shoot);
    }
}

void d_kte_b_shoot(Task *task, ObjSolid *obj)
{
    Task *bomb;

    if (task->Etimer--) {
        return;
    }

    (*sd_location_play_solid_yaw_range)(0x259, g_cam_main_cam, obj, 400.0f);
    bomb =
        (*ene_move_bullet_create)(task, d_kte_b_bomb, ENE_CATEGORY_BULLET, 0.0f, 12.0f, 10.0f, 0);
    if (bomb != NULL) {
        bomb->wave.wave_no = WAVE_POWER_OTUKITAI_TLB;
        bomb->wave.data = (*wave_uty_get_addr)(WAVE_POWER_OTUKITAI_TLB);
    }

    (*tsk_chg)(d_kte_b_shoot_end);
}

void d_kte_b_shoot_end(Task *task, ObjSolid *obj)
{
    if (obj->ani_fg & ANI_FG_END) {
        (*ene_util_set_anim)(task, 0, 1.0f / 3, 1);
        task->Etimer = 120;
        (*tsk_chg)(d_kte_b_rest);
    }
}

void d_kte_b_rest(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    (*ene_util_set_pl)(task);
    (*ene_move_range_check)(task, 0, 1);
}

void d_kte_b_far_start(Task *task, ObjSolid *obj)
{
    (*ene_move_range_check)(task, 1, 0);
    (*ene_util_set_anim)(task, 0, 0.5f, 1);
    (*ene_util_ellipse_init)(task, task->Ebuf06B[0], task->Ebuf06B[1], task->Ebuf06B[2],
                             task->Ebuf06B[3] * 4, obj->ry);
    (*tsk_chg)(d_kte_b_far_move);
}

void d_kte_b_far_move(Task *task, ObjSolid *obj)
{
    (*ene_util_ellipse_move_at_speed)(task, 1.0f);
    obj->ry = (*ene_move_atan2)(task->Evx, task->Evz);
    (*ene_util_set_pl)(task);
    (*ene_move_range_check)(task, 1, 0);
}

void d_kte_b_next(Task *task, ObjSolid *obj)
{
    (*ene_move_range_check)(task, 0, 1);
}

void d_kte_b_bomb(Task *task, ObjSolid *obj)
{
    Task *puff;
    ObjSolid *node;

    (*ene_util_set_pl)(task);
    task->Etype2 = 126;
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                    | ENE_FLAG_BREAK_BY_PLACE | ENE_FLAG_FLAMMABLE | ENE_FLAG_CUTTABLE
                    | ENE_FLAG_FREEZABLE | ENE_FLAG_HITTABLE | ENE_FLAG_GRAVITY
                    | ENE_FLAG_STAGE_PUSH;
    task->Ecol_mask = ENE_COL_GROUND | ENE_COL_WALL_FRONT;

    (*ene_util_set_model_scaled)(task, 7);
    obj->sx = obj->sy = obj->sz = 0.1f;
    task->Evx = (*trig_sin)(obj->ry) * 1.5;
    task->Evy = 1.0f;
    task->Evz = (*trig_cos)(obj->ry) * 1.5;

    (*ene_util_face_cam)(task);
    (*ene_util_set_atk_sphere)(task, 0x46, 0x46, 0);
    (*ene_util_set_col_size)(task, 10, 10, 5, 0);

    task->hit_kind = HIT_KIND_SHOT;
    task->Egravity = 20;

    puff = (*ene_util_create_child)(task, ene_common_smoke_init, ENE_CATEGORY_EFFECT);
    if (puff != NULL) {
        node = (ObjSolid *)puff->obj_head;
        node->sx = node->sy = node->sz = 0.1f;
        node->ty -= 5.0f;
    }

    (*tsk_chg)(d_kte_b_bomb_fall);
}

void d_kte_b_bomb_fall(Task *task, ObjSolid *obj)
{
    if (!(task->Eflags_0c & ENE_STATE_IN_AIR)) {
        task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_ATK | ENE_FLAG_UNK_80 | ENE_FLAG_STAGE_COLLIDE
                        | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE | ENE_FLAG_GRAVITY
                        | ENE_FLAG_STAGE_PUSH;
        task->Etimer = 40;
        task->Evy = 0.0f;
        (*tsk_chg)(d_kte_b_bomb_explode);
    }
}

void d_kte_b_bomb_explode(Task *task, ObjSolid *obj)
{
    Task *base = task;
    Task *fire;

    if (task->Etimer % 5 == 0) {
        (*sd_location_play_solid_yaw_range)(0x263, g_cam_main_cam, obj, 400.0f);
        fire = (*ene_move_bullet_create)(base, d_kte_b_fire_init, ENE_CATEGORY_EFFECT, 0.0f, 0.0f,
                                         0.0f, 0);
        if (fire != NULL) {
            fire->wave.wave_no = WAVE_POWER_OTUKITAI_TLB;
            fire->wave.data = (*wave_uty_get_addr)(WAVE_POWER_OTUKITAI_TLB);
            fire->Efire_kind = 0;
        }

        fire = (*ene_move_bullet_create)(base, d_kte_b_fire_init, ENE_CATEGORY_EFFECT, 0.0f, 0.0f,
                                         0.0f, 0);
        if (fire != NULL) {
            fire->wave.wave_no = WAVE_POWER_OTUKITAI_TLB;
            fire->wave.data = (*wave_uty_get_addr)(WAVE_POWER_OTUKITAI_TLB);
            fire->Efire_kind = 1;
        }
    }

    if (task->Etimer--) {
        return;
    }

    (*tsk_kill_self_and_children)();
}

void d_kte_nop(void) {}

void d_kte_b_bomb_idle(Task *task, ObjSolid *obj) {}

void d_kte_b_fire_init(Task *task, ObjSolid *obj)
{
    task->Efire_alpha = 250;

    if (task->Efire_kind == 0) {
        obj->init_glist =
            (Gfx *)((unsigned int)(*ene_util_env_color_dl)(task, task->Efire_alpha, 255, 255, 100)
                    | ANIME_GLIST_COPY);
    } else if (task->Efire_kind == 1) {
        obj->init_glist =
            (Gfx *)((unsigned int)(*ene_util_env_color_dl)(task, task->Efire_alpha / 2, 255, 100, 0)
                    | ANIME_GLIST_COPY);
    }

    task->Etype2 = 269;
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE;
    (*ene_util_set_model_scaled)(task, 0);

    if (task->Efire_kind == 0) {
        obj->sx = obj->sz = 1.0f / 30;
        obj->sy = 0.5f;
    } else if (task->Efire_kind == 1) {
        obj->sx = obj->sz = 0.025f;
        obj->sy = 0.5f;
    }

    obj->rx = obj->ry = obj->rz = 0;
    task->hit_kind = HIT_KIND_SHOT;
    (*tsk_chg)(d_kte_b_fire_fade);
}

void d_kte_b_fire_fade(Task *task, ObjSolid *obj)
{
    task->Efire_alpha -= 10;
    obj->sx -= 0.001;
    obj->sy -= 0.015;

    if (obj->sy < 0.0f) {
        obj->sy = 0.0f;
    }

    obj->sz -= 0.001;

    if (task->Efire_kind == 0) {
        (*ene_util_env_color_dl)(task, task->Efire_alpha, 255, 255, 100);
    } else if (task->Efire_kind == 1) {
        (*ene_util_env_color_dl)(task, task->Efire_alpha / 2, 255, 100, 0);
    }

    if (task->Efire_alpha <= 10) {
        (*tsk_kill_self_and_children)();
    }
}

void d_kte_b_ocs_init(Task *task, ObjSolid *obj)
{
    PRINTF(("パワーアップお付き隊ＢＯＣＳをセットします。\n"));
    task->Etype2 = 253;
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                    | ENE_FLAG_BREAK_BY_PLACE | ENE_FLAG_FLAMMABLE | ENE_FLAG_CUTTABLE
                    | ENE_FLAG_FREEZABLE | ENE_FLAG_HITTABLE | ENE_FLAG_GRAVITY
                    | ENE_FLAG_STAGE_PUSH;
    task->Ecol_mask = ENE_COL_GROUND | ENE_COL_WALL_FRONT;
    task->Ecut_top_model = 4;
    task->Ecut_bottom_model = 6;
    task->Eatk_power = 2;

    (*ene_util_set_pl)(task);
    (*ene_move_ground_set)(task);
    (*ene_util_shadow_create)(task, 10, 0);
    (*ene_ctrl_set)(task, task->Earg_program);
    (*ene_util_set_anim)(task, 1, 1.0f / 3, 0);
    (*ene_util_set_tex)(task, (unsigned int)g_otukitai_present_tex_1, 3, 2);
    (*ene_util_set_tex)(task, (unsigned int)g_otukitai_present_tex_1, 4, 2);
    (*tsk_chg)(d_kte_b_ocs_patrol);
}

void d_kte_b_ocs_patrol(Task *task, ObjSolid *obj)
{
    if ((*ene_move_is_pl_within)(task, 300.0f) && (task->Eflags_0c & ENE_STATE_CAN_TALK)) {
        task->Ebuf04FL = obj->ry;
        (*tsk_chg)(d_kte_b_ocs_aim);
    }

    (*enemy_control)(task);
}

void d_kte_b_ocs_aim(Task *task, ObjSolid *obj)
{
    task->Evx = task->Evz = 0.0f;

    if ((*ene_util_turn_to_pl)(task, 16) == 0) {
        (*ene_util_set_anim)(task, 1, 1.0f / 3, 0);
        task->Etimer = 18;
        (*tsk_chg)(d_kte_b_ocs_shoot);
    }
}

void d_kte_b_ocs_shoot(Task *task, ObjSolid *obj)
{
    Task *bomb;

    if (task->Etimer--) {
        return;
    }

    (*sd_location_play_solid_yaw_range)(0x259, g_cam_main_cam, obj, 400.0f);
    bomb =
        (*ene_move_bullet_create)(task, d_kte_b_bomb, ENE_CATEGORY_BULLET, 0.0f, 12.0f, 10.0f, 0);
    if (bomb != NULL) {
        bomb->wave.wave_no = WAVE_POWER_OTUKITAI_TLB;
        bomb->wave.data = (*wave_uty_get_addr)(WAVE_POWER_OTUKITAI_TLB);
    }

    (*tsk_chg)(d_kte_b_ocs_shoot_end);
}

void d_kte_b_ocs_shoot_end(Task *task, ObjSolid *obj)
{
    if (obj->ani_fg & ANI_FG_END) {
        task->Etimer = 30;
        (*tsk_chg)(d_kte_b_ocs_rest);
    }
}

void d_kte_b_ocs_rest(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    (*ene_util_set_anim)(task, 0, 0.5f, 1);

    if ((*ene_move_is_pl_within)(task, 200.0f)) {
        (*ene_util_set_pl)(task);
        (*tsk_chg)(d_kte_b_ocs_aim);
    } else {
        (*tsk_chg)(d_kte_b_ocs_turn_back);
    }
}

void d_kte_b_ocs_turn_back(Task *task, ObjSolid *obj)
{
    if ((*ene_move_turn_to_angle)(task, task->Ebuf04FL, 16)) {
        (*ene_util_set_pl)(task);
        (*tsk_chg)(d_kte_b_ocs_patrol);
    }
}

void d_kte_c(Task *task, ObjSolid *obj)
{
    PRINTF(("パワーアップお付き隊Ｃ・弐式をセットします。[d_kte_c][d_kte_c_shadow]\n"));
    task->Etype2 = 255;
    (*ene_util_spawn_smoke)(task);

    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                    | ENE_FLAG_BREAK_BIG_GROUND | ENE_FLAG_FLAMMABLE | ENE_FLAG_CUTTABLE
                    | ENE_FLAG_FREEZABLE | ENE_FLAG_HITTABLE | ENE_FLAG_GRAVITY
                    | ENE_FLAG_STAGE_PUSH;
    task->Ecut_top_model = 4;
    task->Ecut_bottom_model = 6;
    task->Ebuf06U = task->Ebuf00U;
    task->Ecol_mask = ENE_COL_GROUND | ENE_COL_EDGE_FRONT | ENE_COL_EDGE_BACK | ENE_COL_WALL_FRONT
                    | ENE_COL_WALL_LEFT | ENE_COL_WALL_RIGHT;
    task->Ehealth = 3;
    task->Eatk_power = 3;
    task->Ehit_exec = d_kte_on_hit;

    (*ene_util_set_pl)(task);
    (*ene_util_set_anim)(task, 0, 0.25f, 1);
    (*ene_util_set_hit_cylinder)(task, 0xB4, 0x10E, 0);
    (*ene_util_set_col_size)(task, 40, 20, 20, 0);
    (*ene_util_set_atk_sphere)(task, 0x78, 0x78, 0);
    (*ene_move_ground_set)(task);
    (*ene_util_shadow_create)(task, 25, 0);
    (*ene_util_set_tex)(task, (unsigned int)g_hanataba_otukitai_tex_1, 3, 2);
    (*ene_util_set_tex)(task, (unsigned int)g_hanataba_otukitai_tex_3, 4, 2);
    (*ene_move_range_init)(task, g_power_otukitai_c_ranges, 0);
    (*ene_move_range_check)(task, 0, 1);
}

void d_kte_c_near(Task *task, ObjSolid *obj)
{
    (*tsk_chg)(d_kte_c_ready);
}

void d_kte_c_ready(Task *task, ObjSolid *obj)
{
    (*ene_util_set_anim)(task, 1, 0.5f, 0);
    task->Etimer = 10;
    (*tsk_chg)(d_kte_c_aim);
}

void d_kte_c_aim(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    task->Eflags_04 &= ~ENE_FLAG_ANIMATE;
    task->Etimer = 20;
    (*ene_move_swarm_to_pl_xz)(task, 1.5f);
    obj->ry = (*ene_move_atan2)(task->Evx, task->Evz);
    (*tsk_chg)(d_kte_c_charge);
}

void d_kte_c_charge(Task *task, ObjSolid *obj)
{
    if ((*ene_util_turn_to_pl)(task, 6) == 0) {
        (*sd_location_play_solid_yaw_range)(0x261, g_cam_main_cam, obj, 400.0f);
        (*tsk_chg)(d_kte_c_dash);
    }
}

void d_kte_c_dash(Task *task, ObjSolid *obj)
{
    Task *shadow;

    (*ene_util_set_hit_cylinder)(task, 0, 0, 0);
    (*ene_util_set_atk_sphere)(task, 0x78, 0x78, 0);

    if (task->Etimer % 4 == 0) {
        shadow =
            (*ene_move_bullet_create)(task, d_kte_c_shadow, ENE_CATEGORY_MAIN, 0.0f, 0.0f, 0.0f, 0);
        if (shadow != NULL) {
            shadow->wave.wave_no = WAVE_POWER_OTUKITAI_TLB;
            shadow->wave.data = (*wave_uty_get_addr)(WAVE_POWER_OTUKITAI_TLB);
        }
    }

    if (task->Etimer--) {
        return;
    }

    task->Etimer = 10;
    (*ene_util_set_hit_cylinder)(task, 0xB4, 0x10E, 0);
    (*ene_util_set_atk_sphere)(task, 0x78, 0x78, 0);
    (*tsk_chg)(d_kte_c_brake);
}

void d_kte_c_brake(Task *task, ObjSolid *obj)
{
    task->Evx *= 0.9;
    task->Evz *= 0.9;

    if (task->Etimer--) {
        return;
    }

    task->Etimer = 30;
    (*tsk_chg)(d_kte_c_recover);
}

void d_kte_c_recover(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    task->Eflags_04 |= ENE_FLAG_ANIMATE;
    (*ene_move_range_check)(task, 0, 1);
}

void d_kte_c_chase_start(Task *task, ObjSolid *obj)
{
    task->Evx = task->Evz = 0.0f;
    (*ene_util_set_anim)(task, 0, 0.5f, 1);
    (*tsk_chg)(d_kte_c_chase_turn);
}

void d_kte_c_chase_turn(Task *task, ObjSolid *obj)
{
    if (!(*ene_util_turn_to_pl)(task, 6)) {
        (*tsk_chg)(d_kte_c_chase);
    }
}

void d_kte_c_chase(Task *task, ObjSolid *obj)
{
    (*ene_move_swarm_to_pl_xz)(task, 1.0f);
    obj->ry = (*ene_move_atan2)(task->Evx, task->Evz);
    (*ene_util_set_pl)(task);
    (*ene_move_range_check)(task, 0, 0);
}

void d_kte_c_far_start(Task *task, ObjSolid *obj)
{
    (*ene_move_range_check)(task, 0, 1);
    (*ene_util_set_anim)(task, 0, 1.0f / 3, 1);
    (*ene_util_ellipse_init)(task, task->Ebuf06B[0], task->Ebuf06B[1], task->Ebuf06B[2],
                             task->Ebuf06B[3] * 4, obj->ry);
    (*tsk_chg)(d_kte_c_far_move);
}

void d_kte_c_far_move(Task *task, ObjSolid *obj)
{
    (*ene_util_ellipse_move)(task);
    obj->ry = (*ene_move_atan2)(task->Evx, task->Evz);
    (*ene_util_set_pl)(task);
    (*ene_move_range_check)(task, 0, 0);
}

void d_kte_c_go_home(Task *task, ObjSolid *obj)
{
    task->Evx = 0.0f;
    task->Evy = 0.0f;
    task->Evz = 0.0f;
    (*ene_util_set_anim)(task, 0, 0.25f, 1);
    (*tsk_chg)(d_kte_c_turn_home);
}

void d_kte_c_turn_home(Task *task, ObjSolid *obj)
{
    if ((*ene_util_turn_to_point)(task, task->Ehome_x, 0.0f, task->Ehome_z, 6) == 0) {
        (*tsk_chg)(d_kte_c_walk_home);
    }
}

void d_kte_c_walk_home(Task *task, ObjSolid *obj)
{
    if ((*ene_move_to_point_xz)(task, task->Ehome_x, task->Ehome_z, 1.0f) == 0) {
        (*ene_move_range_check)(task, 0, 1);
    }
}

void d_kte_c_idle(Task *task, ObjSolid *obj) {}

void d_kte_c_shadow(Task *task, ObjSolid *obj)
{
    task->Eshadow_alpha = 200;
    task->Eshadow_light = 0;
    obj->init_glist = (Gfx *)((unsigned int)(*ene_move_fade_dl)(task, task->Eshadow_alpha, 0, 0, 70)
                              | ANIME_GLIST_COPY);
    task->Etype2 = 270;
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE;
    (*ene_util_set_model_scaled)(task, 0);
    (*tsk_chg)(d_kte_c_shadow_fade);
}

void d_kte_c_shadow_fade(Task *task, ObjSolid *obj)
{
    task->Eshadow_alpha -= 10;
    task->Eshadow_light += 10;
    (*ene_move_fade_dl)(task, task->Eshadow_alpha, task->Eshadow_light, task->Eshadow_light,
                        task->Eshadow_light + 70);

    if (task->Eshadow_alpha < 10) {
        (*tsk_kill_self_and_children)();
    }
}

void d_kte_d(Task *task, ObjSolid *obj)
{
    PRINTF(("パワーアップお付き隊Ｄ・参式をセットします。[d_kte_d]\n"));
    task->Etype2 = 256;
    (*ene_util_spawn_smoke)(task);

    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                    | ENE_FLAG_BREAK_BY_PLACE | ENE_FLAG_FLAMMABLE | ENE_FLAG_CUTTABLE
                    | ENE_FLAG_FREEZABLE | ENE_FLAG_HITTABLE | ENE_FLAG_GRAVITY
                    | ENE_FLAG_STAGE_PUSH;
    task->Ecut_top_model = 4;
    task->Ecut_bottom_model = 6;
    task->Ebuf06U = task->Ebuf00U;
    task->Ecol_mask = ENE_COL_GROUND | ENE_COL_WALL_FRONT | ENE_COL_WALL_LEFT | ENE_COL_WALL_RIGHT;
    task->Ehealth = 1;
    task->Eatk_power = 2;
    task->Ehit_exec = d_kte_on_hit;

    (*ene_util_set_pl)(task);
    (*ene_util_set_anim)(task, 0, 1.0f / 3, 1);
    (*ene_util_set_hit_cylinder)(task, 0x50, 0xA0, 0);
    (*ene_util_set_col_size)(task, 10, 5, 5, 0);
    (*ene_util_set_atk_sphere)(task, 0x46, 0x46, 0);
    (*ene_move_ground_set)(task);
    (*ene_util_shadow_create)(task, 10, 0);
    (*ene_util_set_tex)(task, (unsigned int)g_otukitai_jump_tex_1, 3, 2);
    (*ene_util_set_tex)(task, (unsigned int)g_otukitai_jump_tex_3, 4, 2);
    (*ene_move_range_init)(task, g_power_otukitai_d_ranges, 0);
    (*ene_move_range_check)(task, 0, 1);
}

void d_kte_d_near(Task *task, ObjSolid *obj)
{
    task->Egravity = 0;
    (*tsk_chg)(d_kte_d_wait_turn);
}

void d_kte_d_wait_turn(Task *task, ObjSolid *obj)
{
    if (!(*ene_util_turn_to_pl)(task, 8)) {
        (*tsk_chg)(d_kte_d_stretch);
    }
}

void d_kte_d_stretch(Task *task, ObjSolid *obj)
{
    (*ene_move_swarm_to_pl_xz)(task, 1.0f);
    obj->ry = (*ene_move_atan2)(task->Evx, task->Evz);
    obj->sy += 0.01;

    if (obj->sy < 0.12) {
        return;
    }

    (*tsk_chg)(d_kte_d_flatten);
}

void d_kte_d_flatten(Task *task, ObjSolid *obj)
{
    (*ene_move_swarm_to_pl_xz)(task, 1.0f);
    obj->ry = (*ene_move_atan2)(task->Evx, task->Evz);
    obj->ty += 0.5;
    obj->sy -= 0.01;

    if (obj->sy < 0.01) {
        obj->sy = 0.01f;
        (*tsk_chg)(d_kte_d_vanish);
    }
}

void d_kte_d_vanish(Task *task, ObjSolid *obj)
{
    (*ene_move_swarm_to_pl_xz)(task, 1.0f);
    obj->ry = (*ene_move_atan2)(task->Evx, task->Evz);
    obj->sx -= 0.01;
    obj->sz -= 0.01;
    (*ene_util_shadow_create)(task, obj->sx * 100.0f, 0);

    if (obj->sx < 0.01) {
        obj->sx = obj->sy = obj->sz = 0.0f;
        task->Evx = task->Evy = task->Evz = 0.0f;
        (*ene_util_shadow_hide)(task);

        obj->tx = task->Eplayer->tx;
        obj->ty = task->Eplayer->ty + 20.0f;
        obj->tz = task->Eplayer->tz;

        (*tsk_chg)(d_kte_d_reappear);
        (*ene_util_spawn_smoke)(task);
    }
}

void d_kte_d_reappear(Task *task, ObjSolid *obj)
{
    (*ene_util_shadow_create)(task, 10, 0);
    obj->sx += 0.01;
    obj->sy += 0.01;
    obj->ry = (obj->ry + 0x40) & 0x3FF;
    obj->sz += 0.01;

    if (obj->sx > 0.1) {
        obj->sx = obj->sy = obj->sz = 0.1f;
        (*tsk_chg)(d_kte_d_spin);
    }
}

void d_kte_d_spin(Task *task, ObjSolid *obj)
{
    obj->ry = (obj->ry + 0x40) & 0x3FF;
    task->Egravity = 20;
    (*tsk_chg)(d_kte_d_land);
}

void d_kte_d_land(Task *task, ObjSolid *obj)
{
    obj->ry = (obj->ry + 0x40) & 0x3FF;

    if (!(task->Eflags_0c & ENE_STATE_IN_AIR)) {
        task->Etimer = 20;
        (*tsk_chg)(d_kte_d_rest);
    }
}

void d_kte_d_rest(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    (*ene_move_range_check)(task, 0, 1);
}

void d_kte_d_chase_start(Task *task, ObjSolid *obj)
{
    task->Evx = task->Evz = 0.0f;
    (*ene_util_set_anim)(task, 0, 0.5f, 1);
    (*tsk_chg)(d_kte_d_chase_turn);
}

void d_kte_d_chase_turn(Task *task, ObjSolid *obj)
{
    if (!(*ene_util_turn_to_pl)(task, 8)) {
        (*tsk_chg)(d_kte_d_chase);
    }
}

void d_kte_d_chase(Task *task, ObjSolid *obj)
{
    (*ene_move_swarm_to_pl_xz)(task, 1.0f);
    obj->ry = (*ene_move_atan2)(task->Evx, task->Evz);
    (*ene_util_set_pl)(task);
    (*ene_move_range_check)(task, 0, 0);
}

void d_kte_d_far_start(Task *task, ObjSolid *obj)
{
    (*ene_move_range_check)(task, 0, 1);
    (*ene_util_set_anim)(task, 0, 1.0f / 3, 1);
    (*ene_util_ellipse_init)(task, task->Ebuf06B[0], task->Ebuf06B[1], task->Ebuf06B[2],
                             task->Ebuf06B[3] * 4, obj->ry);
    (*tsk_chg)(d_kte_d_far_move);
}

void d_kte_d_far_move(Task *task, ObjSolid *obj)
{
    (*ene_util_ellipse_move)(task);
    obj->ry = (*ene_move_atan2)(task->Evx, task->Evz);
    (*ene_util_set_pl)(task);
    (*ene_move_range_check)(task, 0, 0);
}

void d_kte_d_turn_home(Task *task, ObjSolid *obj)
{
    task->Evx = task->Evy = task->Evz = 0.0f;

    if ((*ene_util_turn_to_point)(task, task->Ehome_x, 0.0f, task->Ehome_z, 8) == 0) {
        (*ene_util_set_anim)(task, 0, 0.25f, 1);
        (*tsk_chg)(d_kte_d_walk_home);
    }
}

void d_kte_d_walk_home(Task *task, ObjSolid *obj)
{
    if ((*ene_move_to_point_xz)(task, task->Ehome_x, task->Ehome_z, 1.0f) == 0) {
        (*ene_move_range_check)(task, 0, 1);
    }
}

void d_kte_on_hit(Task *task, ObjSolid *obj)
{
    (*ene_util_play_hit_sd)(task);
    (*tsk_chg)(d_kte_knockback_start);
}

void d_kte_knockback_start(Task *task, ObjSolid *obj)
{
    task->Evx = task->Evy = task->Evz = 0.0f;
    (*ene_move_face_pl)(task);
    (*ene_util_set_anim)(task, 2, 0.25f, 0);
    task->Eflags_04 |= ENE_FLAG_GRAVITY;
    task->Ecol_mask = ENE_COL_GROUND | ENE_COL_WALLS;
    obj->ry = (*ene_move_atan2)(g_pl_1_sld->tx - obj->tx, g_pl_1_sld->tz - obj->tz);

    task->Evx = -(double)(*trig_sin)(obj->ry);
    task->Evz = -(double)(*trig_cos)(obj->ry);
    obj->rx = 0x3C9;
    task->Etimer = 30;
    (*sd_location_play_solid_yaw_range)(0x265, g_cam_main_cam, obj, 400.0f);
    (*tsk_chg)(d_kte_knockback);
}

void d_kte_knockback(Task *task, ObjSolid *obj)
{
    Task *puff;
    ObjSolid *node;

    if (g_sys->game_loops_count % 5 == 0) {
        puff = (*ene_util_create_child)(task, ene_common_smoke_init, ENE_CATEGORY_EFFECT);
        if (puff != NULL) {
            node = (ObjSolid *)puff->obj_head;

            if (task->Etype == OBJECT_hanataba_otukitai || task->Etype == OBJECT_power_otukitai_c) {
                node->sx = node->sy = node->sz = 0.12f;
            } else {
                node->sx = node->sy = node->sz = 0.1f;
            }
        }
    }

    task->Evx *= 0.9;
    task->Evz *= 0.9;

    if (task->Etimer--) {
        return;
    }

    task->Evx = task->Evy = task->Evz = 0.0f;
    (*tsk_chg)(d_kte_recover);
}

void d_kte_recover(Task *task, ObjSolid *obj)
{
    if (!(task->Eflags_0c & ENE_STATE_IN_AIR)) {
        (*ene_move_bounce)(task, 3.0f);
        obj->rx = 0;
        task->Eflags_0c &= ~ENE_STATE_HIT;
        (*ene_move_range_check)(task, 0, 1);
    }
}

void d_kte_nop_2(void) {}

void d_kte_puff(Task *task, int low)
{
    Task *puff;
    ObjSolid *node;

    if (g_sys->game_loops_count % 5 == 0) {
        puff = (*ene_util_create_child)(task, ene_common_smoke_init, ENE_CATEGORY_EFFECT);
        if (puff != NULL) {
            node = (ObjSolid *)puff->obj_head;
            node->sx = node->sy = node->sz = 0.15f;

            if (low == 1) {
                node->ty -= 10.0f;
            }
        }
    }
}
