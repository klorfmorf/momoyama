/*
 * Author: Tomoharu Okutani
 */

#include "boss3d/momo.h"
#include "math_types.h"
#include "boss3d/balberra.h"
#include "boss3d/boss3d.h"
#include "boss3d/boss3d_battle.h"
#include "boss3d/boss3d_bg.h"
#include "boss3d/boss3d_util.h"
#include "boss3d/impact_atk.h"
#include "boss3d/momo_objs.h"
#include "sys/amem.h"
#include "sys/anime.h"
#include "sys/okutani.h"
#include "sys/scenario.h"
#include "sys/sd_location.h"
#include "sys/sd_main.h"
#include "sys/stage.h"
#include "sys/sys.h"
#include "sys/trig.h"
#include "sys/tsk.h"
#include "sys/vpak.h"
#include "sys/warp.h"
#include "waves/enums.h"
#include "gfx/momo/momo.h"

// clang-format off

// <<<<< data >>>>>
Boss3dModelAnim g_momo_anim_stand = { (unsigned int)g_momo_anim_E9C + ANIME_KIND_ANIME, 20, WAVE_MOMO };

Boss3dModelAnim g_momo_anim_hurt = { (unsigned int)g_momo_anim_1C10 + ANIME_KIND_ANIME, 20, WAVE_MOMO };

Boss3dModelAnim g_momo_anim_hurt2 = { (unsigned int)g_momo_anim_29F0 + ANIME_KIND_ANIME, 20, WAVE_MOMO };

Boss3dModelAnim g_momo_anim_hurt_hard = { (unsigned int)g_momo_anim_3778 + ANIME_KIND_ANIME, 19, WAVE_MOMO };

Boss3dModelAnim g_momo_anim_swing = { (unsigned int)g_momo_anim_7060 + ANIME_KIND_ANIME, 15, WAVE_MOMO };

Boss3dModelAnim g_momo_anim_fly = { (unsigned int)g_momo_anim_403C + ANIME_KIND_ANIME, 9, WAVE_MOMO };

Boss3dModelAnim g_momo_anim_spin = { (unsigned int)g_momo_anim_47DC + ANIME_KIND_ANIME, 8, WAVE_MOMO };

Boss3dModelAnim g_momo_anim_tail = { (unsigned int)g_momo_anim_57DC + ANIME_KIND_ANIME, 31, WAVE_MOMO };

Boss3dModelAnim g_momo_anim_dodge = { (unsigned int)g_momo_anim_6444 + ANIME_KIND_ANIME, 20, WAVE_MOMO };

Boss3dModelAnim g_momo_anim_tossed = { (unsigned int)g_momo_anim_7A9C + ANIME_KIND_ANIME, 12, WAVE_MOMO };

Boss3dModelAnim g_momo_anim_spin_fly = { (unsigned int)g_momo_anim_8558 + ANIME_KIND_ANIME, 13, WAVE_MOMO };

Boss3dModelAnim g_momo_anim_barge = { (unsigned int)g_momo_anim_8EF8 + ANIME_KIND_ANIME, 11, WAVE_MOMO };

Boss3dModelAnim g_momo_anim_barge_back = { (unsigned int)g_momo_anim_9AF0 + ANIME_KIND_ANIME, 21, WAVE_MOMO };

Boss3dModelAnim g_momo_anim_pull = { (unsigned int)g_momo_anim_A340 + ANIME_KIND_ANIME, 11, WAVE_MOMO };

#if defined(JAPAN_0) || defined(JAPAN_1)
Boss3dModelAnim g_momo_anim_unused = { (unsigned int)g_momo_anim_A6E4 + ANIME_KIND_ANIME, 21, WAVE_MOMO };
#else
Boss3dModelAnim g_momo_anim_unused = { (unsigned int)g_momo_anim_A340 + ANIME_KIND_ANIME, 11, WAVE_MOMO };
#endif

// <<<<< bss >>>>>
MomoWork *boss_03_all_work;
// clang-format on

void momo_init(Task *task, ObjSolid *obj)
{
    ObjSolid *model;
    Boss3d *work;

    boss3D_all_work->transformed = 1;

    if (g_sys->stage_group == STAGE_GROUP_BOSS3D) {
        if (warp_is_same_stage() == 0) {
            SdSet2(0x16A);
        }
    } else {
        SdSet2(0x16B);
    }

    work = boss3D_all_work;
    tsk_reset(task);
    model = okutani_add_solid(task, (unsigned int)g_momo_anim_E9C + ANIME_KIND_ANIME,
                              g_impact_atk_fog_dl, 0.0f, -200.0f, -500.0f, 0, 0, 0, 0.4f, 0.4f,
                              0.4f, WAVE_MOMO, 0);
    model->cull = 0;
    boss3D_all_work->boss_model = model;

    task->BSpart_id = 100;
    task->hit_flags = HIT_FLAG_HITTABLE;
    task->hit_ref = 0;
    task->width = 200;
    task->height = 500;
    task->offset_y = 0;
    task->BShit_part = 100;

    momo_set_target(task);
    task->BSbuf00I = 0;
    task->BSbuf01U = 0;
    task->BSbuf02I = 0;
    task->BSbuf03I = 0;
    task->BSboss_phase = 0;
    task->BSboss_wait = 100;
    task->AT_COUNT = 0;
    task->AT_KIND = MOMO_ATK_NONE;
    task->BSboss_reaction = BOSS_REACTION_NONE;
    task->BSboss_holder = NULL;
    task->DMG_count = 0;

    boss3d_util_anim_set(model, &g_momo_anim_stand);
    tsk_create_last(momo_objs_trail_rec, 0);
    momo_objs_afterimage_create(task, 10, 0x80);
    momo_objs_afterimage_create(task, 20, 0x40);
    momo_objs_shield_create();
    momo_objs_halo_create(task);
    momo_objs_aura_create(task, 0x155);
    momo_objs_aura_create(task, 0x2AA);
    momo_objs_aura_create(task, 0x3FF);
    momo_objs_reset();
    momo_set_guard_demo();

    work->status.boss_hp = 2000;
    task->BSvy = 1.0f;
    tsk_chg(momo_intro_wait);
}

void momo_intro_wait(Task *task, ObjSolid *obj)
{
    momo_set_guard_demo();
    boss3d_util_task_anim_loop(task, 80.0f);
    task->BSvy = 0.3f;
#ifdef EUROPE
    if (g_sys->stage_group == STAGE_GROUP_BOSS3D) {
        task->BStimer = 100;
    } else {
        task->BStimer = 90;
    }
#else
    task->BStimer = 100;
#endif
    tsk_chg(momo_intro_smoke);
}

void momo_intro_smoke(Task *task, ObjSolid *obj)
{
    if ((--task->BStimer & 7) == 0) {
        impact_atk_effect_scatter_create(task, IMPACT_ATK_SCATTER_EXPLOSION, 0.6f, 0.1f, obj->tx,
                                         -10.0f, obj->tz, 60.0f, 3.0f, 20.0f);
    }
    if ((task->BStimer & 3) == 0) {
        impact_atk_effect_scatter_create(task, IMPACT_ATK_SCATTER_SMOKE_SLOW, 0.6f, 0.2f, obj->tx,
                                         -6.0f, obj->tz, 60.0f, 3.0f, 40.0f);
    }

    if (task->BStimer == 2) {
        if (g_sys->stage_group == STAGE_GROUP_BOSS3D) {
            scTalkStart(SC_IMPACT_530);
        } else {
#ifdef EUROPE
            task->BStimer2 = 1;
#else
            task->BStimer2 = 80;
#endif
        }

        tsk_chg(momo_intro_talk);
    }
}

void momo_intro_talk(Task *task, ObjSolid *obj)
{
    if ((--task->BStimer & 7) == 0) {
        impact_atk_effect_scatter_create(task, IMPACT_ATK_SCATTER_EXPLOSION, 0.6f, 0.1f, obj->tx,
                                         -10.0f, obj->tz, 60.0f, 3.0f, 20.0f);
    }
    if ((task->BStimer & 3) == 0) {
        impact_atk_effect_scatter_create(task, IMPACT_ATK_SCATTER_SMOKE_SLOW, 0.6f, 0.2f, obj->tx,
                                         -6.0f, obj->tz, 60.0f, 3.0f, 40.0f);
    }

    if (g_sys->stage_group == STAGE_GROUP_BOSS3D) {
        if (scenario_is_running() == 0) {
            SdSet2(0x37);
            tsk_chg(momo_intro_rise);
        }
    } else if (--task->BStimer2 == 0) {
        SdSet2(0x37);
        tsk_chg(momo_intro_rise);
    }
}

void momo_intro_rise(Task *task, ObjSolid *obj)
{
    if ((--task->BStimer & 7) == 0) {
        impact_atk_effect_scatter_create(task, IMPACT_ATK_SCATTER_EXPLOSION, 0.6f, 0.1f, obj->tx,
                                         -10.0f, obj->tz, 60.0f, 3.0f, 20.0f);
    }
    if ((task->BStimer & 3) == 0) {
        impact_atk_effect_scatter_create(task, IMPACT_ATK_SCATTER_SMOKE_SLOW, 0.6f, 0.2f, obj->tx,
                                         -6.0f, obj->tz, 60.0f, 3.0f, 40.0f);
    }

    if (boss3d_util_move_y_to(task, -127.0f)) {
        task->BStimer = 0;
        tsk_chg(momo_intro_eyes);
    }
}

