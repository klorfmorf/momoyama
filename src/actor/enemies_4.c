/*
 * Author: Katsuma Kashiwagi and Osamu Maruyama (likely)
 */

#include "actor/enemies_4.h"
#include "math_types.h"
#include "douchu/cam_main.h"
#include "douchu/pl_init.h"
#include "enemy/ene_common.h"
#include "enemy/ene_ctrl.h"
#include "enemy/ene_move.h"
#include "enemy/ene_util.h"
#include "enemy/ocs_player.h"
#include "sys/sd_location.h"
#include "sys/sys.h"
#include "sys/trig.h"
#include "sys/tsk.h"
#include "sys/vram.h"
#include "sys/wave_uty.h"
#include "data/files/enums.h"
#include "data/gfx/kakasi/kakasi.h"
#include "data/gfx/otukitai/otukitai.h"
#include "data/gfx/otukitai_jump/otukitai_jump.h"
#include "data/gfx/otukitai_present/otukitai_present.h"
#include "data/gfx/sikaodori/sikaodori.h"

// clang-format off

// <<<<< data >>>>>
static EneRange sisigasira_ranges[ENE_RANGE_COUNT] = {
    { sisigasira_check_height, 150 },
    { sisigasira_check_height, 150 },
    { sisigasira_idle_start, 180 },
    { sisigasira_turn_home, 0 },
};

static EneRange sikaodori_ranges[ENE_RANGE_COUNT] = {
    { sikaodori_stop, 60 },
    { sikaodori_chase_start, 120 },
    { sikaodori_wait_start, 180 },
    { sikaodori_wait_start, 2 },
};

static EneRange otukitai_normal_ranges[ENE_RANGE_COUNT] = {
    { otukitai_normal_idle_start, 10 },
    { otukitai_normal_chase_start, 150 },
    { otukitai_normal_far_start, 300 },
    { otukitai_normal_turn_home, 0 },
};

static EneRange otukitai_present_ranges[ENE_RANGE_COUNT] = {
    { otukitai_present_turn, 120 },
    { otukitai_present_turn, 120 },
    { otukitai_present_far_start, 240 },
    { otukitai_present_far_start, 2 },
};

static EneRange otukitai_jump_ranges[ENE_RANGE_COUNT] = {
    { otukitai_jump_start, 30 },
    { otukitai_jump_chase_start, 100 },
    { otukitai_jump_far_start, 200 },
    { otukitai_jump_far_start, 2 },
};

static EneRange syansyan_ranges[ENE_RANGE_COUNT] = {
    { syansyan_turn, 100 },
    { syansyan_dive_start, 150 },
    { syansyan_far_start, 200 },
    { syansyan_turn_home, 0 },
};
// clang-format on

void sisigasira_init(Task *task, ObjSolid *obj)
{
    (*ene_util_spawn_smoke)(task);
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_TEX_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK
                    | ENE_FLAG_UNK_80 | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                    | ENE_FLAG_BREAK_GROUND | ENE_FLAG_FLAMMABLE | ENE_FLAG_CUTTABLE
                    | ENE_FLAG_FREEZABLE | ENE_FLAG_HITTABLE | ENE_FLAG_STAGE_PUSH
                    | ENE_FLAG_RIDE_COLLIDE;
    task->Eflags_08 = ENE_ATTR_FAR_SMOKE;
    task->Ecol_mask = ENE_COL_GROUND | ENE_COL_EDGE_FRONT | ENE_COL_WALL_FRONT | ENE_COL_CEILING;
    task->Ecut_top_model = 1;
    task->Ecut_bottom_model = 2;
    task->Ehome_start_y = obj->ty;

    (*ene_util_set_anim)(task, 0, 0.5f, 1);
    (*ocs_player_tex_anim_set)(task, 0, 1.0f, 1);
    (*ene_util_shadow_create)(task, 10, 0);
    (*ene_util_set_hit_cylinder)(task, 200, 200, -40);
    (*ene_util_set_atk_sphere)(task, 100, 10, 0);
    (*ene_util_set_col_size)(task, 15, 8, 8, -3);
    (*ene_move_range_init)(task, sisigasira_ranges, 0);
    PRINTF(("獅子頭をセットします。\n"));
    (*ene_move_range_check)(task, 1, 1);
}

void sisigasira_check_height(Task *task, ObjSolid *obj)
{
    (*ene_util_set_anim)(task, 0, 0.5f, 1);
    (*ene_util_set_pl)(task);

    if (task->Eplayer->ty + 80.0f < obj->ty || obj->ty < task->Eplayer->ty) {
        (*tsk_chg)(sisigasira_idle);
    } else {
        (*tsk_chg)(sisigasira_chase);
    }
}

void sisigasira_chase(Task *task, ObjSolid *obj)
{
    (*ene_move_wobble)(task, 0.1f, 0.09f, 0.09f, 0.09f, 64.0f);
    (*ene_move_range_check)(task, 1, 0);

    if (task->Ehome_chase_xz) {
        (*ene_move_swarm_to_pl_xz)(task, 0.8f);
    } else {
        (*ene_move_swarm_to_pl)(task, 0.8f);
    }

    obj->ry = (*ene_move_atan2)(task->Evx, task->Evz);

    if ((*ene_move_is_pl_within)(task, 10.0f)) {
        task->Etimer = 30;
        (*tsk_chg)(sisigasira_slow_down);
    }
}

void sisigasira_slow_down(Task *task, ObjSolid *obj)
{
    task->Evx *= 0.9;
    task->Evy *= 0.9;
    task->Evy = ABS(task->Evy);
    task->Evz *= 0.9;
    (*ene_move_range_check)(task, 1, 0);

    if (task->Etimer--) {
        return;
    }

    (*ene_util_set_pl)(task);
    (*ene_move_range_check)(task, 1, 1);
}

void sisigasira_idle_start(Task *task, ObjSolid *obj)
{
    (*ene_util_set_anim)(task, 0, 0.5f, 1);
    (*tsk_chg)(sisigasira_idle);
}

void sisigasira_idle(Task *task, ObjSolid *obj)
{
    (*ene_move_hover)(task, 1.0f, 64.0f);
    (*ene_util_turn_to_pl)(task, 8);
    (*ene_move_range_check)(task, 1, 0);
}

void sisigasira_turn_home(Task *task, ObjSolid *obj)
{
    task->Evz = 0.0f;
    task->Evx = 0.0f;

    if ((*ene_util_turn_to_point)(task, task->Ehome_x, 0.0f, task->Ehome_z, 8) == 0) {
        (*ene_util_set_anim)(task, 0, 0.5f, 1);
        (*tsk_chg)(sisigasira_go_home);
    }
}

void sisigasira_go_home(Task *task, ObjSolid *obj)
{
    if (!(*ene_move_to_point)(task, task->Ehome_x, task->Ehome_start_y, task->Ehome_z, 1.0f)) {
        (*ene_move_range_check)(task, 1, 1);
    }
}

