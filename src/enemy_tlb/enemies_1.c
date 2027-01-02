/*
 * Author: Katsuma Kashiwagi and Osamu Maruyama (likely)
 */

#include "enemy_tlb/enemies_1.h"
#include "math_types.h"
#include "douchu/cam_main.h"
#include "douchu/pl_init.h"
#include "enemy/ene_move.h"
#include "enemy/ene_spawn.h"
#include "enemy/ene_util.h"
#include "stage_object_types.h"
#include "sys/anime.h"
#include "sys/sd_location.h"
#include "sys/sys.h"
#include "sys/trig.h"
#include "sys/tsk.h"
#include "sys/vram.h"
#include "sys/water.h"
#include "gfx/take_hebi/take_hebi.h"

// clang-format off

// <<<<< data >>>>>
EneRange g_enemies_1_daruma_san_ranges[ENE_RANGE_COUNT] = {
    { daruma_san_wait_pl, 100 },
    { daruma_san_wait_pl, 100 },
    { daruma_san_land, 200 },
    { daruma_san_turn_home, 0 },
};

EneRange g_enemies_1_oba_ranges[ENE_RANGE_COUNT] = {
    { oba_stop, 1000 },
    { oba_stop, 1000 },
    { oba_turn_start, 1000 },
    { oba_turn_home, 0 },
};

EneRange g_enemies_1_take_hebi_ranges[ENE_RANGE_COUNT] = {
    { take_hebi_chase, 150 },
    { take_hebi_chase, 150 },
    { take_hebi_wander, 350 },
    { take_hebi_turn_home, 0 },
};

EneRange g_enemies_1_sumotako_ranges[ENE_RANGE_COUNT] = {
    { sumotako_follow_start, 100 },
    { sumotako_follow_start, 100 },
    { sumotako_sway_start, 300 },
    { sumotako_return_start, 0 },
};

EneRange g_enemies_1_hikeshi_ranges[ENE_RANGE_COUNT] = {
    { hikeshi_crouch, 200 },
    { hikeshi_crouch, 200 },
    { hikeshi_drop_start, 300 },
    { hikeshi_turn_home, 0 },
};

EneRange g_enemies_1_danser_ranges[ENE_RANGE_COUNT] = {
    { danser_hop_start, 100 },
    { danser_hop_start, 100 },
    { danser_turn_home, 200 },
    { danser_turn_home_far, 0 },
};
// clang-format on

#if defined(JAPAN_0) || defined(JAPAN_1)
#define daruma_san_check_height(task)
#else
void daruma_san_check_height(Task *task)
{
    ObjSolid *head = (ObjSolid *)task->obj_head;

    if (head->ty > 3000.0f) {
        task->Eflags_0c |= ENE_STATE_DEAD;
    }
}
#endif

void daruma_san_init(Task *task, ObjSolid *obj)
{
    PRINTF(("Set [Daruma-san.]\n "));
    (*ene_util_spawn_smoke)(task);
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                    | ENE_FLAG_BREAK_GROUND | ENE_FLAG_FLAMMABLE | ENE_FLAG_CUTTABLE
                    | ENE_FLAG_FREEZABLE | ENE_FLAG_HITTABLE | ENE_FLAG_GRAVITY
                    | ENE_FLAG_STAGE_PUSH | ENE_FLAG_RIDE_COLLIDE;
    task->Ecol_mask = ENE_COL_GROUND | ENE_COL_WALLS | ENE_COL_CEILING;
    (*ene_util_set_anim)(task, 0, 0.25f, 1);

    task->Egravity = 15;
    task->Ecut_top_model = 1;
    task->Ecut_bottom_model = 2;

    (*ene_move_ground_set)(task);
    (*ene_util_shadow_create)(task, 10, 0);
    (*ene_util_set_col_size)(task, 10, 7, 7, 0);
    (*ene_move_range_init)(task, g_enemies_1_daruma_san_ranges, 0);
    (*ene_move_range_check)(task, 0, 1);
}

void daruma_san_wait_pl(Task *task, ObjSolid *obj)
{
    daruma_san_check_height(task);

    if (ABS(g_pl_1_sld->ty - obj->ty) > 100.0) {
        return;
    }

    task->Eflags_04 |= ENE_FLAG_HITTABLE;
    obj->rx = 0x300;
    task->Etimer = 8;
    task->Eflags_04 &= ~(ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH);
    (*tsk_chg)(daruma_san_tip_back);
}

void daruma_san_tip_back(Task *task, ObjSolid *obj)
{
    daruma_san_check_height(task);
    obj->rx += 32;
    obj->ty -= (float)task->Ecol_depth / 8;

    if (task->Etimer--) {
        return;
    }

    task->Eflags_04 |= ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH;
    task->Evy = task->Edaruma_san_hops = 1;
    (*tsk_chg)(daruma_san_hop);
}

