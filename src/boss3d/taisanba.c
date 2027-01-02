/*
 * Author: Tomoharu Okutani
 */

#include "boss3d/taisanba.h"
#include "math_types.h"
#include "boss3d/boss3d.h"
#include "boss3d/boss3d_battle.h"
#include "boss3d/boss3d_util.h"
#include "boss3d/impact_atk.h"
#include "boss3d/taisanba_objs.h"
#include "sys/amem.h"
#include "sys/anime.h"
#include "sys/demo.h"
#include "sys/okutani.h"
#include "sys/scenario.h"
#include "sys/sd_location.h"
#include "sys/sd_main.h"
#include "sys/sys.h"
#include "sys/trig.h"
#include "sys/tsk.h"
#include "sys/vpak.h"
#include "files/enums.h"
#include "gfx/taisanba/taisanba.h"

// clang-format off

// <<<<< data >>>>>
Boss3dModelAnim g_taisanba_anim_swim = { (unsigned int)g_taisanba_anim_E28 + ANIME_KIND_ANIME, 19, FILE_TAISANBA };

Boss3dModelAnim g_taisanba_anim_turn = { (unsigned int)g_taisanba_anim_14D8 + ANIME_KIND_ANIME, 7, FILE_TAISANBA };

Boss3dModelAnim g_taisanba_anim_dash = { (unsigned int)g_taisanba_anim_1B88 + ANIME_KIND_ANIME, 7, FILE_TAISANBA };

Boss3dModelAnim g_taisanba_anim_idle = { (unsigned int)g_taisanba_anim_2578 + ANIME_KIND_ANIME, 24, FILE_TAISANBA };

Boss3dModelAnim g_taisanba_anim_surface = { (unsigned int)g_taisanba_anim_2E54 + ANIME_KIND_ANIME, 12, FILE_TAISANBA };

Boss3dModelAnim g_taisanba_anim_breach = { (unsigned int)g_taisanba_anim_3B44 + ANIME_KIND_ANIME, 25, FILE_TAISANBA };

Boss3dModelAnim g_taisanba_anim_club = { (unsigned int)g_taisanba_anim_42CC + ANIME_KIND_ANIME, 9, FILE_TAISANBA };

Boss3dModelAnim g_taisanba_anim_fire = { (unsigned int)g_taisanba_anim_4844 + ANIME_KIND_ANIME, 6, FILE_TAISANBA };

Boss3dModelAnim g_taisanba_anim_eye = { (unsigned int)g_taisanba_anim_4A8 + ANIME_KIND_ANIME, 8, FILE_TAISANBA };

Boss3dModelAnim g_taisanba_anim_twirl = { (unsigned int)g_taisanba_anim_4EE8 + ANIME_KIND_ANIME, 9, FILE_TAISANBA };

Boss3dModelAnim g_taisanba_anim_limp = { (unsigned int)g_taisanba_anim_5730 + ANIME_KIND_ANIME, 13, FILE_TAISANBA };

Boss3dModelAnim g_taisanba_anim_hurt = { (unsigned int)g_taisanba_anim_6270 + ANIME_KIND_ANIME, 19, FILE_TAISANBA };

Boss3dModelAnim g_taisanba_anim_hurt2 = { (unsigned int)g_taisanba_anim_6D98 + ANIME_KIND_ANIME, 19, FILE_TAISANBA };

Boss3dModelAnim g_taisanba_anim_hurt_hard = { (unsigned int)g_taisanba_anim_7420 + ANIME_KIND_ANIME, 9, FILE_TAISANBA };

Boss3dModelAnim g_taisanba_anim_tossed = { (unsigned int)g_taisanba_anim_7E28 + ANIME_KIND_ANIME, 15, FILE_TAISANBA };

Boss3dModelAnim g_taisanba_anim_rise = { (unsigned int)g_taisanba_anim_853C + ANIME_KIND_ANIME, 14, FILE_TAISANBA };

// <<<<< bss >>>>>
TaisanbaWork *g_taisanba_work;
// clang-format on

void taisanba_init(Task *task, ObjSolid *obj)
{
    ObjSolid *model;

    model = okutani_add_solid(task, (unsigned int)g_taisanba_anim_E28 + ANIME_KIND_ANIME,
                              g_impact_atk_fog_dl, 0.0f, -100.0f, -500.0f, 0, 0, 0, 0.3f, 0.3f,
                              0.3f, FILE_TAISANBA, 0);
    model->cull = 0;
    boss3D_all_work->boss_model = model;

    task->BSpart_id = 90;
    task->hit_flags = HIT_FLAG_HITTABLE;
    task->width = 200;
    task->height = 500;
    task->offset_y = 0;

    taisanba_set_target(task);
    task->BSbuf00U = 0;
    task->BSbuf01U = 0;
    task->BSbuf02I = 0;
    task->BSbuf03I = 0;
    task->BSboss_phase = 0;

    if (g_sys->demo_mode == DEMO_MODE_STAFF_ROLL) {
        task->BSboss_wait = 0;
    } else {
        task->BSboss_wait = 100;
    }

    task->AT_COUNT = 0;
    task->BStaisanba_atk_kind = TAISANBA_ATK_NONE;
    task->BSboss_reaction = BOSS_REACTION_NONE;
    task->BSboss_holder = NULL;
    task->DMG_count = 0;

    boss3d_util_anim_set(model, &g_taisanba_anim_idle);
    taisanba_drift_create(task);
    taisanba_set_guard_demo();
    tsk_chg(taisanba_intro_hide);
}

void taisanba_intro_hide(Task *task, ObjSolid *obj)
{
    g_taisanba_work->bubbles_off = 1;
    obj->hidden = 1;
    taisanba_set_guard_demo();
    obj->tx = 500.0f;
    obj->ty = -100.0f;
    obj->tz = -300.0f;

    if (boss3D_all_work->demo_phase == 1) {
        obj->rx = 0;
        obj->ry = 0x300;
        obj->rz = 0;
        task->BSvx = -6.0f;
        obj->hidden = 0;
        tsk_chg(taisanba_intro_swim);
    }
}

void taisanba_intro_swim(Task *task, ObjSolid *obj)
{
    taisanba_bubbles(task);
    boss3d_util_task_anim_loop(task, 40.0f);
    boss3d_util_move_x(task);

    if (boss3D_all_work->demo_phase == 2) {
        boss3d_util_task_anim_set(task, &g_taisanba_anim_swim);
        obj->rx = 0;
        obj->ry = 0;
        obj->rz = 0;
        obj->tx = 0.0f;
        obj->ty = -500.0f;
        obj->tz = -500.0f;

        task->BSvx = 0.0f;
        task->BSvy = 5.0f;
        tsk_chg(taisanba_intro_leap);
    }
}

void taisanba_intro_leap(Task *task, ObjSolid *obj)
{
    float level;

    if (boss3D_all_work->demo_phase == 3) {
        boss3d_util_task_anim_loop(task, 40.0f);
        boss3d_util_move_y(task);

        level = taisanba_get_water_level() - 450.0f * obj->sy;
        if (level <= obj->ty) {
            SdSet2(0x12F);
            taisanba_splash(task, 0.8f, 0.6f, 0.4f);
            tsk_chg(taisanba_intro_fall);
        }
    }
}

void taisanba_intro_fall(Task *task, ObjSolid *obj)
{
    float level = taisanba_get_water_level() - 200.0f * obj->sy;

    boss3d_util_task_anim_loop(task, 40.0f);
    boss3d_util_fall(task, -0.1f);

    if (task->BSvy <= 0.0f && obj->ty <= level) {
        boss3D_all_work->demo_phase = 4;
        scTalkStart(SC_BOSSNAME_666);
        taisanba_splash(task, 0.7f, 0.5f, 0.3f);
        tsk_chg(taisanba_intro_float);
    }
}

void taisanba_intro_float(Task *task, ObjSolid *obj)
{
    float target;

    boss3d_util_task_anim_loop(task, 40.0f);
    target = taisanba_get_water_level() - 200.0f * obj->sy;
    boss3d_util_swing_y(task, target, 0.02f, 0.4f);

    if (boss3D_all_work->demo_phase == 5) {
        obj->header.pri = 5;
        boss3d_util_task_anim_set(task, &g_taisanba_anim_fire);
        tsk_chg(taisanba_intro_roar);
    }
}

void taisanba_intro_roar(Task *task, ObjSolid *obj)
{
    if (boss3d_util_task_anim_play(task, 80.0f) == 0.0f) {
        task->BStimer = 30;
        tsk_chg(taisanba_intro_end);
    }

    if (boss3d_util_anim_has_passed(obj, 80.0f, 4.0f)) {
        SdSet2(0x153);
    }
}

void taisanba_intro_end(Task *task, ObjSolid *obj)
{
    if (--task->BStimer < 0) {
        boss3d_util_task_anim_play(task, -50.0f);
    }
}

void taisanba_fight_start(Task *task, ObjSolid *obj)
{
    obj->header.pri = 5;
    obj->hidden = 0;
    boss3d_util_task_anim_set(task, &g_taisanba_anim_swim);
    tsk_chg(taisanba_fight_settle);
}

void taisanba_fight_settle(Task *task, ObjSolid *obj)
{
    boss3d_util_task_anim_play(task, 40.0f);

    if (taisanba_float(task)) {
        tsk_chg(taisanba_fight_ready);
    }
}

void taisanba_fight_ready(Task *task, ObjSolid *obj)
{
    boss3d_util_task_anim_play(task, 40.0f);
    taisanba_float_to(task, 0.02f, 0.4f);

    if (boss3D_all_work->demo_lock == 0) {
        taisanba_to_main(task);
    }
}

void taisanba_defeat_wait(Task *task, ObjSolid *obj)
{
    taisanba_set_target(task);
    taisanba_bubbles(task);
    taisanba_set_guard_demo();
}

void taisanba_defeat_start(Task *task, ObjSolid *obj)
{
    taisanba_set_target(task);
    taisanba_bubbles(task);
    taisanba_set_guard_demo();
    tsk_chg(taisanba_defeat_sink);
}

void taisanba_defeat_sink(Task *task, ObjSolid *obj)
{
    taisanba_bubbles(task);

    if (boss3d_util_anim_play(obj, -300.0f) == 0.0f) {
        boss3d_util_task_anim_set(task, &g_taisanba_anim_limp);
        SdSet2(0x4A);
        impact_atk_ring_create(task, obj->tx, obj->ty + 50.0f, obj->tz);
        impact_atk_swell_create(1, obj->tx, obj->ty, obj->tz);
        vpak_set_duration(0, 120);
        vpak_action(0, VPAK_START, 0xAAAAAAAA);
        task->BStimer = 120;
        task->BStimer2 = 0;
        tsk_chg(taisanba_defeat_burn);
    }

    obj->ty += 1.0f;
}

void taisanba_defeat_burn(Task *task, ObjSolid *obj)
{
    if (--task->BStimer2 <= 0) {
        SdSet2(0x276);
        task->BStimer2 = okutani_rand(800) / 100 + 7;
    }

    impact_atk_effect_scatter_create(task, IMPACT_ATK_SCATTER_EXPLOSION, 1.0f, 1.0f, obj->tx,
                                     obj->ty + 50.0f, obj->tz, 100.0f, 80.0f, 80.0f);
    taisanba_bubbles(task);

    if (obj->rx < 0x100) {
        boss3d_util_task_anim_loop(task, 60.0f);
    }
    if (--task->BStimer == 1) {
        boss3D_all_work->demo_phase = 1;
    }

    if (task->BStimer == 0) {
        tsk_chg(taisanba_defeat_rise);
        PRINTF(("MOGU MOGU MOGU MOGU SET!!!!!!!\n"));
        vpak_set_duration(0, 3000);
        vpak_action(0, VPAK_START, 0x11111111);
    }
}

void taisanba_defeat_rise(Task *task, ObjSolid *obj)
{
    ObjSolid *model = obj;

    model->rx = 0;
    model->ry = 0;
    model->rz = 0;
    model->ty = -136.0f;
    model->tx = 0.0f;
    model->tz = -500.0f;

    task->BSvx = 0.0f;
    task->BSvy = 0.4f;
    task->BSvz = 0.0f;

    boss3d_util_task_anim_set(task, &g_taisanba_anim_rise);
    PRINTF(("MOGU MOGU MOGU MOGU AAAAAAAA!\n"));
    tsk_chg(taisanba_defeat_float);
}

void taisanba_defeat_float(Task *task, ObjSolid *obj)
{
    taisanba_bubbles(task);
    boss3d_util_task_anim_play(task, 80.0f);
    boss3d_util_swing_y(task, -135.0f, 0.02f, 0.4f);

    if (boss3D_all_work->demo_phase == 2) {
        vpak_set_duration(0, 100);
        vpak_action(0, VPAK_START, 0x33333333);
        boss3d_util_anim_set(obj, &g_taisanba_anim_tossed);
        task->BSvy = 7.0f;
        task->BSvz = -3.0f;
        SdSetPosVol(0x153, 0x40, 0xC0);
        PRINTF(("MOGU MOGU MOGU MOGU BBBBBBB!\n"));
        tsk_chg(taisanba_defeat_leap);
    }
}