void sd_set(Task *task, ObjSolid *obj)
{
    PRINTF(("sd_set start\n"));
    (*ene_util_spawn_smoke)(task);
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_TEX_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK
                    | ENE_FLAG_UNK_80 | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                    | ENE_FLAG_BREAK_BIG_BY_PLACE | ENE_FLAG_FLAMMABLE | ENE_FLAG_CUTTABLE
                    | ENE_FLAG_FREEZABLE | ENE_FLAG_HITTABLE | ENE_FLAG_GRAVITY
                    | ENE_FLAG_STAGE_PUSH;
    task->Ecol_mask = ENE_COL_GROUND | ENE_COL_WALL_FRONT | ENE_COL_WALL_LEFT | ENE_COL_WALL_RIGHT;
    task->Ecut_top_model = 3;
    task->Ecut_bottom_model = 4;
    task->Ehealth = 2;
    task->Ehit_exec = sikaodori_on_hit;
    task->Ebuf06U = task->Ebuf00U | 0x20;

    (*ene_util_set_pl)(task);
    (*ene_util_set_hit_cylinder)(task, 0x50, 0xB4, 0);
    (*ene_util_set_atk_sphere)(task, 0x50, 0x50, 0);
    (*ene_util_set_col_size)(task, 16, 8, 8, 0);
    (*ene_util_set_anim)(task, 0, 1.0f / 3, 1);
    (*ene_util_set_tex)(task, (unsigned int)g_sikaodori_tex_1, 3, 2);
    (*ene_move_ground_set)(task);
    (*ene_util_shadow_create)(task, 10, 0);
    (*ene_move_range_init)(task, sikaodori_ranges, 0);
    (*ene_move_range_check)(task, 0, 1);
}

void sikaodori_stop(Task *task, ObjSolid *obj)
{
    task->Evx = task->Evz = 0.0f;
    (*ene_util_set_anim)(task, 0, 0.25f, 1);
    (*tsk_chg)(sikaodori_turn);
}

void sikaodori_turn(Task *task, ObjSolid *obj)
{
    if (!(*ene_util_turn_to_pl)(task, 8)) {
        (*ene_util_set_anim)(task, 1, 0.25f, 1);
        (*tsk_chg)(sikaodori_shoot_start);
    }
}

void sikaodori_shoot_start(Task *task, ObjSolid *obj)
{
    task->Etimer = 39;
    (*tsk_chg)(sikaodori_shoot);
}

void sikaodori_shoot(Task *task, ObjSolid *obj)
{
    Task *ball;

    (*ene_util_turn_to_pl)(task, 4);

    if (task->Etimer % 40 == 32) {
        ball = (*ene_move_bullet_create)(task, sikaodori_bullet_init, ENE_CATEGORY_BULLET, 0.0f,
                                         3.0f, 8.0f, 0);
        if (ball != NULL) {
            ball->Esikaodori_bullet_kind |= 0x10;
            ball->file.file_id = FILE_ENEMIES_4_TLB;
            ball->file.data = (*wave_uty_get_addr)(FILE_ENEMIES_4_TLB);
        }
    }

    if (task->Etimer % 40 == 16) {
        ball = (*ene_move_bullet_create)(task, sikaodori_bullet_init, ENE_CATEGORY_BULLET, 0.0f,
                                         3.0f, 8.0f, 0);
        if (ball != NULL) {
            ball->Esikaodori_bullet_kind |= 0x4;
            ball->file.file_id = FILE_ENEMIES_4_TLB;
            ball->file.data = (*wave_uty_get_addr)(FILE_ENEMIES_4_TLB);
        }
    }

    if (task->Etimer % 40 == 0) {
        ball = (*ene_move_bullet_create)(task, sikaodori_bullet_init, ENE_CATEGORY_BULLET, 0.0f,
                                         3.0f, 8.0f, 0);
        if (ball != NULL) {
            ball->Esikaodori_bullet_kind |= 0x1;
            ball->file.file_id = FILE_ENEMIES_4_TLB;
            ball->file.data = (*wave_uty_get_addr)(FILE_ENEMIES_4_TLB);
        }
    }

    if (task->Etimer--) {
        return;
    }

    (*ene_util_set_anim)(task, 0, 0.25f, 1);
    task->Etimer = 60;
    (*tsk_chg)(sikaodori_shoot_rest);
}

void sikaodori_shoot_rest(Task *task, ObjSolid *obj)
{
    (*ene_util_turn_to_pl)(task, 8);

    if (task->Etimer--) {
        return;
    }

    (*ene_move_range_check)(task, 0, 1);
}

void sikaodori_chase_start(Task *task, ObjSolid *obj)
{
    task->Evx = 0.0f;
    task->Evy = 0.0f;
    task->Evz = 0.0f;
    (*ene_util_set_anim)(task, 0, 0.25f, 1);
    (*tsk_chg)(sikaodori_chase);
}

void sikaodori_chase(Task *task, ObjSolid *obj)
{
    (*ene_move_chase_pl_xz)(task, 1.0f);
    obj->ry = (*ene_move_atan2)(task->Evx, task->Evz);
    (*ene_util_set_pl)(task);
    (*ene_move_range_check)(task, 0, 0);
}

void sikaodori_wait_start(Task *task, ObjSolid *obj)
{
    task->Evx = 0.0f;
    task->Evy = 0.0f;
    task->Evz = 0.0f;
    (*ene_util_set_anim)(task, 0, 0.25f, 1);
    (*tsk_chg)(sikaodori_wait);
}

void sikaodori_wait(Task *task, ObjSolid *obj)
{
    (*ene_util_turn_to_pl)(task, 8);
    (*ene_move_range_check)(task, 0, 0);
}

void sikaodori_on_hit(Task *task, ObjSolid *obj)
{
    (*ene_util_play_hit_sd)(task);
    (*tsk_chg)(sd_koke);
}

void sd_koke(Task *task, ObjSolid *obj)
{
    PRINTF(("sd koke 0\n"));
    (*ene_util_stop)(task);
    (*ene_util_set_anim)(task, 2, 1.0f, 1);

    (*ocs_player_tex_anim_set)(task, 0, 1.0f, 1);
    task->Ecol_mask = ENE_COL_GROUND | ENE_COL_WALLS;
    task->Evy = task->Ecol_height / 10 + 2.5;
    PRINTF(("sd koke 2.5 %x\n", obj->rx));
    task->Egravity = 20;

    obj->ry = (*ene_move_atan2)(g_pl_1_sld->tx - obj->tx, g_pl_1_sld->tz - obj->tz);
    task->Evx = (*trig_sin)(obj->ry) * -1.0f;
    task->Evz = (*trig_cos)(obj->ry) * -1.0f;
    obj->rx = (obj->rx - 0x40) & 0x3FF;
    PRINTF(("sd koke 5\n"));
    (*tsk_chg)(sikaodori_land);
}

void sikaodori_land(Task *task, ObjSolid *obj)
{
    if (obj->rx != 0) {
        obj->rx = (obj->rx - 0x40) & 0x3FF;
    }
    if (task->Eflags_0c & ENE_STATE_IN_AIR) {
        return;
    }

    (*ene_util_set_anim)(task, 2, 0.25f, 1);
    task->Eflags_0c &= ~ENE_STATE_HIT;
    task->Egravity = 25;
    task->Ecol_mask = ENE_COL_GROUND | ENE_COL_WALL_FRONT | ENE_COL_WALL_LEFT | ENE_COL_WALL_RIGHT;
    obj->rx = 0;

    if (task->Ebuf06U & 0x20) {
        (*ene_move_range_check)(task, 0, 1);
    } else {
        (*tsk_chg)(sikaodori_ocs_wait);
    }
}

void sikaodori_bullet_init(Task *task, ObjSolid *obj)
{
    task->Etype2 = 126;
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80 | ENE_FLAG_MOVE
                    | ENE_FLAG_FALL_OUT | ENE_FLAG_NO_DMG | ENE_FLAG_GRAVITY;
    (*ene_util_set_model_scaled)(task, 7);
    obj->sx = obj->sy = obj->sz = 0.1f;

    if (task->Esikaodori_bullet_kind & 0x1) {
        task->Evy = 1.2f;
    } else if (task->Esikaodori_bullet_kind & 0x2) {
        task->Evy = 2.4f;
    } else if (task->Esikaodori_bullet_kind & 0x4) {
        task->Evy = 3.6f;
    } else if (task->Esikaodori_bullet_kind & 0x8) {
        task->Evy = 4.8f;
    } else if (task->Esikaodori_bullet_kind & 0x10) {
        task->Evy = 6.0f;
    }

    task->Evx = (*trig_sin)(obj->ry) * 1.0;
    task->Evz = (*trig_cos)(obj->ry) * 1.0;
    (*ene_util_face_cam)(task);
    task->Etimer = 180;
    (*ene_util_set_atk_sphere)(task, 20, 0, 0);
    task->hit_kind = HIT_KIND_SHOT;
    (*ene_util_shadow_create)(task, 3, 0);
    task->Egravity = 20;
    (*sd_location_play_solid_yaw_range)(0x25A, g_cam_main_cam, obj, 400.0f);
    (*tsk_chg)(sikaodori_bullet_fly);
}