void daruma_san_hop(Task *task, ObjSolid *obj)
{
    daruma_san_check_height(task);

    if (!(*ene_util_turn_to_pl)(task, 8) && !(task->Eflags_0c & ENE_STATE_IN_AIR)) {
        if (task->Edaruma_san_visible_sound != 0.0f) {
            (*sd_location_play_solid_on_screen)(0x257, g_cam_main_cam, obj, 400.0f);
        } else {
            (*sd_location_play_solid_range)(0x257, g_cam_main_cam, obj, 400.0f);
        }

        (*ene_util_set_anim)(task, 0, 0.25f, 0);
        task->Evy = task->Edaruma_san_hops;

        if (task->Edaruma_san_hops < 3) {
            task->Edaruma_san_hops++;
        } else {
            (*ene_move_chase_pl_xz)(task, 1.0f);
            obj->ry = (*ene_move_atan2)(task->Evx, task->Evz);
        }

        (*ene_move_range_check)(task, 0, 0);
    }
}

void daruma_san_land(Task *task, ObjSolid *obj)
{
    daruma_san_check_height(task);
    task->Eflags_04 &= ~ENE_FLAG_HITTABLE;
    (*ene_util_turn_to_pl)(task, 8);

    if (!(task->Eflags_0c & ENE_STATE_IN_AIR)) {
        obj->rx = 0;
        (*ene_util_set_anim)(task, 0, 0.0f, 0);
        task->Etimer = 8;
        task->Eflags_04 &= ~(ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH);
        task->Evz = 0.0f;
        task->Evx = 0.0f;
        (*tsk_chg)(daruma_san_tip_forward);
    }
}

void daruma_san_tip_forward(Task *task, ObjSolid *obj)
{
    daruma_san_check_height(task);
    obj->rx -= 32;
    obj->ty += (float)task->Ecol_depth / 8;

    if (task->Etimer--) {
        return;
    }

    (*tsk_chg)(daruma_san_resume);
}

void daruma_san_resume(Task *task, ObjSolid *obj)
{
    daruma_san_check_height(task);
    (*ene_move_range_check)(task, 0, 0);
}

void daruma_san_turn_home(Task *task, ObjSolid *obj)
{
    daruma_san_check_height(task);
    task->Eflags_04 |= ENE_FLAG_HITTABLE;

    if ((*ene_util_turn_to_point)(task, task->Ehome_x, 0.0f, task->Ehome_z, 8) == 0
        && !(task->Eflags_0c & ENE_STATE_IN_AIR)) {
        (*tsk_chg)(daruma_san_hop_home);
    }
}

void daruma_san_hop_home(Task *task, ObjSolid *obj)
{
    daruma_san_check_height(task);

    if (SQ(task->Ehome_x - obj->tx) + SQ(task->Ehome_z - obj->tz) < 900.0f) {
        task->Evx = task->Evz = 0.0f;
        (*ene_move_range_check)(task, 0, 1);
    } else if (!(task->Eflags_0c & ENE_STATE_IN_AIR)) {
        if (task->Edaruma_san_visible_sound != 0.0f) {
            (*sd_location_play_solid_on_screen)(0x257, g_cam_main_cam, obj, 400.0f);
        } else {
            (*sd_location_play_solid_range)(0x257, g_cam_main_cam, obj, 400.0f);
        }

        (*ene_util_set_anim)(task, 0, 0.25f, 0);
        task->Evy = 4.0f;
        (*ene_move_to_point_xz)(task, task->Ehome_x, task->Ehome_z, 2.0f);
        obj->ry = (*ene_move_atan2)(task->Evx, task->Evz);
    }
}

void oba_update(Task *task)
{
    ObjSolid *head = (ObjSolid *)task->obj_head;
    unsigned short angle;
    float wave;
    int alpha;

    if (head->ty < task->Eplayer->ty) {
        angle = g_ene_mgr.frame * 32 + (unsigned int)task;
        task->Evy = (*trig_cos)(angle) * 0.06 + 0.1;
    } else {
        angle = g_ene_mgr.frame * 32 + (unsigned int)task;
        task->Evy = (*trig_cos)(angle) * 0.06 - 0.1;
    }

    if (task->Eoba_solid || g_pl_1->hit_kind == HIT_KIND_PL_CAMERA) {
        PRINTF(("jittaika\n"));
        task->Eshadow_size = 10;
        (*ene_move_fade_dl)(task, 0xFF, 0, 0, 0);
        task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK
                        | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_BREAK_BY_PLACE
                        | ENE_FLAG_HITTABLE | ENE_FLAG_STAGE_PUSH | ENE_FLAG_SHADOW;
        task->Eoba_solid = 1;
    } else {
        task->Eoba_phase += 5;
        wave = ABS((*trig_sin)((unsigned short)(task->Eoba_phase + (unsigned int)task)));
        alpha = wave * 80.0f;
        (*ene_move_fade_dl)(task, alpha, 0, 0, 0);
        task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK
                        | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_STAGE_PUSH;
    }
}