void taisanba_defeat_leap(Task *task, ObjSolid *obj)
{
    taisanba_bubbles(task);

    if (0.0f <= task->BSvy) {
        obj->time += obj->Oseg_frames / 80.0;

        if (4.0 <= obj->time) {
            obj->time = 4.0f;
        }
    } else {
        obj->time += obj->Oseg_frames / 120.0;

        if (6.0 <= obj->time) {
            obj->time = 6.0f;
        }
    }

    PRINTF(("JAMP FLAG = %d, sld->ty = %f, D->BSvy = %f\n", boss3D_all_work->demo_phase, obj->ty,
            task->BSvy));
    boss3d_util_move_z(task);
    boss3d_util_fall(task, -0.15f);

    if (obj->ty <= -200.0f) {
        boss3D_all_work->demo_phase = 3;
        PRINTF(("TAISANBA GYORAI SET !!!!!!!!\n"));
        impact_atk_effect_fly_create(task, 4.0f, 29, IMPACT_ATK_FLY_SMOKE_BLUE, obj->sx * 6.0f,
                                     obj->tx, obj->ty + 60.0f, obj->tz);
        impact_atk_effect_fly_create(task, 4.0f, 30, IMPACT_ATK_FLY_SMOKE_BLUE, obj->sx * 6.0f,
                                     obj->tx, obj->ty + 60.0f, obj->tz);
        impact_atk_effect_fly_create(task, 4.0f, 31, IMPACT_ATK_FLY_SMOKE_BLUE, obj->sx * 6.0f,
                                     obj->tx, obj->ty + 60.0f, obj->tz);
        impact_atk_effect_fly_create(task, 4.0f, 32, IMPACT_ATK_FLY_SMOKE_BLUE, obj->sx * 6.0f,
                                     obj->tx, obj->ty + 60.0f, obj->tz);
        impact_atk_effect_fly_create(task, 4.0f, 33, IMPACT_ATK_FLY_SMOKE_BLUE, obj->sx * 6.0f,
                                     obj->tx, obj->ty + 60.0f, obj->tz);
        impact_atk_effect_fly_create(task, 4.0f, 34, IMPACT_ATK_FLY_SMOKE_BLUE, obj->sx * 6.0f,
                                     obj->tx, obj->ty + 60.0f, obj->tz);
        impact_atk_effect_fly_create(task, 4.0f, 35, IMPACT_ATK_FLY_SMOKE_BLUE, obj->sx * 6.0f,
                                     obj->tx, obj->ty + 60.0f, obj->tz);
        impact_atk_effect_fly_create(task, 4.0f, 36, IMPACT_ATK_FLY_SMOKE_BLUE, obj->sx * 6.0f,
                                     obj->tx, obj->ty + 60.0f, obj->tz);
        impact_atk_effect_fly_create(task, 3.0f, 0, IMPACT_ATK_FLY_SMOKE_BLUE, obj->sx * 7.0f,
                                     obj->tx, obj->ty + 60.0f, obj->tz);

        PRINTF(("TAI MARUPOSI sld->tz = %f, sld->tx = %f\n", obj->tz, obj->tx));
        tsk_chg(boss3D_TAISANBA_down1_tsk);
    }
}

void boss3D_TAISANBA_down1_tsk(Task *task, ObjSolid *obj)
{
    PRINTF(("boss3D_TAISANBA_down1_tsk END END END!!!! \n"));
}

void taisanba_victory_start(Task *task, ObjSolid *obj)
{
    taisanba_set_target(task);
    taisanba_set_guard_demo();
    task->BSboss_reaction = BOSS_REACTION_NONE;
    task->BStaisanba_atk_kind = TAISANBA_ATK_NONE;
    boss3d_util_task_anim_set(task, &g_taisanba_anim_idle);
    okutani_set_vel_to(5.0f, 0.0f, 0.0f, -500.0f, task);
    tsk_chg(taisanba_victory_return);
}

void taisanba_victory_return(Task *task, ObjSolid *obj)
{
    unsigned char there = 0;

    boss3d_util_anim_loop(obj, 40.0f);
    taisanba_bubbles(task);
    boss3d_util_steer_to(0.0f, 0.0f, -500.0f, task, 16);
    boss3d_util_move_head(task);
    okutani_turn_solid_to(0.0f, 0.0f, -500.0f, obj);
    boss3d_util_turn_rz(task, 0, 8);

    if (-5.0f <= obj->tx && obj->tx <= 5.0f) {
        there++;
    }
    if (-5.0f <= obj->ty && obj->ty <= 5.0f) {
        there++;
    }
    if (-505.0f <= obj->tz && obj->tz <= -495.0f) {
        there++;
    }

    if (there == 3) {
        boss3d_util_task_anim_set(task, &g_taisanba_anim_dash);
        tsk_chg(taisanba_victory_turn);
    }
}

void taisanba_victory_turn(Task *task, ObjSolid *obj)
{
    taisanba_bubbles(task);
    boss3d_util_turn_rz(task, 0, 8);

    if (boss3d_util_turn_to(0.0f, 0.0f, 0.0f, task, 10)
        && boss3d_util_anim_play(obj, 50.0f) == 0.0f) {
        boss3d_util_task_anim_set(task, &g_taisanba_anim_swim);
        tsk_chg(taisanba_victory_settle);
    }
}

void taisanba_victory_settle(Task *task, ObjSolid *obj)
{
    boss3d_util_anim_loop(obj, 40.0f);
    taisanba_bubbles(task);
    boss3d_util_turn_rz(task, 0, 8);

    if (taisanba_float(task)) {
        boss3d_util_task_anim_set(task, &g_taisanba_anim_twirl);
        tsk_chg(taisanba_victory_idle);
    }
}

void taisanba_victory_idle(Task *task, ObjSolid *obj)
{
    taisanba_bubbles(task);
    boss3d_util_anim_play(obj, 40.0f);
}

void taisanba_surface_start(Task *task, ObjSolid *obj)
{
    taisanba_set_target(task);
    boss3d_util_anim_loop(obj, 40.0f);

    if (taisanba_float(task)) {
        task->BStimer = 0;
        tsk_chg(taisanba_surface_settle);
    }
}

void taisanba_surface_settle(Task *task, ObjSolid *obj)
{
    boss3d_util_anim_loop(obj, 40.0f);
    taisanba_float_to(task, 0.02f, 0.4f);

    if (--task->BStimer <= 0) {
        taisanba_set_guard_atk();
        tsk_chg(taisanba_surface_main);
    }
}

void taisanba_deep_start(Task *task, ObjSolid *obj)
{
    taisanba_set_target(task);
    task->BSvy = 8.0f;
    taisanba_bubbles(task);

    if (boss3d_util_move_y_to(task, -110.0f)) {
        task->BStimer = 2;
        tsk_chg(taisanba_deep_settle);
    }
}

void taisanba_deep_settle(Task *task, ObjSolid *obj)
{
    boss3d_util_anim_loop(obj, 40.0f);
    taisanba_float_to(task, 0.02f, 0.4f);

    if (--task->BStimer <= 0) {
        tsk_chg(taisanba_deep_turn);
    }
}

void taisanba_to_main(Task *task)
{
    task->BStaisanba_atk_kind = TAISANBA_ATK_NONE;
    task->BSboss_reaction = BOSS_REACTION_NONE;
    taisanba_set_guard_normal();
    taisanba_set_target(task);
    boss3d_util_task_anim_set(task, &g_taisanba_anim_swim);

    if (taisanba_is_underwater() == 0) {
        tsk_chg_for(task, taisanba_surface_start);
    } else {
        tsk_chg_for(task, taisanba_deep_start);
    }
}

void taisanba_unused_rise(Task *task, ObjSolid *obj)
{
    taisanba_set_target(task);
    boss3d_util_task_anim_set(task, &g_taisanba_anim_turn);
    task->BSvy = 1.0f;
    tsk_chg(taisanba_unused_rise_main);
}

void taisanba_unused_rise_main(Task *task, ObjSolid *obj)
{
    task->BSvy -= 0.2;
    boss3d_util_clamp_abs(&task->BSvy, 1.0f);
    boss3d_util_move_y(task);

    if (boss3d_util_anim_play(obj, 50.0f) == 0.0f) {
        taisanba_swim_start(task, 100);
    }
}

void taisanba_swim_start(Task *task, int time)
{
    ObjSolid *model;

    taisanba_set_guard_normal();
    taisanba_set_target(task);
    model = (ObjSolid *)task->obj_head;
    boss3d_util_task_anim_set(task, &g_taisanba_anim_idle);
    task->BSvx = trig_sin(model->ry) * 5.0;
    task->BSvz = trig_cos(model->ry) * 5.0;

    if (model->tx >= 450.0f) {
        task->BSswim_x = -500.0f;
    } else if (model->tx <= -450.0f) {
        task->BSswim_x = 500.0f;
    } else if (okutani_rand(100) <= 50) {
        task->BSswim_x = 500.0f;
    } else {
        task->BSswim_x = -500.0f;
    }

    task->BSswim_z = okutani_rand(200) - 600;
    task->BStimer = time;
    tsk_chg_for(task, taisanba_swim);
}

void taisanba_swim(Task *task, ObjSolid *obj)
{
    float depth;

    boss3d_util_anim_loop(obj, 40.0f);
    taisanba_bubbles(task);
    boss3d_util_steer_xz_to(task->BSswim_x, task->BSswim_z, task, 24);
    depth = taisanba_get_water_level() - 430.0f * obj->sy;
    boss3d_util_swing_y(task, depth, 0.02f, 0.4f);
    boss3d_util_move_head_xz(task);

    obj->rx = 0;
    obj->ry = okutani_yaw_to(task->BSvx, task->BSvz, 0.0f, 0.0f);
    obj->rz = 0;

    if (obj->tx >= 450.0f && task->BSswim_x > 0.0f) {
        task->BSswim_x = -500.0f;
        task->BSswim_z = okutani_rand(200) - 600;
    }

    if (obj->tx <= -450.0f && task->BSswim_x < 0.0f) {
        task->BSswim_x = 500.0f;
        task->BSswim_z = okutani_rand(200) - 600;
    }

    taisanba_surface_think(task);

    if (boss3d_util_get_oil_2() <= 200) {
        taisanba_set_guard_demo();
        boss3D_all_work->no_damage = 1;
        tsk_chg(taisanba_sink_start);
    } else if (boss3d_util_get_boss_hp_2() <= 1200) {
        taisanba_set_guard_demo();
        boss3D_all_work->no_damage = 1;
        tsk_chg(taisanba_sink_start);
    } else if (--task->BStimer <= 0) {
        tsk_chg(taisanba_submerge);
    }
}

void taisanba_unused_sink(Task *task, ObjSolid *obj)
{
    boss3d_util_task_anim_set(task, &g_taisanba_anim_dash);
    task->BSvy = 0.0f;
    tsk_chg(taisanba_unused_sink_main);
}

void taisanba_unused_sink_main(Task *task, ObjSolid *obj)
{
    task->BSvy += 0.2;
    boss3d_util_clamp_abs(&task->BSvy, 1.0f);
    boss3d_util_move_y(task);

    if (boss3d_util_anim_play(obj, 50.0f) == 0.0f) {
        taisanba_to_main(task);
    }
}

void taisanba_surface_main(Task *task, ObjSolid *obj)
{
    ObjSolid *boss_model = (ObjSolid *)boss3D_all_work->BOSS_MAIN->obj_head;
    ObjSolid *impact_model = (ObjSolid *)boss3D_all_work->impact_task->obj_head;

    if (okutani_solid_dist_xz(boss_model, impact_model) <= 400.0f) {
        taisanba_set_guard_atk();
        task->BSvx = task->BSvz = 0.0f;
        task->BSvy = obj->ty;
        okutani_calc_vel_to(8.0f, obj->tx, obj->ty, obj->tz, &task->BSvx, &task->BSvy, &task->BSvz);
        tsk_chg(taisanba_flee);
    } else {
        taisanba_set_guard_atk();
        boss3d_util_task_anim_set(task, &g_taisanba_anim_surface);
        task->BSvy = 2.0f;
        task->BSvx = trig_sin(obj->ry) * 1.0;
        task->BSvz = trig_cos(obj->ry) * 1.0;
        tsk_chg(taisanba_surface_dive);
    }
}

void taisanba_flee(Task *task, ObjSolid *obj)
{
    ObjSolid *boss_model = (ObjSolid *)boss3D_all_work->BOSS_MAIN->obj_head;
    ObjSolid *impact_model = (ObjSolid *)boss3D_all_work->impact_task->obj_head;

    boss3d_util_turn_ry(task, okutani_yaw_to(task->BSvx, task->BSvz, 0.0f, 0.0f), 32);
    boss3d_util_move_head_xz(task);

    if (okutani_solid_dist_xz(boss_model, impact_model) >= 400.0f) {
        taisanba_set_guard_atk();
        boss3d_util_task_anim_set(task, &g_taisanba_anim_surface);
        task->BSvy = 2.0f;
        task->BSvx = trig_sin(obj->ry) * 1.0;
        task->BSvz = trig_cos(obj->ry) * 1.0;
        tsk_chg(taisanba_surface_dive);
    }
}

void taisanba_surface_dive(Task *task, ObjSolid *obj)
{
    float height;

    boss3d_util_fall(task, -0.1f);
    boss3d_util_move_head_xz(task);
    boss3d_util_anim_play(obj, 100.0f);

    if (obj->time >= 9.0) {
        obj->time = 9.0f;
    }

    if (boss3d_util_anim_has_passed(obj, 100.0f, 6.0f)) {
        sd_location_play_solid_range(0x283, &boss3D_all_work->view, obj, 1500.0f);
        taisanba_splash(task, 0.3f, 0.2f, 0.1f);
    }

    height = taisanba_get_water_level() - 430.0f * obj->sy;
    if (obj->ty < height) {
        tsk_chg(taisanba_surface_dive_end);
    }
}

void taisanba_surface_dive_end(Task *task, ObjSolid *obj)
{
    unsigned char frame;

    taisanba_bubbles(task);
    frame = boss3d_util_anim_play(obj, 100.0f);
    task->BSvy += 0.05;

    if (task->BSvy >= 0.0f) {
        task->BSvy = 0.0f;
    }

    boss3d_util_move_head(task);

    if (frame == 0 && task->BSvy == 0.0f) {
        taisanba_set_guard_normal();
        taisanba_swim_start(task, 50);
    }
}

void taisanba_submerge(Task *task, ObjSolid *obj)
{
    float height;

    taisanba_bubbles(task);
    boss3d_util_anim_loop(obj, 40.0f);
    height = taisanba_get_water_level() - 560.0f * obj->sy;
    task->BSvy = -2.0f;
    boss3d_util_move_head(task);

    if (obj->ty < height) {
        tsk_chg(taisanba_breach_start);
    }
}

void taisanba_breach_start(Task *task, ObjSolid *obj)
{
    taisanba_bubbles(task);
    boss3d_util_task_anim_set(task, &g_taisanba_anim_breach);
    task->BSvy = 9.0f;
    task->BSvx = trig_sin(obj->ry) * 3.0;
    task->BSvz = trig_cos(obj->ry) * 3.0;
    tsk_chg(taisanba_breach_rise);
}

void taisanba_breach_rise(Task *task, ObjSolid *obj)
{
    taisanba_bubbles(task);
    boss3d_util_move_head(task);

    if (taisanba_is_above_water(task, 350.0f * obj->sy)) {
        sd_location_play_solid_range(0x281, &boss3D_all_work->view, obj, 1500.0f);
        taisanba_splash(task, 0.5f, 0.4f, 0.3f);
        tsk_chg(taisanba_breach_fall);
    }
}