void momo_intro_eyes(Task *task, ObjSolid *obj)
{
    if (++task->BStimer == 1) {
        scTalkStart(SC_BOSSNAME_668);
        boss3d_bg_flash(0xFF, 0xFF, 0xFF, 0xFF);
        momo_objs_eye_glow_create(task, obj->sx * 15.0f + obj->tx, obj->sy * 347.0f + obj->ty,
                                  obj->sz * 40.0f + obj->tz, 0);
        momo_objs_eye_glow_create(task, obj->sx * -15.0f + obj->tx, obj->sy * 347.0f + obj->ty,
                                  obj->sz * 40.0f + obj->tz, 0);
    }

    if (task->BStimer == 280) {
        boss3D_all_work->demo_phase = 1;
        tsk_chg(momo_intro_idle);
    }
}

void momo_intro_idle(Task *task, ObjSolid *obj)
{
    boss3d_util_task_anim_loop(task, 80.0f);
}

void momo_fight_start(Task *task, ObjSolid *obj)
{
    obj->header.pri = 5;
    momo_to_main(task);
}

void momo_defeat_wait(Task *task, ObjSolid *obj)
{
    momo_set_target(task);
    boss_03_all_work->trail_on = 0;
    momo_set_guard_demo();
    task->BSpart_id = 0x82;
    task->BStimer = 200;
}

void momo_defeat_start(Task *task, ObjSolid *obj)
{
    momo_set_target(task);
    boss_03_all_work->trail_on = 0;
    momo_set_guard_demo();
    task->BSpart_id = 0x82;
    task->BStimer = 200;
    tsk_chg(momo_defeat_rise);
}

void momo_defeat_rise(Task *task, ObjSolid *obj)
{
    if (--task->BStimer == 0) {
        boss3d_util_task_anim_set(task, &g_momo_anim_hurt2);
        SdSet2(0x4A);
        impact_atk_ring_create(task, obj->tx, obj->ty + 50.0f, obj->tz);
        impact_atk_swell_create(1, obj->tx, obj->ty, obj->tz);
        vpak_set_duration(0, 120);
        vpak_action(0, VPAK_START, 0xAAAAAAAA);
        task->BStimer = 120;
        task->BStimer2 = 0;
        tsk_chg(momo_defeat_burn);
    }

    obj->ty += 1.0f;
}

void momo_defeat_burn(Task *task, ObjSolid *obj)
{
    if (--task->BStimer2 <= 0) {
        SdSet2(0x276);
        task->BStimer2 = okutani_rand(800) / 100 + 7;
    }

    impact_atk_effect_scatter_create(task, IMPACT_ATK_SCATTER_EXPLOSION, 1.0f, 1.0f, obj->tx,
                                     obj->ty + 50.0f, obj->tz, 100.0f, 80.0f, 80.0f);
    boss3d_util_anim_play(obj, 100.0f);

    if (--task->BStimer == 1) {
        boss3D_all_work->demo_phase = 1;
    }

    if (task->BStimer == 0) {
        tsk_chg(momo_defeat_place);
        vpak_set_duration(0, 10000);
        vpak_action(0, VPAK_START, 0x11111111);
    }
}

void momo_defeat_place(Task *task, ObjSolid *obj)
{
    ObjSolid *model = obj;

    model->rx = 0;
    model->ry = 0;
    model->rz = 0;
    model->ty = -135.0f;
    model->tx = 0.0f;
    model->tz = -500.0f;

    task->BSvx = 0.0f;
    task->BSvy = 0.4f;
    task->BSvz = 0.0f;

    boss3d_util_task_anim_set(task, &g_momo_anim_tossed);
    model->time = 2.0f;
    momo_set_guard_normal();
    task->BSguard_flags |= BOSS3D_GUARD_NGA_HOU;
    tsk_chg(momo_defeat_float);
}

void momo_defeat_float(Task *task, ObjSolid *obj)
{
    boss3d_util_swing_y(task, -135.0f, 0.02f, 0.4f);

    if (task->hit_by != NULL) {
        task->BSdefeat_x = obj->tx;
        tsk_chg(momo_defeat_shake);
    }
}

void momo_defeat_shake(Task *task, ObjSolid *obj)
{
    Boss3dControls *state = &boss3D_all_work->controls;
    int shake;

    if (g_sys->cur_frame_buf != 0) {
        shake = 3;
    } else {
        shake = -3;
    }

    obj->tx = task->BSdefeat_x + shake;

    if (state->busy[IMPACT_BUSY_NGA_HOU] >= 10) {
        task->BStimer = 60;
        task->BSvx = 0.0f;
        task->BSvy = 0.0f;
        task->BSvz = -10.0f;
        SdSet2(0x34E);
        tsk_chg(momo_defeat_fall);
    }
}

void momo_defeat_fall(Task *task, ObjSolid *obj)
{
    boss3d_util_anim_play(obj, 100.0f);

    if (--task->BStimer == 0) {
        boss3D_all_work->demo_phase = 3;
        tsk_chg(momo_defeat_idle);
    } else {
        boss3d_util_stop_z(task, 0.2f);
        obj->tz -= 0.5;
    }
}

void momo_defeat_idle(Task *task, ObjSolid *obj)
{
    obj->tz -= 0.5;
    boss3d_util_anim_play(obj, 80.0f);
}

void momo_victory_start(Task *task, ObjSolid *obj)
{
    momo_set_target(task);
    boss_03_all_work->trail_on = 0;
    boss_03_all_work->dark_alpha = 0;
    SdSet2(0x152 | SD_SE_FADE_OUT);
    momo_set_guard_demo();
    task->BSboss_reaction = BOSS_REACTION_NONE;
    task->AT_KIND = MOMO_ATK_NONE;
    boss3d_util_task_anim_set(task, &g_momo_anim_stand);
    tsk_chg(momo_victory_turn);
}

void momo_victory_turn(Task *task, ObjSolid *obj)
{
    boss3d_util_anim_loop(obj, 80.0f);

    if (boss3d_util_turn_rz(task, 0, 6) && boss3d_util_turn_rx(task, 0, 6)) {
        okutani_set_vel_to(3.0f, 0.0f, -80.0f, -700.0f, task);
        tsk_chg(momo_victory_return);
    }
}

void momo_victory_return(Task *task, ObjSolid *obj)
{
    unsigned char done;

    boss3d_util_anim_loop(obj, 80.0f);
    done = boss3d_util_turn_to_center(task, 80.0f, 4);
    done += boss3d_util_move_x_to(task, 0.0f);
    done += boss3d_util_move_y_to(task, -80.0f);
    done += boss3d_util_move_z_to(task, -700.0f);

    if (done == 4) {
        tsk_chg(momo_victory_idle);
    }
}

void momo_victory_idle(Task *task, ObjSolid *obj)
{
    boss3d_util_anim_loop(obj, 80.0f);
}

void momo_main(Task *task, ObjSolid *obj)
{
    Boss3dControls *state = &boss3D_all_work->controls;

    momo_set_guard_normal();
    momo_set_target(task);
    task->BSboss_reaction = BOSS_REACTION_NONE;
    task->AT_KIND = MOMO_ATK_NONE;
    boss_03_all_work->trail_on = 1;
    boss_03_all_work->dark_alpha = 0;

    if (boss3d_util_is_oil_empty()) {
        tsk_chg(momo_victory_start);
    } else if (boss3d_util_is_boss_hp_empty()) {
        boss3D_all_work->result = 1;
    } else if (state->busy[IMPACT_BUSY_NGA_HOU] == 2) {
        tsk_chg(momo_wince_start);
    } else {
        momo_think(task);
        boss3d_util_anim_loop(obj, 80.0f);
        boss3d_util_wander_x(task, -400.0f, 400.0f, 0.1f, 4.0f);
        boss3d_util_wander_y(task, -150.0f, 50.0f, 0.1f, 4.0f);
        boss3d_util_wander_z(task, -700.0f, -200.0f, 0.1f, 3.0f);
        boss3d_util_tilt_xz(task, task->BSvx, task->BSvz,
                            boss3d_util_get_lean_angle(task, 0x80, 4.0f, 3.0f), 0);
    }
}

void momo_think(Task *task)
{
    Boss3d *work = boss3D_all_work;

    if (work->status.boss_hp > 1500) {
        if (task->BSboss_phase != 0) {
            task->AT_COUNT = 0;
            task->BSboss_phase = 0;
        }
    } else if (work->status.boss_hp > 1000) {
        if (task->BSboss_phase != 1) {
            task->AT_COUNT = 0;
            task->BSboss_phase = 1;
        }
    } else {
        if (task->BSboss_phase != 2) {
            task->AT_COUNT = 0;
            task->BSboss_phase = 2;
        }
    }

    if (--task->BSboss_wait <= 0) {
        switch (task->BSboss_phase) {
            case 0:
                momo_script_0(task);
                break;
            case 1:
                momo_script_1(task);
                break;
            case 2:
            default:
                momo_script_2(task);
                break;
        }
    }
}