void sikaodori_bullet_fly(Task *task, ObjSolid *obj)
{
    Task *child;

    if (task->Etimer-- == 0 || (*vram_is_inside)(obj->tx, obj->ty, obj->tz)
        || (task->Eflags_0c & ENE_STATE_TOUCHED)) {
        child = (*ene_util_create_child)(task, ene_common_smoke_init, ENE_CATEGORY_EFFECT);
        if (child != NULL) {
            (*ene_util_scale_by)(child, (float)(*ene_util_rand)(10) / 10.0 + 0.5);
        }

        (*tsk_kill_self_and_children)();
    }
}

void sikaodori_ocs_init(Task *task, ObjSolid *obj)
{
    (*ene_util_spawn_smoke)(task);
    task->Etype2 = 304;
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_TEX_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK
                    | ENE_FLAG_UNK_80 | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                    | ENE_FLAG_BREAK_BIG_BY_PLACE | ENE_FLAG_FLAMMABLE | ENE_FLAG_CUTTABLE
                    | ENE_FLAG_FREEZABLE | ENE_FLAG_HITTABLE | ENE_FLAG_GRAVITY
                    | ENE_FLAG_STAGE_PUSH;
    task->Ecol_mask = ENE_COL_GROUND | ENE_COL_WALL_FRONT | ENE_COL_WALL_LEFT | ENE_COL_WALL_RIGHT;
    task->Ecut_top_model = 3;
    task->Ecut_bottom_model = 4;
    task->Ehealth = 2;
    task->Ehit_exec = sikaodori_on_hit;

    (*ene_util_set_pl)(task);
    (*ene_move_ground_set)(task);
    (*ene_util_shadow_create)(task, 10, 0);
    (*ene_util_set_anim)(task, 0, 1.0f / 3, 1);
    (*ene_util_set_tex)(task, (unsigned int)g_sikaodori_tex_1, 3, 2);
    (*ene_ctrl_set)(task, task->Eyaw_ocs);
    (*ene_util_set_col_size)(task, 16, 8, 8, 0);

    PRINTF(("鹿踊りＯＣＳをセットします。\n"));
    (*tsk_chg)(sikaodori_ocs_wait);
}

void sikaodori_ocs_wait(Task *task, ObjSolid *obj)
{
    if ((*ene_move_is_pl_within)(task, 120.0f) && (task->Eflags_0c & ENE_STATE_CAN_TALK)) {
        task->Eyaw_yaw = obj->ry;
        (*tsk_chg)(sikaodori_ocs_turn);
    }

    (*enemy_control)(task);
}

void sikaodori_ocs_turn(Task *task, ObjSolid *obj)
{
    task->Evx = task->Evz = 0.0f;

    if ((*ene_util_turn_to_pl)(task, 8) == 0) {
        (*ene_util_set_anim)(task, 1, 0.25f, 1);
        task->Etimer = 39;
        (*tsk_chg)(sikaodori_ocs_shoot);
    }
}

void sikaodori_ocs_shoot(Task *task, ObjSolid *obj)
{
    Task *ball;

    (*ene_util_turn_to_pl)(task, 4);

    if (task->Etimer % 40 == 32) {
        ball = (*ene_move_bullet_create)(task, sikaodori_bullet_init, ENE_CATEGORY_BULLET, 0.0f,
                                         3.0f, 8.0f, 0);
        if (ball != NULL) {
            ball->Esikaodori_bullet_kind |= 0x10;
            ball->file.file_id = FILE_ENEMIES_4_TLB;
            ball->file.data = (*wave_uty_get_addr)(FILE_ENEMIES_4_TLB);
        }
    }

    if (task->Etimer % 40 == 16) {
        ball = (*ene_move_bullet_create)(task, sikaodori_bullet_init, ENE_CATEGORY_BULLET, 0.0f,
                                         3.0f, 8.0f, 0);
        if (ball != NULL) {
            ball->Esikaodori_bullet_kind |= 0x4;
            ball->file.file_id = FILE_ENEMIES_4_TLB;
            ball->file.data = (*wave_uty_get_addr)(FILE_ENEMIES_4_TLB);
        }
    }

    if (task->Etimer % 40 == 0) {
        ball = (*ene_move_bullet_create)(task, sikaodori_bullet_init, ENE_CATEGORY_BULLET, 0.0f,
                                         3.0f, 8.0f, 0);
        if (ball != NULL) {
            ball->Esikaodori_bullet_kind |= 0x1;
            ball->file.file_id = FILE_ENEMIES_4_TLB;
            ball->file.data = (*wave_uty_get_addr)(FILE_ENEMIES_4_TLB);
        }
    }

    if (task->Etimer--) {
        return;
    }

    (*ene_util_set_anim)(task, 0, 0.25f, 1);
    task->Etimer = 60;
    (*tsk_chg)(sikaodori_ocs_shoot_rest);
}

void sikaodori_ocs_shoot_rest(Task *task, ObjSolid *obj)
{
    (*ene_util_turn_to_pl)(task, 8);

    if (task->Etimer--) {
        return;
    }

    if ((*ene_move_is_pl_within)(task, 120.0f)) {
        (*ene_util_set_pl)(task);
        (*tsk_chg)(sikaodori_ocs_turn);
    } else {
        (*tsk_chg)(sikaodori_ocs_turn_back);
    }
}

void sikaodori_ocs_turn_back(Task *task, ObjSolid *obj)
{
    if ((*ene_move_turn_to_angle)(task, task->Eyaw_yaw, 8)) {
        (*ene_util_set_pl)(task);
        (*tsk_chg)(sikaodori_ocs_wait);
    }
}

int otukitai_normal_check_fall(Task *task)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    if (task->Ehome_y - model->ty > 100.0f) {
        (*ene_util_smoke_in_front)(task, 2.0f);
        task->Eflags_0c |= ENE_STATE_DEAD;
        return 1;
    }

    return 0;
}

void otukitai_normal_init(Task *task, ObjSolid *obj)
{
    (*ene_util_spawn_smoke)(task);
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                    | ENE_FLAG_BREAK_BY_PLACE | ENE_FLAG_FLAMMABLE | ENE_FLAG_CUTTABLE
                    | ENE_FLAG_FREEZABLE | ENE_FLAG_HITTABLE | ENE_FLAG_GRAVITY
                    | ENE_FLAG_STAGE_PUSH;
    task->Ecut_top_model = 3;
    task->Ecut_bottom_model = 4;
    task->Ebuf06U = task->Ebuf00U;
    task->Ecol_mask = ENE_COL_GROUND | ENE_COL_WALL_FRONT;
    task->Eatk_power = 1;

    (*ene_util_set_pl)(task);
    (*ene_util_set_anim)(task, 0, 1.0f / 3, 1);
    (*ene_util_set_atk_sphere)(task, 40, 40, 0);
    (*ene_move_ground_set)(task);
    (*ene_util_shadow_create)(task, 10, 0);
    (*ene_util_set_tex)(task, (unsigned int)g_otukitai_tex_1, 3, 2);
    (*ene_util_set_tex)(task, (unsigned int)g_otukitai_tex_1, 4, 2);

    task->Ehome_y = obj->ty;
    (*ene_move_range_init)(task, otukitai_normal_ranges, 0);
    PRINTF(("ノーマルお付き隊をセットします。\n"));
    (*ene_move_range_check)(task, 0, 1);
}