void taisanba_breach_fall(Task *task, ObjSolid *obj)
{
    boss3d_util_fall(task, -0.2f);
    boss3d_util_move_head_xz(task);

    if (task->BSvy < 1.0f) {
        boss3d_util_anim_play(obj, 60.0f);

        if (obj->time >= 12.0) {
            obj->time = 12.0f;
        }

        if (!taisanba_is_above_water(task, obj->sy * 200.0f)) {
            sd_location_play_solid_range(0x282, &boss3D_all_work->view, obj, 1500.0f);
            taisanba_splash(task, 0.7f, 0.5f, 0.3f);
            tsk_chg(taisanba_breach_land);
        }
    }
}

void taisanba_breach_land(Task *task, ObjSolid *obj)
{
    unsigned char done = 0;

    taisanba_bubbles(task);
    boss3d_util_anim_play(obj, 100.0f);

    if (obj->time >= 18.0) {
        obj->time = 18.0f;
        done = 1;
    }

    task->BSvy += 0.2;

    if (task->BSvy >= 0.0f) {
        task->BSvy = 0.0f;
        done++;
    }

    boss3d_util_move_head(task);

    if (done == 2) {
        taisanba_swim_start(task, 50);
    }
}

void taisanba_deep_turn(Task *task, ObjSolid *obj)
{
    taisanba_set_target(task);
    taisanba_bubbles(task);
    boss3d_util_task_anim_set(task, &g_taisanba_anim_turn);
    tsk_chg(taisanba_deep_wait);
}

void taisanba_deep_wait(Task *task, ObjSolid *obj)
{
    taisanba_bubbles(task);

    if (boss3d_util_anim_play(obj, 50.0f) == 0.0f) {
        taisanba_deep_swim_start(task, 100, 8.0f);
    }
}

void taisanba_deep_swim_start(Task *task, int time, float speed)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    boss3d_util_task_anim_set(task, &g_taisanba_anim_idle);
    task->BSvx = trig_sin(model->ry) * speed;
    task->BSvz = trig_cos(model->ry) * speed;
    taisanba_set_target(task);

    if (model->tx > 0.0f) {
        task->BSswim_x = -100 - okutani_rand(500);
        task->BSswim_y = okutani_rand(140) - 110;
        task->BSswim_z = -200 - okutani_rand(600);
    } else {
        task->BSswim_x = okutani_rand(500) + 100;
        task->BSswim_y = okutani_rand(140) - 110;
        task->BSswim_z = -200 - okutani_rand(600);
    }

    task->BStimer = time;
    sd_location_play_solid_range(0x280, &boss3D_all_work->view, model, 1500.0f);
    tsk_chg_for(task, taisanba_deep_swim);
}

void taisanba_deep_swim(Task *task, ObjSolid *obj)
{
    boss3d_util_anim_loop(obj, 40.0f);
    taisanba_bubbles(task);
    boss3d_util_steer_to(task->BSswim_x, task->BSswim_y, task->BSswim_z, task, 32);
    boss3d_util_move_head(task);
    okutani_pitch_yaw_to(task->BSvx, task->BSvy, task->BSvz, 0.0f, 0.0f, 0.0f, &obj->rx, &obj->ry);

    if (task->BSswim_x < obj->tx && task->BSswim_x > 0.0f) {
        task->BSswim_x = -100 - okutani_rand(400);
        task->BSswim_y = okutani_rand(140) - 110;
        task->BSswim_z = -200 - okutani_rand(600);
    } else if (obj->tx < task->BSswim_x && task->BSswim_x < 0.0f) {
        task->BSswim_x = okutani_rand(400) + 100;
        task->BSswim_y = okutani_rand(140) - 110;
        task->BSswim_z = -200 - okutani_rand(600);
    }

    taisanba_deep_think(task);
}

void taisanba_unused_sink_2(Task *task, ObjSolid *obj)
{
    taisanba_bubbles(task);
    boss3d_util_task_anim_set(task, &g_taisanba_anim_dash);
    task->BSvy = 1.0f;
    tsk_chg(taisanba_unused_sink_main);
}

void taisanba_unused_rise_2(Task *task, ObjSolid *obj)
{
    taisanba_bubbles(task);
    boss3d_util_move_y(task);

    if (boss3d_util_anim_play(obj, 50.0f) == 0.0f) {
        taisanba_to_main(task);
    }
}

void taisanba_sink_start(Task *task, ObjSolid *obj)
{
    task->BSvx = 0.0f;
    task->BSvy = 0.0f;
    task->BSvz = -10.0f;
    taisanba_set_guard_demo();
    taisanba_set_target(task);
    tsk_chg(taisanba_sink);
}

void taisanba_sink(Task *task, ObjSolid *obj)
{
    float surface;
    Boss3dStage *stage = &boss3D_all_work->stage;

    surface = taisanba_get_water_level();

    if (obj->tz > -2000.0f) {
        boss3d_util_anim_loop(obj, 40.0f);
        taisanba_bubbles(task);
        boss3d_util_steer_to(0.0f, -400.0f + surface, -2000.0f, task, 32);
        boss3d_util_move_head(task);
        okutani_pitch_yaw_to(task->BSvx, task->BSvy, task->BSvz, 0.0f, 0.0f, 0.0f, &obj->rx,
                             &obj->ry);
    } else {
        obj->tz = -2000.0f;
        obj->rx = obj->ry = obj->rz = 0;
        obj->ty = -400.0f + surface;
        obj->hidden = 1;
        obj->tx = 0.0f;
    }

    taisanba_objs_bubbles_for(40);
    stage->vel.y = 1.0f;

    if (stage->y >= 400.0) {
        SdSet2(0x131);
        vpak_set_duration(0, 100);
        vpak_action(0, VPAK_START, 0xA0A0A0A0);

        impact_atk_effect_fly_create(task, 0.3f, 0, IMPACT_ATK_FLY_SMOKE_BLUE, 0.5f, 0.0f, -10.0f,
                                     -30.0f);
        impact_atk_effect_fly_create(task, 0.3f, 0, IMPACT_ATK_FLY_SMOKE_BLUE, 0.5f, 10.0f, -10.0f,
                                     -25.0f);
        impact_atk_effect_fly_create(task, 0.3f, 0, IMPACT_ATK_FLY_SMOKE_BLUE, 0.5f, -10.0f, -10.0f,
                                     -25.0f);
        impact_atk_effect_fly_create(task, 0.3f, 0, IMPACT_ATK_FLY_SMOKE_BLUE, 0.5f, 20.0f, -10.0f,
                                     -20.0f);
        impact_atk_effect_fly_create(task, 0.3f, 0, IMPACT_ATK_FLY_SMOKE_BLUE, 0.5f, -20.0f, -10.0f,
                                     -20.0f);

        boss3D_all_work->no_damage = 0;
        okutani_set_vel_to(20.0f, 0.0f, obj->sy * -230.0, 0.0f, task);
        okutani_pitch_yaw_to(task->BSvx, task->BSvy, task->BSvz, 0.0f, 0.0f, 0.0f, &obj->rx,
                             &obj->ry);
        obj->hidden = 0;
        taisanba_set_guard_atk();
        taisanba_headbutt_create();
        task->BStaisanba_atk_kind = TAISANBA_ATK_HEADBUTT;
        tsk_chg(taisanba_headbutt);
    }
}

void taisanba_nop(Task *task, ObjSolid *obj) {}

void taisanba_surface_think(Task *task)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    if (--task->BSboss_wait <= 0 && model->tz < -100.0f) {
        if (g_sys->demo_mode == DEMO_MODE_STAFF_ROLL) {
            taisanba_script_demo(task);
        } else {
            taisanba_script_0(task);
        }
    }
}

void taisanba_deep_think(Task *task)
{
    if (--task->BSboss_wait <= 0) {
        taisanba_script_1(task);
    }
}

void taisanba_circle_think(Task *task)
{
    if (--task->BSboss_wait <= 0) {
        taisanba_script_2(task);
    }
}

void taisanba_script_demo(Task *task)
{
    switch (task->AT_COUNT) {
        case 0:
            taisanba_set_atk(task, TAISANBA_ATK_CLUB, 80);
            break;
        case 1:
        default:
            taisanba_set_atk(task, TAISANBA_ATK_CLUB, 80);
            task->AT_COUNT = 0;
            break;
    }
}

void taisanba_script_0(Task *task)
{
    switch (task->AT_COUNT) {
        case 0:
            taisanba_set_atk(task, TAISANBA_ATK_MARBLE, 20);
            break;
        case 1:
            taisanba_set_atk(task, TAISANBA_ATK_MARBLE, 60);
            break;
        case 2:
            taisanba_set_atk(task, TAISANBA_ATK_CLUB, 60);
            break;
        case 3:
            taisanba_set_atk(task, TAISANBA_ATK_TAI, 80);
            break;
        case 4:
            taisanba_set_atk(task, TAISANBA_ATK_CLUB, 80);
            break;
        case 5:
            taisanba_set_atk(task, TAISANBA_ATK_TAI, 80);
            break;
        case 6:
            taisanba_set_atk(task, TAISANBA_ATK_MARBLE, 20);
            break;
        case 7:
            taisanba_set_atk(task, TAISANBA_ATK_MARBLE, 100);
            break;
        case 8:
            taisanba_set_atk(task, TAISANBA_ATK_CLUB, 100);
            break;
        case 9:
            taisanba_set_atk(task, TAISANBA_ATK_CLUB, 80);
            break;
        case 10:
            taisanba_set_atk(task, TAISANBA_ATK_TAI, 100);
            break;
        case 11:
            taisanba_set_atk(task, TAISANBA_ATK_TAI, 20);
            break;
        case 12:
        default:
            taisanba_set_atk(task, TAISANBA_ATK_CLUB, 100);
            task->AT_COUNT = 0;
            break;
    }
}

void taisanba_script_1(Task *task)
{
    switch (task->AT_COUNT) {
        case 0:
            taisanba_set_atk(task, TAISANBA_ATK_SPIN, 20);
            break;
        case 1:
            taisanba_set_atk(task, TAISANBA_ATK_DEEP_MARBLE, 80);
            break;
        case 2:
            taisanba_set_atk(task, TAISANBA_ATK_DEEP_CLUB, 10);
            break;
        case 3:
            taisanba_set_atk(task, TAISANBA_ATK_SPIN, 10);
            break;
        case 4:
            taisanba_set_atk(task, TAISANBA_ATK_HEADBUTT, 10);
            break;
        case 5:
            taisanba_set_atk(task, TAISANBA_ATK_SPIN, 10);
            break;
        case 6:
            taisanba_set_atk(task, TAISANBA_ATK_DEEP_CLUB, 10);
            break;
        case 7:
            taisanba_set_atk(task, TAISANBA_ATK_HEADBUTT, 10);
            break;
        case 8:
            taisanba_set_atk(task, TAISANBA_ATK_SPIN, 20);
            break;
        case 9:
            taisanba_set_atk(task, TAISANBA_ATK_DEEP_MARBLE, 10);
            break;
        case 10:
        default:
            taisanba_set_atk(task, TAISANBA_ATK_HEADBUTT, 10);
            task->AT_COUNT = 0;
            break;
    }
}

void taisanba_script_2(Task *task)
{
    switch (task->AT_COUNT) {
        case 0:
            taisanba_set_atk(task, TAISANBA_ATK_CIRCLE_MARBLE, 10);
            break;
        case 1:
            taisanba_set_atk(task, TAISANBA_ATK_CIRCLE_MARBLE, 10);
            break;
        case 2:
            taisanba_set_atk(task, TAISANBA_ATK_CIRCLE_MARBLE, 10);
            break;
        case 3:
            taisanba_set_atk(task, TAISANBA_ATK_CIRCLE_MARBLE, 10);
            break;
        case 4:
            taisanba_set_atk(task, TAISANBA_ATK_CIRCLE_MARBLE, 80);
            break;
        case 5:
            taisanba_set_atk(task, TAISANBA_ATK_EYE, 80);
            break;
        case 6:
            taisanba_set_atk(task, TAISANBA_ATK_CIRCLE_MARBLE, 10);
            break;
        case 7:
            taisanba_set_atk(task, TAISANBA_ATK_CIRCLE_MARBLE, 10);
            break;
        case 8:
            taisanba_set_atk(task, TAISANBA_ATK_CIRCLE_MARBLE, 10);
            break;
        case 9:
            taisanba_set_atk(task, TAISANBA_ATK_CIRCLE_MARBLE, 10);
            break;
        case 10:
        default:
            taisanba_set_atk(task, TAISANBA_ATK_CIRCLE_MARBLE, 80);
            break;
    }
}

void taisanba_set_atk(Task *task, unsigned char attack, int delay)
{
    task->BSboss_wait = delay;
    task->AT_COUNT++;
    task->BStaisanba_atk_kind = attack;

    switch (attack) {
        case TAISANBA_ATK_NONE:
        default:
            task->BStaisanba_atk_kind = TAISANBA_ATK_NONE;
            task->BSboss_wait = 10;
            break;
        case TAISANBA_ATK_MARBLE:
            tsk_chg_for(task, taisanba_marble_start);
            break;
        case TAISANBA_ATK_TAI:
            tsk_chg_for(task, taisanba_tai_start);
            break;
        case TAISANBA_ATK_CLUB:
            tsk_chg_for(task, taisanba_club_start);
            break;
        case TAISANBA_ATK_HEADBUTT:
            tsk_chg_for(task, taisanba_headbutt_start);
            break;
        case TAISANBA_ATK_SPIN:
            tsk_chg_for(task, taisanba_spin_start);
            break;
        case TAISANBA_ATK_DEEP_MARBLE:
            tsk_chg_for(task, taisanba_deep_marble_start);
            break;
        case TAISANBA_ATK_DEEP_CLUB:
            tsk_chg_for(task, taisanba_deep_club_start);
            break;
        case TAISANBA_ATK_EYE:
            tsk_chg_for(task, taisanba_eye_start);
            break;
        case TAISANBA_ATK_CIRCLE_MARBLE:
            tsk_chg_for(task, taisanba_circle_marble_start);
            break;
    }
}