void oba_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_STAGE_COLLIDE
                    | ENE_FLAG_MOVE | ENE_FLAG_BREAK_BY_PLACE | ENE_FLAG_HITTABLE
                    | ENE_FLAG_STAGE_PUSH | ENE_FLAG_SHADOW;
    task->Ecol_mask = ENE_COL_GROUND | ENE_COL_WALL_FRONT;
    (*ene_util_shadow_create)(task, 0, 0);
    obj->init_glist = (Gfx *)((unsigned int)(*ene_move_fade_dl)(task, 180, 0, 0, 0)
                              | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
    (*ene_util_set_anim)(task, 0, 1.0f, 1);
    obj->sx = obj->sy = obj->sz = 0.4f;
    (*ene_move_range_init)(task, g_enemies_1_oba_ranges, 0);
    (*ene_move_range_check)(task, 0, 1);
}

void oba_stop(Task *task, ObjSolid *obj)
{
    (*oba_update)(task);
    task->Evx = task->Evy = task->Evz = 0.0f;

    if ((*ene_util_turn_to_pl)(task, 8) == 0) {
        task->Etimer = 100;
        (*tsk_chg)(oba_drift);
    }
}

void oba_drift(Task *task, ObjSolid *obj)
{
    float speed;

    (*oba_update)(task);

    if (task->Etimer-- == 0) {
        (*tsk_chg)(oba_stop);
        return;
    }

    speed = 50 - ABS(50 - task->Etimer);
    task->Evx = (*trig_sin)(obj->ry) * speed / 50.0f;
    task->Evz = (*trig_cos)(obj->ry) * speed / 50.0f;
    (*ene_move_range_check)(task, 0, 0);
}

void oba_turn_start(Task *task, ObjSolid *obj)
{
    (*oba_update)(task);
    (*ene_util_set_anim)(task, 0, 0.5f, 1);
    (*tsk_chg)(oba_turn);
}

void oba_turn(Task *task, ObjSolid *obj)
{
    (*oba_update)(task);
    (*ene_util_turn_to_pl)(task, 5);
    (*ene_move_range_check)(task, 0, 0);
}

void oba_turn_home(Task *task, ObjSolid *obj)
{
    task->Evz = 0.0f;
    task->Evx = 0.0f;

    if ((*ene_util_turn_to_point)(task, task->Ehome_x, 0.0f, task->Ehome_z, 4) == 0) {
        (*tsk_chg)(oba_kitaku);
    }
}

void oba_kitaku(Task *task, ObjSolid *obj)
{
    PRINTF(("kitaku oba1\n"));

    if ((*ene_move_to_point_xz)(task, task->Ehome_x, task->Ehome_z, 1.0f) == 0) {
        (*ene_move_range_check)(task, 0, 1);
    }
}

void take_hebi_init(Task *task, ObjSolid *obj)
{
    ColHit ray;

    ray = (*water_find_surface)(obj->tx, obj->ty + 3.0f, obj->tz);
    if (ray.result) {
        obj->ty += ray.ans_y;
    }

    (*ene_util_spawn_smoke)(task);
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                    | ENE_FLAG_BREAK_BY_PLACE | ENE_FLAG_FLAMMABLE | ENE_FLAG_HITTABLE
                    | ENE_FLAG_STAGE_PUSH;
    (*ene_util_set_anim)(task, 0, 1.0f, 1);
    obj->sx = obj->sy = obj->sz = 0.1f;

    (*ene_util_set_hit_cylinder)(task, 200, 30, 0);
    (*ene_util_set_atk_sphere)(task, 50, 0, 0);
    (*ene_util_shadow_create)(task, 10, 0);
    (*ene_move_range_init)(task, g_enemies_1_take_hebi_ranges, 0);
    (*ene_util_set_tex)(task, (unsigned int)g_take_hebi_tex_1, 3, 2);
    (*ene_util_set_hit_model)(task, 1);
    (*ene_move_range_check)(task, 0, 1);
}

void take_hebi_chase(Task *task, ObjSolid *obj)
{
    if (ABS(obj->ty - g_pl_1_sld->ty) < 30.0f) {
        (*ene_move_steer_to_point)(task, 0.5f, 30, g_pl_1_sld->tx, g_pl_1_sld->tz);
    } else {
        (*ene_move_steer_to_point)(task, 0.3f, 80, g_pl_1_sld->tx, g_pl_1_sld->tz);
    }

    (*ene_move_bounce_off_walls)(task, 40.0f, 20.0f, -3.0f, 0);
    (*ene_move_range_check)(task, 0, 0);
}

void take_hebi_wander(Task *task, ObjSolid *obj)
{
    if (g_ene_mgr.frame & 1) {
        task->Etake_hebi_offset_x = (*ene_util_rand)(80) - 40;
        task->Etake_hebi_offset_z = (*ene_util_rand)(80) - 40;
    }

    (*ene_move_steer_to_point)(task, 0.5f, 10, task->Ehome_x + (float)task->Etake_hebi_offset_x,
                               task->Ehome_z + (float)task->Etake_hebi_offset_z);
    obj->ry = (*ene_move_atan2)(task->Evx, task->Evz);
    (*ene_move_range_check)(task, 0, 0);
}