void otukitai_normal_idle_start(Task *task, ObjSolid *obj)
{
    (*ene_util_set_anim)(task, 0, 1.0f / 3, 1);
    (*tsk_chg)(otukitai_normal_wait_land);
}

void otukitai_normal_wait_land(Task *task, ObjSolid *obj)
{
    if (!otukitai_normal_check_fall(task) && !(task->Eflags_0c & ENE_STATE_IN_AIR)) {
        (*tsk_chg)(otukitai_normal_spin_start);
    }
}

void otukitai_normal_spin_start(Task *task, ObjSolid *obj)
{
    task->Etimer = 60;
    (*tsk_chg)(otukitai_normal_spin);
}

void otukitai_normal_spin(Task *task, ObjSolid *obj)
{
    if (otukitai_normal_check_fall(task)) {
        return;
    }

    task->Evx = task->Evz = 0.0f;
    obj->ry = (obj->ry + 0x20) & 0x3FF;

    if (task->Etimer--) {
        return;
    }

    task->Etimer = 32;
    (*tsk_chg)(otukitai_normal_spin_slow);
}

void otukitai_normal_spin_slow(Task *task, ObjSolid *obj)
{
    if (otukitai_normal_check_fall(task)) {
        return;
    }

    obj->ry = (task->Etimer + obj->ry) & 0x3FF;

    if (task->Etimer--) {
        return;
    }

    task->Etimer = 30;
    (*tsk_chg)(otukitai_normal_spin_rest);
}

void otukitai_normal_spin_rest(Task *task, ObjSolid *obj)
{
    if (otukitai_normal_check_fall(task)) {
        return;
    }
    if (task->Etimer--) {
        return;
    }

    (*ene_util_set_pl)(task);
    (*ene_move_range_check)(task, 0, 1);
}

void otukitai_normal_chase_start(Task *task, ObjSolid *obj)
{
    task->Evx = task->Evz = 0.0f;
    (*ene_util_set_anim)(task, 0, 1.0f / 3, 1);
    (*tsk_chg)(otukitai_normal_chase_turn);
}

void otukitai_normal_chase_turn(Task *task, ObjSolid *obj)
{
    if (!(*ene_util_turn_to_pl)(task, 8)) {
        (*tsk_chg)(otukitai_normal_chase);
    }
}

void otukitai_normal_chase(Task *task, ObjSolid *obj)
{
    if (otukitai_normal_check_fall(task)) {
        return;
    }

    (*ene_move_swarm_to_pl_xz)(task, 1.0f);
    obj->ry = (*ene_move_atan2)(task->Evx, task->Evz);
    (*ene_util_set_pl)(task);
    (*ene_move_range_check)(task, 0, 0);
}

void otukitai_normal_far_start(Task *task, ObjSolid *obj)
{
    (*ene_util_set_anim)(task, 0, 1.0f / 3, 1);
    (*ene_util_ellipse_init)(task, task->Ebuf06B[0], task->Ebuf06B[1], task->Ebuf06B[2],
                             task->Ebuf06B[3] * 4, obj->ry);
    (*tsk_chg)(otukitai_normal_far_move);
}

void otukitai_normal_far_move(Task *task, ObjSolid *obj)
{
    if (otukitai_normal_check_fall(task)) {
        return;
    }

    (*ene_util_ellipse_move)(task);
    obj->ry = (*ene_move_atan2)(task->Evx, task->Evz);
    (*ene_util_set_pl)(task);
    (*ene_move_range_check)(task, 0, 0);
}

void otukitai_normal_turn_home(Task *task, ObjSolid *obj)
{
    if (otukitai_normal_check_fall(task)) {
        return;
    }

    task->Evz = 0.0f;
    task->Evx = 0.0f;

    if ((*ene_util_turn_to_point)(task, task->Ehome_x, 0.0f, task->Ehome_z, 8) == 0) {
        (*ene_util_set_anim)(task, task->Ehome_anim, 0.25f, 1);
        (*tsk_chg)(otukitai_normal_go_home);
    }
}

void otukitai_normal_go_home(Task *task, ObjSolid *obj)
{
    Task *puff;

    if (otukitai_normal_check_fall(task)) {
        return;
    }
    if ((*ene_move_to_point_xz)(task, task->Ehome_x, task->Ehome_z, 2.0f)) {
        return;
    }

    if ((task->Ecol_hits & ENE_COL_WALL_FRONT) || (task->Ecol_hits & ENE_COL_WALL_LEFT)
        || (task->Ecol_hits & ENE_COL_WALL_RIGHT)) {
        task->Eflags_0c |= ENE_STATE_DEAD;
        PRINTF(("帰宅中に壁当たりがありました。殺します。\n"));

        puff = (*ene_util_create_child)(task, ene_common_smoke_init, ENE_CATEGORY_EFFECT);
        if (puff != NULL) {
            (*ene_util_scale_by)(puff, (float)(*ene_util_rand)(5) / 10.0 + 2.0);
        }
    } else {
        (*ene_move_range_check)(task, 0, 1);
    }
}

void otukitai_normal_ocs_init(Task *task, ObjSolid *obj)
{
    (*ene_util_spawn_smoke)(task);
    task->Etype2 = 251;

    if (task->Eocs_squad_pass_through) {
        task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_MOVE
                        | ENE_FLAG_BREAK_BY_PLACE | ENE_FLAG_FLAMMABLE | ENE_FLAG_CUTTABLE
                        | ENE_FLAG_FREEZABLE | ENE_FLAG_HITTABLE;
    } else {
        task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                        | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                        | ENE_FLAG_BREAK_BY_PLACE | ENE_FLAG_FLAMMABLE | ENE_FLAG_CUTTABLE
                        | ENE_FLAG_FREEZABLE | ENE_FLAG_HITTABLE | ENE_FLAG_GRAVITY
                        | ENE_FLAG_STAGE_PUSH;
        (*ene_move_ground_set)(task);
    }

    task->Eatk_power = 1;
    task->Ecol_mask = ENE_COL_GROUND | ENE_COL_WALL_FRONT;
    task->Ecut_top_model = 3;
    task->Ecut_bottom_model = 4;
    task->hit_kind = HIT_KIND_BODY;

    (*ene_util_shadow_create)(task, 10, 0);
    (*ene_util_set_atk_sphere)(task, 40, 40, 0);
    (*ene_ctrl_set)(task, task->Eocs_squad_ocs);
    (*ene_util_set_anim)(task, 0, 1.0f / 3, 1);
    (*ene_util_set_tex)(task, (unsigned int)g_otukitai_tex_1, 3, 2);
    (*ene_util_set_tex)(task, (unsigned int)g_otukitai_tex_1, 4, 2);

    PRINTF(("ノーマルお付き隊ＯＣＳをセットします。\n"));
    (*tsk_chg)(otukitai_normal_ocs_play);
}

void otukitai_normal_ocs_play(Task *task, ObjSolid *obj)
{
    if ((*enemy_control)(task)) {
        task->Eflags_0c |= ENE_STATE_DEAD;
    }
}