void taisanba_club_start(Task *task, ObjSolid *obj)
{
    ObjSolid *model = obj;

    boss3d_util_anim_loop(model, 40.0f);
    taisanba_bubbles(task);
    okutani_set_vel_to(6.0f, 0.0f, -200.0f, 0.0f, task);
    okutani_pitch_yaw_to(task->BSvx, task->BSvy, task->BSvz, 0.0f, 0.0f, 0.0f, &model->rx,
                         &model->ry);
    tsk_chg(taisanba_club_approach);
}

void taisanba_club_approach(Task *task, ObjSolid *obj)
{
    boss3d_util_anim_loop(obj, 40.0f);
    taisanba_bubbles(task);
    boss3d_util_move_head(task);

    if (_nsqrtf(obj->tx * obj->tx + obj->tz * obj->tz) < 180.0f) {
        obj->ry = okutani_solid_yaw_to(0.0f, 0.0f, obj);
        obj->rx = obj->rz = 0;
        boss3d_util_task_anim_set(task, &g_taisanba_anim_club);

        task->BSclub_splashed = 0;
        task->BStimer = 30;
        task->hit_flags = HIT_FLAG_HITTABLE;
        task->hit_ref = (unsigned int)&g_taisanba_hit_85D8;
        task->hit_kind = HIT_KIND_IMPACT_PIPE_HEAD;
        task->BSvy = 8.0f;

        taisanba_set_guard_atk();
        tsk_chg(taisanba_club_leap);
    }
}

void taisanba_club_leap(Task *task, ObjSolid *obj)
{
    if (taisanba_is_above_water(task, obj->sy * 350.0f)) {
        if (task->BSclub_splashed == 0) {
            sd_location_play_solid_range(0x281, &boss3D_all_work->view, obj, 1500.0f);
            taisanba_splash(task, 0.5f, 0.4f, 0.3f);
            task->BSclub_splashed = 1;
        }
    }

    if (boss3d_util_move_y_to(task, -90.0f)) {
        if (boss3d_util_anim_play(obj, 40.0f) == 0.0f) {
            task->BStimer = 60;
            task->BSvx = -task->BSvx;
            task->BSvz = -task->BSvz;
            task->hit_flags |= HIT_FLAG_ATK;
            task->BSvy = 4.0f;
            boss3d_util_clear_hit_2(task);
            tsk_chg(taisanba_club_hit);
        }
    }
}

void taisanba_club_hit(Task *task, ObjSolid *obj)
{
    Boss3dControls *state = &boss3D_all_work->controls;

    if (boss3d_util_get_hit_2(task) == boss3D_all_work->impact_task
        && state->busy[IMPACT_BUSY_NGA_HOU] == 0 && boss3D_all_work->no_damage == 0) {
        task->hit_flags &= ~HIT_FLAG_ATK;
        task->hit_ref = 0;
        SdSet2(0x24A);
    }

    boss3d_util_clear_hit_2(task);

    if (--task->BStimer < 0) {
        task->hit_flags &= ~HIT_FLAG_ATK;
        task->hit_ref = 0;
        boss3d_util_move_xz(task);

        if (taisanba_float(task)) {
            tsk_chg(taisanba_club_end);
        }
    }
}

void taisanba_club_end(Task *task, ObjSolid *obj)
{
    taisanba_to_main(task);
}

void taisanba_tai_start(Task *task, ObjSolid *obj)
{
    if (okutani_rand_bool()) {
        task->BStai_x = 500;
    } else {
        task->BStai_x = -500;
    }

    boss3d_util_anim_loop(obj, 40.0f);
    taisanba_bubbles(task);
    okutani_set_vel_to(6.0f, task->BStai_x, -300.0f, -600.0f, task);
    okutani_pitch_yaw_to(task->BSvx, task->BSvy, task->BSvz, 0.0f, 0.0f, 0.0f, &obj->rx, &obj->ry);
    tsk_chg(taisanba_tai_move);
}

void taisanba_tai_move(Task *task, ObjSolid *obj)
{
    boss3d_util_anim_loop(obj, 40.0f);
    taisanba_bubbles(task);
    boss3d_util_move_head(task);

    if (obj->tz <= -590.0f && -610.0f <= obj->tz) {
        task->BSvz = 0.0f;
        task->BSvx = 0.0f;
        task->BSvy = 6.0f;
        boss3d_util_task_anim_set(task, &g_taisanba_anim_swim);
        tsk_chg(taisanba_tai_leap);
    }
}

void taisanba_tai_leap(Task *task, ObjSolid *obj)
{
    boss3d_util_anim_loop(obj, 40.0f);
    boss3d_util_move_head(task);

    if (taisanba_is_above_water(task, 350.0f * obj->sy)) {
        sd_location_play_solid_range(0x281, &boss3D_all_work->view, obj, 1500.0f);
        taisanba_splash(task, 0.5f, 0.4f, 0.3f);
        tsk_chg(taisanba_tai_aim);
    }
}

void taisanba_tai_aim(Task *task, ObjSolid *obj)
{
    boss3d_util_anim_loop(obj, 40.0f);
    boss3d_util_turn_to_center(task, 300.0f * obj->sy, 16);
    boss3d_util_turn_rz(task, 0, 8);
    boss3d_util_fall(task, -0.2f);

    if (task->BSvy <= 0.0f) {
        tsk_chg(taisanba_tai_ready);
    }
}

void taisanba_tai_ready(Task *task, ObjSolid *obj)
{
    unsigned char aimed;

    boss3d_util_anim_loop(obj, 40.0f);
    boss3d_util_turn_rz(task, 0, 8);

    aimed = boss3d_util_turn_to_center(task, 300.0f * obj->sy, 16);
    if (taisanba_float(task) && aimed) {
        task->BStimer = 200;
        boss3d_util_task_anim_set(task, &g_taisanba_anim_fire);
        tsk_chg(taisanba_tai_fire);
    }
}

void taisanba_tai_fire(Task *task, ObjSolid *obj)
{
    if (boss3d_util_anim_loop(obj, 40.0f) == 0.0f) {
        taisanba_objs_tai_create(task);
    }

    boss3d_util_wander_x(task, -300.0f, 300.0f, 0.1f, 4.0f);
    task->BSvy = 0.0f;
    task->BSvz = 0.0f;
    boss3d_util_tilt_xz(task, task->BSvx, task->BSvz,
                        boss3d_util_get_lean_angle(task, 0x30, 4.0f, 3.0f), 0);

    if (--task->BStimer == 0) {
        tsk_chg(taisanba_tai_end);
    }
}

void taisanba_tai_end(Task *task, ObjSolid *obj)
{
    if (boss3d_util_turn_rz(task, 0, 2) && boss3d_util_turn_rx(task, 0, 2)) {
        taisanba_to_main(task);
    }
}

void taisanba_marble_start(Task *task, ObjSolid *obj)
{
    boss3d_util_anim_loop(obj, 40.0f);
    taisanba_bubbles(task);
    task->BSmarble_x = okutani_rand(800) - 400;
    okutani_set_vel_to(10.0f, task->BSmarble_x, -300.0f, -600.0f, task);
    tsk_chg(taisanba_marble_move);
}

void taisanba_marble_move(Task *task, ObjSolid *obj)
{
    unsigned char there;

    boss3d_util_anim_loop(obj, 40.0f);
    taisanba_bubbles(task);
    there = boss3d_util_move_x_to(task, task->BSmarble_x);
    there += boss3d_util_move_y_to(task, -300.0f);
    there += boss3d_util_move_z_to(task, -600.0f);
    okutani_pitch_yaw_to(task->BSvx, task->BSvy, task->BSvz, 0.0f, 0.0f, 0.0f, &obj->rx, &obj->ry);

    if (there == 3) {
        task->BSvx = task->BSvz = 0.0f;
        task->BSvy = 8.0f;
        boss3d_util_task_anim_set(task, &g_taisanba_anim_fire);
        tsk_chg(taisanba_marble_leap);
    }
}

void taisanba_marble_leap(Task *task, ObjSolid *obj)
{
    boss3d_util_move_head(task);

    if (taisanba_is_above_water(task, 350.0f * obj->sy)) {
        sd_location_play_solid_range(0x281, &boss3D_all_work->view, obj, 1500.0f);
        taisanba_splash(task, 0.5f, 0.4f, 0.3f);
        tsk_chg(taisanba_marble_aim);
    }
}

void taisanba_marble_aim(Task *task, ObjSolid *obj)
{
    boss3d_util_turn_to_center(task, 300.0f * obj->sy, 16);
    boss3d_util_turn_rz(task, 0, 8);
    boss3d_util_fall(task, -0.3f);

    if (task->BSvy <= 0.0f) {
        tsk_chg(taisanba_marble_ready);
    }
}

void taisanba_marble_ready(Task *task, ObjSolid *obj)
{
    if (boss3d_util_turn_to_center(task, 300.0f * obj->sy, 16)) {
        task->BSmarble_count = 0;
        task->BStimer = 4;
        tsk_chg(taisanba_marble_fire);
    }
}

void taisanba_marble_fire(Task *task, ObjSolid *obj)
{
    if (task->BStimer == 0) {
        if (boss3d_util_anim_play(obj, 30.0f) == 0.0f) {
            taisanba_objs_marble_create(task, task->BSmarble_count);
            task->BStimer = 2;

            if (++task->BSmarble_count == 5) {
                tsk_chg(taisanba_marble_end);
            }
        }
    } else if (--task->BStimer == 0) {
        boss3d_util_task_anim_set(task, &g_taisanba_anim_fire);
    }
}

void taisanba_marble_end(Task *task, ObjSolid *obj)
{
    if (--task->BStimer <= 0 && boss3d_util_turn_rx(task, 0, 3)) {
        taisanba_to_main(task);
    }
}

void taisanba_headbutt_start(Task *task, ObjSolid *obj)
{
    task->BSvx = 0.0f;
    task->BSvy = 0.0f;
    task->BSvz = -10.0f;
    tsk_chg(taisanba_headbutt_away);
}

void taisanba_headbutt_away(Task *task, ObjSolid *obj)
{
    if (obj->tz > -2000.0f) {
        boss3d_util_anim_loop(obj, 40.0f);
        taisanba_bubbles(task);
        boss3d_util_steer_to(0.0f, 0.0f, -2000.0f, task, 32);
        boss3d_util_move_head(task);
        okutani_pitch_yaw_to(task->BSvx, task->BSvy, task->BSvz, 0.0f, 0.0f, 0.0f, &obj->rx,
                             &obj->ry);

        return;
    }

    obj->tz = -2000.0f;
    obj->rx = obj->ry = obj->rz = 0;
    obj->ty = obj->tx = 0.0f;
    task->BStimer = okutani_rand(140);
    task->BScircle_angle = 0x100;

    if (okutani_rand_bool()) {
        task->BScircle_turn = 1;
    } else {
        task->BScircle_turn = 0x3FF;
    }

    taisanba_set_guard_demo();
    obj->hidden = 1;
    tsk_chg(taisanba_headbutt_circle);
}

void taisanba_headbutt_circle(Task *task, ObjSolid *obj)
{
    task->BScircle_angle = (task->BScircle_turn + task->BScircle_angle) & 0x3FF;
    okutani_polar_to_xy(-2000.0f, task->BScircle_angle, &obj->tx, &obj->tz);
    obj->ty = 0.0f;

    if (--task->BStimer <= 0) {
        okutani_set_vel_to(20.0f, 0.0f, obj->sy * -230.0, 0.0f, task);
        okutani_pitch_yaw_to(task->BSvx, task->BSvy, task->BSvz, 0.0f, 0.0f, 0.0f, &obj->rx,
                             &obj->ry);
        obj->hidden = 0;
        taisanba_set_guard_atk();
        taisanba_headbutt_create();
        tsk_chg(taisanba_headbutt);
    }
}

void taisanba_headbutt(Task *task, ObjSolid *obj)
{
    boss3d_util_anim_loop(obj, 40.0f);
    taisanba_bubbles(task);
    boss3d_util_move(task);

    if (okutani_task_dist(boss3D_all_work->impact_task, task) <= 150.0f) {
        task->BSvx /= -5.0;
        task->BSvy = 3.0f;
        task->BSvz /= -5.0;
        boss3d_util_task_anim_set(task, &g_taisanba_anim_dash);
        tsk_chg(taisanba_headbutt_end);
    }
}

void taisanba_headbutt_end(Task *task, ObjSolid *obj)
{
    float frame = boss3d_util_anim_play(obj, 50.0f);

    taisanba_bubbles(task);
    boss3d_util_move_xz(task);

    if (taisanba_float(task) && frame == 0.0f) {
        taisanba_to_main(task);
    }
}

void taisanba_spin_start(Task *task, ObjSolid *obj)
{
    boss3d_util_anim_loop(obj, 40.0f);
    taisanba_bubbles(task);
    okutani_polar_to_xy(500.0f, okutani_angle_to(obj->tx, obj->tz, 0.0f, 0.0f), &task->BSapproach_x,
                        &task->BSapproach_z);

    task->BSvx = 0.0f;
    task->BSvy = 0.0f;
    task->BSvz = -8.0f;
    tsk_chg(taisanba_spin_approach);
}

void taisanba_spin_approach(Task *task, ObjSolid *obj)
{
    float distance;

    boss3d_util_anim_loop(obj, 40.0f);
    taisanba_bubbles(task);
    boss3d_util_steer_to(task->BSapproach_x, 0.0f, task->BSapproach_z, task, 32);
    boss3d_util_move(task);
    okutani_pitch_yaw_to(task->BSvx, task->BSvy, task->BSvz, 0.0f, 0.0f, 0.0f, &obj->rx, &obj->ry);

    distance = okutani_task_dist(boss3D_all_work->impact_task, task);
    if (distance < 505.0f && distance > 495.0f) {
        task->BSvx = task->BSvy = task->BSvz = 0.0f;
        boss3d_util_task_anim_set(task, &g_taisanba_anim_dash);
        tsk_chg(taisanba_spin_rise);
    }
}

void taisanba_spin_rise(Task *task, ObjSolid *obj)
{
    taisanba_bubbles(task);
    boss3d_util_turn_to_center(task, obj->sy * 300.0f, 16);
    boss3d_util_turn_rz(task, 0, 8);
    taisanba_float(task);

    if (boss3d_util_anim_play(obj, 50.0f) == 0.0f) {
        taisanba_set_guard_atk();
        boss3d_util_task_anim_set(task, &g_taisanba_anim_twirl);
        tsk_chg(taisanba_spin_ready);
    }
}