void take_hebi_turn_home(Task *task, ObjSolid *obj)
{
    task->Evz = 0.0f;
    task->Evx = 0.0f;

    if ((*ene_util_turn_to_point)(task, task->Ehome_x, 0.0f, task->Ehome_z, 8) == 0) {
        (*tsk_chg)(take_hebi_go_home);
    }
}

void take_hebi_go_home(Task *task, ObjSolid *obj)
{
    PRINTF(("kitaku oba2\n"));

    if ((*ene_move_to_point_xz)(task, task->Ehome_x, task->Ehome_z, 2.0f) == 0) {
        (*ene_move_range_check)(task, 0, 1);
    }
}

void sumotako_init(Task *task, ObjSolid *obj)
{
    PRINTF(("すもうたこをセットします。\n"));
    (*ene_util_spawn_smoke)(task);
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_STAGE_COLLIDE
                    | ENE_FLAG_MOVE | ENE_FLAG_BREAK_BY_PLACE | ENE_FLAG_CUTTABLE
                    | ENE_FLAG_HITTABLE | ENE_FLAG_STAGE_PUSH;
    task->Ecut_top_model = 1;
    task->Ecut_bottom_model = 2;
    task->Ecol_mask = ENE_COL_GROUND | ENE_COL_WALLS;
    task->atk_radius = 20;

    (*ene_util_set_anim)(task, 0, 1.0f / 3, 1);
    (*ene_util_shadow_create)(task, 10, 0);
    (*ene_util_set_col_size)(task, 40, 20, 20, -20);
    (*ene_move_range_init)(task, g_enemies_1_sumotako_ranges, 0);
    (*ene_move_range_check)(task, 0, 1);
}

void sumotako_follow_start(Task *task, ObjSolid *obj)
{
    task->Esway_phase_x = (*ene_util_rand)(20);
    task->Esway_phase_y = (*ene_util_rand)(20);
    task->Esway_phase_z = (*ene_util_rand)(20);
    (*tsk_chg)(sumotako_follow);
}

void sumotako_follow(Task *task, ObjSolid *obj)
{
    if (obj->ty < task->Eplayer->ty + 18.0f) {
        task->Evy = (*trig_cos)(g_ene_mgr.frame + (unsigned int)task) * 0.03 + 0.02;
    } else {
        task->Evy = (*trig_cos)(g_ene_mgr.frame + (unsigned int)task) * 0.03 - 0.02;
    }

    obj->rx += 2.0f - 4.0f * (*trig_sin)(task->Esway_phase_x * g_ene_mgr.frame);
    obj->ry += 2.0f - 4.0f * (*trig_sin)(task->Esway_phase_y * (g_ene_mgr.frame / 2));
    obj->rz += 2.0f - 4.0f * (*trig_cos)(task->Esway_phase_z * obj->ry);
    (*ene_move_steer_to_point)(task, 0.6f, task->Evy * 10.0f, task->Eplayer->tx, task->Eplayer->tz);
    (*ene_move_range_check)(task, 0, 0);
}

void sumotako_sway_start(Task *task, ObjSolid *obj)
{
    task->Esway_phase_x = (*ene_util_rand)(20);
    task->Esway_phase_y = (*ene_util_rand)(20);
    task->Esway_phase_z = (*ene_util_rand)(20);
    (*tsk_chg)(sumotako_sway);
}

void sumotako_sway(Task *task, ObjSolid *obj)
{
    task->Evy = (*trig_cos)(g_ene_mgr.frame + (unsigned int)task) * 0.03;
    obj->rx += 2.0f - 4.0f * (*trig_sin)(task->Esway_phase_x * g_ene_mgr.frame);
    obj->ry += 2.0f - 4.0f * (*trig_sin)(task->Esway_phase_y * (g_ene_mgr.frame / 2));
    obj->rz += 2.0f - 4.0f * (*trig_cos)(task->Esway_phase_z * obj->ry);

    (*ene_move_steer_to_point)(task, 0.3f, task->Evy * 10.0f, task->Ehome_x, task->Ehome_z);
    (*ene_move_range_check)(task, 0, 0);
}

void sumotako_return_start(Task *task, ObjSolid *obj)
{
    task->Esway_phase_x = (*ene_util_rand)(20);
    task->Esway_phase_y = (*ene_util_rand)(20);
    task->Esway_phase_z = (*ene_util_rand)(20);
    (*tsk_chg)(sumotako_return);
}