void otukitai_present_init(Task *task, ObjSolid *obj)
{
    (*ene_util_spawn_smoke)(task);
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                    | ENE_FLAG_BREAK_BY_PLACE | ENE_FLAG_FLAMMABLE | ENE_FLAG_CUTTABLE
                    | ENE_FLAG_FREEZABLE | ENE_FLAG_HITTABLE | ENE_FLAG_GRAVITY
                    | ENE_FLAG_STAGE_PUSH;
    task->Ecut_top_model = 4;
    task->Ecut_bottom_model = 5;
    task->Ebuf06U = task->Ebuf00U;
    task->Eatk_power = 1;

    (*ene_util_set_pl)(task);
    (*ene_util_set_anim)(task, 0, 0.5f, 1);

#ifdef JAPAN_0
    task->Ecol_mask = ENE_COL_GROUND | ENE_COL_WALL_FRONT;
#else
    task->Ecol_mask = ENE_COL_GROUND | ENE_COL_WALL_FRONT | ENE_COL_WALL_LEFT | ENE_COL_WALL_RIGHT;
#endif

#ifdef JAPAN_0
    (*ene_util_set_hit_cylinder)(task);
#else
    (*ene_util_set_hit_cylinder)(task, 80, 160, 0);
    (*ene_util_set_col_size)(task, 10, 5, 5, 0);
    (*ene_util_set_atk_sphere)(task, 500, 0, 0);
    (*ene_move_ground_set)(task);
#endif

    (*ene_util_shadow_create)(task, 10, 0);
    (*ene_util_set_tex)(task, (unsigned int)g_otukitai_present_tex_1, 3, 2);
    (*ene_util_set_tex)(task, (unsigned int)g_otukitai_present_tex_1, 4, 2);
    (*ene_move_range_init)(task, otukitai_present_ranges, 0);
    PRINTF(("プレゼントお付き隊をセットします。\n"));
    (*ene_move_range_check)(task, 0, 1);
}

void otukitai_present_turn(Task *task, ObjSolid *obj)
{
    task->Evx = task->Evz = 0.0f;

    if ((*ene_util_turn_to_pl)(task, 16) == 0) {
        (*ene_util_set_anim)(task, 1, 1.0f / 3, 0);
        task->Etimer = 18;
        (*tsk_chg)(otukitai_present_shoot);
    }
}

void otukitai_present_shoot(Task *task, ObjSolid *obj)
{
    Task *bomb;

    if (task->Etimer--) {
        return;
    }

    (*sd_location_play_solid_yaw_range)(0x259, g_cam_main_cam, obj, 400.0f);
    bomb = (*ene_move_bullet_create)(task, otukitai_present_bullet_init, ENE_CATEGORY_BULLET, 0.0f,
                                     12.0f, 10.0f, 0);
    if (bomb != NULL) {
        bomb->file.file_id = FILE_ENEMIES_4_TLB;
        bomb->file.data = (*wave_uty_get_addr)(FILE_ENEMIES_4_TLB);
    }

    (*tsk_chg)(otukitai_present_shoot_end);
}

void otukitai_present_shoot_end(Task *task, ObjSolid *obj)
{
    if (obj->ani_fg & ANI_FG_END) {
        task->Etimer = 30;
        (*tsk_chg)(otukitai_present_rest);
    }
}

void otukitai_present_rest(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    (*ene_util_set_pl)(task);
    (*ene_move_range_check)(task, 0, 1);
}

void otukitai_present_far_start(Task *task, ObjSolid *obj)
{
    (*ene_util_set_anim)(task, 0, 0.5f, 1);
    (*ene_util_ellipse_init)(task, task->Ebuf06B[0], task->Ebuf06B[1], task->Ebuf06B[2],
                             task->Ebuf06B[3] * 4, obj->ry);
    (*tsk_chg)(otukitai_present_circle);
}

void otukitai_present_circle(Task *task, ObjSolid *obj)
{
    (*ene_util_ellipse_move_at_speed)(task, 1.0f);
    obj->ry = (*ene_move_atan2)(task->Evx, task->Evz);
    (*ene_util_set_pl)(task);
    (*ene_move_range_check)(task, 1, 0);
}

void otukitai_present_bullet_init(Task *task, ObjSolid *obj)
{
    Task *shadow;
    ObjSolid *node;

    (*ene_util_set_pl)(task);
    task->Etype2 = 126;
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80 | ENE_FLAG_MOVE
                    | ENE_FLAG_FALL_OUT | ENE_FLAG_NO_DMG;
    (*ene_util_set_model_scaled)(task, 7);
    obj->sx = obj->sy = obj->sz = 0.1f;
    (*ene_move_to_point)(task, task->Eplayer->tx, task->Eplayer->ty + 10.0f, task->Eplayer->tz,
                         1.5f);
    task->Evx = (*trig_sin)(obj->ry) * 1.5;
    task->Evz = (*trig_cos)(obj->ry) * 1.5;
    (*ene_util_face_cam)(task);
    task->Etimer = 60;
    (*ene_util_set_atk_sphere)(task, 20, 0, 0);
    task->hit_kind = HIT_KIND_SHOT;
    (*ene_util_shadow_create)(task, 3, 0);

    shadow = (*ene_util_create_child)(task, ene_common_smoke_init, ENE_CATEGORY_EFFECT);
    if (shadow != NULL) {
        node = (ObjSolid *)shadow->obj_head;
        node->sx = node->sy = node->sz = 0.1f;
        node->ty -= 5.0f;
    }

    (*tsk_chg)(otukitai_present_bullet_fly);
}

void otukitai_present_bullet_fly(Task *task, ObjSolid *obj)
{
    Task *child;

    if (task->Etimer-- == 0 || (*vram_is_inside)(obj->tx, obj->ty, obj->tz)
        || (task->Eflags_0c & ENE_STATE_TOUCHED)) {
        child = (*ene_util_create_child)(task, ene_common_smoke_init, ENE_CATEGORY_EFFECT);
        if (child != NULL) {
            (*ene_util_scale_by)(child, (float)(*ene_util_rand)(10) / 10.0 + 0.5);
        }

        (*tsk_kill_self_and_children)();
    }
}

void otukitai_present_ocs_init(Task *task, ObjSolid *obj)
{
    (*ene_util_spawn_smoke)(task);
    task->Etype2 = 253;
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                    | ENE_FLAG_BREAK_BY_PLACE | ENE_FLAG_FLAMMABLE | ENE_FLAG_CUTTABLE
                    | ENE_FLAG_FREEZABLE | ENE_FLAG_HITTABLE | ENE_FLAG_GRAVITY
                    | ENE_FLAG_STAGE_PUSH;
    task->Ecol_mask = ENE_COL_GROUND | ENE_COL_WALL_FRONT;
    task->Ecut_top_model = 4;
    task->Ecut_bottom_model = 5;
    task->Eatk_power = 1;

#ifdef JAPAN_0
    (*ene_util_set_hit_cylinder)(task);
#else
    (*ene_util_set_hit_cylinder)(task, 80, 160, 0);
    (*ene_util_set_col_size)(task, 10, 5, 5, 0);
    (*ene_util_set_atk_sphere)(task, 500, 0, 0);
    (*ene_util_set_pl)(task);
#endif

    (*ene_move_ground_set)(task);
    (*ene_util_shadow_create)(task, 10, 0);
    (*ene_ctrl_set)(task, task->Eyaw_ocs);
    (*ene_util_set_anim)(task, 1, 1.0f / 3, 0);
    (*ene_util_set_tex)(task, (unsigned int)g_otukitai_present_tex_1, 3, 2);
    (*ene_util_set_tex)(task, (unsigned int)g_otukitai_present_tex_1, 4, 2);

    PRINTF(("プレゼントお付き隊ＯＣＳをセットします。\n"));
    (*tsk_chg)(otukitai_present_ocs_wait);
}

void otukitai_present_ocs_wait(Task *task, ObjSolid *obj)
{
    if ((*ene_move_is_pl_within)(task, 160.0f) && (task->Eflags_0c & ENE_STATE_CAN_TALK)) {
        task->Eyaw_yaw = obj->ry;
        (*tsk_chg)(otukitai_present_ocs_turn);
    }

    (*enemy_control)(task);
}