void momo_script_0(Task *task)
{
    switch (task->AT_COUNT) {
        case 0:
        default:
            momo_set_atk(task, MOMO_ATK_ZIGZAG, 100);
            break;
        case 1:
            momo_set_atk(task, MOMO_ATK_BARGE, 100);
            break;
        case 2:
            momo_set_atk(task, MOMO_ATK_ZIGZAG, 20);
            break;
        case 3:
            momo_set_atk(task, MOMO_ATK_BARGE, 100);
            break;
        case 4:
            momo_set_atk(task, MOMO_ATK_ZIGZAG, 40);
            break;
        case 5:
            momo_set_atk(task, MOMO_ATK_TAIL, 100);
            break;
        case 6:
            momo_set_atk(task, MOMO_ATK_ZIGZAG, 60);
            break;
        case 7:
            momo_set_atk(task, MOMO_ATK_ZIGZAG, 100);
            break;
        case 8:
            momo_set_atk(task, MOMO_ATK_TAIL, 50);
            break;
        case 9:
            momo_set_atk(task, MOMO_ATK_BARGE, 80);
            break;
        case 10:
            momo_set_atk(task, MOMO_ATK_TAIL, 100);
            task->AT_COUNT = 0;
            break;
    }
}

void momo_script_1(Task *task)
{
    switch (task->AT_COUNT) {
        case 0:
        default:
            momo_set_atk(task, MOMO_ATK_TAIL, 40);
            break;
        case 1:
            momo_set_atk(task, MOMO_ATK_SHIELD, 60);
            break;
        case 2:
            momo_set_atk(task, MOMO_ATK_TAIL, 100);
            break;
        case 3:
            momo_set_atk(task, MOMO_ATK_TWIRL, 100);
            break;
        case 4:
            momo_set_atk(task, MOMO_ATK_BARGE, 20);
            break;
        case 5:
            momo_set_atk(task, MOMO_ATK_ZIGZAG, 80);
            break;
        case 6:
            momo_set_atk(task, MOMO_ATK_TAIL, 40);
            break;
        case 7:
            momo_set_atk(task, MOMO_ATK_TAIL, 100);
            break;
        case 8:
            momo_set_atk(task, MOMO_ATK_BARGE, 20);
            break;
        case 9:
            momo_set_atk(task, MOMO_ATK_ZIGZAG, 80);
            break;
        case 10:
            momo_set_atk(task, MOMO_ATK_SHIELD, 60);
            task->AT_COUNT = 0;
            break;
    }
}

void momo_script_2(Task *task)
{
    switch (task->AT_COUNT) {
        case 0:
        default:
            momo_set_atk(task, MOMO_ATK_METEOR, 80);
            break;
        case 1:
            momo_set_atk(task, MOMO_ATK_SHIELD, 20);
            break;
        case 2:
            momo_set_atk(task, MOMO_ATK_TWIRL, 60);
            break;
        case 3:
            momo_set_atk(task, MOMO_ATK_TWIRL, 60);
            break;
        case 4:
            momo_set_atk(task, MOMO_ATK_METEOR, 80);
            break;
        case 5:
            momo_set_atk(task, MOMO_ATK_SHIELD, 60);
            break;
        case 6:
            momo_set_atk(task, MOMO_ATK_METEOR, 80);
            break;
        case 7:
            momo_set_atk(task, MOMO_ATK_SHIELD, 20);
            break;
        case 8:
            momo_set_atk(task, MOMO_ATK_TWIRL, 20);
            break;
        case 9:
            momo_set_atk(task, MOMO_ATK_BARGE, 30);
            break;
        case 10:
            momo_set_atk(task, MOMO_ATK_SHIELD, 20);
            task->AT_COUNT = 0;
            break;
    }
}

void momo_set_atk(Task *task, unsigned char attack, int delay)
{
    task->BSboss_wait = delay;
    task->AT_COUNT++;
    task->AT_KIND = attack;

    switch (attack) {
        case MOMO_ATK_NONE:
        default:
            task->AT_KIND = MOMO_ATK_NONE;
            task->BSboss_wait = 10;
            break;
        case MOMO_ATK_BARGE:
            tsk_chg_for(task, momo_barge_start);
            break;
        case MOMO_ATK_ZIGZAG:
            tsk_chg_for(task, momo_zigzag_start);
            break;
        case MOMO_ATK_TWIRL:
            tsk_chg(momo_twirl_start);
            break;
        case MOMO_ATK_METEOR:
            tsk_chg_for(task, momo_meteor_start);
            break;
        case MOMO_ATK_TAIL:
            tsk_chg_for(task, momo_tail_start);
            break;
        case MOMO_ATK_SHIELD:
            tsk_chg_for(task, momo_shield_start);
            break;
    }
}

void momo_to_main(Task *task)
{
    task->AT_KIND = MOMO_ATK_NONE;
    task->BSboss_reaction = BOSS_REACTION_NONE;
    task->hit_flags = HIT_FLAG_HITTABLE;
    task->hit_ref = 0;
    task->hit_kind = HIT_KIND_NONE;

    momo_set_guard_normal();
    boss3d_util_task_anim_set(task, &g_momo_anim_stand);
    tsk_chg_for(task, momo_main);
}

void momo_nop(Task *task, ObjSolid *obj) {}

void momo_barge_start(Task *task, ObjSolid *obj)
{
    PRINTF(("ZUKAZUKAZUKAZUKAZUKA START\n"));
    boss3d_util_task_anim_set(task, &g_momo_anim_barge);
    task->BSvx = 0.0f;
    task->BSvy = 0.0f;
    task->BSvz = 0.0f;

    task->BSbarge_count = okutani_rand(200) / 100 + 2;
    okutani_calc_vel_to(6.0f, obj->tx, obj->ty, obj->tz, &task->BSvx, &task->BSvy, &task->BSvz);
    tsk_chg(momo_barge_back);
    task->BSvy = 2.0f;
}

void momo_barge_back(Task *task, ObjSolid *obj)
{
    boss3d_util_move_xz(task);
    boss3d_util_move_y_to(task, -80.0f);
    boss3d_util_turn_rz(task, 0, 6);

    if (boss3d_util_task_anim_play(task, 80.0f) == 0.0f) {
        boss_03_all_work->trail_on = 0;
        boss3d_util_task_anim_set(task, &g_momo_anim_barge_back);
        momo_set_guard_atk();
        task->BSvx = -task->BSvx * 3.0f;
        task->BSvy = 0.0f;
        task->BSvz = -task->BSvz * 3.0f;

        if (okutani_rand_bool()) {
            task->BSbarge_away_x = 1000;
        } else {
            task->BSbarge_away_x = -1000;
        }

        if (okutani_rand_bool()) {
            task->BSbarge_away_y = -480;
        } else {
            task->BSbarge_away_y = 320;
        }

        obj->ry = okutani_yaw_to(task->BSvx, task->BSvz, 0.0f, 0.0f);
        obj->rx = 0;
        obj->rz = 0;
        momo_barge_hit_create();
        tsk_chg(momo_barge_away);
    }
}

void momo_barge_away(Task *task, ObjSolid *obj)
{
    boss3d_util_steer_to(task->BSbarge_away_x, task->BSbarge_away_y, -2000.0f, task, 8);
    boss3d_util_move(task);
    boss3d_util_anim_loop(obj, 40.0f);

    if (boss3d_util_anim_has_passed(obj, 40.0f, 1.0f)) {
        sd_location_play_solid_range(0x248, &boss3D_all_work->view, obj, 1500.0f);
    }

    obj->ry = okutani_yaw_to(task->BSvx, task->BSvz, 0.0f, 0.0f);
    obj->rx = 0;
    obj->rz = 0;

    if (obj->tz <= -1900.0) {
        task->BSvx = -task->BSvx * 2;
        task->BSvy = 0.0f;
        task->BSvz = -task->BSvz * 2;
        tsk_chg(momo_barge_charge);
    }
}

void momo_barge_charge(Task *task, ObjSolid *obj)
{
    PRINTF(("ZUKAZUKAZUKAZUKAZUKA START2\n"));
    boss3d_util_steer_to(0.0f, 0.0f, 20.0f, task, 10);
    boss3d_util_move(task);
    boss3d_util_anim_loop(obj, 10.0f);

    if (boss3d_util_anim_has_passed(obj, 10.0f, 1.0f)) {
        sd_location_play_solid_range(0x248, &boss3D_all_work->view, obj, 1500.0f);
    }

    obj->ry = okutani_yaw_to(task->BSvx, task->BSvz, 0.0f, 0.0f);
    obj->rx = 0;
    obj->rz = 0;

    if (okutani_task_dist(task, boss3D_all_work->impact_task) <= 160.0) {
        task->BSvx = 0.0f;
        task->BSvy = 0.0f;
        task->BSvz = 0.0f;
        task->BStimer = 100;
        task->BStimer2 = 10;

        okutani_calc_vel_to(4.0f, obj->tx, 0.0f, obj->tz, &task->BSvx, &task->BSvy, &task->BSvz);
        task->AT_KIND = MOMO_ATK_BARGE_PUSH;
        tsk_chg(momo_barge_push);
    }
}