void taisanba_spin_ready(Task *task, ObjSolid *obj)
{
    boss3d_util_turn_to_center(task, obj->sy * 300.0f, 16);
    boss3d_util_turn_rz(task, 0, 8);
    taisanba_float(task);

    if (boss3d_util_anim_play(obj, 50.0f) == 0.0f) {
        taisanba_objs_whirlpool_create(task, obj->sy * 0.8);
        task->BStimer = 200;
        task->BSspin_speed = 0.0f;
        tsk_chg(taisanba_spin);
    }
}

void taisanba_spin(Task *task, ObjSolid *obj)
{
    task->BSspin_speed += 1.0;

    if (task->BSspin_speed > 32.0f) {
        task->BSspin_speed = 32.0f;
    }

    obj->ry += task->BSspin_speed;

    if (--task->BStimer <= 0) {
        if (boss3d_util_anim_play(obj, -40.0f) <= 2.0) {
            obj->time = 2.0f;
            task->BStimer = 200;
            task->BStaisanba_atk_kind = TAISANBA_ATK_SPIN_SLOW;
            tsk_chg(taisanba_spin_slow);
        }
    }
}

void taisanba_spin_slow(Task *task, ObjSolid *obj)
{
    task->BSspin_speed -= 1.0;

    if (task->BSspin_speed <= 0.0f) {
        task->BSspin_speed = 0.0f;
        boss3d_util_turn_to_center(task, obj->sy * 320.0f, 10);
    } else {
        obj->ry += task->BSspin_speed;
    }

    if (--task->BStimer <= 0) {
        if (boss3d_util_anim_play(obj, -40.0f) == 0.0f) {
            boss3d_util_task_anim_set(task, &g_taisanba_anim_swim);
            task->AT_COUNT = 0;
            task->BScircle_count = 10;
            tsk_chg(taisanba_circle_start);
        }
    }
}

void taisanba_circle_start(Task *task, ObjSolid *obj)
{
    if (--task->BScircle_count == 0) {
        taisanba_to_main(task);
        return;
    }

    boss3d_util_anim_loop(obj, 40.0f);
    taisanba_bubbles(task);
    task->BScircle_angle = okutani_angle_to(obj->tx, obj->tz, 0.0f, 0.0f);
    task->BScircle_radius = 500;
    okutani_polar_to_xy(500.0f, task->BScircle_angle, &obj->tx, &obj->tz);

    if (okutani_rand_bool()) {
        task->BScircle_turn = 2;
    } else {
        task->BScircle_turn = 0x3FE;
    }

    task->BStimer2 = okutani_rand(80) + 80;
    taisanba_set_guard_atk();
    tsk_chg(taisanba_circle);
}

void taisanba_circle(Task *task, ObjSolid *obj)
{
    boss3d_util_turn_to_center(task, obj->sy * 400.0f, 16);

    if (boss3D_all_work->controls.busy[IMPACT_BUSY_NGA_HOU] != 2) {
        task->BScircle_angle = (task->BScircle_turn + task->BScircle_angle) & 0x3FF;
        if (task->BScircle_angle < 0x280) {
            task->BScircle_turn = 2;
        }
        if (task->BScircle_angle > 0x380) {
            task->BScircle_turn = 0x3FE;
        }

        okutani_polar_to_xy(task->BScircle_radius, task->BScircle_angle, &obj->tx, &obj->tz);
        taisanba_set_guard_atk();
        taisanba_circle_think(task);
    } else {
        task->BStimer2 = 0;
    }
}

void taisanba_eye_start(Task *task, ObjSolid *obj)
{
    ObjSolid *model = obj;

    taisanba_set_guard_normal();
    task->BScircle_radius -= 2;

    if (task->BScircle_radius <= 180) {
        tsk_chg(taisanba_eye_rise);
    }

    model->ty -= 1.0f;
    okutani_polar_to_xy(task->BScircle_radius, task->BScircle_angle, &model->tx, &model->tz);
}

void taisanba_eye_rise(Task *task, ObjSolid *obj)
{
    task->BSvy = 8.0f;
    taisanba_bubbles(task);

    if (boss3d_util_move_y_to(task, -120.0f)) {
        task->BStimer2 = 200;
        boss3d_util_task_anim_set(task, &g_taisanba_anim_eye);
        tsk_chg(taisanba_eye_fire);
    }
}

void taisanba_eye_fire(Task *task, ObjSolid *obj)
{
    task->BSvy = 8.0f;
    taisanba_bubbles(task);
    boss3d_util_task_anim_play(task, 40.0f);

    if (boss3d_util_anim_has_passed(obj, 40.0f, 2.0f)) {
        task->BSeye_shot = taisanba_objs_eye_create(task);
        tsk_chg(taisanba_eye_wait);
    }
}

void taisanba_eye_wait(Task *task, ObjSolid *obj)
{
    Task *eye = task->BSeye_shot;

    if (eye->BSpart_id != 0x5B && boss3d_util_task_anim_play(task, -60.0f) == 0.0f) {
        tsk_chg(taisanba_eye_back);
    }
}

void taisanba_eye_back(Task *task, ObjSolid *obj)
{
    ObjSolid *model = obj;

    task->BScircle_radius += 8;

    if (task->BScircle_radius >= 500) {
        task->BScircle_radius = 500;
        boss3D_all_work->BOSS_MAIN->BStaisanba_atk_kind = TAISANBA_ATK_SPIN;
        tsk_chg(taisanba_circle_start);
    }

    taisanba_float(task);
    okutani_polar_to_xy(task->BScircle_radius, task->BScircle_angle, &model->tx, &model->tz);
}

void taisanba_circle_marble_start(Task *task, ObjSolid *obj)
{
    boss3d_util_task_anim_set(task, &g_taisanba_anim_fire);
    tsk_chg(taisanba_circle_marble_fire);
}

void taisanba_circle_marble_fire(Task *task, ObjSolid *obj)
{
    if (boss3d_util_anim_play(obj, 30.0f) == 0.0f) {
        taisanba_objs_marble_create(task, okutani_rand(5));
        tsk_chg(taisanba_circle_start);
    }
}

void taisanba_deep_marble_start(Task *task, ObjSolid *obj)
{
    taisanba_set_guard_normal();
    taisanba_bubbles(task);
    boss3d_util_task_anim_set(task, &g_taisanba_anim_dash);
    task->BSvy = 1.0f;
    tsk_chg(taisanba_deep_marble_rise);
}

void taisanba_deep_marble_rise(Task *task, ObjSolid *obj)
{
    taisanba_bubbles(task);
    boss3d_util_move_y(task);

    if (boss3d_util_anim_play(obj, 50.0f) == 0.0f) {
        boss3d_util_anim_set(obj, &g_taisanba_anim_swim);
        task->BStimer = 40;
        task->BSdeep_marble_idx = 0;
        task->BSvx = 0.0f;
        task->BSvy = 0.0f;
        task->BSvz = 0.0f;
        tsk_chg(taisanba_deep_marble_move);
    }
}

void taisanba_deep_marble_move(Task *task, ObjSolid *obj)
{
    boss3d_util_wander_x(task, -300.0f, 300.0f, 0.2f, 6.0f);
    boss3d_util_wander_z(task, -600.0f, -400.0f, 0.2f, 3.0f);
    boss3d_util_swing_y(task, -100.0f, 0.2f, 1.0f);
    boss3d_util_tilt_xz(task, task->BSvx, task->BSvz,
                        boss3d_util_get_lean_angle(task, 0x30, 4.0f, 3.0f), 0);
    taisanba_bubbles(task);
    boss3d_util_anim_loop(obj, 20.0f);

    if (--task->BStimer == 0) {
        boss3d_util_anim_set(obj, &g_taisanba_anim_fire);
        tsk_chg(taisanba_deep_marble_fire);
    }
}

void taisanba_deep_marble_fire(Task *task, ObjSolid *obj)
{
    boss3d_util_wander_x(task, -300.0f, 300.0f, 0.2f, 6.0f);
    boss3d_util_wander_z(task, -600.0f, -400.0f, 0.2f, 3.0f);
    boss3d_util_swing_y(task, -100.0f, 0.2f, 1.0f);
    boss3d_util_tilt_xz(task, task->BSvx, task->BSvz,
                        boss3d_util_get_lean_angle(task, 0x30, 4.0f, 3.0f), 0);
    taisanba_bubbles(task);

    if (boss3d_util_anim_play(obj, 50.0f) == 0.0f) {
        taisanba_objs_marble_create(task, task->BSdeep_marble_idx);

        if (++task->BSdeep_marble_idx == 8) {
            tsk_chg(taisanba_deep_marble_end);
        } else {
            task->BStimer = 20;
            boss3d_util_anim_set(obj, &g_taisanba_anim_swim);
            tsk_chg(taisanba_deep_marble_move);
        }
    }
}

void taisanba_deep_marble_end(Task *task, ObjSolid *obj)
{
    taisanba_bubbles(task);

    if (boss3d_util_stop(task, 0.1f) && boss3d_util_turn_rz(task, 0, 8)) {
        taisanba_to_main(task);
    }
}

void taisanba_deep_club_start(Task *task, ObjSolid *obj)
{
    boss3d_util_anim_loop(obj, 40.0f);
    taisanba_bubbles(task);
    okutani_polar_to_xy(700.0f, okutani_angle_to(obj->tx, obj->tz, 0.0f, 0.0f), &task->BSapproach_x,
                        &task->BSapproach_z);

    task->BSvx = 0.0f;
    task->BSvy = 0.0f;
    task->BSvz = -8.0f;
    tsk_chg(taisanba_deep_club_approach);
}

void taisanba_deep_club_approach(Task *task, ObjSolid *obj)
{
    float distance;

    boss3d_util_anim_loop(obj, 40.0f);
    taisanba_bubbles(task);
    boss3d_util_steer_to(task->BSapproach_x, 0.0f, task->BSapproach_z, task, 32);
    boss3d_util_move(task);
    okutani_pitch_yaw_to(task->BSvx, task->BSvy, task->BSvz, 0.0f, 0.0f, 0.0f, &obj->rx, &obj->ry);

    distance = okutani_task_dist(boss3D_all_work->impact_task, task);
    if (distance < 705.0f && distance > 695.0f) {
        task->BSvx = task->BSvy = task->BSvz = 0.0f;
        taisanba_set_guard_atk();
        boss3d_util_task_anim_set(task, &g_taisanba_anim_dash);
        tsk_chg(taisanba_deep_club_land);
    }
}

void taisanba_deep_club_land(Task *task, ObjSolid *obj)
{
    unsigned char grounded;

    taisanba_bubbles(task);
    boss3d_util_fall(task, -0.5f);
    boss3d_util_clamp_abs(&task->BSvy, 6.0f);
    grounded = boss3d_util_put_on_floors(task, -20.0f);

    if (boss3d_util_anim_play(obj, 30.0f) == 0.0f) {
        if (boss3d_util_turn_to_center(task, obj->sy * 300.0f, 16) && grounded) {
            boss3d_util_anim_set(obj, &g_taisanba_anim_club);
            task->hit_flags = HIT_FLAG_HITTABLE;
            task->hit_ref = (unsigned int)&g_taisanba_hit_85D8;
            task->hit_kind = HIT_KIND_IMPACT_PIPE_HEAD;
            okutani_set_vel_to(10.0f, 0.0f, obj->sy * -300.0, 0.0f, task);
            tsk_chg(taisanba_deep_club_dash);
        }
    }
}

void taisanba_deep_club_dash(Task *task, ObjSolid *obj)
{
    float dist;

    boss3d_util_move_head(task);
    taisanba_bubbles(task);

    if (boss3d_util_anim_play(obj, 80.0f) >= 2.0) {
        obj->time = 2.0f;
    }

    dist = okutani_task_dist(task, boss3D_all_work->impact_task);
    if (dist <= 400.0f) {
        task->BScircle_angle = okutani_angle_to(obj->tx, obj->tz, 0.0f, 0.0f);
        task->BScircle_radius = dist;
        okutani_polar_to_xy(task->BScircle_radius, task->BScircle_angle, &obj->tx, &obj->tz);

        if (obj->tx >= 0.0f) {
            task->BScircle_turn = 0x3FC;
        } else {
            task->BScircle_turn = 4;
        }

        task->BStimer2 = 20;
        sd_location_play_solid_range(0x280, &boss3D_all_work->view, obj, 1500.0f);
        tsk_chg(taisanba_deep_club_circle);
    }
}

void taisanba_deep_club_circle(Task *task, ObjSolid *obj)
{
    taisanba_bubbles(task);

    if (boss3d_util_anim_play(obj, 80.0f) >= 2.0) {
        obj->time = 2.0f;
    }

    boss3d_util_turn_to_center(task, obj->sy * 400.0f, 16);
    task->BScircle_angle = (task->BScircle_turn + task->BScircle_angle) & 0x3FF;
    if (task->BScircle_angle < 0x280) {
        task->BScircle_turn = 4;
    }
    if (task->BScircle_angle > 0x380) {
        task->BScircle_turn = 0x3FC;
    }

    okutani_polar_to_xy(task->BScircle_radius, task->BScircle_angle, &obj->tx, &obj->tz);
    taisanba_float(task);

    if (--task->BStimer2 == 0) {
        okutani_set_vel_to(10.0f, 0.0f, obj->sy * -300.0, 0.0f, task);
        tsk_chg(taisanba_deep_club_close);
    }
}

void taisanba_deep_club_close(Task *task, ObjSolid *obj)
{
    boss3d_util_move_head(task);
    taisanba_bubbles(task);

    if (okutani_task_dist(task, boss3D_all_work->impact_task) <= 180.0f) {
        tsk_chg(taisanba_deep_club_swing);
    }
}

void taisanba_deep_club_swing(Task *task, ObjSolid *obj)
{
    if (boss3d_util_anim_play(obj, 50.0f) == 0.0f) {
        task->hit_flags |= HIT_FLAG_ATK;
        boss3d_util_clear_hit_2(task);
        task->BStimer = 30;
        tsk_chg(taisanba_deep_club_hit);
    }
}