void otukitai_present_ocs_turn(Task *task, ObjSolid *obj)
{
    task->Evx = task->Evz = 0.0f;

    if ((*ene_util_turn_to_pl)(task, 16) == 0) {
        (*ene_util_set_anim)(task, 1, 1.0f / 3, 0);
        task->Etimer = 18;
        (*tsk_chg)(otukitai_present_ocs_shoot);
    }
}

void otukitai_present_ocs_shoot(Task *task, ObjSolid *obj)
{
    Task *bomb;

    if (task->Etimer--) {
        return;
    }

    (*sd_location_play_solid_yaw_range)(0x259, g_cam_main_cam, obj, 400.0f);
    bomb = (*ene_move_bullet_create)(task, otukitai_present_bullet_init, ENE_CATEGORY_BULLET, 0.0f,
                                     12.0f, 10.0f, 0);
    if (bomb != NULL) {
        bomb->file.file_id = FILE_ENEMIES_4_TLB;
        bomb->file.data = (*wave_uty_get_addr)(FILE_ENEMIES_4_TLB);
    }

    (*tsk_chg)(otukitai_present_ocs_shoot_end);
}

void otukitai_present_ocs_shoot_end(Task *task, ObjSolid *obj)
{
    if (obj->ani_fg & ANI_FG_END) {
        task->Etimer = 30;
        (*tsk_chg)(otukitai_present_ocs_rest);
    }
}

void otukitai_present_ocs_rest(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    (*ene_util_set_anim)(task, 0, 0.5f, 1);

    if ((*ene_move_is_pl_within)(task, 160.0f)) {
        (*ene_util_set_pl)(task);
        (*tsk_chg)(otukitai_present_ocs_turn);
    } else {
        (*tsk_chg)(otukitai_present_ocs_turn_back);
    }
}

void otukitai_present_ocs_turn_back(Task *task, ObjSolid *obj)
{
    if ((*ene_move_turn_to_angle)(task, task->Eyaw_yaw, 16)) {
        (*ene_util_set_pl)(task);
        (*tsk_chg)(otukitai_present_ocs_wait);
    }
}

void otukitai_jump_init(Task *task, ObjSolid *obj)
{
    (*ene_util_spawn_smoke)(task);
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                    | ENE_FLAG_BREAK_BY_PLACE | ENE_FLAG_FLAMMABLE | ENE_FLAG_CUTTABLE
                    | ENE_FLAG_FREEZABLE | ENE_FLAG_HITTABLE | ENE_FLAG_GRAVITY
                    | ENE_FLAG_STAGE_PUSH;
    task->Ecut_top_model = 4;
    task->Ecut_bottom_model = 5;
    task->Ebuf06U = task->Ebuf00U;
    task->Ecol_mask = ENE_COL_GROUND | ENE_COL_WALL_FRONT | ENE_COL_WALL_LEFT | ENE_COL_WALL_RIGHT;
    task->Eatk_power = 1;

    (*ene_util_set_pl)(task);
    (*ene_util_set_anim)(task, 0, 0.25f, 1);
    (*ene_move_ground_set)(task);
    (*ene_util_shadow_create)(task, 10, 0);
    (*ene_util_set_tex)(task, (unsigned int)g_otukitai_jump_tex_1, 3, 2);
    (*ene_util_set_tex)(task, (unsigned int)g_otukitai_jump_tex_1, 4, 2);
    (*ene_move_range_init)(task, otukitai_jump_ranges, 0);
    PRINTF(("ジャンプお付き隊をセットします。\n"));
    (*ene_move_range_check)(task, 0, 1);
}

void otukitai_jump_start(Task *task, ObjSolid *obj)
{
    (*ene_util_set_anim)(task, 1, 0.5f, 0);
    (*ene_move_chase_pl_xz)(task, 1.0f);
    task->Etimer = 5;
    (*tsk_chg)(otukitai_jump_hop_1);
}

void otukitai_jump_hop_1(Task *task, ObjSolid *obj)
{
    if (!(task->Eflags_0c & ENE_STATE_IN_AIR)) {
        (*ene_move_bounce)(task, 4.0f);

        if (g_ene_mgr.plate_hit_sd_alt++ & 1) {
            (*sd_location_play_solid_yaw_range)(0x257, g_cam_main_cam, obj, 400.0f);
        } else {
            (*sd_location_play_solid_yaw_range)(0x258, g_cam_main_cam, obj, 400.0f);
        }

        (*tsk_chg)(otukitai_jump_hop_2);
    }
}

void otukitai_jump_hop_2(Task *task, ObjSolid *obj)
{
    if (!(task->Eflags_0c & ENE_STATE_IN_AIR)) {
        (*ene_move_bounce)(task, 2.0f);
        (*tsk_chg)(otukitai_jump_hop_3);
    }
}

void otukitai_jump_hop_3(Task *task, ObjSolid *obj)
{
    if (!(task->Eflags_0c & ENE_STATE_IN_AIR)) {
        (*ene_move_bounce)(task, 4.0f / 3);
        task->Etimer = 20;
        (*tsk_chg)(otukitai_jump_land);
    }
}

void otukitai_jump_land(Task *task, ObjSolid *obj)
{
    task->Evx *= 0.9;
    task->Evz *= 0.9;

    if (task->Etimer--) {
        return;
    }

    task->Eflags_04 |= ENE_FLAG_ANIMATE;
    (*ene_util_set_anim)(task, 0, 0.5f, 1);
    (*tsk_chg)(otukitai_jump_turn);
}

void otukitai_jump_turn(Task *task, ObjSolid *obj)
{
    if (!(*ene_util_turn_to_pl)(task, 8)) {
        (*ene_util_set_pl)(task);
        (*ene_move_range_check)(task, 0, 1);
    }
}

void otukitai_jump_chase_start(Task *task, ObjSolid *obj)
{
    task->Evx = task->Evz = 0.0f;
    (*ene_util_set_anim)(task, 0, 0.5f, 1);
    (*tsk_chg)(otukitai_jump_chase_turn);
}

void otukitai_jump_chase_turn(Task *task, ObjSolid *obj)
{
    if (!(*ene_util_turn_to_pl)(task, 8)) {
        (*tsk_chg)(otukitai_jump_chase);
    }
}

void otukitai_jump_chase(Task *task, ObjSolid *obj)
{
    (*ene_move_chase_pl_xz)(task, 1.0f);
    obj->ry = (*ene_move_atan2)(task->Evx, task->Evz);
    (*ene_util_set_pl)(task);
    (*ene_move_range_check)(task, 0, 0);
}

void otukitai_jump_far_start(Task *task, ObjSolid *obj)
{
    (*ene_util_set_anim)(task, 0, 0.5f, 1);
    (*ene_util_ellipse_init)(task, task->Ebuf06B[0], task->Ebuf06B[1], task->Ebuf06B[2],
                             task->Ebuf06B[3] * 4, obj->ry);
    (*tsk_chg)(otukitai_jump_far_move);
}

void otukitai_jump_far_move(Task *task, ObjSolid *obj)
{
    (*ene_util_ellipse_move)(task);
    obj->ry = (*ene_move_atan2)(task->Evx, task->Evz);
    (*ene_util_set_pl)(task);
    (*ene_move_range_check)(task, 0, 0);
}