void momo_barge_push(Task *task, ObjSolid *obj)
{
    boss3d_util_anim_loop(obj, 30.0f);

    if (boss3d_util_anim_has_passed(obj, 30.0f, 1.0f)) {
        sd_location_play_solid_range(0x248, &boss3D_all_work->view, obj, 1500.0f);
    }

    if (--task->BStimer2 < 0) {
        boss3d_util_move(task);

        if (--task->BStimer < 0) {
            if (--task->BSbarge_count != 0) {
                task->BSvx = -task->BSvx * 3.0f;
                task->BSvy = 0.0f;
                task->BSvz = -task->BSvz * 3.0f;
                task->AT_KIND = MOMO_ATK_BARGE;
                momo_barge_hit_create();
                tsk_chg(momo_barge_away);

                return;
            }

            if (obj->tx > 0.0f) {
                task->BSvx = -4.0f;
            } else {
                task->BSvx = 4.0f;
            }

            task->BSvy = 0.0f;
            task->BSvz = 0.0f;
            tsk_chg(momo_barge_turn);
        }
    }
}

void momo_barge_turn(Task *task, ObjSolid *obj)
{
    if (boss3d_util_turn_rz(task, 0, 8)) {
        if (boss3d_util_anim_play(obj, 30.0f) == 0.0f) {
            momo_set_guard_normal();
            boss3d_util_task_anim_set(task, &g_momo_anim_barge);
            obj->time = 10.0f;
            tsk_chg(momo_barge_end);
        }
    }
}

void momo_barge_end(Task *task, ObjSolid *obj)
{
    if (boss3d_util_anim_play(obj, -80.0f) == 0.0f) {
        momo_to_main(task);
    }
}

void momo_zigzag_start(Task *task, ObjSolid *obj)
{
    if (boss3d_util_turn_rz(task, 0, 6) && boss3d_util_turn_rx(task, 0, 6)) {
        if (obj->tx >= 0.0f) {
            okutani_set_vel_to(6.0f, 500.0f, 30.0f, -800.0f, task);
        } else {
            okutani_set_vel_to(6.0f, -500.0f, 30.0f, -800.0f, task);
        }

        task->BSzigzag_shots = okutani_rand(400) / 100 + 4;
        tsk_chg(momo_zigzag_approach);
    }
}

void momo_zigzag_approach(Task *task, ObjSolid *obj)
{
    boss3d_util_move(task);
    obj->ry += 0x10;

    if (obj->tz < -790.0f && -810.0f < obj->tz) {
        task->BSvx = (obj->tx >= 0.0f) ? -3.0 : 3.0;
        task->BSvy = 3.7f;
        task->BSvz = 0.0f;
        boss3d_util_task_anim_set(task, &g_momo_anim_fly);
        tsk_chg(momo_zigzag_shoot);
    }
}

void momo_zigzag_shoot(Task *task, ObjSolid *obj)
{
    obj->ry = okutani_solid_yaw_to(0.0f, 0.0f, obj);

    if (boss3d_util_anim_play(obj, 20.0f) == 0.0f) {
        momo_shoot_marble(task, 26);

        if (--task->BSzigzag_shots != 0) {
            task->BStimer = 64;
            task->BSvy = -task->BSvy;
            boss3d_util_task_anim_set(task, &g_momo_anim_spin);
            tsk_chg(momo_zigzag_move);
        } else {
            momo_to_main(task);
        }
    }
}

void momo_zigzag_move(Task *task, ObjSolid *obj)
{
    if (boss3d_util_anim_play(obj, 20.0f) == 0.0f) {
        boss3d_util_move(task);
        obj->ry += 0x10;

        if (--task->BStimer == 0) {
            boss3d_util_task_anim_set(task, &g_momo_anim_fly);
            tsk_chg(momo_zigzag_shoot);
        }
    }
}

void momo_twirl_start(Task *task, ObjSolid *obj)
{
    if (boss3d_util_turn_rz(task, 0, 6) && boss3d_util_turn_rx(task, 0, 6)) {
        if (obj->tx >= 0.0f) {
            okutani_set_vel_to(6.0f, 500.0f, 30.0f, -800.0f, task);
        } else {
            okutani_set_vel_to(6.0f, -500.0f, 30.0f, -800.0f, task);
        }

        boss3d_util_task_anim_set(task, &g_momo_anim_fly);
        tsk_chg(momo_twirl_approach);
    }
}

void momo_twirl_approach(Task *task, ObjSolid *obj)
{
    boss3d_util_turn_ry(task, 0, 8);
    boss3d_util_move(task);

    if (obj->tz < -790.0f && obj->tz > -810.0f) {
        if (obj->tx >= 0.0f) {
            okutani_set_vel_to(6.0f, -500.0f, -210.0f, -800.0f, task);
        } else {
            okutani_set_vel_to(6.0f, 500.0f, -210.0f, -800.0f, task);
        }

        obj->ry = 0;
        boss3d_util_task_anim_set(task, &g_momo_anim_fly);
        tsk_chg(momo_twirl_cross);
    }
}

void momo_twirl_cross(Task *task, ObjSolid *obj)
{
    if (boss3d_util_anim_play(obj, 80.0f) == 0.0f) {
        obj->ry += 0x40;
        obj->ry &= ANGLE_MASK;

        if (obj->ry == 0) {
            momo_shoot_marble(task, 22);
        }

        boss3d_util_move(task);

        if (obj->ty < -210.0f) {
            boss3d_util_task_anim_set(task, &g_momo_anim_spin);
            tsk_chg(momo_twirl_end);
        }
    }
}

void momo_twirl_end(Task *task, ObjSolid *obj)
{
    obj->ry = okutani_solid_yaw_to(0.0f, 0.0f, obj);

    if (boss3d_util_anim_play(obj, 80.0f) == 0.0f) {
        momo_to_main(task);
    }
}

void momo_meteor_start(Task *task, ObjSolid *obj)
{
    if (boss3d_util_turn_rz(task, 0, 6)) {
        if (boss3d_util_turn_rx(task, 0, 6)) {
            okutani_set_vel_to(10.0f, 0.0f, -80.0f, -900.0f, task);
            boss3d_util_task_anim_set(task, &g_momo_anim_fly);
            boss_03_all_work->dark_alpha = 0;
            tsk_chg(momo_meteor_move);
        }
    }
}

void momo_meteor_move(Task *task, ObjSolid *obj)
{
    unsigned char done;

    done = boss3d_util_turn_to_center(task, 80.0f, 4);
    done += boss3d_util_move_x_to(task, 0.0f);
    done += boss3d_util_move_y_to(task, -80.0f);
    done += boss3d_util_move_z_to(task, -900.0f);

    if (done == 4) {
        task->BSmeteor_rock_wait = 100;
        boss_03_all_work->trail_on = 0;
        momo_set_guard_atk();
        SdSet2(0x152);
        SdSet2(0x108);
        tsk_chg(momo_meteor_fade);
    }
}

void momo_meteor_fade(Task *task, ObjSolid *obj)
{
    float z = -1100.0f;
    float x;
    float y;

    boss3d_util_task_anim_play(task, 100.0f);

    if (obj->time >= 6.0) {
        obj->time = 6.0f;
    }

    boss_03_all_work->dark_alpha++;
    boss3d_bg_flash(0, 0, 0x4C, boss_03_all_work->dark_alpha);

    if (--task->BSmeteor_rock_wait == 0) {
        okutani_polar_to_xy(200.0f, okutani_rand(0x400), &x, &y);
        momo_objs_rock_create(task, 1.0f, x, y, z, 0.0f, 0.0f, 14.0f);
        task->BSmeteor_rock_wait = 10;
    }

    if (boss_03_all_work->dark_alpha == 200) {
#ifdef EUROPE
        task->BStimer = 750;
#else
        task->BStimer = 1000;
#endif
        task->BStimer2 = 1;
        task->BSmeteor_interval = 100;
        tsk_chg(momo_meteor_fire);
    }
}

void momo_meteor_fire(Task *task, ObjSolid *obj)
{
    float z = -1100.0f;
    float x;
    float y;

    task->BSvz = 2.0f;
    boss3d_util_move_z_to(task, -1400.0f);
    boss3d_bg_flash(0, 0, 0x4C, boss_03_all_work->dark_alpha);

    if (--task->BSmeteor_rock_wait == 0) {
        okutani_polar_to_xy(200.0f, okutani_rand(0x400), &x, &y);
        momo_objs_rock_create(task, 1.0f, x, y, z, 0.0f, 0.0f, 14.0f);
        task->BSmeteor_rock_wait = 50;
    }

    if (--task->BStimer2 == 0 && task->BStimer > 0) {
        momo_objs_meteor_create(task, 140.0f, 8.0f);

        if ((task->BSmeteor_interval -= 10) <= 70) {
            task->BSmeteor_interval = 70;
        }

        task->BStimer2 = task->BSmeteor_interval;
    }

    if (task->BStimer == -100) {
        momo_objs_meteor_create(task, 0.0f, 16.0f);
    }

    if (--task->BStimer < -200) {
        boss_03_all_work->dark_alpha = 0;
        SdSet2(0x152 | SD_SE_FADE_OUT);
        momo_to_main(task);
    }
}