void taisanba_deep_club_hit(Task *task, ObjSolid *obj)
{
    Boss3dControls *state = &boss3D_all_work->controls;

    if (boss3d_util_get_hit_2(task) == boss3D_all_work->impact_task
        && state->busy[IMPACT_BUSY_NGA_HOU] == 0 && boss3D_all_work->no_damage == 0) {
        task->hit_flags &= ~HIT_FLAG_ATK;
        task->hit_ref = 0;
        SdSet2(0x24A);
    }

    boss3d_util_clear_hit_2(task);

    if (--task->BStimer == 0) {
        task->BSvx /= -3.0;
        task->BSvy = 3.0f;
        task->BSvz /= -3.0;
        task->hit_flags &= ~HIT_FLAG_ATK;
        task->hit_ref = 0;
        boss3d_util_clear_hit_2(task);
        tsk_chg(taisanba_deep_club_end);
    }
}

void taisanba_deep_club_end(Task *task, ObjSolid *obj)
{
    taisanba_bubbles(task);
    boss3d_util_move_xz(task);

    if (taisanba_float(task) && boss3d_util_anim_play(obj, -50.0f) == 0.0f) {
        taisanba_to_main(task);
    }
}

void taisanba_flinch_hard_start(Task *task, ObjSolid *obj)
{
    taisanba_set_target(task);
    taisanba_bubbles(task);
    boss3d_util_anim_set(obj, &g_taisanba_anim_hurt_hard);
    tsk_chg(taisanba_flinch);
}

void taisanba_flinch_start(Task *task, ObjSolid *obj)
{
    ObjSolid *model = obj;

    taisanba_set_target(task);
    taisanba_bubbles(task);

    if (model->ry <= 0x200) {
        boss3d_util_anim_set(model, &g_taisanba_anim_hurt2);
    } else {
        boss3d_util_anim_set(model, &g_taisanba_anim_hurt);
    }

    tsk_chg(taisanba_flinch);
}

void taisanba_flinch(Task *task, ObjSolid *obj)
{
    Boss3dControls *state = &boss3D_all_work->controls;

    if (obj->time >= obj->Oseg_frames * 2 / 3 && task->DMG_count < 2 && state->hooked == NULL) {
        taisanba_set_guard_normal();
    }

    taisanba_bubbles(task);
    boss3d_util_knock_back_main(task);
    taisanba_keep_in();
    taisanba_float(task);

    if (boss3d_util_anim_play(obj, 40.0f) == 0.0f) {
        if (task == state->hooked) {
            task->BSboss_reaction = BOSS_REACTION_HOOKED;
            tsk_chg(taisanba_hooked_start);
            return;
        }

        if (task->DMG_count >= 2) {
            task->DMG_count = 0;
            task->BSboss_reaction = BOSS_REACTION_NONE;
            taisanba_set_guard_atk();
            tsk_chg(taisanba_dodge_start);

            return;
        }

        taisanba_to_main(task);
    }
}

void taisanba_toss_start(Task *task, ObjSolid *obj)
{
    taisanba_set_target(task);
    task->BSvy = 7.0f;
    boss3d_util_anim_set(obj, &g_taisanba_anim_tossed);
    task->BSboss_toss_count++;
    tsk_chg(taisanba_toss_fly);
}

void taisanba_toss_high_start(Task *task, ObjSolid *obj)
{
    taisanba_set_target(task);
    task->BSvy = 14.0f;
    task->BSvx /= 2;
    task->BSvz /= 2;
    boss3d_util_anim_set(obj, &g_taisanba_anim_tossed);
    task->BSboss_toss_count++;
    tsk_chg(taisanba_toss_fly);
}

void taisanba_toss_fly(Task *task, ObjSolid *obj)
{
    task->BSboss_reaction = BOSS_REACTION_TOSSED;

    if (boss3d_util_is_boss_hp_empty()) {
        taisanba_set_guard_demo();
    } else {
        taisanba_set_guard_hurt();
    }

    if (task->BSvy >= 0.0f) {
        obj->time += obj->Oseg_frames / 80.0;

        if (obj->time >= 5.0) {
            obj->time = 5.0f;
        }
    } else {
        obj->time += obj->Oseg_frames / 120.0;

        if (obj->time >= 9.0) {
            obj->time = 9.0f;
        }
    }

    boss3d_util_move_xz(task);
    boss3d_util_fall(task, -0.3f);

    if (task->BSvy <= 0.0f && !taisanba_is_above_water(task, 80.0f)) {
        task->BStimer = 40;
        task->BSvy /= 2;
        sd_location_play_solid_range(0x282, &boss3D_all_work->view, obj, 1500.0f);
        taisanba_splash(task, 0.8f, 0.6f, 0.4f);
        tsk_chg(taisanba_toss_splash);
    }
}

void taisanba_toss_splash(Task *task, ObjSolid *obj)
{
    obj->time = 14.0f;
    taisanba_float_to(task, 0.1f, 4.0f);

    if (task->BSvy >= 0.0f && !taisanba_is_above_water(task, 80.0f)) {
        task->BStimer = 80;
        task->BSvy = 3.0f;
        tsk_chg(taisanba_toss_float);
    }
}

void taisanba_toss_float(Task *task, ObjSolid *obj)
{
    unsigned char settled = taisanba_float_to(task, 0.1f, 1.5f);

    if (--task->BStimer < 0 && settled && task->BSvy <= 0.0f) {
        obj->time = 6.0f;
        task->BStimer = 0;
        tsk_chg(taisanba_toss_recover);
    }
}

void taisanba_toss_recover(Task *task, ObjSolid *obj)
{
    if (boss3d_util_anim_play(obj, -100.0f) == 0.0f) {
        if (--task->BStimer < 0) {
            if (boss3d_util_is_boss_hp_empty()) {
                boss3D_all_work->result = 1;
                tsk_chg(taisanba_defeat_wait);
            } else if (task->BSboss_toss_count >= 2) {
                task->BSboss_toss_count = 0;
                task->BSboss_reaction = BOSS_REACTION_NONE;
                taisanba_set_guard_atk();
                tsk_chg(taisanba_dodge_start);
            } else {
                taisanba_to_main(task);
            }
        }
    }
}

void taisanba_deep_toss_start(Task *task, ObjSolid *obj)
{
    taisanba_set_target(task);
    taisanba_bubbles(task);
    task->BSvy = 4.0f;
    boss3d_util_anim_set(obj, &g_taisanba_anim_tossed);
    task->BSboss_toss_count++;
    tsk_chg(taisanba_deep_toss_fly);
}

void taisanba_deep_toss_high_start(Task *task, ObjSolid *obj)
{
    taisanba_bubbles(task);
    task->BSvy = 7.0f;
    task->BSvx /= 2;
    task->BSvz /= 2;
    boss3d_util_anim_set(obj, &g_taisanba_anim_tossed);
    task->BSboss_toss_count++;
    tsk_chg(taisanba_deep_toss_fly);
}

void taisanba_deep_toss_fly(Task *task, ObjSolid *obj)
{
    taisanba_bubbles(task);
    taisanba_set_target(task);
    task->BSboss_reaction = BOSS_REACTION_TOSSED;

    if (boss3d_util_is_boss_hp_empty()) {
        taisanba_set_guard_demo();
    } else {
        taisanba_set_guard_hurt();
    }

    if (0.0f <= task->BSvy) {
        obj->time += obj->Oseg_frames / 80.0;

        if (4.0 <= obj->time) {
            obj->time = 4.0f;
        }
    } else {
        obj->time += obj->Oseg_frames / 120.0;

        if (6.0 <= obj->time) {
            obj->time = 6.0f;
        }
    }

    boss3d_util_move_xz(task);
    boss3d_util_fall(task, -0.17f);

    if (task->BSvy <= 0.0f && boss3d_util_put_on_floors(task, obj->sx * 200.0f)) {
        SdSet2(0x117);
        obj->time = 6.0f;
        task->BSvy = -(task->BSvy / 1.5);
        task->BSvx = task->BSvx / 3;
        task->BSvz = task->BSvz / 3;

        impact_atk_effect_fly_create(task, 4.0f, 29, IMPACT_ATK_FLY_SMOKE_BLUE, obj->sx * 6.0f,
                                     obj->tx, obj->ty + 60.0f, obj->tz);
        impact_atk_effect_fly_create(task, 4.0f, 30, IMPACT_ATK_FLY_SMOKE_BLUE, obj->sx * 6.0f,
                                     obj->tx, obj->ty + 60.0f, obj->tz);
        impact_atk_effect_fly_create(task, 4.0f, 31, IMPACT_ATK_FLY_SMOKE_BLUE, obj->sx * 6.0f,
                                     obj->tx, obj->ty + 60.0f, obj->tz);
        impact_atk_effect_fly_create(task, 4.0f, 32, IMPACT_ATK_FLY_SMOKE_BLUE, obj->sx * 6.0f,
                                     obj->tx, obj->ty + 60.0f, obj->tz);
        impact_atk_effect_fly_create(task, 4.0f, 33, IMPACT_ATK_FLY_SMOKE_BLUE, obj->sx * 6.0f,
                                     obj->tx, obj->ty + 60.0f, obj->tz);
        impact_atk_effect_fly_create(task, 4.0f, 34, IMPACT_ATK_FLY_SMOKE_BLUE, obj->sx * 6.0f,
                                     obj->tx, obj->ty + 60.0f, obj->tz);
        impact_atk_effect_fly_create(task, 4.0f, 35, IMPACT_ATK_FLY_SMOKE_BLUE, obj->sx * 6.0f,
                                     obj->tx, obj->ty + 60.0f, obj->tz);
        impact_atk_effect_fly_create(task, 4.0f, 36, IMPACT_ATK_FLY_SMOKE_BLUE, obj->sx * 6.0f,
                                     obj->tx, obj->ty + 60.0f, obj->tz);
        impact_atk_effect_fly_create(task, 3.0f, 0, IMPACT_ATK_FLY_SMOKE_BLUE, obj->sx * 7.0f,
                                     obj->tx, obj->ty + 60.0f, obj->tz);
        tsk_chg(taisanba_deep_toss_bounce);
    }
}

void taisanba_deep_toss_bounce(Task *task, ObjSolid *obj)
{
    taisanba_bubbles(task);
    obj->time += obj->Oseg_frames / 60.0;

    if (11.0 <= obj->time) {
        obj->time = 11.0f;
    }

    boss3d_util_move_xz(task);
    boss3d_util_fall(task, -0.22f);

    if (task->BSvy <= 0.0f && boss3d_util_put_on_floors(task, obj->sx * 200.0f)) {
        SdSet2(0x118);
        task->BSvy = -(task->BSvy / 2);
        task->BSvx = task->BSvx / 3.0f;
        task->BSvz = task->BSvz / 3.0f;

        if (task->BSvy > 1.0) {
            obj->time = 6.0f;
        } else {
            obj->time = 11.0f;
            boss3d_util_is_boss_hp_empty();
            tsk_chg(taisanba_deep_toss_lie);
        }

        impact_atk_effect_fly_create(task, 3.0f, 29, IMPACT_ATK_FLY_SMOKE_BLUE, obj->sx * 5.0f,
                                     obj->tx, obj->ty + 60.0f, obj->tz);
        impact_atk_effect_fly_create(task, 3.0f, 30, IMPACT_ATK_FLY_SMOKE_BLUE, obj->sx * 5.0f,
                                     obj->tx, obj->ty + 60.0f, obj->tz);
        impact_atk_effect_fly_create(task, 3.0f, 31, IMPACT_ATK_FLY_SMOKE_BLUE, obj->sx * 5.0f,
                                     obj->tx, obj->ty + 60.0f, obj->tz);
        impact_atk_effect_fly_create(task, 3.0f, 32, IMPACT_ATK_FLY_SMOKE_BLUE, obj->sx * 5.0f,
                                     obj->tx, obj->ty + 60.0f, obj->tz);
        impact_atk_effect_fly_create(task, 3.0f, 33, IMPACT_ATK_FLY_SMOKE_BLUE, obj->sx * 5.0f,
                                     obj->tx, obj->ty + 60.0f, obj->tz);
        impact_atk_effect_fly_create(task, 3.0f, 34, IMPACT_ATK_FLY_SMOKE_BLUE, obj->sx * 5.0f,
                                     obj->tx, obj->ty + 60.0f, obj->tz);
        impact_atk_effect_fly_create(task, 3.0f, 35, IMPACT_ATK_FLY_SMOKE_BLUE, obj->sx * 5.0f,
                                     obj->tx, obj->ty + 60.0f, obj->tz);
        impact_atk_effect_fly_create(task, 3.0f, 36, IMPACT_ATK_FLY_SMOKE_BLUE, obj->sx * 5.0f,
                                     obj->tx, obj->ty + 60.0f, obj->tz);
        impact_atk_effect_fly_create(task, 2.0f, 0, IMPACT_ATK_FLY_SMOKE_BLUE, obj->sx * 6.0f,
                                     obj->tx, obj->ty + 60.0f, obj->tz);
    }
}

void taisanba_deep_toss_lie(Task *task, ObjSolid *obj)
{
    taisanba_bubbles(task);

    if (obj->time < obj->Oseg_frames - 1.0f) {
        obj->time += obj->Oseg_frames / 50.0;

        if (obj->time >= obj->Oseg_frames - 1.0f) {
            obj->time = obj->Oseg_frames - 1.0f;
            task->BStimer = 0;
        }
    } else if (task->BStimer-- <= 0) {
        obj->time = 6.0f;

        if (boss3d_util_is_boss_hp_empty()) {
            boss3D_all_work->result = 1;
            tsk_chg(taisanba_defeat_wait);
        } else {
            tsk_chg(taisanba_deep_get_up);
        }
    }
}

void taisanba_deep_get_up(Task *task, ObjSolid *obj)
{
    obj->ty += 2.0f;

    if (boss3d_util_anim_play(obj, -120.0f) == 0.0f) {
        if (task->BSboss_toss_count >= 2) {
            task->BSboss_toss_count = 0;
            task->BSboss_reaction = BOSS_REACTION_NONE;
            taisanba_set_guard_atk();
            tsk_chg(taisanba_dodge_start);
        } else {
            taisanba_to_main(task);
        }
    }
}

void taisanba_rushed_start(Task *task, ObjSolid *obj)
{
    taisanba_set_target(task);
    boss3d_util_anim_set(obj, &g_taisanba_anim_hurt_hard);
    tsk_chg(taisanba_rushed);
    task->BSrushed_count = 0;
}