void sumotako_return(Task *task, ObjSolid *obj)
{
    task->Evy = (*trig_cos)(g_ene_mgr.frame + (unsigned int)task) * 0.03;
    obj->rx += 2.0f - 4.0f * (*trig_sin)(task->Esway_phase_x * g_ene_mgr.frame);
    obj->ry += 2.0f - 4.0f * (*trig_sin)(task->Esway_phase_y * (g_ene_mgr.frame / 2));
    obj->rz += 2.0f - 4.0f * (*trig_cos)(task->Esway_phase_z * obj->ry);
    (*ene_move_steer_to_point)(task, 0.9f, 15, task->Ehome_x, task->Ehome_z);

    if (SQ(task->Ehome_x - obj->tx) + SQ(task->Ehome_z - obj->tz) < 3600.0f) {
        (*ene_move_range_check)(task, 0, 1);
    }
}

void hikeshi_init(Task *task, ObjSolid *obj)
{
    PRINTF(("Set [Hikeshi.]\n "));
    (*ene_util_spawn_smoke)(task);
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_BREAK_BY_PLACE
                    | ENE_FLAG_FLAMMABLE | ENE_FLAG_CUTTABLE | ENE_FLAG_FREEZABLE
                    | ENE_FLAG_HITTABLE | ENE_FLAG_STAGE_PUSH;
    task->Ecol_mask = ENE_COL_GROUND | ENE_COL_WALLS | ENE_COL_CEILING;
    task->Ecut_top_model = 2;
    task->Ecut_bottom_model = 3;

    (*ene_util_set_anim)(task, 0, 0.25f, 1);
    (*ene_move_ground_set)(task);
    (*ene_util_shadow_create)(task, 10, 0);
    (*ene_util_set_hit_cylinder)(task, 100, 50, -20);
    (*ene_util_set_atk_sphere)(task, 20, 60, 0);
    (*ene_util_set_col_size)(task, 20, 7, 7, 0);
    (*ene_move_range_init)(task, g_enemies_1_hikeshi_ranges, 0);
    (*ene_move_range_check)(task, 0, 1);
}

void hikeshi_crouch(Task *task, ObjSolid *obj)
{
    (*ene_util_set_anim)(task, 0, 0.25f, 1);
    task->Etimer = 10;
    task->Evy = 0.0f;
    (*tsk_chg)(hikeshi_crouch_wait);
}

void hikeshi_crouch_wait(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    task->Evy = 2.0f;
    task->Etimer = 12;
    (*tsk_chg)(hikeshi_rise);
}

void hikeshi_rise(Task *task, ObjSolid *obj)
{
    (*ene_util_turn_to_pl)(task, 8);

    if (task->Etimer--) {
        return;
    }

    task->Etimer = 16;
    task->Evy = 0.0f;
    (*tsk_chg)(hikeshi_hover);
}

void hikeshi_hover(Task *task, ObjSolid *obj)
{
    (*ene_move_hover)(task, 0.05f, 8.0f);

    if (task->Etimer--) {
        return;
    }

    (*tsk_chg)(hikeshi_sink);
}

void hikeshi_sink(Task *task, ObjSolid *obj)
{
    ColHit ray;

    task->Evy = -0.2f;
    (*ene_move_steer_to_pl)(task, 1.0f, 15);

    ray = (*water_find_surface)(obj->tx, obj->ty + 6.0f, obj->tz);
    if (!(task->Eflags_0c & ENE_STATE_IN_AIR) || ray.result) {
        task->Etimer = 15;
        task->Evx = task->Evy = task->Evz = 0.0f;
        (*tsk_chg)(hikeshi_rest);
    }

    (*ene_move_range_check)(task, 0, 0);
}

void hikeshi_rest(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    (*ene_move_range_check)(task, 0, 1);
}

void hikeshi_drop_start(Task *task, ObjSolid *obj)
{
    (*ene_util_set_anim)(task, 0, 0.25f, 1);
    task->Evy = -2.0f;
    (*tsk_chg)(hikeshi_drop_land);
}

void hikeshi_drop_land(Task *task, ObjSolid *obj)
{
    if (!(task->Eflags_0c & ENE_STATE_IN_AIR)) {
        (*ene_util_set_anim)(task, 0, 0.0f, 1);
        task->Evy = 0.0f;
        (*tsk_chg)(hikeshi_resume);
    }
}

void hikeshi_resume(Task *task, ObjSolid *obj)
{
    (*ene_move_range_check)(task, 0, 0);
}

void hikeshi_turn_home(Task *task, ObjSolid *obj)
{
    if ((*ene_util_turn_to_point)(task, task->Ehome_x, 0.0f, task->Ehome_z, 8) == 0) {
        (*tsk_chg)(hikeshi_home_crouch);
    }
}

void hikeshi_home_crouch(Task *task, ObjSolid *obj)
{
    (*ene_util_set_anim)(task, 0, 0.25f, 1);
    task->Etimer = 30;
    task->Evy = 0.0f;
    (*tsk_chg)(hikeshi_home_crouch_wait);
}