void momo_tail_start(Task *task, ObjSolid *obj)
{
    boss3d_util_anim_loop(obj, 80.0f);
    okutani_polar_to_xy(430.0f, okutani_angle_to(obj->tx, obj->tz, 0.0f, 0.0f), &task->BSapproach_x,
                        &task->BSapproach_z);
    obj->rx = 0;
    obj->ry = okutani_solid_yaw_to(0.0f, 0.0f, obj);
    obj->rz = 0;
    tsk_chg(momo_tail_jump);
}

void momo_tail_jump(Task *task, ObjSolid *obj)
{
    unsigned char there = 0;

    boss3d_util_anim_loop(obj, 80.0f);
    task->BSvz = task->BSvx = 8.0f;
    task->BSvy = 12.0f;

    there += boss3d_util_move_x_to(task, task->BSapproach_x);
    there += boss3d_util_move_y_to(task, 500.0f);
    there += boss3d_util_move_z_to(task, task->BSapproach_z);

    obj->rx = 0;
    obj->ry = okutani_solid_yaw_to(0.0f, 0.0f, obj);
    obj->rz = 0;

    if (there == 3) {
        task->BScircle_angle = okutani_angle_to(obj->tx, obj->tz, 0.0f, 0.0f);
        okutani_polar_to_xy(400.0f, task->BScircle_angle, &obj->tx, &obj->tz);
        task->BScircle_turn = (obj->tx >= 0.0f) ? 0x3FE : 2;
        task->BStimer2 = 60;
        tsk_chg(momo_tail_circle);
    }
}

void momo_tail_circle(Task *task, ObjSolid *obj)
{
    obj->ry = okutani_solid_yaw_to(0.0f, 0.0f, obj);
    task->BScircle_angle = (task->BScircle_turn + task->BScircle_angle) & 0x3FF;
    if (task->BScircle_angle < 0x280) {
        task->BScircle_turn = 2;
    }
    if (task->BScircle_angle > 0x380) {
        task->BScircle_turn = 0x3FE;
    }

    okutani_polar_to_xy(400.0f, task->BScircle_angle, &obj->tx, &obj->tz);

    if (--task->BStimer2 == 0) {
        boss3d_util_clear_hit_2(task);
        boss3d_util_task_anim_set(task, &g_momo_anim_tail);
        task->hit_flags = HIT_FLAG_HITTABLE | HIT_FLAG_ATK;
        task->hit_ref = (unsigned int)&g_momo_hit_A7A0;
        task->hit_kind = HIT_KIND_BOSS_TAIL;
        momo_set_guard_normal();
        tsk_chg(momo_tail_strike);
    }
}

void momo_tail_strike(Task *task, ObjSolid *obj)
{
    Boss3dControls *state = &boss3D_all_work->controls;

    task->BSvy = 12.0f;

    if (boss3d_util_move_y_to(task, -40.0f)) {
        if (boss3d_util_anim_has_passed(obj, 80.0f, 22.0f)) {
            sd_location_play_solid(0x247, &boss3D_all_work->view, obj);
        }

        if (boss3d_util_task_anim_play(task, 80.0f) == 0.0f) {
            task->hit_flags = HIT_FLAG_HITTABLE;
            task->hit_ref = 0;
            task->hit_kind = HIT_KIND_NONE;
            momo_set_guard_normal();
            tsk_chg(momo_tail_end);

            return;
        }
    }

    if (boss3d_util_get_hit_2(task) == boss3D_all_work->impact_task
        && state->busy[IMPACT_BUSY_NGA_HOU] == 0 && boss3D_all_work->no_damage == 0) {
        task->hit_flags = HIT_FLAG_HITTABLE;
        task->hit_ref = 0;
        task->hit_kind = HIT_KIND_NONE;
        SdSet2(0x24A);
    }

    boss3d_util_clear_hit_2(task);
}

void momo_tail_end(Task *task, ObjSolid *obj)
{
    if (boss3d_util_task_anim_play(task, -100.0f) == 0.0f) {
        momo_to_main(task);
    }
}

void momo_shield_start(Task *task, ObjSolid *obj)
{
    PRINTF(("SHILD NON NON START  !!!!!!!!!!\n"));
    task->BSshield_count = okutani_rand(5) + 1;
    task->BSvx = 0.0f;
    task->BSvy = 0.0f;
    task->BSvz = -14.0f;
    boss3d_util_anim_loop(obj, 80.0f);
    tsk_chg(momo_shield_away);
}

void momo_shield_away(Task *task, ObjSolid *obj)
{
    if (obj->tz > -2000.0f) {
        boss3d_util_anim_loop(obj, 80.0f);
        boss3d_util_steer_to(0.0f, 0.0f, -2000.0f, task, 32);
        boss3d_util_move_head(task);
        boss3d_util_turn_to_center(task, 80.0f, 4);
        boss3d_util_turn_rz(task, 0, 6);
    } else {
        obj->tz = -2000.0f;
        obj->rx = obj->ry = obj->rz = 0;
        obj->ty = obj->tx = 0.0f;
        task->BStimer = okutani_rand(35);
        task->BScircle_angle = 0x100;

        if (okutani_rand_bool()) {
            task->BScircle_turn = 4;
        } else {
            task->BScircle_turn = 0x3FC;
        }

        momo_set_guard_demo();
        obj->hidden = 1;
        boss_03_all_work->trail_on = 0;
        boss_03_all_work->shield = 0;
        tsk_chg(momo_shield_circle);
    }
}

void momo_shield_again(Task *task, ObjSolid *obj)
{
    boss_03_all_work->trail_on = 0;

    if (obj->tz > -2000.0f) {
        boss3d_util_anim_loop(obj, 80.0f);
        boss3d_util_steer_to(0.0f, 0.0f, -2000.0f, task, 32);
        boss3d_util_move_head(task);
        boss3d_util_turn_to_center(task, 80.0f, 4);
        boss3d_util_turn_rz(task, 0, 6);
    } else {
        obj->tz = -2000.0f;
        obj->rx = obj->ry = obj->rz = 0;
        obj->ty = obj->tx = 0.0f;
        task->BStimer = okutani_rand(35) + 35;
        task->BScircle_angle = 0x100;

        if (okutani_rand_bool()) {
            task->BScircle_turn = 1;
        } else {
            task->BScircle_turn = 0x3FF;
        }

        momo_set_guard_demo();
        obj->hidden = 1;
        boss_03_all_work->trail_on = 0;
        boss_03_all_work->shield = 0;
        tsk_chg(momo_shield_circle);

        return;
    }

    momo_check_shield(task);
}

void momo_shield_circle(Task *task, ObjSolid *obj)
{
    task->BScircle_angle = (task->BScircle_turn + task->BScircle_angle) & 0x3FF;
    okutani_polar_to_xy(-2000.0f, task->BScircle_angle, &obj->tx, &obj->tz);
    obj->ty = 0.0f;

    if (--task->BStimer <= 0) {
        okutani_set_vel_to(20.0f, 0.0f, obj->sy * -230.0, 0.0f, task);
        okutani_pitch_yaw_to(task->BSvx, task->BSvy, task->BSvz, 0.0f, 0.0f, 0.0f, &obj->rx,
                             &obj->ry);
        obj->hidden = 0;
        momo_set_guard_atk();
        boss3d_util_anim_set(obj, &g_momo_anim_dodge);
        boss_03_all_work->shield = 1;
        tsk_chg(momo_shield_charge);
    }
}

void momo_shield_charge(Task *task, ObjSolid *obj)
{
    boss3d_util_anim_loop(obj, 80.0f);
    boss3d_util_move(task);

    if (okutani_task_dist(boss3D_all_work->impact_task, task) <= 190.0f) {
        task->BSvx = task->BSvx / ABS(task->BSvx) * ABS(task->BSvz);
        task->BSvz = -ABS(task->BSvx);
        boss_03_all_work->trail_on = 1;
        tsk_chg(momo_shield_stop);
    }

    momo_check_shield(task);
}

void momo_shield_stop(Task *task, ObjSolid *obj)
{
    unsigned char stopped;

    boss3d_util_anim_loop(obj, 80.0f);
    boss3d_util_turn_to_center(task, 80.0f, 4);
    boss3d_util_turn_rz(task, 0, 6);
    momo_check_shield(task);
    stopped = boss3d_util_stop_x(task, 0.3f);
    stopped += boss3d_util_stop_y(task, 0.3f);
    stopped += boss3d_util_stop_z(task, 0.3f);

    if (stopped == 3) {
        if (--task->BSshield_count == 0) {
            momo_to_main(task);
            return;
        }

        task->BSvx = 0.0f;
        task->BSvy = 0.0f;
        task->BSvz = -14.0f;
        boss3d_util_anim_loop(obj, 80.0f);
        boss_03_all_work->trail_on = 0;
        tsk_chg(momo_shield_again);
    }
}