void taisanba_rushed(Task *task, ObjSolid *obj)
{
    Boss3dControls *state = &boss3D_all_work->controls;
    Boss3d *work = boss3D_all_work;
    short angle;

    obj->ty += 0.4;

    if (obj->ty > -55.0f) {
        obj->ty = -55.0f;
    }

    angle = 0x400 - (short)(work->status.aim_yaw / 360.0f * 1024.0f + 256.0f);
    okutani_polar_to_xy(230.0f, angle, &obj->tx, &obj->tz);

    if (boss3d_util_anim_play(obj, 6.0f) == 0.0f) {
        int *count = &task->BSrushed_count;

        switch (*count) {
            case 0:
                boss3d_util_anim_set(obj, &g_taisanba_anim_hurt);
                break;
            case 1:
                boss3d_util_anim_set(obj, &g_taisanba_anim_hurt2);
                break;
            case 2:
                boss3d_util_anim_set(obj, &g_taisanba_anim_hurt);
                break;
            case 3:
                boss3d_util_anim_set(obj, &g_taisanba_anim_hurt2);
                break;
        }

        task->BSrushed_count = (*count + 1) & 3;
    }

    if (state->busy[IMPACT_BUSY_RUSH] == 0) {
        tsk_chg(taisanba_rushed_end);
    }
}

void taisanba_rushed_end(Task *task, ObjSolid *obj)
{
    Boss3d *work = boss3D_all_work;
    float pitch = (short)(work->status.aim_yaw / 360.0f * 1024.0f) + 0x100;
    float yaw = 0x400 - (short)(work->status.aim_pitch / 360.0f * 1024.0f);

    okutani_polar_to_xyz(1.0f, yaw, pitch, &task->BSvx, &task->BSvy, &task->BSvz);
    boss3d_util_anim_set(obj, &g_taisanba_anim_tossed);

    if (taisanba_is_underwater() == 0) {
        task->BSvy = 4.0f;
        tsk_chg(taisanba_toss_fly);
    } else {
        task->BSvy = 2.0f;
        tsk_chg(taisanba_deep_toss_fly);
    }
}

void taisanba_hooked_start(Task *task, ObjSolid *obj)
{
    float radius;
    int angle;

    taisanba_set_target(task);
    radius = _nsqrtf(obj->tx * obj->tx + obj->tz * obj->tz);
    angle = okutani_angle_to(obj->tx, obj->tz, 0.0f, 0.0f);

    task->BShooked_radius = radius;
    task->BShooked_angle = angle;
    task->BShooked_start_angle = angle;
    task->BStimer = 50;
    task->BShooked_swing = 0.0f;

    boss3d_util_anim_set(obj, &g_taisanba_anim_limp);
    tsk_chg(taisanba_hooked_pull);
}

void taisanba_hooked_pull(Task *task, ObjSolid *obj)
{
    float turn = 0.0f;
    Boss3d *work = boss3D_all_work;
    float step;

    task->BShooked_swing += 2.0f;
    boss3d_util_anim_loop(obj, 45.0f);
    taisanba_bubbles(task);

    if (task->BStimer == 40) {
        SdSet2(0x246);
        vpak_set_duration(0, 30);
        vpak_action(0, VPAK_START, 0xAAAAAAAA);
    }

    if (--task->BStimer != 0) {
        if (g_sys->controller[boss3D_all_work->port].stick_magnitude > 0.5) {
            step = 4.0f;

            if (obj->tx <= -450.0f) {
                step = 0.0f;
            }
            if (obj->tx >= 450.0f) {
                step = 0.0f;
            }

            task->BShooked_radius += step;
            boss3d_util_shake_value(&turn, 3.0f);
            task->BShooked_angle += turn;
            okutani_polar_to_xy(task->BShooked_radius, task->BShooked_angle, &obj->tx, &obj->tz);
            task->BShooked_swing += 1.0;
        } else {
            step = 10.0f;

            if (obj->tx <= -450.0f) {
                step = 0.0f;
            }
            if (obj->tx >= 450.0f) {
                step = 0.0f;
            }

            task->BShooked_radius += step;
            okutani_polar_to_xy(task->BShooked_radius, task->BShooked_angle, &obj->tx, &obj->tz);
            task->BShooked_swing += 0.4;
        }

        taisanba_float(task);

        if (task->BShooked_swing >= 50.0) {
            task->BShooked_swing = 50.0f;
        }

        work->status.hook_gauge = task->BShooked_swing;
    } else {
        task->BShooked_dir = (okutani_rand(4) - 2 <= 0) ? -1.0 : 1.0;
        task->BStimer = 300;
        task->BStimer2 = 0;
        task->BSvy = 4.0f;
        tsk_chg(taisanba_hooked_swing);
    }
}

void taisanba_hooked_swing(Task *task, ObjSolid *obj)
{
    Task *thaisamba = task;
    ObjSolid *model = obj;
    Boss3dControls *state = &boss3D_all_work->controls;
    Boss3d *work = boss3D_all_work;
    float screen_x;
    float screen_y;
    Task *boss = thaisamba;
    Task *header = boss;
    float turn = 0.0f;

    boss3d_util_anim_loop(model, 45.0f);
    taisanba_bubbles(header);
    thaisamba->BShooked_swing -= 0.5;

    if (g_sys->controller[boss3D_all_work->port].btn_pressed & R_TRIG) {
        boss->BStimer = 0;
    }

    if (g_sys->controller[boss3D_all_work->port].btn_pressed
        & (A_BUTTON | B_BUTTON | L_TRIG | R_TRIG)) {
        if (thaisamba->BShooked_dir >= 0.0f) {
            if (g_sys->controller[boss3D_all_work->port].stick_x > 0.5) {
                thaisamba->BShooked_swing += 11.0;
            } else {
                thaisamba->BShooked_swing += 9.0;
            }
        } else {
            if (g_sys->controller[boss3D_all_work->port].stick_x < -0.5) {
                thaisamba->BShooked_swing += 11.0;
            } else {
                thaisamba->BShooked_swing += 9.0;
            }
        }
    }

    if (thaisamba->BShooked_swing <= 0.0f) {
        thaisamba->BShooked_swing = 0.0f;
    }

    if (thaisamba->BShooked_swing >= 100.0f) {
        thaisamba->BShooked_swing = 100.0f;
        boss->BStimer = 0;
    }

    work->status.hook_gauge = thaisamba->BShooked_swing;
    boss3d_util_is_off_screen(model, &screen_x, &screen_y);

    if (screen_x <= 40.0f) {
        thaisamba->BShooked_dir = 1.0f;
    }
    if (screen_x >= 280.0f) {
        thaisamba->BShooked_dir = -1.0f;
    }
    if (model->tx <= -450.0f) {
        thaisamba->BShooked_dir = 1.0f;
    }
    if (model->tx >= 450.0f) {
        thaisamba->BShooked_dir = -1.0f;
    }

    boss3d_util_shake_value(&turn, 2.0f);
    thaisamba->BShooked_angle += thaisamba->BShooked_dir;
    thaisamba->BShooked_angle += turn;

    if (--boss->BStimer2 <= 0) {
        vpak_set_duration(0, 10);
        vpak_action(0, VPAK_START, 0x22222222);
        boss->BStimer2 = 20;
    }

    okutani_polar_to_xy(thaisamba->BShooked_radius, thaisamba->BShooked_angle, &model->tx,
                        &model->tz);
    model->ry = okutani_solid_yaw_to(0.0f, 0.0f, model);
    taisanba_float(header);

    if (--boss->BStimer <= 0) {
        if (thaisamba->BShooked_swing >= 100.0f) {
            tsk_chg(taisanba_hooked_throw);
            return;
        }

        state->hooked = NULL;
        work->status.hook_gauge = 0;
        thaisamba->BShooked_radius = model->ry;
        model->ry += 0x20;
        tsk_chg(taisanba_hooked_free);
    }
}

void taisanba_hooked_throw(Task *task, ObjSolid *obj)
{
    Boss3dControls *state = &boss3D_all_work->controls;

    taisanba_bubbles(task);
    task->BShooked_radius -= 10.0f;
    okutani_polar_to_xy(task->BShooked_radius, task->BShooked_angle, &obj->tx, &obj->tz);
    obj->ry = okutani_solid_yaw_to(0.0f, 0.0f, obj);
    boss3d_util_anim_loop(obj, 60.0f);

    if (state->hooked == 0) {
        task->BStimer = 50;
        taisanba_set_guard_normal();
        tsk_chg(taisanba_hooked_land);
    }
}

void taisanba_hooked_land(Task *task, ObjSolid *obj)
{
    Boss3d *work = boss3D_all_work;

    if (task->BShooked_radius >= 200.0f) {
        task->BShooked_radius -= 6.0f;
    }

    okutani_polar_to_xy(task->BShooked_radius, task->BShooked_angle, &obj->tx, &obj->tz);
    obj->ry = okutani_solid_yaw_to(0.0f, 0.0f, obj);
    boss3d_util_anim_loop(obj, 120.0f);

    if (--task->BStimer == 0) {
        taisanba_to_main(task);
        work->status.hook_gauge = 0;
    }
}

void taisanba_hooked_free(Task *task, ObjSolid *obj)
{
    ObjSolid *model = obj;

    if (task->BShooked_radius != model->ry) {
        model->ry += 32;
    } else {
        task->BSvx = 0.0f;
        task->BSvz = 0.0f;
        taisanba_to_main(task);
    }
}

void taisanba_held_start(Task *task, ObjSolid *obj)
{
    taisanba_set_target(task);
    boss3d_util_anim_set(obj, &g_taisanba_anim_tossed);
    tsk_chg(taisanba_held);
}

void taisanba_held(Task *task, ObjSolid *obj)
{
    Task *held;
    ObjSolid *held_model;
    Boss3dControls *state;
    int side;
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;

    obj->time += 0.4;

    if (obj->time >= 4.0) {
        obj->time = 4.0f;
    }

    state = &boss3D_all_work->controls;
    held = task->BSboss_holder;
    held_model = (ObjSolid *)held->obj_head;
    okutani_calc_vel_to(70.0f, held->BSvx, held->BSvy, held->BSvz, &x, &y, &z);
    obj->tx = held_model->tx + x;
    obj->ty = held_model->ty + y + -260.0f * obj->sy;
    obj->tz = held_model->tz + z;

    if (g_sys->cur_frame_buf) {
        side = 3;
    } else {
        side = -3;
    }

    obj->tx += side * trig_cos(held_model->ry);
    obj->tz += side * trig_sin(held_model->ry);
    obj->ry = okutani_solid_yaw_to(held_model->tx, held_model->tz, obj);
    obj->rx = 0;
    obj->rz = 0;

    if (state->busy[IMPACT_BUSY_NGA_HOU] == 10) {
        taisanba_keep_in();
        task->BSvx = 0.0f;
        task->BSvz = 0.0f;
        task->BSvy = 10.0f;

        if (taisanba_is_underwater() == 0) {
            task->BSvy = 10.0f;
            tsk_chg(taisanba_toss_fly);
        } else {
            task->BSvy = 5.0f;
            tsk_chg(taisanba_deep_toss_fly);
        }
    }
}

void taisanba_keep_in(void)
{
    Task *boss = boss3D_all_work->BOSS_MAIN;
    ObjSolid *model = (ObjSolid *)boss->obj_head;

    if (model->tx <= -700.0f || 700.0f <= model->tx || model->tz <= -2200.0f
        || -110.0f <= model->tz) {
        boss->BSvx = boss->BSvz = 0.0f;
    }

    if (model->tx <= -700.0f) {
        model->tx = -700.0f;
    }
    if (700.0f <= model->tx) {
        model->tx = 700.0f;
    }
    if (model->tz <= -2200.0f) {
        model->tz = -2200.0f;
    }
    if (-110.0f <= model->tz) {
        model->tz = -110.0f;
    }
}

void taisanba_dodge_start(Task *task, ObjSolid *obj)
{
    taisanba_set_guard_atk();
    taisanba_set_target(task);
    boss3d_util_task_anim_set(task, &g_taisanba_anim_twirl);
    task->BSboss_dodge_count++;
    tsk_chg(taisanba_dodge_turn);
}

void taisanba_dodge_turn(Task *task, ObjSolid *obj)
{
    if (boss3d_util_anim_play(obj, 10.0f) == 0.0f && boss3d_util_turn_rz(task, 0, 16)) {
        if (obj->tz <= -300.0f) {
            task->BSvz = -3.0f;
        } else {
            task->BSvz = -10.0f;
        }

        if (obj->tx >= 0.0f) {
            task->BSvx = -8.0f;
        } else {
            task->BSvx = 8.0f;
        }

        task->BStimer = 30;
        tsk_chg(taisanba_dodge_run);
    }
}

void taisanba_dodge_run(Task *task, ObjSolid *obj)
{
    obj->ry += task->BSvx * 4.0f;
    boss3d_util_move_xz(task);
    taisanba_float(task);

    if (--task->BStimer <= 0) {
        tsk_chg(taisanba_dodge_stop);
    }
}

void taisanba_dodge_stop(Task *task, ObjSolid *obj)
{
    taisanba_float(task);

    if (boss3d_util_anim_play(obj, -20.0f) == 0.0f && boss3d_util_stop_xz(task, 0.2f)) {
        if (task->BSboss_dodge_count > 0) {
            task->BSboss_dodge_count = 0;
            task->BSboss_wait = 0;
        }

        taisanba_to_main(task);
    }
}