void hikeshi_home_crouch_wait(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    task->Evy = 2.0f;
    task->Etimer = 50;
    (*tsk_chg)(hikeshi_home_rise);
}

void hikeshi_home_rise(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    task->Evy = 0.0f;
    (*tsk_chg)(hikeshi_go_home);
}

void hikeshi_go_home(Task *task, ObjSolid *obj)
{
    float dz;
    float dx;

    (*ene_move_hover)(task, 0.05f, 8.0f);
    (*ene_move_to_point_xz)(task, task->Ehome_x, task->Ehome_z, 2.0f);
    obj->ry = (*ene_move_atan2)(task->Evx, task->Evz);
    dz = task->Ehome_z - obj->tz;

    dx = task->Ehome_x - obj->tx;
    if (dz * dz + dx * dx < 900.0f) {
        task->Evx = task->Evz = 0.0f;
        (*ene_move_range_check)(task, 0, 1);
    }
}

void danser_sound(ObjSolid *obj)
{
    (*sd_location_play_solid_yaw_range)(0x258, g_cam_main_cam, obj, 400.0f);
}

void danser_sound_every12(Task *task)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    if (task->Edanser_frames++ % 12 == 0) {
        danser_sound(model);
    }
}

void danser_sound_every21(Task *task)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    if (task->Edanser_frames++ % 21 == 0) {
        danser_sound(model);
    }
}

void danser_init(Task *task, ObjSolid *obj)
{
    PRINTF(("Set [Hikeshi.]1\n "));
    (*ene_util_spawn_smoke)(task);
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                    | ENE_FLAG_BREAK_BY_PLACE | ENE_FLAG_FLAMMABLE | ENE_FLAG_CUTTABLE
                    | ENE_FLAG_HITTABLE | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH;
    task->Ecut_top_model = 2;
    task->Ecut_bottom_model = 3;
    task->Ecol_mask = ENE_COL_GROUND | ENE_COL_WALL_FRONT;

    (*ene_move_ground_set)(task);
    (*ene_util_shadow_create)(task, 10, 0);
    task->Edanser_pose = 0;
    (*tsk_chg)(danser_set_sides);
}

void danser_set_sides(Task *task, ObjSolid *obj)
{
    Task *part;

    (*ene_move_range_init)(task, g_enemies_1_danser_ranges, 0);
    part = (*apper_set)(task, 0x10F, ENE_CATEGORY_ENEMY);
    if (part != NULL) {
        PRINTF(("danser1set\n"));
        part->Edanser_side_parent = task;
        part->Edanser_side_index = 0;
    }

    part = (*apper_set)(task, 0x10F, ENE_CATEGORY_ENEMY);
    if (part != NULL) {
        PRINTF(("danser2set\n"));
        part->Edanser_side_parent = task;
        part->Edanser_side_index = 1;
    }

    task->Eflags_04 |= ENE_FLAG_MOVE;
    task->Edanser_pose = 2;
    (*ene_util_set_anim)(task, 1, 1.0f / 3, 1);
    (*tsk_chg)(danser_hop_home);
}

void danser_hop_start(Task *task, ObjSolid *obj)
{
    task->Edanser_pose = 3;
    task->Eflags_04 |= ENE_FLAG_MOVE;
    task->Evx = task->Evz = 0.0f;
    (*ene_util_set_anim)(task, 1, 1.0f / 3, 1);
    (*tsk_chg)(danser_hop);
}

void danser_hop(Task *task, ObjSolid *obj)
{
    task->Edanser_pose = 4;
    (*ene_util_turn_to_pl)(task, 8);

    if (!(task->Eflags_0c & ENE_STATE_IN_AIR)) {
        (*ene_move_chase_pl_xz)(task, 0.5f);
        task->Evy += 3.0;
        obj->ry = (*ene_move_atan2)(task->Evx, task->Evz);
        (*ene_move_range_check)(task, 0, 0);
    }
}

void danser_turn_home(Task *task, ObjSolid *obj)
{
    task->Eflags_04 |= ENE_FLAG_MOVE;
    task->Evx = task->Evz = 0.0f;

    if (!(*ene_util_turn_to_point)(task, task->Ehome_x, 0.0f, task->Ehome_z, 8)) {
        task->Edanser_pose = 2;
        (*ene_util_set_anim)(task, 1, 1.0f / 3, 1);
        (*tsk_chg)(danser_hop_home);
    }
}

void danser_hop_home(Task *task, ObjSolid *obj)
{
    task->Edanser_pose = 5;

    if ((*ene_move_bounce)(task, 2.0f)) {
        danser_sound(obj);
    }

    if (!(*ene_move_to_point_xz)(task, task->Ehome_x, task->Ehome_z, 2.0f)) {
        (*ene_util_set_anim)(task, 0, 1.0f / 3, 1);
        task->Edanser_pose = 1;
        task->Edanser_frames = 0;
        (*tsk_chg)(danser_turn_heading);
    }
}