void momo_shield_bounced(Task *task, ObjSolid *obj)
{
    boss3d_util_anim_loop(obj, 120.0f);
    boss3d_util_turn_to_center(task, 80.0f, 4);

    if (okutani_task_dist(boss3D_all_work->impact_task, task) >= 200.0f) {
        boss3d_util_stop_x(task, 0.02f);
        boss3d_util_stop_z(task, 0.02f);
        task->BSvy = 1.0f;
        boss3d_util_move_y_to(task, -100.0f);
    }

    if (--task->BStimer2 == 0) {
        momo_to_main(task);
    }
}

void momo_check_shield(Task *task)
{
    ObjSolid *boss_model = (ObjSolid *)boss3D_all_work->BOSS_MAIN->obj_head;

    if (boss_03_all_work->shield == 0xFF) {
        boss_03_all_work->shield = 0;
        task->BSvx = 0.0f;
        task->BSvz = 0.0f;
        task->BSvy = boss_model->ty;
        okutani_calc_vel_to(1.0f, boss_model->tx, boss_model->ty, boss_model->tz, &task->BSvx,
                            &task->BSvy, &task->BSvz);
        momo_set_guard_normal();
        task->BStimer2 = 60;
        tsk_chg_for(task, momo_shield_bounced);
    } else {
        boss_03_all_work->shield = 1;
    }
}

void momo_flinch_hard_start(Task *task, ObjSolid *obj)
{
    PRINTF(("ITE ITE ITE START\n"));
    momo_set_target(task);
    boss_03_all_work->trail_on = 0;
    boss3d_util_anim_set(obj, &g_momo_anim_hurt_hard);
    tsk_chg(momo_flinch);
}

void momo_flinch_start(Task *task, ObjSolid *obj)
{
    momo_set_target(task);
    boss_03_all_work->trail_on = 0;

    if (obj->ry <= 0x200) {
        boss3d_util_anim_set(obj, &g_momo_anim_hurt);
    } else {
        boss3d_util_anim_set(obj, &g_momo_anim_hurt2);
    }

    tsk_chg(momo_flinch);
}

void momo_flinch(Task *task, ObjSolid *obj)
{
    Boss3dControls *state = &boss3D_all_work->controls;

    PRINTF(("D->DMG_count = %08x\n", task->DMG_count));

    if (obj->time >= obj->Oseg_frames * 2 / 3 && task->DMG_count < 2 && state->hooked == NULL) {
        momo_set_guard_normal();
    }

    boss3d_util_knock_back_main(task);

    if (boss3d_util_anim_play(obj, 40.0f) == 0.0f) {
        if (task == state->hooked) {
            task->BSboss_reaction = BOSS_REACTION_HOOKED;
            tsk_chg(momo_hooked_start);
            return;
        }

        if (task->DMG_count >= 2) {
            task->DMG_count = 0;
            task->BSboss_reaction = BOSS_REACTION_NONE;
            momo_set_guard_atk();
            tsk_chg(momo_dodge_start);

            return;
        }

        momo_to_main(task);
    }
}

void momo_toss_start(Task *task, ObjSolid *obj)
{
    momo_set_target(task);
    boss_03_all_work->trail_on = 0;
    task->BSvy = 7.0f;
    task->BSvx *= 2;
    task->BSvz *= 2;
    task->BStimer = task->BStimer2 = 84;

    boss3d_util_anim_set(obj, &g_momo_anim_tossed);
    SdSet2(0x34E);
    task->BSboss_toss_count++;
    tsk_chg(momo_toss_fly);
}

void momo_toss_high_start(Task *task, ObjSolid *obj)
{
    momo_set_target(task);
    boss_03_all_work->trail_on = 0;
    task->BStimer = task->BStimer2 = 146;
    task->BSvy = 14.0f;
    boss3d_util_anim_set(obj, &g_momo_anim_tossed);
    SdSet2(0x34E);
    task->BSboss_toss_count++;
    tsk_chg(momo_toss_fly);
}

void momo_toss_fly(Task *task, ObjSolid *obj)
{
    boss3d_util_anim_play(obj, task->BStimer2);
    task->BSboss_reaction = BOSS_REACTION_TOSSED;

    if (boss3d_util_is_boss_hp_empty()) {
        momo_set_guard_demo();
    } else {
        momo_set_guard_hurt();
    }

    boss3d_util_move_xz(task);
    boss3d_util_fall(task, -0.2f);

    if (--task->BStimer <= 0) {
        boss3d_util_anim_set(obj, &g_momo_anim_spin_fly);
        tsk_chg(momo_toss_land);
    }
}

void momo_toss_land(Task *task, ObjSolid *obj)
{
    if (boss3d_util_anim_play(obj, 60.0f) == 0.0f) {
        if (boss3d_util_is_boss_hp_empty()) {
            boss3D_all_work->result = 1;
            tsk_chg(momo_defeat_wait);
        } else if (task->BSboss_toss_count >= 2) {
            task->BSboss_toss_count = 0;
            task->BSboss_reaction = BOSS_REACTION_NONE;
            momo_set_guard_atk();
            tsk_chg(momo_dodge_start);
        } else {
            momo_to_main(task);
        }
    }
}

void momo_nop_2(Task *task, ObjSolid *obj) {}

void momo_rushed_start(Task *task, ObjSolid *obj)
{
    momo_set_target(task);
    boss_03_all_work->trail_on = 0;
    boss3d_util_anim_set(obj, &g_momo_anim_hurt_hard);
    tsk_chg(momo_rushed);
    task->BSrushed_count = 0;
}

void momo_rushed(Task *task, ObjSolid *obj)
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
                boss3d_util_anim_set(obj, &g_momo_anim_hurt2);
                break;
            case 1:
                boss3d_util_anim_set(obj, &g_momo_anim_hurt);
                break;
            case 2:
                boss3d_util_anim_set(obj, &g_momo_anim_hurt2);
                break;
            case 3:
                boss3d_util_anim_set(obj, &g_momo_anim_hurt);
                break;
        }

        task->BSrushed_count = (*count + 1) & 3;
    }

    if (state->busy[IMPACT_BUSY_RUSH] == 0) {
        tsk_chg(momo_rushed_end);
    }
}

void momo_rushed_end(Task *task, ObjSolid *obj)
{
    Boss3d *work = boss3D_all_work;
    float yaw;
    float pitch;

    yaw = (short)(work->status.aim_yaw / 360.0f * 1024.0f) + 0x100;
    pitch = 0x400 - (short)(work->status.aim_pitch / 360.0f * 1024.0f);
    okutani_polar_to_xyz(1.0f, pitch, yaw, &task->BSvx, &task->BSvy, &task->BSvz);
    boss_03_all_work->trail_on = 0;

    task->BSvy = 3.0f;
    task->BSvx *= 1.5;
    task->BSvz *= 1.5;
    task->BStimer = task->BStimer2 = 40;

    boss3d_util_anim_set(obj, &g_momo_anim_tossed);
    tsk_chg(momo_toss_fly);
}

void momo_hooked_start(Task *task, ObjSolid *obj)
{
    float radius;
    int angle;

    momo_set_target(task);
    boss_03_all_work->trail_on = 0;
    radius = _nsqrtf(obj->tx * obj->tx + obj->tz * obj->tz);
    angle = okutani_angle_to(obj->tx, obj->tz, 0.0f, 0.0f);

    task->BShooked_radius = radius;
    task->BShooked_angle = angle;
    task->BShooked_start_angle = angle;
    task->BStimer = 50;
    task->BShooked_swing = 0.0f;

    boss3d_util_anim_set(obj, &g_momo_anim_fly);
    tsk_chg(momo_hooked_pull);
}

void momo_hooked_pull(Task *task, ObjSolid *obj)
{
    float turn = 0.0f;
    Boss3d *work = boss3D_all_work;
    float step;

    task->BShooked_swing += 2.0f;

    if (obj->time >= 5.0) {
        obj->time = 5.0f;
    } else {
        boss3d_util_anim_play(obj, 60.0f);
    }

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

        task->BSvy = 1.0f;
        boss3d_util_move_y_to(task, 100.0f);

        if (task->BShooked_swing >= 50.0) {
            task->BShooked_swing = 50.0f;
        }

        work->status.hook_gauge = task->BShooked_swing;
    } else {
        task->BShooked_dir = (okutani_rand(4) - 2 <= 0) ? -1.0 : 1.0;
        task->BStimer = 300;
        task->BStimer2 = 0;
        task->BSvy = 4.0f;
        boss3d_util_anim_set(obj, &g_momo_anim_pull);
        tsk_chg(momo_hooked_swing);
    }
}