void otukitai_rote_init(Task *task, ObjSolid *obj)
{
    (*ene_util_spawn_smoke)(task);
    task->Etype2 = 251;
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                    | ENE_FLAG_BREAK_BY_PLACE | ENE_FLAG_FLAMMABLE | ENE_FLAG_CUTTABLE
                    | ENE_FLAG_FREEZABLE | ENE_FLAG_HITTABLE | ENE_FLAG_GRAVITY
                    | ENE_FLAG_STAGE_PUSH;
    task->Eatk_power = 1;
    task->Eotukitai_rote_turn = (unsigned short)task->Eotukitai_rote_turn - 100;
    task->Ecol_mask = ENE_COL_GROUND | ENE_COL_WALL_FRONT;
    task->Ecut_top_model = 3;
    task->Ecut_bottom_model = 4;

    (*ene_move_ground_set)(task);
    (*ene_util_shadow_create)(task, 10, 0);
    (*ene_ctrl_set)(task, task->Eotukitai_rote_ocs);
    (*ene_util_set_anim)(task, 0, 1.0f / 3, 1);
    (*ene_util_set_tex)(task, (unsigned int)g_otukitai_tex_1, 3, 2);
    (*ene_util_set_tex)(task, (unsigned int)g_otukitai_tex_1, 4, 2);

    PRINTF(("ノーマルお付き隊ROTEをセットします。\n"));
    (*tsk_chg)(otukitai_rote_walk_start);
}

void otukitai_rote_walk_start(Task *task, ObjSolid *obj)
{
    (*ene_util_stop)(task);
    (*ene_util_set_anim)(task, 0, 0.5f, 1);
    (*ene_move_at_angle)(task, obj->ry, (float)(short)task->Eotukitai_rote_ocs / 10.0);
    task->Eotukitai_rote_turned = 0;
    PRINTF(("rot 0 %x \n", obj->ry));
    task->Eotukitai_rote_walk_left = task->Eotukitai_rote_walk_frames;
    (*tsk_chg)(otukitai_rote_walk);
}

void otukitai_rote_walk(Task *task, ObjSolid *obj)
{
    float dx = (task->Ecol_depth + 10) * (*trig_sin)(obj->ry);
    float dz = (task->Ecol_depth + 10) * (*trig_cos)(obj->ry);

    if (!(*vram_is_inside)(obj->tx + dx, obj->ty - 1.0f, obj->tz + dz)) {
        (*tsk_chg)(otukitai_rote_turn);
    }
    if ((*vram_is_inside)(obj->tx + dx, obj->ty + 1.0f, obj->tz + dz)) {
        (*tsk_chg)(otukitai_rote_turn);
    }
    if (task->Eotukitai_rote_walk_left-- == 0) {
        (*tsk_chg)(otukitai_rote_turn);
    }
}

void otukitai_rote_turn(Task *task, ObjSolid *obj)
{
    (*ene_util_stop)(task);
    obj->ry += task->Eotukitai_rote_turn;
    task->Eotukitai_rote_turned += task->Eotukitai_rote_turn;

    if (ABS(task->Eotukitai_rote_turned) == 0x100) {
        (*tsk_chg)(otukitai_rote_walk_start);
    }
}

void syansyan_init(Task *task, ObjSolid *obj)
{
    (*ene_util_spawn_smoke)(task);
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                    | ENE_FLAG_BREAK_AIR | ENE_FLAG_FLAMMABLE | ENE_FLAG_FREEZABLE
                    | ENE_FLAG_HITTABLE | ENE_FLAG_STAGE_PUSH | ENE_FLAG_RIDE_COLLIDE;
    task->Ecol_mask = ENE_COL_GROUND | ENE_COL_EDGES | ENE_COL_WALL_FRONT;
    task->Eflags_08 = ENE_ATTR_FAR_SMOKE;
    task->Ehome_start_y = obj->ty;

    (*ene_util_set_pl)(task);
    (*ene_util_shadow_create)(task, 10, 0);
    (*ene_util_set_hit_cylinder)(task, 100, 100, -40);
    (*ene_util_set_atk_sphere)(task, 10, 10, 0);
    (*ene_util_set_anim)(task, 0, 1.0f, 1);
    (*ene_move_range_init)(task, syansyan_ranges, 0);
    PRINTF((" syansyan \n"));
    (*ene_move_range_check)(task, 1, 1);
}

void syansyan_hover(Task *task, ObjSolid *obj)
{
    obj->rz = (short)(task->Evy * 64.0f) & 0x3FF;
    (*ene_move_hover)(task, 1.0f, 30.0f);

    if (task->Etimer--) {
        return;
    }

    (*ene_move_range_check)(task, 1, 1);
}

void syansyan_rise(Task *task, ObjSolid *obj)
{
    obj->rz = (short)(task->Evy * 64.0f) & 0x3FF;
    task->Evy = 1.0f;

    if (task->Etimer--) {
        return;
    }

    task->Etimer = 15;
    task->Evy = 0.0f;
    (*tsk_chg)(syansyan_hover);
}

void syansyan_chase(Task *task, ObjSolid *obj)
{
    obj->rz = (short)(task->Evy * 64.0f) & 0x3FF;
    (*ene_move_chase_pl)(task, 0.5f);

    if (task->Etimer--) {
        return;
    }

    task->Etimer = 15;
    (*tsk_chg)(syansyan_rise);
}

void syansyan_turn(Task *task, ObjSolid *obj)
{
    (*ene_util_stop)(task);
    obj->rz = (short)(task->Evy * 64.0f) & 0x3FF;
    (*ene_move_hover)(task, 1.0f, 30.0f);

    if ((*ene_util_turn_to_pl)(task, 8) == 0) {
        task->Etimer = 120;
        (*tsk_chg)(syansyan_chase);
    }
}

void syansyan_rest(Task *task, ObjSolid *obj)
{
    task->Evx = task->Evz = 0.0f;
    obj->rz = (short)(task->Evy * 64.0f) & 0x3FF;
    (*ene_move_hover)(task, 1.0f, 30.0f);
    (*ene_util_turn_to_pl)(task, 8);

    if (task->Etimer--) {
        return;
    }

    (*ene_move_range_check)(task, 1, 1);
}

void syansyan_dive(Task *task, ObjSolid *obj)
{
    (*ene_move_chase_point)(task, task->Eplayer->tx, task->Eplayer->ty + 15.0f, task->Eplayer->tz,
                            0.5f);
    obj->rz = (short)(task->Evy * 64.0f) & 0x3FF;
    (*ene_move_hover)(task, 1.0f, 30.0f);
    obj->ry = (*ene_move_atan2)(task->Evx, task->Evz);
    (*ene_util_set_pl)(task);

    if (task->Etimer--) {
        return;
    }

    task->Etimer = 50;
    (*tsk_chg)(syansyan_rest);
}

void syansyan_dive_turn(Task *task, ObjSolid *obj)
{
    obj->rz = (short)(task->Evy * 64.0f) & 0x3FF;
    (*ene_move_hover)(task, 1.0f, 30.0f);

    if ((*ene_util_turn_to_pl)(task, 8) == 0) {
        (*ene_util_set_pl)(task);
        task->Etimer = 120;
        (*tsk_chg)(syansyan_dive);
    }
}

void syansyan_dive_start(Task *task, ObjSolid *obj)
{
    obj->rz = (short)(task->Evy * 64.0f) & 0x3FF;
    (*ene_util_stop)(task);
    (*ene_util_set_anim)(task, 0, 1.0f, 1);
    (*ene_util_set_pl)(task);
    (*tsk_chg)(syansyan_dive_turn);
}

void syansyan_far_move(Task *task, ObjSolid *obj)
{
    (*ene_util_ellipse_move)(task);
    (*ene_move_hover)(task, 1.0f, 30.0f);
    obj->ry = (*ene_move_atan2)(task->Evx, task->Evz);
    obj->rz = (short)(task->Evy * 64.0f) & 0x3FF;
    (*ene_util_set_pl)(task);
    (*ene_move_range_check)(task, 1, 0);
}