void danser_turn_heading(Task *task, ObjSolid *obj)
{
    task->Edanser_pose = 5;
    danser_sound_every12(task);

    if ((*ene_move_turn_to_angle)(task, task->Edanser_heading, 5)) {
        task->Edanser_frames = 0;
        (*ene_util_set_anim)(task, 1, 1.0f / 3, 1);
        task->Edanser_pose = 2;
        task->Etimer = 30;
        obj->ry = task->Edanser_heading;
        (*ene_move_at_angle)(task, obj->ry, 1.0f);
        (*tsk_chg)(danser_walk);
    }
}

void danser_walk(Task *task, ObjSolid *obj)
{
    task->Edanser_pose = 5;
    danser_sound_every21(task);

    if (task->Etimer-- == 0) {
        task->Etimer = 64;
        task->Edanser_pose = 1;
        task->Edanser_frames = 0;
        (*ene_util_set_anim)(task, 0, 2.0f / 3, 1);
        (*tsk_chg)(danser_turn_round);
    }

    if (task->Edanser_keep_range) {
        (*ene_move_range_check)(task, 0, 0);
    }
}

void danser_turn_round(Task *task, ObjSolid *obj)
{
    task->Edanser_pose = 5;
    task->Evx = task->Evz = 0.0f;
    danser_sound_every12(task);

    if (task->Edanser_turn) {
        obj->ry += 8;
    } else {
        obj->ry -= 8;
    }

    if (task->Etimer-- == 0) {
        (*ene_util_set_anim)(task, 1, 1.0f / 3, 1);
        task->Edanser_pose = 2;
        task->Edanser_frames = 0;
        task->Etimer = 30;
        obj->ry = (task->Edanser_heading + 0x200) & 0x3FF;
        (*ene_move_at_angle)(task, obj->ry, 1.0f);
        (*tsk_chg)(danser_walk_back);
    }

    if (task->Edanser_keep_range) {
        (*ene_move_range_check)(task, 0, 0);
    }
}

void danser_walk_back(Task *task, ObjSolid *obj)
{
    task->Edanser_pose = 5;
    danser_sound_every21(task);

    if (task->Etimer-- == 0) {
        task->Etimer = 64;
        task->Edanser_pose = 1;
        (*ene_util_set_anim)(task, 0, 2.0f / 3, 1);
        (*tsk_chg)(danser_turn_round_back);
    }

    if (task->Edanser_keep_range) {
        (*ene_move_range_check)(task, 0, 0);
    }
}

void danser_turn_round_back(Task *task, ObjSolid *obj)
{
    task->Edanser_pose = 5;
    task->Evx = task->Evz = 0.0f;
    danser_sound_every12(task);

    if (task->Edanser_turn) {
        obj->ry += 8;
    } else {
        obj->ry -= 8;
    }

    if (task->Etimer-- == 0) {
        task->Edanser_frames = 0;
        (*ene_util_set_anim)(task, 1, 1.0f / 3, 1);
        task->Edanser_pose = 2;
        task->Etimer = 30;
        obj->ry = task->Edanser_heading;
        (*ene_move_at_angle)(task, obj->ry, 1.0f);
        (*tsk_chg)(danser_walk);
    }

    if (task->Edanser_keep_range) {
        (*ene_move_range_check)(task, 0, 0);
    }
}

void danser_turn_home_far(Task *task, ObjSolid *obj)
{
    task->Eflags_04 |= ENE_FLAG_MOVE;
    task->Evx = task->Evz = 0.0f;

    if (!(*ene_util_turn_to_point)(task, task->Ehome_x, 0.0f, task->Ehome_z, 8)) {
        task->Edanser_pose = 2;
        (*ene_util_set_anim)(task, 1, 1.0f / 3, 1);
        (*tsk_chg)(danser_hop_home_far);
    }
}

void danser_hop_home_far(Task *task, ObjSolid *obj)
{
    task->Edanser_pose = 5;

    if ((*ene_move_bounce)(task, 2.0f)) {
        danser_sound(obj);
    }

    if (!(*ene_move_to_point_xz)(task, task->Ehome_x, task->Ehome_z, 2.0f)) {
        (*ene_util_set_anim)(task, 0, 1.0f / 3, 1);
        task->Edanser_pose = 1;
        (*tsk_chg)(danser_hop_in_place);
    }
}

void danser_hop_in_place(Task *task, ObjSolid *obj)
{
    task->Edanser_pose = 5;

    if ((*ene_move_bounce)(task, 2.0f)) {
        danser_sound(obj);
    }
    if ((*ene_move_turn_to_angle)(task, task->Edanser_heading, 5)) {
        (*ene_move_range_check)(task, 0, 1);
    }
}