void taisanba_hit_main(Task *task, ObjSolid *obj)
{
    int at_kind;
    Task *hit;
    Task *thaisamba;
    Boss3dControls *state = &boss3D_all_work->controls;

    Task *other;

    thaisamba = boss3D_all_work->BOSS_MAIN;
    if (thaisamba == NULL) {
        return;
    }

    other = (Task *)thaisamba->obj_head;
    if (other == NULL) {
        return;
    }

    other = thaisamba->hit_by;
    hit = other;

    at_kind = thaisamba->BSguard_flags;
    if (at_kind & BOSS3D_GUARD_ALL) {
        hit = NULL;
    }

    if (hit != NULL) {
        thaisamba->BSboss_holder = other;

        switch (hit->hit_kind) {
            default:
                if (!(at_kind & BOSS3D_GUARD_OTHERS)) {
                    boss3d_util_knock_back(thaisamba);
                    taisanba_set_guard_hurt();
                    thaisamba->BSboss_reaction = BOSS_REACTION_FLINCH;
                    tsk_chg_for(thaisamba, taisanba_flinch_start);
                    boss3d_battle_add_gauge(5);
                } else {
                    boss3d_util_clear_hit_by(thaisamba);
                    return;
                }
                break;

            case HIT_KIND_IMPACT_KOBAN:
                if (!(at_kind & (BOSS3D_GUARD_KOBAN_BOUNCE | BOSS3D_GUARD_KOBAN))) {
                    thaisamba->DMG_count++;
                    boss3d_util_knock_back(thaisamba);
                    taisanba_set_guard_hurt();
                    thaisamba->BSboss_reaction = BOSS_REACTION_FLINCH;
                    tsk_chg_for(thaisamba, taisanba_flinch_hard_start);
                    boss3d_battle_add_gauge(3);
                } else {
                    boss3d_util_clear_hit_by(thaisamba);
                    return;
                }
                break;

            case HIT_KIND_IMPACT_PIPE_HEAD:
                if (!(at_kind & (BOSS3D_GUARD_PIPE_HOOK | BOSS3D_GUARD_PIPE_HEAD))) {
                    thaisamba->DMG_count++;
                    boss3d_util_knock_back(thaisamba);
                    taisanba_set_guard_hurt();
                    thaisamba->BSboss_reaction = BOSS_REACTION_FLINCH;
                    tsk_chg_for(thaisamba, taisanba_flinch_hard_start);
                    boss3d_battle_add_gauge(3);
                } else {
                    boss3d_util_clear_hit_by(thaisamba);
                    return;
                }
                break;

            case HIT_KIND_IMPACT_HARD_PUNCH:
                boss3d_battle_add_gauge(10);

            case HIT_KIND_IMPACT_NGA_HOU_BURST:
                taisanba_set_guard_hurt();
                thaisamba->BSboss_reaction = BOSS_REACTION_TOSSED;
                boss3d_util_knock_back(thaisamba);

                if (taisanba_is_underwater() == 0) {
                    tsk_chg_for(thaisamba, taisanba_toss_start);
                } else {
                    tsk_chg_for(thaisamba, taisanba_deep_toss_start);
                }
                break;

            case HIT_KIND_IMPACT_KICK:
                boss3d_battle_add_gauge(6);
                taisanba_set_guard_hurt();
                thaisamba->BSboss_reaction = BOSS_REACTION_TOSSED;
                boss3d_util_knock_back(thaisamba);

                if (taisanba_is_underwater() == 0) {
                    tsk_chg_for(thaisamba, taisanba_toss_high_start);
                } else {
                    tsk_chg_for(thaisamba, taisanba_deep_toss_high_start);
                }
                break;

            case HIT_KIND_IMPACT_RUSH:
                if (thaisamba->BSboss_reaction != BOSS_REACTION_RUSHED) {
                    boss3d_battle_add_gauge(8);
                    taisanba_set_guard_hurt();
                    thaisamba->BSboss_reaction = BOSS_REACTION_RUSHED;
                    boss3d_util_knock_back(thaisamba);
                    tsk_chg_for(thaisamba, taisanba_rushed_start);
                }
                break;

            case HIT_KIND_IMPACT_NGA_HOU:
                if (thaisamba->BSboss_reaction != BOSS_REACTION_HELD) {
                    taisanba_set_guard_demo();
                    thaisamba->BSboss_reaction = BOSS_REACTION_HELD;
                    boss3d_util_knock_back(thaisamba);
                    tsk_chg_for(thaisamba, taisanba_held_start);
                }
                break;
        }

        if (boss3d_util_sub_boss_hp(boss3d_util_get_boss_dmg(thaisamba)) <= 1200
            && taisanba_is_underwater() == 0) {
            boss3D_all_work->no_damage = 1;
        }

        if (boss3d_util_is_boss_hp_empty()) {
            switch (hit->hit_kind) {
                case HIT_KIND_IMPACT_KOBAN:
                case HIT_KIND_IMPACT_MISSILE:
                case HIT_KIND_IMPACT_PUNCH:
                case HIT_KIND_IMPACT_PIPE_SWING:
                case HIT_KIND_IMPACT_PIPE_HEAD:
                    boss3d_util_knock_back(thaisamba);
                    state->hooked = NULL;

                    if (taisanba_is_underwater() == 0) {
                        tsk_chg_for(thaisamba, taisanba_toss_start);
                    } else {
                        tsk_chg_for(thaisamba, taisanba_deep_toss_start);
                    }

                default:
                    taisanba_set_guard_demo();
                    break;
            }
        }

        thaisamba->BStaisanba_atk_kind = TAISANBA_ATK_NONE;
    }

    boss3d_util_clear_hit_by(thaisamba);
}

void taisanba_set_guard_normal(void)
{
    boss3D_all_work->BOSS_MAIN->BSguard_flags = BOSS3D_GUARD_KOBAN_BURST;
}

void taisanba_set_guard_demo(void)
{
    boss3D_all_work->BOSS_MAIN->BSguard_flags =
        BOSS3D_GUARD_PIPE_HOOK | BOSS3D_GUARD_KOBAN_BURST | BOSS3D_GUARD_ALL;
}

void taisanba_nop_2(void) {}

void taisanba_set_guard_atk(void)
{
    boss3D_all_work->BOSS_MAIN->BSguard_flags = BOSS3D_GUARD_KOBAN_BOUNCE | BOSS3D_GUARD_PIPE_HOOK
                                              | BOSS3D_GUARD_KOBAN | BOSS3D_GUARD_PIPE_HEAD
                                              | BOSS3D_GUARD_KOBAN_BURST;
}

void taisanba_nop_3(void) {}

void taisanba_set_guard_hurt(void)
{
    boss3D_all_work->BOSS_MAIN->BSguard_flags = BOSS3D_GUARD_PIPE_HOOK | BOSS3D_GUARD_KOBAN
                                              | BOSS3D_GUARD_PIPE_HEAD | BOSS3D_GUARD_KOBAN_BURST;
}

void taisanba_set_target(Task *task)
{
    task->hit_flags = HIT_FLAG_HITTABLE;
    task->hit_ref = 0;
    task->hit_kind = HIT_KIND_NONE;
}

Task *taisanba_create(void)
{
    TaisanbaWork *all;
    Boss3d *work = boss3D_all_work;

    g_taisanba_work = NULL;
    all = amem_alloc(g_sys->memory_blocks, sizeof(TaisanbaWork));
    if (all == NULL) {
        PRINTF(("BOOOOOOOOOOOOOO malloc faild\n"));
        return NULL;
    }

    g_taisanba_work = all;
    boss3D_all_work->hit_task =
        tsk_create_last_from(boss3D_all_work->stage_task, taisanba_hit_main, 0);
    boss3D_all_work->BOSS_MAIN =
        tsk_create_last_from(boss3D_all_work->stage_task, taisanba_init, 0);
    boss3D_all_work->demo_task =
        tsk_create_last_from(boss3D_all_work->system_task, boss3d_battle_nop, 0);

    work->status.boss_hp = 2000;
    return boss3D_all_work->BOSS_MAIN;
}

float taisanba_get_water_level(void)
{
    Boss3dStage *state = &boss3D_all_work->stage;
    float height = state->y - 30.0f;

    return height;
}

int taisanba_is_above_water(Task *task, float offset)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    if (taisanba_get_water_level() <= model->ty + offset) {
        return 1;
    }

    return 0;
}

int taisanba_is_underwater(void)
{
    Boss3dStage *state = &boss3D_all_work->stage;

    if (state->y == 0.0f) {
        return 0;
    }

    return 1;
}

void taisanba_drift(Task *task)
{
    Boss3dStage *state = &boss3D_all_work->stage;
    ObjSolid *model = (ObjSolid *)task->obj_head;

    model->tx += state->vel.x;
    model->ty += state->vel.y;
    model->tz += state->vel.z;
}

void taisanba_drift_create(Task *task)
{
    Task *carry = tsk_create_last_from(task, taisanba_drift_main, 0);

    carry->BSdrift_boss = task;
}

void taisanba_drift_main(Task *task, ObjSolid *obj)
{
    taisanba_drift(task->BSdrift_boss);
}

unsigned char taisanba_float_to(Task *task, float step, float max)
{
    unsigned char settled;
    float target;
    ObjSolid *model = (ObjSolid *)task->obj_head;

    if (taisanba_is_underwater() == 0) {
        target = taisanba_get_water_level() - 300.0f * model->sy;
    } else {
        target = -110.0f;
    }

    settled = boss3d_util_swing_y(task, target, step, max);
    return settled;
}

int taisanba_float(Task *task)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;
    float water;

    if (model == NULL) {
        return 0;
    }

    if (taisanba_is_underwater() == 0) {
        water = taisanba_get_water_level() - 300.0f * model->sy;
        if (water < model->ty) {
            boss3d_util_fall(task, -0.4f);
            boss3d_util_clamp_abs(&task->BSvy, 5.0f);

            if (model->ty <= water && task->BSvy < -1.0) {
                sd_location_play_solid_range(0x284, &boss3D_all_work->view, model, 1500.0f);
                taisanba_splash(task, 0.7f, 0.5f, 0.3f);
            }

            return 0;
        }

        if (model->ty < water) {
            boss3d_util_fall(task, 0.4f);
            boss3d_util_clamp_abs(&task->BSvy, 5.0f);

            if (water <= model->ty) {
                model->ty = water;
            }

            return 0;
        }

        return 1;
    }

    boss3d_util_fall(task, -0.3f);
    boss3d_util_clamp_abs(&task->BSvy, 4.0f);

    if (boss3d_util_put_on_floors(task, -20.0f)) {
        return 1;
    }

    return 0;
}

void taisanba_splash(Task *task, float scale_a, float scale_b, float scale_c)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;
    float x;
    float y;
    float z;

    x = model->tx;
    y = model->ty;
    z = model->tz;
    okutani_calc_vel_to(40.0f, 0.0f, 0.0f, 0.0f, &x, &y, &z);
    impact_atk_spray_create(task, scale_a, 70, model->tx + x, taisanba_get_water_level(),
                            model->tz + z, 0.0f, 0.0f, 0.0f);
    x = model->tx;
    y = model->ty;
    z = model->tz;
    okutani_calc_vel_to(30.0f, 0.0f, 0.0f, 0.0f, &x, &y, &z);
    impact_atk_spray_create(task, scale_b, 55, model->tx + x, taisanba_get_water_level(),
                            model->tz + z, 0.0f, 0.0f, 0.0f);
    x = model->tx;
    y = model->ty;
    z = model->tz;
    okutani_calc_vel_to(20.0f, 0.0f, 0.0f, 0.0f, &x, &y, &z);
    impact_atk_spray_create(task, scale_c, 40, model->tx + x, taisanba_get_water_level(),
                            model->tz + z, 0.0f, 0.0f, 0.0f);
}

void taisanba_bubbles(Task *task)
{
    Task *effect;
    ObjSolid *model = (ObjSolid *)task->obj_head;
    Boss3dStage *stage = &boss3D_all_work->stage;

    if ((boss3D_all_work->frame & 3) == 0) {
        effect = impact_atk_effect_scatter_create(task, IMPACT_ATK_SCATTER_BUBBLE_2, 1.0f, 0.8f,
                                                  model->tx, model->ty + 250.0f * model->sy,
                                                  model->tz, 80.0f, 80.0f, 80.0f);
        g_taisanba_work->bubble_wait--;
        if (g_taisanba_work->bubble_wait < 0 && effect != NULL && stage->y == 400.0
            && g_taisanba_work->bubbles_off == 0) {
            taisanba_bubble_sd(effect);
            g_taisanba_work->bubble_wait = okutani_rand(400) / 100 + 2;
        }
    }
}

void taisanba_bubble_sd(Task *task)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;
    int sound;
    unsigned char tries;

    for (tries = 0; tries < 11; tries++) {
        sound = okutani_rand(1000) / 250;
        if (sound != g_taisanba_work->bubble_sd) {
            break;
        }
    }

    switch (sound) {
        default:
        case 0:
            sd_location_play_solid_range(0x279, &boss3D_all_work->view, model, 1500.0f);
            break;
        case 1:
            sd_location_play_solid_range(0x27A, &boss3D_all_work->view, model, 1500.0f);
            break;
        case 2:
            sd_location_play_solid_range(0x27B, &boss3D_all_work->view, model, 1500.0f);
            break;
        case 3:
            sd_location_play_solid_range(0x27C, &boss3D_all_work->view, model, 1500.0f);
            break;
    }

    g_taisanba_work->bubble_sd = sound;
}

Task *taisanba_headbutt_create(void)
{
    Task *task;
    ObjSolid *boss_model = (ObjSolid *)boss3D_all_work->BOSS_MAIN->obj_head;

    task = tsk_create_model_last_from(boss3D_all_work->BOSS_MAIN, taisanba_headbutt_main, 0, NULL,
                                      boss_model->tx, boss_model->ty, boss_model->tz, 0, 0, 0,
                                      boss_model->sx, boss_model->sy, boss_model->sz, 0, 0);
    if (task != NULL) {
        task->hit_flags = HIT_FLAG_ATK;
        task->hit_ref = -1;
        task->hit_kind = HIT_KIND_BOSS_HEADBUTT;
        task->atk_radius = 400;
        task->atk_offset_y = 50;
        task->atk_offset_z = 0;
        boss3d_util_clear_hit_2(task);
    }

    return task;
}

void taisanba_headbutt_main(Task *task, ObjSolid *obj)
{
    Task *thaisamba;
    ObjSolid *boss_model;
    Boss3dControls *state = &boss3D_all_work->controls;

    thaisamba = boss3D_all_work->BOSS_MAIN;
    boss_model = (ObjSolid *)boss3D_all_work->BOSS_MAIN->obj_head;
    okutani_copy_solid_transform(boss_model, obj);

    if (boss3d_util_get_hit_2(task) == boss3D_all_work->impact_task
        && state->busy[IMPACT_BUSY_NGA_HOU] == 0 && boss3D_all_work->no_damage == 0) {
        task->hit_flags = 0;
        task->hit_ref = 0;
        SdSet2(0x24A);
        PRINTF(("dutuki_attack_HIT_KILL DDDDDD = %08x\n", task));
    }

    boss3d_util_clear_hit_2(task);

    if (thaisamba->BStaisanba_atk_kind != TAISANBA_ATK_HEADBUTT) {
        tsk_kill_self_and_children();
    }
}