void momo_hooked_swing(Task *task, ObjSolid *obj)
{
    Task *etoile = task;
    ObjSolid *model = obj;
    Boss3dControls *state = &boss3D_all_work->controls;
    Boss3d *work = boss3D_all_work;
    float screen_x;
    float screen_y;
    Task *boss = etoile;
    Task *header = boss;
    float turn = 0.0f;

    boss3d_util_anim_play(model, 40.0f);
    etoile->BShooked_swing -= 0.5;

    if (g_sys->controller[boss3D_all_work->port].btn_pressed & R_TRIG) {
        boss->BStimer = 0;
    }

    if (g_sys->controller[boss3D_all_work->port].btn_pressed
        & (A_BUTTON | B_BUTTON | L_TRIG | R_TRIG)) {
        if (etoile->BShooked_dir >= 0.0f) {
            if (g_sys->controller[boss3D_all_work->port].stick_x > 0.5) {
                etoile->BShooked_swing += 11.0;
            } else {
                etoile->BShooked_swing += 9.0;
            }
        } else {
            if (g_sys->controller[boss3D_all_work->port].stick_x < -0.5) {
                etoile->BShooked_swing += 11.0;
            } else {
                etoile->BShooked_swing += 9.0;
            }
        }
    }

    if (etoile->BShooked_swing <= 0.0f) {
        etoile->BShooked_swing = 0.0f;
    }

    if (etoile->BShooked_swing >= 100.0f) {
        etoile->BShooked_swing = 100.0f;
        boss->BStimer = 0;
    }

    work->status.hook_gauge = etoile->BShooked_swing;
    boss3d_util_is_off_screen(model, &screen_x, &screen_y);

    if (screen_x <= 40.0f) {
        etoile->BShooked_dir = 1.0f;
    }
    if (screen_x >= 280.0f) {
        etoile->BShooked_dir = -1.0f;
    }
    if (model->tx <= -450.0f) {
        etoile->BShooked_dir = 1.0f;
    }
    if (model->tx >= 450.0f) {
        etoile->BShooked_dir = -1.0f;
    }

    boss3d_util_shake_value(&turn, 2.0f);
    etoile->BShooked_angle += etoile->BShooked_dir;
    etoile->BShooked_angle += turn;

    if (--boss->BStimer2 <= 0) {
        vpak_set_duration(0, 10);
        vpak_action(0, VPAK_START, 0x22222222);
        boss->BStimer2 = 20;
    }

    okutani_polar_to_xy(etoile->BShooked_radius, etoile->BShooked_angle, &model->tx, &model->tz);
    model->ry = okutani_solid_yaw_to(0.0f, 0.0f, model);
    boss3d_util_swing_y(boss, -100.0f, 0.1f, 4.0f);

    if (--boss->BStimer <= 0) {
        if (etoile->BShooked_swing >= 100.0f) {
            boss3d_util_anim_set(model, &g_momo_anim_swing);
            tsk_chg(momo_hooked_throw);
            return;
        }

        state->hooked = NULL;
        work->status.hook_gauge = 0;
        etoile->BShooked_radius = model->ry;
        model->ry += 0x20;
        tsk_chg(momo_hooked_free);
    }
}

void momo_hooked_throw(Task *task, ObjSolid *obj)
{
    Boss3dControls *state = &boss3D_all_work->controls;

    task->BSvy = 6.0f;
    boss3d_util_move_y_to(task, -100.0f);
    boss3d_util_anim_loop(obj, 45.0f);
    task->BShooked_radius -= 10.0f;
    okutani_polar_to_xy(task->BShooked_radius, task->BShooked_angle, &obj->tx, &obj->tz);
    obj->ry = okutani_solid_yaw_to(0.0f, 0.0f, obj);
    boss3d_util_anim_loop(obj, 60.0f);

    if (state->hooked == NULL) {
        if (task->DMG_count >= 2) {
            task->BStimer = 20;
        } else {
            task->BStimer = 40;
        }

        momo_set_guard_normal();
        tsk_chg(momo_hooked_land);
    }
}

void momo_hooked_land(Task *task, ObjSolid *obj)
{
    Boss3d *work = boss3D_all_work;

    if (task->BShooked_radius >= 200.0f) {
        task->BShooked_radius -= 6.0f;
    }

    okutani_polar_to_xy(task->BShooked_radius, task->BShooked_angle, &obj->tx, &obj->tz);
    obj->ry = okutani_solid_yaw_to(0.0f, 0.0f, obj);
    boss3d_util_anim_loop(obj, 100.0f);

    if (--task->BStimer == 0) {
        if (task->DMG_count >= 2) {
            task->DMG_count = 0;
            tsk_chg(momo_dodge_start);
        } else {
            momo_to_main(task);
            work->status.hook_gauge = 0;
        }
    }
}

void momo_hooked_free(Task *task, ObjSolid *obj)
{
    ObjSolid *model = obj;

    if (task->BShooked_radius != model->ry) {
        model->ry += 32;
    } else {
        task->BSvx = 0.0f;
        task->BSvz = 0.0f;
        momo_to_main(task);
    }
}

void momo_held_start(Task *task, ObjSolid *obj)
{
    momo_set_target(task);
    SdSet2(0x152 | SD_SE_FADE_OUT);
    boss_03_all_work->trail_on = 0;
    boss_03_all_work->dark_alpha = 0;
    boss3d_util_anim_set(obj, &g_momo_anim_tossed);
    tsk_chg(momo_held);
}

void momo_held(Task *task, ObjSolid *obj)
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
        task->BStimer = task->BStimer2 = 110;
        task->BSvx = 0.0f;
        task->BSvz = 0.0f;
        task->BSvy = 10.0f;
        boss3d_util_anim_set(obj, &g_momo_anim_tossed);
        tsk_chg(momo_toss_fly);
    }
}

void momo_nop_3(void) {}

void momo_dodge_start(Task *task, ObjSolid *obj)
{
    momo_set_target(task);
    momo_set_guard_atk();
    boss3d_util_anim_set(obj, &g_momo_anim_dodge);
    boss_03_all_work->shield = 2;
    task->BSboss_dodge_count++;
    tsk_chg(momo_dodge_turn);
}

void momo_dodge_turn(Task *task, ObjSolid *obj)
{
    boss_03_all_work->shield = 2;

    if (boss3d_util_anim_play(obj, 10.0f) == 0.0f) {
        if (obj->tx >= 0.0f) {
            task->BSvx = -10.0f;
        } else {
            task->BSvx = 10.0f;
        }

        if (obj->ty >= -80.0f) {
            task->BSvy = -6.0f;
        } else {
            task->BSvy = 6.0f;
        }

        if (obj->tz <= -300.0f) {
            task->BSvz = -4.0f;
        } else {
            task->BSvz = -10.0f;
        }

        task->BStimer = 40;
        tsk_chg(momo_dodge_run);
    }
}

void momo_dodge_run(Task *task, ObjSolid *obj)
{
    boss3d_util_anim_loop(obj, 60.0f);
    boss_03_all_work->shield = 2;
    boss3d_util_move(task);

    if (--task->BStimer <= 0) {
        tsk_chg(momo_dodge_stop);
    }

    boss3d_util_tilt_xz(task, task->BSvx, task->BSvz,
                        boss3d_util_get_lean_angle(task, 0x30, 10.0f, 8.0f), 0);
}

void momo_dodge_stop(Task *task, ObjSolid *obj)
{
    unsigned char stopped;

    boss3d_util_anim_loop(obj, 60.0f);
    boss_03_all_work->shield = 2;
    stopped = boss3d_util_stop_xz(task, 0.4f);
    boss3d_util_tilt_xz(task, task->BSvx, task->BSvz,
                        boss3d_util_get_lean_angle(task, 0x30, 10.0f, 8.0f), 0);

    if (stopped) {
        if (task->BSboss_dodge_count > 0) {
            task->BSboss_dodge_count = 0;
            task->BSboss_wait = 0;
        }

        momo_to_main(task);
    }
}

void momo_wince_start(Task *task, ObjSolid *obj)
{
    momo_set_target(task);
    momo_set_guard_atk();
    boss3d_util_anim_set(obj, &g_momo_anim_dodge);
    boss_03_all_work->shield = 2;
    tsk_chg(momo_wince);
}

void momo_wince(Task *task, ObjSolid *obj)
{
    Boss3dControls *state = &boss3D_all_work->controls;

    boss_03_all_work->shield = 2;
    boss3d_util_anim_loop(obj, 60.0f);

    if (state->busy[IMPACT_BUSY_NGA_HOU] == 3) {
        task->BSboss_wait = 10;
        momo_to_main(task);
    }
}