void danser_side_init(Task *task, ObjSolid *obj)
{
    task->Etype2 = 260;
    (*ene_util_set_anim)(task, 0, 2.0f / 3, 1);
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                    | ENE_FLAG_BREAK_BY_PLACE | ENE_FLAG_FLAMMABLE | ENE_FLAG_CUTTABLE
                    | ENE_FLAG_HITTABLE | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH;
    task->Ecut_top_model = 2;
    task->Ecut_bottom_model = 3;
    task->Ecol_mask = ENE_COL_GROUND | ENE_COL_WALL_FRONT;

    (*ene_move_ground_set)(task);
    (*ene_util_shadow_create)(task, 10, 0);
    task->hit_kind = HIT_KIND_BODY;
    (*tsk_chg)(danser_side_follow);
}

void danser_side_follow(Task *task, ObjSolid *obj)
{
    ObjSolid *parent_model;
    int side_z;
    int side_x;
    Task *parent = task->Edanser_side_parent;

    if (parent == NULL || parent->Etype != OBJECT_danser) {
        (*tsk_chg)(danser_side_leave);
        return;
    }

    parent_model = (ObjSolid *)parent->obj_head;

    switch (parent->Edanser_pose) {
        case 0:
            (*tsk_chg)(danser_side_leave);
            return;

        case 1:
            (*ene_util_set_anim)(task, 0, 2.0f / 3, 1);
            break;

        case 2:
            (*ene_util_set_anim)(task, 1, 1.0f / 3, 1);
            break;

        case 3:
            (*ene_util_set_anim)(task, 1, 1.0f / 3, 1);
            break;

        case 4:
            if ((*ene_util_turn_to_pl)(task, 8) || (task->Eflags_0c & ENE_STATE_IN_AIR)) {
                return;
            }

            if (task->Edanser_side_index) {
                (*ene_move_chase_pl_xz)(task, 1.0f);
            } else {
                (*ene_move_chase_pl_xz)(task, 1.5f);
            }

            task->Evy += 3.0;
            obj->ry = (*ene_move_atan2)(task->Evx, task->Evz);
            return;

        case 5:
            break;
    }

    if (task->Edanser_side_index) {
        side_x = (*trig_sin)(parent_model->ry + 0x100) * 16.6;
        side_z = (*trig_cos)(parent_model->ry + 0x100) * 16.6;
        (*ene_move_to_point_xz)(task, parent_model->tx + side_x, parent_model->tz + side_z, 2.0f);
        obj->ry = parent_model->ry;
    }

    if (!task->Edanser_side_index) {
        side_x = (*trig_sin)(parent_model->ry + 0x300) * 16.6;
        side_z = (*trig_cos)(parent_model->ry + 0x300) * 16.6;
        (*ene_move_to_point_xz)(task, parent_model->tx + side_x, parent_model->tz + side_z, 5.0f);
        obj->ry = parent_model->ry;
    }
}

void danser_side_leave(Task *task, ObjSolid *obj)
{
    (*ene_util_turn_to_pl)(task, 8);

    if (!(task->Eflags_0c & ENE_STATE_IN_AIR)) {
        (*ene_move_chase_pl_xz)(task, ((unsigned int)task & 0x3FF) / 1023.0);
        danser_sound(obj);
        task->Evy += 3.0;
        obj->ry = (*ene_move_atan2)(task->Evx, task->Evz);
    }
}

void misosirru_init(Task *task, ObjSolid *obj)
{
    PRINTF(("misosirru gu\n"));
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE
                    | ENE_FLAG_STAGE_PUSH;
    task->Etype2 = 811;
    task->Ecol_mask = ENE_COL_GROUND | ENE_COL_WALL_FRONT | ENE_COL_WALL_LEFT | ENE_COL_WALL_RIGHT;
    (*ene_util_set_col_size)(task, 60, 30, 30, -30);

    switch (task->Esway_variant) {
        case 0:
            (*ene_util_set_model_scaled)(task, 1);
            break;
        case 1:
            (*ene_util_set_model_scaled)(task, 2);
            break;
        case 2:
            (*ene_util_set_model_scaled)(task, 3);
            break;
        case 3:
            (*ene_util_set_anim)(task, 5, 0.5f, 1);
            break;
    }

    task->Esway_phase_x = (*ene_util_rand)(20);
    task->Esway_phase_y = (*ene_util_rand)(20);
    task->Esway_phase_z = (*ene_util_rand)(20);
    (*tsk_chg)(misosirru_sway);
}

void misosirru_sway(Task *task, ObjSolid *obj)
{
    task->Evy = (*trig_cos)(g_ene_mgr.frame + (unsigned int)task) * 0.02;
    obj->rx += 2.0f - 4.0f * (*trig_sin)(task->Esway_phase_x * g_ene_mgr.frame);
    obj->ry += 2.0f - 4.0f * (*trig_sin)(task->Esway_phase_y * (g_ene_mgr.frame / 2));
    obj->rz += 2.0f - 4.0f * (*trig_cos)(task->Esway_phase_z * obj->ry);
    (*ene_move_steer_to_point)(task, 0.3f, task->Evy * 30.0f, task->Ehome_x, task->Ehome_z);
}