void syansyan_far_start(Task *task, ObjSolid *obj)
{
    obj->rz = (short)(task->Evy * 64.0f) & 0x3FF;
    (*ene_util_set_anim)(task, 0, 1.0f / 3, 1);
    (*ene_util_ellipse_init)(task, task->Ebuf06B[0], task->Ebuf06B[1], task->Ebuf06B[2],
                             task->Ebuf06B[3] * 4, obj->ry);
    (*tsk_chg)(syansyan_far_move);
}

void syansyan_go_home(Task *task, ObjSolid *obj)
{
    if (!(*ene_move_to_point)(task, task->Ehome_x, task->Ehome_start_y, task->Ehome_z, 1.0f)) {
        (*ene_move_range_check)(task, 1, 1);
    }
}

void syansyan_turn_home(Task *task, ObjSolid *obj)
{
    task->Evz = 0.0f;
    task->Evx = 0.0f;

    if ((*ene_util_turn_to_point)(task, task->Ehome_x, 0.0f, task->Ehome_z, 8) == 0) {
        (*ene_util_set_anim)(task, 0, 0.5f, 1);
        (*tsk_chg)(syansyan_go_home);
    }
}

void kubideko_init(Task *task, ObjSolid *obj)
{
    (*ene_util_spawn_smoke)(task);
    (*ene_util_set_anim)(task, 0, 1.0f, 0);
    task->Etimer = ((unsigned int)task & 0x3FF) * 300 / 1024 + 2;
    (*ocs_player_tex_anim_set)(task, 0, 1.0f, 0);

    switch (task->Ekubideko_mode) {
        case 0:
            task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_TEX_ANIMATE | ENE_FLAG_VISIBLE
                            | ENE_FLAG_ATK | ENE_FLAG_UNK_80 | ENE_FLAG_FALL_OUT
                            | ENE_FLAG_BREAK_GROUND | ENE_FLAG_FLAMMABLE | ENE_FLAG_FREEZABLE
                            | ENE_FLAG_HITTABLE;
            (*tsk_chg)(kubideko_wait_shoot);
            break;

        case 1:
            task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_TEX_ANIMATE | ENE_FLAG_VISIBLE
                            | ENE_FLAG_ATK | ENE_FLAG_UNK_80 | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                            | ENE_FLAG_BREAK_GROUND | ENE_FLAG_FLAMMABLE | ENE_FLAG_FREEZABLE
                            | ENE_FLAG_HITTABLE;
            (*tsk_chg)(kubideko_hidden_wait);
            break;
    }
}

void kubideko_wait_shoot(Task *task, ObjSolid *obj)
{
    if ((*ene_util_turn_to_pl)(task, 8)) {
        return;
    }
    if ((*ene_move_is_off_screen)(task)) {
        return;
    }
    if (task->Etimer--) {
        return;
    }

    (*ene_util_set_anim)(task, 1, 1.0f, 0);
    (*ocs_player_tex_anim_set)(task, 0, 1.0f, 0);
    (*ene_util_bullet_at_pl)(task, 12, 4, 0, 30, ene_common_shot_wait, 1.0f);
    (*tsk_chg)(kubideko_shot_end);
}

void kubideko_shot_end(Task *task, ObjSolid *obj)
{
    if (obj->ani_fg & ANI_FG_END) {
        (*ocs_player_tex_anim_set)(task, 0, 1.0f, 0);
        (*ene_util_set_anim)(task, 0, 1.0f, 1);
        task->Etimer = 300;
        (*tsk_chg)(kubideko_wait_shoot);
    }
}

void kubideko_hidden_wait(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    task->Evy = 1.0f;
    task->Etimer = 10;
    (*tsk_chg)(kubideko_rise);
}

void kubideko_rise(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    task->Etimer = 50;
    task->Evy = 0.0f;
    (*tsk_chg)(kubideko_up_shoot);
}

void kubideko_up_shoot(Task *task, ObjSolid *obj)
{
    if ((*ene_util_turn_to_pl)(task, 8)) {
        return;
    }
    if (task->Etimer--) {
        return;
    }

    (*tsk_chg)(kubideko_up_shot_end);
    (*ene_util_set_anim)(task, 1, 1.0f, 0);
    (*ocs_player_tex_anim_set)(task, 0, 1.0f, 0);
    (*ene_util_bullet_at_pl)(task, 12, 4, 0, 30, ene_common_shot_wait, 1.0f);
}

void kubideko_up_shot_end(Task *task, ObjSolid *obj)
{
    if (obj->ani_fg & ANI_FG_END) {
        (*tsk_chg)(kubideko_wait_shoot);
        (*ene_util_set_anim)(task, 0, 1.0f, 1);
        task->Etimer = 10;
        task->Evy = -1.0f;
        (*tsk_chg)(kubideko_sink);
    }
}

void kubideko_sink(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    task->Etimer = 80;
    task->Evy = 0.0f;
    (*tsk_chg)(kubideko_hidden_wait);
}

void kakasi_shot_end(Task *task, ObjSolid *obj)
{
    if (obj->ani_fg & ANI_FG_END) {
        (*tsk_chg)(kakasi_wait);
        (*ene_util_set_anim)(task, 0, 1.0f, 1);
        task->Etimer = 150;
    }
}

void kakasi_wait(Task *task, ObjSolid *obj)
{
    Task *shot;
    int aim;
    int angle;
    float dx;
    float dz;
    unsigned short yaw;
    unsigned short timer;
    float cos;
    float sin;

    if ((*ene_util_turn_to_pl)(task, 8)) {
        return;
    }
    if ((*ene_move_is_off_screen)(task)) {
        return;
    }

    timer = task->Etimer;
    task->Etimer = timer - 1;

    if (timer) {
        return;
    }

    (*tsk_chg)(kakasi_shot_end);
    (*ene_util_set_anim)(task, 1, 1.0f, 0);

    shot = (*ene_util_bullet_create)(task, 10, 1, 0, 7, ene_common_shot_wait, 1.0f, 1.0f, 1.0f);
    if (shot != NULL) {
        dx = g_pl_1_sld->tx - obj->tx;
        dz = g_pl_1_sld->tz - obj->tz;
        yaw = (*ene_move_atan2)(dx, dz);
        aim = ((*ene_util_rand)(0x30) + yaw - 0x18) & 0x3FF;
        angle = (aim + 0x10) & 0x3FF;
        sin = (*trig_sin)(angle);
        cos = (*trig_cos)(angle);
        (*ene_move_to_point)(shot, sin * 100.0f + obj->tx, obj->ty + 10.0f, cos * 100.0f + obj->tz,
                             2.0f);
    }

    shot =
        (*ene_util_bullet_create)(task, 10, 1, 0xFFF0, 7, ene_common_shot_wait, 1.0f, 1.0f, 1.0f);
    if (shot != NULL) {
        shot->Ebuf00H[0] = 1;
        angle = (aim - 0x10) & 0x3FF;
        sin = (*trig_sin)(angle);
        cos = (*trig_cos)(angle);
        (*ene_move_to_point)(shot, sin * 100.0f + obj->tx, obj->ty + 10.0f, cos * 100.0f + obj->tz,
                             2.0f);
    }
}

void kakasi_init(Task *task, ObjSolid *obj)
{
    (*ene_util_spawn_smoke)(task);
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_FALL_OUT | ENE_FLAG_BREAK_GROUND | ENE_FLAG_FLAMMABLE
                    | ENE_FLAG_CUTTABLE | ENE_FLAG_FREEZABLE | ENE_FLAG_HITTABLE;
    task->Ecut_top_model = 2;
    task->Ecut_bottom_model = 3;
    task->Etimer = task->Ekakasi_wait;

    (*ene_move_ground_set)(task);
    (*ene_util_set_anim)(task, 0, 1.0f, 1);
    (*ene_util_set_tex)(task, (unsigned int)g_kakasi_tex_1, 3, 2);

    PRINTF(("Ed_kkh\n"));
    (*tsk_chg)(kakasi_wait);
}