void momo_hit_main(Task *task, ObjSolid *obj)
{
    int at_kind;
    Task *hit;
    Task *etoile;
    Boss3dControls *state = &boss3D_all_work->controls;
    TaskFunc func;

    Task *other;

    PRINTF(("ITE NOMAL_HIT KIND OK!!!!!!!\n"));
    etoile = boss3D_all_work->BOSS_MAIN;
    if (etoile->BSpart_id != 100) {
        return;
    }
    if (etoile == NULL) {
        return;
    }

    other = (Task *)etoile->obj_head;
    if (other == NULL) {
        return;
    }

    other = etoile->hit_by;
    hit = other;

    at_kind = etoile->BSguard_flags;
    if (at_kind & BOSS3D_GUARD_ALL) {
        hit = NULL;
    }

    if (hit != NULL) {
        etoile->BSboss_holder = other;

        switch (hit->hit_kind) {
            default:
                if (!(at_kind & BOSS3D_GUARD_OTHERS)) {
                    boss3d_util_knock_back(etoile);
                    momo_set_guard_hurt();
                    etoile->BSboss_reaction = BOSS_REACTION_FLINCH;
                    tsk_chg_for(etoile, momo_flinch_start);
                    boss3d_battle_add_gauge(5);
                } else {
                    boss3d_util_clear_hit_by(etoile);
                    return;
                }
                break;

            case HIT_KIND_IMPACT_KOBAN:
                if (!(at_kind & (BOSS3D_GUARD_KOBAN_BOUNCE | BOSS3D_GUARD_KOBAN))) {
                    etoile->DMG_count++;
                    boss3d_util_knock_back(etoile);
                    momo_set_guard_hurt();
                    etoile->BSboss_reaction = BOSS_REACTION_FLINCH;
                    tsk_chg_for(etoile, momo_flinch_hard_start);
                    boss3d_battle_add_gauge(3);
                } else {
                    boss3d_util_clear_hit_by(etoile);
                    return;
                }
                break;

            case HIT_KIND_IMPACT_PIPE_HEAD:
                if (!(at_kind & (BOSS3D_GUARD_PIPE_HOOK | BOSS3D_GUARD_PIPE_HEAD))) {
                    etoile->DMG_count++;
                    boss3d_util_knock_back(etoile);
                    momo_set_guard_hurt();
                    etoile->BSboss_reaction = BOSS_REACTION_FLINCH;
                    tsk_chg_for(etoile, momo_flinch_hard_start);
                    boss3d_battle_add_gauge(3);
                } else {
                    boss3d_util_clear_hit_by(etoile);
                    return;
                }
                break;

            case HIT_KIND_IMPACT_HARD_PUNCH:
                boss3d_battle_add_gauge(10);

            case HIT_KIND_IMPACT_NGA_HOU_BURST:
                momo_set_guard_hurt();
                etoile->BSboss_reaction = BOSS_REACTION_TOSSED;
                boss3d_util_knock_back(etoile);
                tsk_chg_for(etoile, momo_toss_start);
                break;

            case HIT_KIND_IMPACT_KICK:
                boss3d_battle_add_gauge(6);
                momo_set_guard_hurt();
                etoile->BSboss_reaction = BOSS_REACTION_TOSSED;
                boss3d_util_knock_back(etoile);
                tsk_chg_for(etoile, momo_toss_high_start);
                break;

            case HIT_KIND_IMPACT_RUSH:
                if (etoile->BSboss_reaction != BOSS_REACTION_RUSHED) {
                    boss3d_battle_add_gauge(8);
                    momo_set_guard_hurt();
                    etoile->BSboss_reaction = BOSS_REACTION_RUSHED;
                    boss3d_util_knock_back(etoile);
                    tsk_chg_for(etoile, momo_rushed_start);
                }
                break;

            case HIT_KIND_IMPACT_NGA_HOU:
                if (etoile->BSpart_id == 0x82) {
                    break;
                }

                if (etoile->BSboss_reaction != BOSS_REACTION_HELD) {
                    momo_set_guard_demo();
                    etoile->BSboss_reaction = BOSS_REACTION_HELD;
                    boss3d_util_knock_back(etoile);
                    tsk_chg_for(etoile, momo_held_start);
                }
                break;
        }

        boss3d_util_sub_boss_hp(boss3d_util_get_boss_dmg(etoile));

        if (boss3d_util_is_boss_hp_empty()) {
            switch (hit->hit_kind) {
                case HIT_KIND_IMPACT_KOBAN:
                case HIT_KIND_IMPACT_MISSILE:
                case HIT_KIND_IMPACT_PUNCH:
                case HIT_KIND_IMPACT_PIPE_SWING:
                case HIT_KIND_IMPACT_PIPE_HEAD:
                    func = momo_toss_start;
                    boss3d_util_knock_back(etoile);
                    state->hooked = NULL;
                    tsk_chg_for(etoile, func);

                default:
                    momo_set_guard_demo();
                    break;
            }
        }

        etoile->AT_KIND = MOMO_ATK_NONE;
    }

    boss3d_util_clear_hit_by(etoile);
}

void momo_set_guard_normal(void)
{
    boss3D_all_work->BOSS_MAIN->BSguard_flags = BOSS3D_GUARD_KOBAN_BURST;
}

void momo_set_guard_demo(void)
{
    boss3D_all_work->BOSS_MAIN->BSguard_flags =
        BOSS3D_GUARD_PIPE_HOOK | BOSS3D_GUARD_KOBAN_BURST | BOSS3D_GUARD_ALL;
}

void momo_nop_4(void) {}

void momo_set_guard_atk(void)
{
    boss3D_all_work->BOSS_MAIN->BSguard_flags = BOSS3D_GUARD_KOBAN_BOUNCE | BOSS3D_GUARD_PIPE_HOOK
                                              | BOSS3D_GUARD_KOBAN | BOSS3D_GUARD_PIPE_HEAD
                                              | BOSS3D_GUARD_KOBAN_BURST;
}

void momo_nop_5(void) {}

void momo_set_guard_hurt(void)
{
    boss3D_all_work->BOSS_MAIN->BSguard_flags = BOSS3D_GUARD_PIPE_HOOK | BOSS3D_GUARD_KOBAN
                                              | BOSS3D_GUARD_PIPE_HEAD | BOSS3D_GUARD_KOBAN_BURST;
}

void momo_set_target(Task *task)
{
    task->hit_flags = HIT_FLAG_HITTABLE;
    task->hit_ref = 0;
    task->hit_kind = HIT_KIND_NONE;
}

Task *momo_create_balberra(void)
{
    MomoWork *all;

    boss_03_all_work = NULL;
    all = amem_alloc(g_sys->memory_blocks, sizeof(MomoWork));
    if (all == NULL) {
        PRINTF(("BOOOOOOOOOOOOOO malloc faild\n"));
        return NULL;
    }

    boss_03_all_work = all;
    boss3D_all_work->hit_task = tsk_create_last_from(boss3D_all_work->stage_task, momo_hit_main, 0);
    boss3D_all_work->BOSS_MAIN =
        tsk_create_last_from(boss3D_all_work->stage_task, balberra_init, 0);
    boss3D_all_work->demo_task =
        tsk_create_last_from(boss3D_all_work->system_task, boss3d_battle_nop, 0);

    if (warp_is_same_stage() == 0) {
        SdSet2(0x35);
    } else {
        SdSet2(0x36);
    }

    return boss3D_all_work->BOSS_MAIN;
}

Task *momo_create(void)
{
    MomoWork *all;

    boss_03_all_work = NULL;
    all = amem_alloc(g_sys->memory_blocks, sizeof(MomoWork));
    if (all == NULL) {
        PRINTF(("BOOOOOOOOOOOOOO malloc faild\n"));
        return NULL;
    }

    boss_03_all_work = all;
    boss3D_all_work->hit_task = tsk_create_last_from(boss3D_all_work->stage_task, momo_hit_main, 0);
    boss3D_all_work->BOSS_MAIN = tsk_create_last_from(boss3D_all_work->stage_task, momo_init, 0);
    boss3D_all_work->demo_task =
        tsk_create_last_from(boss3D_all_work->system_task, boss3d_battle_nop, 0);

    return boss3D_all_work->BOSS_MAIN;
}

void momo_shoot_marble(Task *task, unsigned char base)
{
    if (++task->BSetoile_marble_idx >= 3) {
        task->BSetoile_marble_idx = 0;
    }

    MARBLE_set_sub(task, task->BSetoile_marble_idx + base);
}

Task *momo_barge_hit_create(void)
{
    Task *task;
    ObjSolid *boss_model = (ObjSolid *)boss3D_all_work->BOSS_MAIN->obj_head;

    task = tsk_create_model_last_from(boss3D_all_work->BOSS_MAIN, momo_barge_hit_main, 0, NULL,
                                      boss_model->tx, boss_model->ty, boss_model->tz, 0, 0, 0,
                                      boss_model->sx, boss_model->sy, boss_model->sz, 0, 0);

    if (task != NULL) {
        task->hit_flags = HIT_FLAG_ATK;
        task->hit_ref = -1;
        task->hit_kind = HIT_KIND_IMPACT_NGA_HOU;
        task->atk_radius = 0x1B8;
        task->atk_offset_y = 0;
        task->atk_offset_z = 0;
        boss3d_util_clear_hit_2(task);
    }

    return task;
}

void momo_barge_hit_main(Task *task, ObjSolid *obj)
{
    Task *etoile;
    ObjSolid *boss_model;
    Boss3dControls *state = &boss3D_all_work->controls;

    etoile = boss3D_all_work->BOSS_MAIN;
    boss_model = (ObjSolid *)boss3D_all_work->BOSS_MAIN->obj_head;
    okutani_copy_solid_transform(boss_model, obj);

    if (etoile->AT_KIND != MOMO_ATK_BARGE) {
        tsk_kill_self_and_children();
        return;
    }

    if (boss3d_util_get_hit_2(task) == boss3D_all_work->impact_task
        && state->busy[IMPACT_BUSY_NGA_HOU] == 0 && boss3D_all_work->no_damage == 0) {
        task->hit_flags = 0;
        SdSet2(0x24A);
    }

    boss3d_util_clear_hit_2(task);
}
