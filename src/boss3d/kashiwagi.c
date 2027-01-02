/*
 * Author: Tomoharu Okutani
 */

#include "boss3d/kashiwagi.h"
#include "math_types.h"
#include "boss3d/boss3d.h"
#include "boss3d/boss3d_battle.h"
#include "boss3d/boss3d_bg.h"
#include "boss3d/boss3d_imgs.h"
#include "boss3d/boss3d_util.h"
#include "boss3d/impact_atk.h"
#include "sys/amem.h"
#include "sys/anime.h"
#include "sys/math.h"
#include "sys/okutani.h"
#include "sys/scenario.h"
#include "sys/sd_location.h"
#include "sys/sd_main.h"
#include "sys/stage.h"
#include "sys/sys.h"
#include "sys/trig.h"
#include "sys/tsk.h"
#include "sys/vpak.h"
#include "sys/vram.h"
#include "sys/warp.h"
#include "sys/window.h"
#include "waves/enums.h"
#include "gfx/boss3d_uni/boss3d_uni.h"
#include "gfx/kashiwagi/kashiwagi.h"

// clang-format off

// <<<<< data >>>>>
Boss3dModelAnim g_kashiwagi_anim_stand = { (unsigned int)g_kashiwagi_anim_EEC + ANIME_KIND_ANIME, 5, WAVE_KASHIWAGI };

Boss3dModelAnim g_kashiwagi_anim_dodge = { (unsigned int)g_kashiwagi_anim_22DC + ANIME_KIND_ANIME, 13, WAVE_KASHIWAGI };

Boss3dModelAnim g_kashiwagi_anim_hurt = { (unsigned int)g_kashiwagi_anim_3700 + ANIME_KIND_ANIME, 25, WAVE_KASHIWAGI };

Boss3dModelAnim g_kashiwagi_anim_tossed = {
    (unsigned int)g_kashiwagi_anim_42AC + ANIME_KIND_ANIME, 40, WAVE_KASHIWAGI,
};

Boss3dModelAnim g_kashiwagi_anim_flinch = {
    (unsigned int)g_kashiwagi_anim_4A80 + ANIME_KIND_ANIME, 25, WAVE_KASHIWAGI,
};

Boss3dModelAnim g_kashiwagi_anim_jump = { (unsigned int)g_kashiwagi_anim_51C4 + ANIME_KIND_ANIME, 25, WAVE_KASHIWAGI };

Boss3dModelAnim g_kashiwagi_anim_fly = { (unsigned int)g_kashiwagi_anim_58E8 + ANIME_KIND_ANIME, 30, WAVE_KASHIWAGI };

Boss3dModelAnim g_kashiwagi_anim_swing = { (unsigned int)g_kashiwagi_anim_1CDC + ANIME_KIND_ANIME, 34, WAVE_KASHIWAGI };

Boss3dModelAnim g_kashiwagi_anim_sakura = { (unsigned int)g_kashiwagi_anim_6080 + ANIME_KIND_ANIME, 25, WAVE_KASHIWAGI };

Boss3dModelAnim g_kashiwagi_anim_ready = { (unsigned int)g_kashiwagi_anim_28F4 + ANIME_KIND_ANIME, 15, WAVE_KASHIWAGI };

Boss3dModelAnim g_kashiwagi_anim_pose = { (unsigned int)g_kashiwagi_anim_2B3C + ANIME_KIND_ANIME, 33, WAVE_KASHIWAGI };

Boss3dModelAnim g_kashiwagi_anim_rush = { (unsigned int)g_kashiwagi_anim_2F34 + ANIME_KIND_ANIME, 7, WAVE_KASHIWAGI };

Boss3dModelAnim g_kashiwagi_anim_defeat = { (unsigned int)g_kashiwagi_anim_633C + ANIME_KIND_ANIME, 5, WAVE_KASHIWAGI };

Vec3f g_kashiwagi_umbrella_offsets[4] = {
    { -200.0f, 410.0f, 150.0f },
    { -80.0f, 440.0f, 150.0f },
    { 80.0f, 440.0f, 150.0f },
    { 200.0f, 410.0f, 150.0f },
};

Boss3dShotSpec g_kashiwagi_umbrella_specs[4] = {
    { { -4.5f, 2.5f, 5.0f }, 10, { 0, 0 } },
    { { -2.0f, 5.0f, 5.0f }, 10, { 0, 0 } },
    { { 2.0f, 5.0f, 5.0f }, 10, { 0, 0 } },
    { { 4.5f, 2.5f, 5.0f }, 10, { 0, 0 } },
};

Boss3dModelAnim g_kashiwagi_petals_anim = { (unsigned int)g_kashiwagi_anim_BEC + ANIME_KIND_ANIME, 19, WAVE_KASHIWAGI };

Boss3dModelAnim g_kashiwagi_anim_unused = { (unsigned int)g_kashiwagi_anim_C34 + ANIME_KIND_ANIME, 20, WAVE_KASHIWAGI };

// <<<<< bss >>>>>
unsigned char *g_kashiwagi_buf;
// clang-format on

void kashiwagi_init(Task *task, ObjSolid *obj)
{
    ObjSolid *model = okutani_add_solid(task, (unsigned int)g_kashiwagi_anim_EEC + ANIME_KIND_ANIME,
                                        g_impact_atk_decal_dl, 0.0f, 100.0f, -500.0f, 0, 0, 0, 0.3f,
                                        0.3f, 0.3f, WAVE_KASHIWAGI, 0);

    model->cull = 0;
    boss3D_all_work->boss_model = model;
    task->BSpart_id = 0x50;
    task->hit_flags = HIT_FLAG_HITTABLE;
    task->width = 200;
    task->height = 500;
    task->offset_y = 0;
    task->BSbuf00I = 0;
    task->BSbuf01I = 0;
    task->BSbuf02I = 0;
    task->BSbuf03I = 0;
    task->BSboss_phase = 0;
    task->BSboss_wait = 100;
    task->AT_COUNT = 0;
    task->AT_KIND = KASHIWAGI_ATK_NONE;
    task->BSboss_reaction = BOSS_REACTION_NONE;
    task->BSboss_holder = NULL;
    task->DMG_count = 0;

    boss3d_util_anim_set(model, &g_kashiwagi_anim_stand);
    boss3d_util_seg_anim_reset(model, g_boss3d_imgs_face, 0);
    task->BSkashiwagi_hover = 1;
    tsk_create_last(kashiwagi_hover_main, 0);
    tsk_chg(kashiwagi_wait);
}

void kashiwagi_wait(Task *task, ObjSolid *obj)
{
    kashiwagi_set_guard_demo();
    boss3D_all_work->demo_phase = 0;
    boss3d_util_task_anim_loop(task, 40.0f);
}

void kashiwagi_intro_rise(Task *task, ObjSolid *obj)
{
    boss3D_all_work->demo_phase = 1;
    boss3d_util_task_anim_loop(task, 40.0f);

    if (obj->ty != -135.0f) {
        obj->ty -= 1.0f;

        if (obj->ty == -70.0f) {
            SdSet2(0x10F);
            vpak_set_duration(0, 240);
            vpak_action(0, VPAK_START, 0xA0A0A0A0);
        }
    } else {
        SdSet2(0x27);
        tsk_chg(kashiwagi_wait);
    }
}

void kashiwagi_intro_pose(Task *task, ObjSolid *obj)
{
    boss3D_all_work->demo_phase = 2;
    boss3d_util_task_anim_set(task, &g_kashiwagi_anim_ready);
    boss3d_util_seg_anim_show(obj, g_boss3d_imgs_face, 0, 1);
    tsk_chg(kashiwagi_intro_pose_2);
}

void kashiwagi_intro_pose_2(Task *task, ObjSolid *obj)
{
    boss3D_all_work->demo_phase = 3;

    if (boss3d_util_task_anim_play(task, 60.0f) == 0.0f) {
        SdSet2(0x235);
        boss3d_util_task_anim_set(task, &g_kashiwagi_anim_pose);
        boss3d_util_seg_anim_show(obj, g_boss3d_imgs_face, 0, 0);
        tsk_chg(kashiwagi_intro_hold);
        task->BStimer = 150;
    }
}

void kashiwagi_intro_hold(Task *task, ObjSolid *obj)
{
    if (boss3d_util_task_anim_play(task, 60.0f) == 0.0f) {
        if (boss3D_all_work->demo_phase != 0) {
            SdSet2(0x116);
            SdSet2(0x11A);
            obj->header.pri = 7;
            boss3D_all_work->demo_phase = 0;
        }
    } else {
        boss3D_all_work->demo_phase = 4;
    }
}

void kashiwagi_fight_start(Task *task, ObjSolid *obj)
{
    boss3d_util_task_anim_set(task, &g_kashiwagi_anim_rush);
    tsk_chg(kashiwagi_fight_ready);
}

void kashiwagi_fight_ready(Task *task, ObjSolid *obj)
{
    obj->header.pri = 5;
    kashiwagi_float(task);

    if (boss3d_util_task_anim_play(task, 60.0f) == 0.0f && boss3D_all_work->demo_lock == 0) {
        kashiwagi_to_main(task);
    }
}

void kashiwagi_defeat_wait(Task *task, ObjSolid *obj)
{
    kashiwagi_set_guard_demo();
    boss3d_util_seg_anim_show(obj, g_boss3d_imgs_face, 0, 1);
}

void kashiwagi_defeat_start(Task *task, ObjSolid *obj)
{
    kashiwagi_set_guard_demo();
    task->BSkashiwagi_hover = 0;
    boss3d_util_seg_anim_show(obj, g_boss3d_imgs_face, 0, 1);
    tsk_chg(kashiwagi_defeat_sink);
}

void kashiwagi_defeat_sink(Task *task, ObjSolid *obj)
{
    if (boss3d_util_anim_play(obj, -300.0f) == 0.0f) {
        boss3d_util_task_anim_set(task, &g_kashiwagi_anim_defeat);
        SdSet2(0x4A);
        impact_atk_ring_create(task, obj->tx, obj->ty + 50.0f, obj->tz);
        impact_atk_swell_create(1, obj->tx, obj->ty, obj->tz);
        vpak_set_duration(0, 120);
        vpak_action(0, VPAK_START, 0xAAAAAAAA);
        task->BStimer = 120;
        task->BStimer2 = 0;
        tsk_chg(kashiwagi_defeat_burn);
    }

    if (obj->time > 13.0f) {
        obj->ty += 1.2;
    }
}

void kashiwagi_defeat_burn(Task *task, ObjSolid *obj)
{
    if (--task->BStimer2 <= 0) {
        SdSet2(0x276);
        task->BStimer2 = okutani_rand(800) / 100 + 7;
    }

    impact_atk_effect_scatter_create(task, IMPACT_ATK_SCATTER_EXPLOSION, 1.0f, 1.0f, obj->tx,
                                     obj->ty + 50.0f, obj->tz, 100.0f, 80.0f, 80.0f);

    if (obj->rx < 0x100) {
        boss3d_util_task_anim_loop(task, 60.0f);
    }
    if (--task->BStimer == 1) {
        boss3D_all_work->demo_phase = 1;
    }

    if (task->BStimer == 0) {
        tsk_chg(kashiwagi_defeat_place);
        vpak_set_duration(0, 3000);
        vpak_action(0, VPAK_START, 0x11111111);
    }
}

void kashiwagi_defeat_place(Task *task, ObjSolid *obj)
{
    obj->rx = 0;
    obj->ry = 0;
    obj->rz = 0;
    obj->tx = 0.0f;
    obj->ty = -135.0f;
    obj->tz = -500.0f;

    boss3d_util_seg_anim_show(obj, g_boss3d_imgs_face, 0, 1);
    boss3d_util_task_anim_set(task, &g_kashiwagi_anim_defeat);
    tsk_chg(kashiwagi_defeat_idle);
}

void kashiwagi_defeat_idle(Task *task, ObjSolid *obj)
{
    boss3d_util_task_anim_loop(task, 60.0f);
}

void kashiwagi_victory_start(Task *task, ObjSolid *obj)
{
    kashiwagi_set_guard_demo();
    task->BSkashiwagi_hover = 1;
    task->BSboss_reaction = BOSS_REACTION_NONE;
    task->AT_KIND = KASHIWAGI_ATK_NONE;

    boss3d_util_task_anim_set(task, &g_kashiwagi_anim_stand);
    boss3d_util_seg_anim_show(obj, g_boss3d_imgs_face, 0, 0);
    okutani_set_vel_to(5.0f, 0.0f, obj->ty, -500.0f, task);
    tsk_chg(kashiwagi_victory_return);
}

void kashiwagi_victory_return(Task *task, ObjSolid *obj)
{
    unsigned char turned;

    boss3d_util_task_anim_play(task, 60.0f);
    turned = boss3d_util_turn_to_center(task, 80.0f, 10);
    turned += boss3d_util_turn_rz(task, 0, 10);
    boss3d_util_move_xz(task);
    kashiwagi_fall(task);

    if (obj->tz < -490.0 && -510.0 < obj->tz) {
        task->BSvx = task->BSvy = task->BSvz = 0.0f;

        if (turned == 2) {
            task->BStimer = 100;
            tsk_chg(kashiwagi_victory_wait);
        }
    }
}

void kashiwagi_victory_wait(Task *task, ObjSolid *obj)
{
    int ready = kashiwagi_fall(task);

    if (boss3D_all_work->demo_phase == 1 && --task->BStimer <= 0 && ready) {
        SdSet2(0x12E);
        boss3d_util_task_anim_set(task, &g_kashiwagi_anim_ready);
        boss3d_util_seg_anim_show(obj, g_boss3d_imgs_face, 0, 1);
        tsk_chg(kashiwagi_victory_pose);
    }

    kashiwagi_float(task);
    kashiwagi_keep_up(task);
}

void kashiwagi_victory_pose(Task *task, ObjSolid *obj)
{
    if (boss3d_util_task_anim_play(task, 60.0f) == 0.0f) {
        SdSet2(0x235);
        boss3d_util_task_anim_set(task, &g_kashiwagi_anim_pose);
        boss3d_util_seg_anim_show(obj, g_boss3d_imgs_face, 0, 0);
        tsk_chg(kashiwagi_victory_pose_2);
        task->BStimer = 150;
    }
}

void kashiwagi_victory_pose_2(Task *task, ObjSolid *obj)
{
    if (boss3d_util_task_anim_play(task, 60.0f) == 0.0f) {
        SdSet2(0x116);
        SdSet2(0x11A);
        tsk_chg(kashiwagi_nop);
    }
}

void kashiwagi_nop(Task *task, ObjSolid *obj) {}

void kashiwagi_main(Task *task, ObjSolid *obj)
{
    Boss3dControls *state = &boss3D_all_work->controls;
    Boss3dStage *stage;

    kashiwagi_set_guard_normal();
    task->BSboss_reaction = BOSS_REACTION_NONE;
    task->AT_KIND = KASHIWAGI_ATK_NONE;
    task->BSkashiwagi_hover = 1;

    if (boss3d_util_is_oil_empty()) {
        tsk_chg(kashiwagi_victory_start);
        return;
    }

    if (boss3d_util_is_boss_hp_empty()) {
        boss3D_all_work->result = 1;
        return;
    }

    if (state->busy[IMPACT_BUSY_NGA_HOU] == 2) {
        tsk_chg(kashiwagi_brace_start);
        return;
    }

    kashiwagi_think(task);
    stage = &boss3D_all_work->stage;
    stage->mode = BOSS3D_ROAD_SPEED_UP;

    boss3d_util_anim_loop(obj, 40.0f);
    boss3d_util_task_seg_anim_show(task, g_boss3d_imgs_face, 0, 0);
    boss3d_util_wander_x(task, -300.0f, 300.0f, 0.1f, 4.0f);
    boss3d_util_wander_z(task, -600.0f, -200.0f, 0.1f, 3.0f);
    boss3d_util_tilt_xz(task, task->BSvx, task->BSvz,
                        boss3d_util_get_lean_angle(task, 0x30, 4.0f, 3.0f), task->BSbuf09I);

    kashiwagi_float(task);
    kashiwagi_keep_up(task);
}

int kashiwagi_think(Task *task)
{
    Boss3d *work = boss3D_all_work;

    if (work->status.boss_hp > 1500) {
        if (task->BSboss_phase != 0) {
            kashiwagi_set_atk(task, KASHIWAGI_ATK_JUMP, 50);
            task->AT_COUNT = 0;
            task->BSboss_phase = 0;
        }
    } else if (work->status.boss_hp > 1000) {
        if (task->BSboss_phase != 1) {
            kashiwagi_set_atk(task, KASHIWAGI_ATK_JUMP, 50);
            task->AT_COUNT = 0;
            task->BSboss_phase = 1;
        }
    } else {
        if (task->BSboss_phase != 2) {
            kashiwagi_set_atk(task, KASHIWAGI_ATK_JUMP, 50);
            task->AT_COUNT = 0;
            task->BSboss_phase = 2;
        }
    }

    if (--task->BSboss_wait <= 0) {
        switch (task->BSboss_phase) {
            case 0:
                kashiwagi_script_0(task);
                break;
            case 1:
                kashiwagi_script_1(task);
                break;
            case 2:
            default:
                kashiwagi_script_2(task);
                break;
        }
    }
}

void kashiwagi_script_0(Task *task)
{
    switch (task->AT_COUNT) {
        case 0:
        default:
            kashiwagi_set_atk(task, KASHIWAGI_ATK_UMBRELLAS, 120);
            break;
        case 1:
            kashiwagi_set_atk(task, KASHIWAGI_ATK_GETA, 100);
            break;
        case 2:
            kashiwagi_set_atk(task, KASHIWAGI_ATK_UMBRELLAS, 100);
            break;
        case 3:
            kashiwagi_set_atk(task, KASHIWAGI_ATK_PALM, 20);
            break;
        case 4:
            kashiwagi_set_atk(task, KASHIWAGI_ATK_UMBRELLAS, 60);
            break;
        case 5:
            kashiwagi_set_atk(task, KASHIWAGI_ATK_PALM, 30);
            break;
        case 6:
            kashiwagi_set_atk(task, KASHIWAGI_ATK_JUMP, 120);
            break;
        case 7:
            kashiwagi_set_atk(task, KASHIWAGI_ATK_FLY, 60);
            break;
        case 8:
            kashiwagi_set_atk(task, KASHIWAGI_ATK_GETA, 100);
            break;
        case 9:
            kashiwagi_set_atk(task, KASHIWAGI_ATK_UMBRELLAS, 120);
            break;
        case 10:
            kashiwagi_set_atk(task, KASHIWAGI_ATK_PALM, 100);
            task->AT_COUNT = 0;
            break;
    }
}

void kashiwagi_script_1(Task *task)
{
    switch (task->AT_COUNT) {
        case 0:
        default:
            kashiwagi_set_atk(task, KASHIWAGI_ATK_FLY, 1);
            break;
        case 1:
            kashiwagi_set_atk(task, KASHIWAGI_ATK_GETA, 60);
            break;
        case 2:
            kashiwagi_set_atk(task, KASHIWAGI_ATK_UMBRELLAS, 70);
            break;
        case 3:
            kashiwagi_set_atk(task, KASHIWAGI_ATK_PALM, 10);
            break;
        case 4:
            kashiwagi_set_atk(task, KASHIWAGI_ATK_JUMP, 30);
            break;
        case 5:
            kashiwagi_set_atk(task, KASHIWAGI_ATK_FLY, 40);
            break;
        case 6:
            kashiwagi_set_atk(task, KASHIWAGI_ATK_UMBRELLAS, 60);
            break;
        case 7:
            kashiwagi_set_atk(task, KASHIWAGI_ATK_FLY, 30);
            break;
        case 8:
            kashiwagi_set_atk(task, KASHIWAGI_ATK_JUMP, 20);
            break;
        case 9:
            kashiwagi_set_atk(task, KASHIWAGI_ATK_GETA, 10);
            break;
        case 10:
            kashiwagi_set_atk(task, KASHIWAGI_ATK_PALM, 15);
            task->AT_COUNT = 0;
            break;
    }
}

void kashiwagi_script_2(Task *task)
{
    switch (task->AT_COUNT) {
        case 0:
        default:
            kashiwagi_set_atk(task, KASHIWAGI_ATK_SAKURA, 1);
            break;
        case 1:
            kashiwagi_set_atk(task, KASHIWAGI_ATK_UMBRELLAS, 30);
            break;
        case 2:
            kashiwagi_set_atk(task, KASHIWAGI_ATK_UMBRELLAS, 30);
            break;
        case 3:
            kashiwagi_set_atk(task, KASHIWAGI_ATK_UMBRELLAS, 30);
            break;
        case 4:
            kashiwagi_set_atk(task, KASHIWAGI_ATK_SAKURA, 1);
            break;
        case 5:
            kashiwagi_set_atk(task, KASHIWAGI_ATK_FLY, 80);
            break;
        case 6:
            kashiwagi_set_atk(task, KASHIWAGI_ATK_PALM, 2);
            break;
        case 7:
            kashiwagi_set_atk(task, KASHIWAGI_ATK_JUMP, 40);
            break;
        case 8:
            kashiwagi_set_atk(task, KASHIWAGI_ATK_SAKURA, 80);
            break;
        case 9:
            kashiwagi_set_atk(task, KASHIWAGI_ATK_UMBRELLAS, 30);
            break;
        case 10:
            kashiwagi_set_atk(task, KASHIWAGI_ATK_JUMP, 10);
            task->AT_COUNT = 0;
            break;
    }
}

void kashiwagi_set_atk(Task *task, unsigned char attack, int delay)
{
    task->BSboss_wait = delay;
    task->AT_COUNT++;
    task->AT_KIND = attack;

    switch (attack) {
        case KASHIWAGI_ATK_NONE:
        default:
            task->AT_KIND = KASHIWAGI_ATK_NONE;
            task->BSboss_wait = 10;
            break;
        case KASHIWAGI_ATK_UMBRELLAS:
            tsk_chg_for(task, kashiwagi_umbrellas_start);
            break;
        case KASHIWAGI_ATK_PALM:
            tsk_chg_for(task, kashiwagi_palm_start);
            break;
        case KASHIWAGI_ATK_GETA:
            tsk_chg_for(task, kashiwagi_geta_start);
            break;
        case KASHIWAGI_ATK_FLY:
            tsk_chg_for(task, kashiwagi_fly_start);
            break;
        case KASHIWAGI_ATK_SAKURA:
            tsk_chg_for(task, kashiwagi_sakura_start);
            break;
        case KASHIWAGI_ATK_JUMP:
            tsk_chg_for(task, kashiwagi_jump_start);
            break;
    }
}

void kashiwagi_to_main(Task *task)
{
    task->AT_KIND = KASHIWAGI_ATK_NONE;
    boss3d_util_task_anim_set(task, &g_kashiwagi_anim_stand);
    boss3d_util_task_seg_anim_reset(task, g_boss3d_imgs_face, 0);
    tsk_chg_for(task, kashiwagi_main);
}

void kashiwagi_nop_2(Task *task, ObjSolid *obj) {}

void kashiwagi_jump_start(Task *task, ObjSolid *obj)
{
    ObjSolid *model = obj;

    kashiwagi_set_guard_atk();
    boss3d_util_anim_set(model, &g_kashiwagi_anim_jump);
    boss3d_util_seg_anim_show(model, g_boss3d_imgs_face, 0, 0);
    boss3d_util_turn_to(model->tx, model->ty - 20.0f, model->tz + 20.0f, task, 10);
    tsk_chg(kashiwagi_jump_crouch);
}

void kashiwagi_jump_crouch(Task *task, ObjSolid *obj)
{
    unsigned char done;

    done = boss3d_util_turn_to(obj->tx, obj->ty - 10.0f, obj->tz + 20.0f, task, 14);
    done += boss3d_util_turn_rz(task, 0, 14);

    if (obj->tz < -300.0f) {
        done++;
    } else {
        task->BSvz = 8.0f;
        done += boss3d_util_move_z_to(task, -300.0f);
    }

    if (boss3d_util_anim_play(obj, 60.0f) >= 10.0) {
        if (done == 3) {
            obj->time = 10.0f;
            task->BStimer = 8;
            task->BSvx = 0.0f;
            task->BSvy = 15.0f;
            task->BSvz = -4.0f;
            tsk_chg(kashiwagi_jump_fly);
        }
    }
}

void kashiwagi_jump_fly(Task *task, ObjSolid *obj)
{
    if (task->BStimer-- <= 0) {
        // clang-format off
        if (boss3d_util_anim_play(obj, 40.0f) >= 14.0) { obj->time = 14.0f; }
        // clang-format on
        boss3d_util_move_z(task);

        if (obj->tz <= -1800.0f) {
            task->BSvz = 0.0f;
            obj->tz = -1800.0f;
        }

        boss3d_util_fall(task, -0.35f);

        if (task->BSvy < 0.0f) {
            obj->rx -= 15;

            if (obj->rx < 20) {
                obj->rx = 20;
            }
            if (boss3d_util_check_floors(task, -60.0f)) {
                tsk_chg(kashiwagi_jump_land);
            }
        } else {
            obj->rx -= 15;

            if (obj->rx > 0x100 && obj->rx <= 0x200) {
                obj->rx = 0x200;
            }
        }
    }
}

void kashiwagi_jump_land(Task *task, ObjSolid *obj)
{
    unsigned char settled = boss3d_util_stop_z(task, 0.2f);

    kashiwagi_float(task);
    kashiwagi_keep_up(task);

    if (boss3d_util_anim_play(obj, -40.0f) == 0.0f && settled) {
        kashiwagi_to_main(task);
    }
}

void kashiwagi_dodge_start(Task *task, ObjSolid *obj)
{
    kashiwagi_set_guard_atk();
    boss3d_util_task_anim_set(task, &g_kashiwagi_anim_dodge);
    boss3d_util_seg_anim_show(obj, g_boss3d_imgs_face, 0, 0);
    task->BSboss_dodge_count++;
    tsk_chg(kashiwagi_dodge_turn);
}

void kashiwagi_dodge_turn(Task *task, ObjSolid *obj)
{
    if (boss3d_util_anim_play(obj, 10.0f) == 0.0f) {
        if (obj->tz >= -350.0f) {
            task->BSvz = -10.0f;
        } else {
            task->BSvz = -4.0f;
        }

        if (obj->tx >= 0.0f) {
            task->BSvx = -8.0f;
        } else {
            task->BSvx = 8.0f;
        }

        task->BStimer = 30;
        tsk_chg(kashiwagi_dodge_run);
    }
}

void kashiwagi_dodge_run(Task *task, ObjSolid *obj)
{
    boss3d_util_move_xz(task);
    kashiwagi_float(task);
    kashiwagi_keep_up(task);

    if (--task->BStimer <= 0) {
        tsk_chg(kashiwagi_dodge_stop);
    }

    boss3d_util_tilt_xz(task, task->BSvx, task->BSvz,
                        boss3d_util_get_lean_angle(task, 0x30, 10.0f, 8.0f), 0);
}

void kashiwagi_dodge_stop(Task *task, ObjSolid *obj)
{
    unsigned char stopped = boss3d_util_stop_xz(task, 0.2f);

    kashiwagi_float(task);
    kashiwagi_keep_up(task);
    boss3d_util_tilt_xz(task, task->BSvx, task->BSvz,
                        boss3d_util_get_lean_angle(task, 0x30, 10.0f, 8.0f), 0);

    if (boss3d_util_anim_play(obj, -20.0f) == 0.0f && stopped) {
        if (task->BSboss_dodge_count >= 2) {
            task->BSboss_dodge_count = 0;
            task->BSboss_wait = 0;
        }

        kashiwagi_to_main(task);
    }
}

void kashiwagi_brace_start(Task *task, ObjSolid *obj)
{
    kashiwagi_set_guard_atk();
    boss3d_util_task_anim_set(task, &g_kashiwagi_anim_dodge);
    boss3d_util_seg_anim_show(obj, g_boss3d_imgs_face, 0, 0);
    tsk_chg(kashiwagi_brace);
}

void kashiwagi_brace(Task *task, ObjSolid *obj)
{
    if (boss3d_util_anim_play(obj, 10.0f) == 0.0f) {
        tsk_chg(kashiwagi_brace_wait);
    }

    kashiwagi_fall(task);
}

void kashiwagi_brace_wait(Task *task, ObjSolid *obj)
{
    Boss3dControls *state = &boss3D_all_work->controls;

    if (state->busy[IMPACT_BUSY_NGA_HOU] == 3 && boss3d_util_anim_play(obj, -20.0f) == 0.0f) {
        task->BSboss_wait = 40;
        task->AT_KIND = KASHIWAGI_ATK_UMBRELLAS;
        tsk_chg_for(task, kashiwagi_umbrellas_start);
    }

    kashiwagi_fall(task);
}

void kashiwagi_umbrellas_start(Task *task, ObjSolid *obj)
{
    kashiwagi_set_guard_normal();
    boss3d_util_anim_set(obj, &g_kashiwagi_anim_jump);
    boss3d_util_seg_anim_show(obj, g_boss3d_imgs_face, 0, 1);
    tsk_chg(kashiwagi_umbrellas_back);
}

void kashiwagi_umbrellas_back(Task *task, ObjSolid *obj)
{
    if (obj->tz >= -500.0f) {
        task->BSvz = -8.0f;
        boss3d_util_move_z(task);
    }

    obj->time += 0.3;

    if (obj->time >= 10.0f) {
        obj->time = 10.0f;
        boss3d_util_seg_anim_show(obj, g_boss3d_imgs_face, 0, 0);
        task->BStimer = 65;
        tsk_chg(kashiwagi_umbrellas_fire);
    }

    boss3d_util_turn_to_center(task, 80.0f, 8);
    boss3d_util_turn_rz(task, 0, 8);
    kashiwagi_fall(task);
}

void kashiwagi_umbrellas_fire(Task *task, ObjSolid *obj)
{
    unsigned char turned;

    turned = boss3d_util_turn_to_center(task, 80.0f, 10);
    turned += boss3d_util_turn_rz(task, 0, 10);

    if (turned == 2) {
        switch (task->BStimer) {
            case 55:
                kashiwagi_umbrella_create(0);
                break;
            case 40:
                kashiwagi_umbrella_create(1);
                break;
            case 25:
                kashiwagi_umbrella_create(2);
                break;
            case 10:
                kashiwagi_umbrella_create(3);
                break;
            case 0:
                tsk_chg(kashiwagi_umbrellas_end);
                break;
        }

        task->BStimer--;
    }

    kashiwagi_fall(task);
}

void kashiwagi_umbrellas_end(Task *task, ObjSolid *obj)
{
    if (--task->BStimer <= 0) {
        boss3d_util_turn_rx(task, 0, 10);
        obj->time += obj->Oseg_frames / 60.0;

        if (obj->time >= obj->Oseg_frames - 1.0f) {
            obj->time = obj->Oseg_frames - 1.0f;
            kashiwagi_to_main(task);
        }
    }

    kashiwagi_fall(task);
}

void kashiwagi_palm_start(Task *task, ObjSolid *obj)
{
    kashiwagi_set_guard_normal();
    boss3d_util_task_anim_set(task, &g_kashiwagi_anim_ready);
    boss3d_util_seg_anim_show(obj, g_boss3d_imgs_face, 0, 1);
    tsk_chg(kashiwagi_palm_pose);
}

void kashiwagi_palm_pose(Task *task, ObjSolid *obj)
{
    boss3d_util_turn_to_center(task, 80.0f, 10);
    boss3d_util_turn_rz(task, 0, 8);

    if (boss3d_util_task_anim_play(task, 20.0f) == 0.0f) {
        SdSet2(0x235);
        boss3d_util_anim_set(obj, &g_kashiwagi_anim_pose);
        boss3d_util_seg_anim_show(obj, g_boss3d_imgs_face, 0, 0);
        tsk_chg(kashiwagi_palm_charge);
        task->BStimer = 20;
    }
}

void kashiwagi_palm_charge(Task *task, ObjSolid *obj)
{
    Task *hand;

    if (boss3d_util_task_anim_play(task, 20.0f) == 0.0f) {
        if (task->BStimer == 20) {
            SdSet2(0x116);
        }

        if (task->BStimer-- == 0) {
            kashiwagi_set_guard_atk();
            hand = kashiwagi_palm_create(task);
            sd_location_play_solid(0x236, &boss3D_all_work->view, obj);
            task->BSpalm_hand = hand;
            task->BStimer = 20;
            tsk_chg(kashiwagi_palm_aim);

            return;
        }
    }

    boss3d_util_turn_to_center(task, 80.0f, 10);
    boss3d_util_turn_rz(task, 0, 10);
}

void kashiwagi_palm_aim(Task *task, ObjSolid *obj)
{
    if (--task->BStimer == 0) {
        task->BSvx = 0.0f;
        task->BSvy = 0.0f;
        task->BSvz = 10.0f;
        okutani_rotate_xyz(obj->rx, obj->ry, obj->rz, &task->BSvx, &task->BSvy, &task->BSvz);
        task->BSpalm_turn = 0;
        task->BSpalm_base_ry = obj->ry;
        tsk_chg(kashiwagi_palm_rush);
        SdSet2(0x237);
    } else {
        boss3d_util_turn_to_center(task, 80.0f, 10);
        boss3d_util_turn_rz(task, 0, 10);
    }
}

void kashiwagi_palm_rush(Task *task, ObjSolid *obj)
{
    task->BSpalm_turn += 5;

    if (task->BSpalm_turn >= 50) {
        task->BSpalm_turn = 50;
    }

    obj->ry = task->BSpalm_turn + task->BSpalm_base_ry;
    boss3d_util_move(task);

    if (_nsqrtf(obj->tx * obj->tx + obj->tz * obj->tz) < 180.0f) {
        task->BStimer = 40;
        boss3d_util_anim_set(obj, &g_kashiwagi_anim_rush);
        tsk_chg(kashiwagi_palm_end);
    }
}

void kashiwagi_palm_end(Task *task, ObjSolid *obj)
{
    if (--task->BStimer <= 0) {
        task->AT_KIND = KASHIWAGI_ATK_NONE;

        if (boss3d_util_task_anim_play(task, 60.0f) == 0.0f) {
            kashiwagi_to_main(task);
        }
    }
}

void kashiwagi_geta_start(Task *task, ObjSolid *obj)
{
    kashiwagi_set_guard_normal();
    boss3d_util_task_anim_set(task, &g_kashiwagi_anim_dodge);
    boss3d_util_seg_anim_show(obj, g_boss3d_imgs_face, 0, 0);
    okutani_set_vel_to(10.0f, 0.0f, obj->ty, -1050.0f, task);
    tsk_chg(kashiwagi_geta_back);
}

void kashiwagi_geta_back(Task *task, ObjSolid *obj)
{
    float frame;
    unsigned char turned;

    if (boss3d_util_task_anim_has_passed(task, 70.0f, 5.0f)) {
        SdSet2(0x234);
    }
    if (boss3d_util_task_anim_has_passed(task, 70.0f, 11.0f)) {
        SdSet2(0x234);
    }

    frame = boss3d_util_task_anim_play(task, 70.0f);
    if (frame == 0.0f) {
        kashiwagi_set_guard_atk();
    }

    turned = boss3d_util_turn_to_center(task, 110.0f, 10);
    turned += boss3d_util_turn_rz(task, 0, 10);
    boss3d_util_move_xz(task);
    kashiwagi_fall(task);

    if (obj->tz < -1000.0 && -1100.0 < obj->tz) {
        task->BSvx = task->BSvy = task->BSvz = 0.0f;

        if (frame == 0.0f && turned == 2) {
            task->BSvz = 10.0f;
            okutani_rotate_xyz(obj->rx, obj->ry, obj->rz, &task->BSvx, &task->BSvy, &task->BSvz);
            task->BSgeta_base_rx = obj->rx;
            task->BSgeta_lean = 0;
            task->BSgeta_base_ry = obj->ry;
            task->BSgeta_turn = 0;
            task->BStimer = 20;
            tsk_chg(kashiwagi_geta_rush);
        }
    }
}

void kashiwagi_geta_rush(Task *task, ObjSolid *obj)
{
    if (task->BStimer < 11) {
        int *lean = &task->BSgeta_lean;

        if ((*lean += 4) >= 40) {
            *lean = 40;
        }

        obj->rx = *lean + task->BSgeta_base_rx;
    }

    if (task->BStimer == 8) {
        impact_atk_effect_fly_create(task, 8.0f, 0, IMPACT_ATK_FLY_SMOKE_WHITE, obj->sx * 3.0f,
                                     obj->tx, obj->ty, obj->tz);
        impact_atk_effect_fly_create(task, 8.0f, 1, IMPACT_ATK_FLY_SMOKE_WHITE, obj->sx * 3.0f,
                                     obj->tx, obj->ty, obj->tz);
        impact_atk_effect_fly_create(task, 8.0f, 2, IMPACT_ATK_FLY_SMOKE_WHITE, obj->sx * 3.0f,
                                     obj->tx, obj->ty, obj->tz);
        impact_atk_effect_fly_create(task, 8.0f, 3, IMPACT_ATK_FLY_SMOKE_WHITE, obj->sx * 3.0f,
                                     obj->tx, obj->ty, obj->tz);
        impact_atk_effect_fly_create(task, 8.0f, 4, IMPACT_ATK_FLY_SMOKE_WHITE, obj->sx * 3.0f,
                                     obj->tx, obj->ty, obj->tz);
        impact_atk_effect_fly_create(task, 8.0f, 5, IMPACT_ATK_FLY_SMOKE_WHITE, obj->sx * 3.0f,
                                     obj->tx, obj->ty, obj->tz);
        impact_atk_effect_fly_create(task, 8.0f, 6, IMPACT_ATK_FLY_SMOKE_WHITE, obj->sx * 3.0f,
                                     obj->tx, obj->ty, obj->tz);
        impact_atk_effect_fly_create(task, 8.0f, 7, IMPACT_ATK_FLY_SMOKE_WHITE, obj->sx * 3.0f,
                                     obj->tx, obj->ty, obj->tz);
        impact_atk_effect_fly_create(task, 8.0f, 8, IMPACT_ATK_FLY_SMOKE_WHITE, obj->sx * 3.0f,
                                     obj->tx, obj->ty, obj->tz);
    }

    if (task->BStimer == 2) {
        SdSet2(0x237);
    }

    if (--task->BStimer <= 0) {
        boss3d_util_move(task);

        if (_nsqrtf(obj->tx * obj->tx + obj->tz * obj->tz) < 220.0f) {
            boss3d_util_anim_set(obj, &g_kashiwagi_anim_swing);
            tsk_chg(kashiwagi_geta_1);
        }
    }
}

void kashiwagi_geta_1(Task *task, ObjSolid *obj)
{
    boss3d_util_task_anim_play(task, 80.0f);

    if (boss3d_util_anim_has_passed(obj, 80.0f, 21.0f)) {
        kashiwagi_geta_create(task, 1);
    }

    if (obj->time >= 22.0) {
        obj->time = 22.0f;
        task->BStimer = 10;
        tsk_chg(kashiwagi_geta_2);
    }

    if ((task->BSgeta_lean -= 4) < 0) {
        task->BSgeta_lean = 0;
    }

    obj->rx = task->BSgeta_lean + task->BSgeta_base_rx;

    if ((task->BSgeta_turn += 4) >= 40) {
        task->BSgeta_turn = 40;
    }

    obj->ry = task->BSgeta_turn + task->BSgeta_base_ry;
}

void kashiwagi_geta_2(Task *task, ObjSolid *obj)
{
    if (--task->BStimer < 0) {
        boss3d_util_task_anim_play(task, 80.0f);

        if (boss3d_util_anim_has_passed(obj, 80.0f, 28.0f)) {
            kashiwagi_geta_create(task, 2);
        }

        if (obj->time >= 29.0) {
            obj->time = 29.0f;
            okutani_set_vel_to(10.0f, 0.0f, obj->ty, -1050.0f, task);
            task->BStimer = 30;
            tsk_chg(kashiwagi_geta_return);
        }

        if ((task->BSgeta_turn -= 8) < -39) {
            task->BSgeta_turn = -40;
        }

        obj->ry = task->BSgeta_turn + task->BSgeta_base_ry;
    }
}

void kashiwagi_geta_return(Task *task, ObjSolid *obj)
{
    if (--task->BStimer < 0) {
        boss3d_util_task_anim_play(task, 80.0f);
        boss3d_util_turn_to_center(task, 80.0f, 10);
        boss3d_util_move_xz(task);
        kashiwagi_fall(task);

        if (obj->tz < -1000.0 && obj->tz > -1100.0) {
            boss3d_util_anim_set(obj, &g_kashiwagi_anim_dodge);
            obj->time = obj->Oseg_frames - 1.0f;
            tsk_chg(kashiwagi_geta_end);
            return;
        }

        if ((task->BSgeta_turn += 4) >= 0) {
            task->BSgeta_turn = 0;
        }

        obj->ry = task->BSgeta_turn + task->BSgeta_base_ry;
    }
}

void kashiwagi_geta_end(Task *task, ObjSolid *obj)
{
    if (boss3d_util_task_anim_play(task, -40.0f) == 0.0f) {
        kashiwagi_to_main(task);
    }
}

void kashiwagi_fly_start(Task *task, ObjSolid *obj)
{
    kashiwagi_set_guard_normal();
    boss3d_util_task_anim_set(task, &g_kashiwagi_anim_fly);
    boss3d_util_seg_anim_show(obj, g_boss3d_imgs_face, 0, 0);
    tsk_chg(kashiwagi_fly_takeoff);
}

void kashiwagi_fly_takeoff(Task *task, ObjSolid *obj)
{
    int count;

    boss3d_util_turn_rz(task, 0, 10);
    kashiwagi_fall(task);

    if (boss3d_util_task_anim_has_passed(task, 90.0f, 18.0f)) {
        kashiwagi_set_guard_fly();
        SdSet2(0x234);
    }

    if (boss3d_util_task_anim_play(task, 90.0f) == 0.0f) {
        task->BSvx = 0.0f;
        task->BSvy = 0.01f;
        task->BSvz = 0.0f;
        task->BSfly_count = count;
        task->BSfly_roll = 0;
        task->BSkashiwagi_hover = 2;

        sd_location_play_solid_range(0x23E, &boss3D_all_work->view, obj, 2000.0f);
        tsk_chg(kashiwagi_fly_rise);
    }
}

void kashiwagi_fly_rise(Task *task, ObjSolid *obj)
{
    task->BSvy += 0.1;
    boss3d_util_move_y(task);

    if (obj->ty >= 400.0f) {
        task->BSkashiwagi_hover = 0;
        task->BSvx = 0.0f;
        task->BSvz = 0.0f;
        task->BSvy = 15.0f;

        if (obj->tx > 0.0f) {
            task->BSfly_side = 400;
        } else {
            task->BSfly_side = -400;
        }

        tsk_chg(kashiwagi_fly_aside);
    }
}

void kashiwagi_fly_aside(Task *task, ObjSolid *obj)
{
    float dist;
    int count;

    boss3d_util_steer_to(task->BSfly_side, 100.0f, -1800.0f, task, 0x40);
    boss3d_util_move(task);
    kashiwagi_bank_to(task, obj->tx, obj->ty - 10.0f, obj->tz);

    dist = okutani_dist(task->BSfly_side, 100.0f, -1800.0f, obj->tx, obj->ty, obj->tz);
    if (dist < 30.0) {
        task->BStimer = 10;
        task->BSkashiwagi_hover = 2;
        sd_location_play_solid_range(0x23E, &boss3D_all_work->view, obj, 2000.0f);
        task->BSfly_count = count;
        tsk_chg(kashiwagi_fly_brake);
    }
}

void kashiwagi_fly_brake(Task *task, ObjSolid *obj)
{
    if (task->BSvx < 0.0f) {
        task->BSvx += 0.3;

        if (0.0f <= task->BSvx) {
            task->BSvx = 0.0f;
        }
    } else if (0.0f < task->BSvx) {
        task->BSvx -= 0.3;

        if (task->BSvx <= 0.0f) {
            task->BSvx = 0.0f;
        }
    }

    if (task->BSvy < 0.0f) {
        task->BSvy += 0.3;

        if (0.0f <= task->BSvy) {
            task->BSvy = 0.0f;
        }
    } else if (0.0f < task->BSvy) {
        task->BSvy -= 0.3;

        if (task->BSvy <= 0.0f) {
            task->BSvy = 0.0f;
        }
    }

    if (task->BSvz < -5.0f) {
        task->BSvz += 0.3;

        if (-5.0f <= task->BSvz) {
            task->BSvz = -5.0f;
        }
    } else if (-5.0f < task->BSvz) {
        task->BSvz -= 0.3;

        if (task->BSvz <= -5.0f) {
            task->BSvz = -5.0f;
        }
    }

    boss3d_util_move(task);
    kashiwagi_bank_to(task, obj->tx, obj->ty - 10.0f, obj->tz);

    if (task->BSvx == 0.0f && task->BSvy == 0.0f && task->BSvz == -5.0f) {
        task->BSfly_turn = 0;
        tsk_chg(kashiwagi_fly_loop);
    }
}

void kashiwagi_fly_loop(Task *task, ObjSolid *obj)
{
    task->BSfly_turn -= 4;

    if (task->BSfly_turn == -0x100) {
        task->BSvx = 0.0f;
        task->BSvz = 0.0f;
        task->BSvy = 5.0f;
        tsk_chg(kashiwagi_fly_climb);
    }

    okutani_polar_to_xy(-5.0f, task->BSfly_turn, &task->BSvz, &task->BSvy);
    boss3d_util_move(task);
    kashiwagi_bank_to(task, obj->tx, obj->ty - 10.0f, obj->tz - 10.0f);
}

void kashiwagi_fly_climb(Task *task, ObjSolid *obj)
{
    if (task->BSvy < 15.0) {
        task->BSvy += 0.2;
    }

    task->BSvx = 0.0f;
    task->BSvz = 0.0f;

    if ((task->BSfly_roll -= 0x20) == 0) {
        if (obj->tz < -1500.0f) {
            task->BSvy = 15.0f;
            tsk_chg(kashiwagi_fly_dive);
        } else {
            task->BSkashiwagi_hover = 1;
            obj->rx = 0;
            obj->ry = okutani_solid_yaw_to(0.0f, 0.0f, obj);
            obj->rz = 0;

            boss3d_util_task_anim_set(task, &g_kashiwagi_anim_fly);
            obj->time = obj->Oseg_frames - 1.0f;
            tsk_chg(kashiwagi_fly_land);
            return;
        }
    }

    boss3d_util_move(task);
    okutani_align_solid(obj, task->BSvx, task->BSvy, task->BSvz, task->BSfly_roll);
}

void kashiwagi_fly_dive(Task *task, ObjSolid *obj)
{
    if (obj->ty > 50.0f) {
        obj->ty -= 2.5;
    }

    boss3d_util_steer_to(obj->tx, 50.0f, -800.0f, task, 8);
    boss3d_util_move(task);
    kashiwagi_bank_to(task, obj->tx, obj->ty - 10.0f, obj->tz);

    if (obj->tz >= -800.0f) {
        if (obj->tx < 0.0f) {
            task->BSfly_turn_step = -6;
            SdSet2(0x240);
        } else {
            task->BSfly_turn_step = 6;
            SdSet2(0x241);
        }

        task->BSfly_turn = 0x100;
        task->BSvy = 0.0f;
        task->BSfly_start_z = obj->tz;
        task->BStimer = 0;
        tsk_chg(kashiwagi_fly_circle);
    }
}

void kashiwagi_fly_circle(Task *task, ObjSolid *obj)
{
    float dz;

    if ((task->BSfly_turn += task->BSfly_turn_step) < -0xFF) {
        task->BSfly_turn = -0x100;
    }
    if (task->BSfly_turn >= 0x300) {
        task->BSfly_turn = 0x300;
    }

    okutani_polar_to_xy(15.0f, task->BSfly_turn, &task->BSvx, &task->BSvz);
    boss3d_util_move(task);
    dz = obj->tz - task->BSfly_start_z;
    kashiwagi_bank_to(task, obj->tx, obj->ty - 10.0f, obj->tz + dz);

    if (task->BSfly_turn_step < 0) {
        if (task->BSfly_turn == -0x100) {
            task->BSfly_turn = 0;
            task->BSvx = 0.0f;
            task->BSvy = 0.0f;
            task->BSvz = -4.0f;
            tsk_chg(kashiwagi_fly_loop);
        }
    } else if (task->BSfly_turn == 0x300) {
        task->BSfly_turn = 0;
        task->BSvx = 0.0f;
        task->BSvy = 0.0f;
        task->BSvz = -4.0f;
        tsk_chg(kashiwagi_fly_loop);
    }

    if (++task->BStimer == 2) {
        kashiwagi_open_umbrella_create(task);
    }
    if (task->BStimer == 18) {
        kashiwagi_open_umbrella_create(task);
    }
    if (task->BStimer == 34) {
        kashiwagi_open_umbrella_create(task);
    }
    if (task->BStimer == 50) {
        kashiwagi_open_umbrella_create(task);
    }
    if (task->BStimer == 66) {
        kashiwagi_open_umbrella_create(task);
    }
}

void kashiwagi_fly_land(Task *task, ObjSolid *obj)
{
    task->BSkashiwagi_hover = 1;

    if (task->BSfly_count == 0) {
        boss3d_util_fall(task, -1.0f);
        boss3d_util_clamp_abs(&task->BSvy, 9.0f);

        if (boss3d_util_check_floors(task, -45.0f)) {
            task->BSfly_count = 1;
        }
    } else {
        kashiwagi_float(task);
        kashiwagi_keep_up(task);
    }

    if (boss3d_util_task_anim_play(task, -100.0f) == 0.0f && task->BSfly_count != 0) {
        boss3d_util_anim_set(obj, &g_kashiwagi_anim_stand);
        tsk_chg(kashiwagi_main);
    }
}

void kashiwagi_bank_to(Task *task, float x, float y, float z)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;
    unsigned short roll;
    Vec3f vel;
    Vec3f target;
    Vec3f local;

    if (ABS(task->BSvx) + ABS(task->BSvy) + ABS(task->BSvz) == 0.0) {
        task->BSvy = 1.0f;
    }

    vel.x = task->BSvx;
    vel.y = task->BSvy;
    vel.z = task->BSvz;

    math_normalize(&vel);
    target.x = x - model->tx;
    target.y = y - model->ty;
    target.z = z - model->tz;
    math_world_to_plane(&target, &local, &vel);

    if (!(ABS(local.z) < 1e-05)) {
        roll = trig_atan2(local.x, local.z);
        math_tilt_rotation(&model->rx, &vel, 0, roll, 0);
        task->BSfly_roll = roll;
    }
}

void kashiwagi_sakura_start(Task *task, ObjSolid *obj)
{
    kashiwagi_set_guard_normal();
    boss3d_util_task_anim_set(task, &g_kashiwagi_anim_sakura);
    boss3d_util_seg_anim_show(obj, g_boss3d_imgs_face, 0, 0);
    tsk_chg(kashiwagi_sakura_place);
}

void kashiwagi_sakura_place(Task *task, ObjSolid *obj)
{
    ObjSolid *model = obj;
    Boss3dFill *fill = &boss3D_all_work->fill;
    unsigned char done;
    float dist;

    done = boss3d_util_turn_rz(task, 0, 10);
    done += boss3d_util_turn_to_center(task, 80.0f, 8);

    dist = okutani_dist(0.0f, 0.0f, 0.0f, model->tx, model->ty, model->tz);
    if (dist <= 500.0f) {
        task->BSvx = 0.0f;
        task->BSvy = 0.0f;
        task->BSvz = 0.0f;
        okutani_calc_vel_to(10.0f, model->tx, model->ty, model->tz, &task->BSvx, &task->BSvy,
                            &task->BSvz);

        if (model->tx <= -400.0f) {
            model->tx = -400.0f;
            task->BSvz += task->BSvx;
            task->BSvx = 0.0f;
        }

        if (400.0f <= model->tx) {
            model->tx = 400.0f;
            task->BSvz -= task->BSvx;
            task->BSvx = 0.0f;
        }

        boss3d_util_move_xz(task);
        kashiwagi_fall(task);
    } else if (520.0f <= dist) {
        task->BSvx = model->tx;
        task->BSvz = model->tz;
        task->BSvy = 0.0f;
        okutani_calc_vel_to(10.0f, 0.0f, 0.0f, 0.0f, &task->BSvx, &task->BSvy, &task->BSvz);

        if (model->tx <= -400.0f) {
            model->tx = -400.0f;
            task->BSvz += task->BSvx;
            task->BSvx = 0.0f;
        }

        if (400.0f <= model->tx) {
            model->tx = 400.0f;
            task->BSvz -= task->BSvx;
            task->BSvx = 0.0f;
        }

        boss3d_util_move_xz(task);
        kashiwagi_fall(task);
    } else {
        done++;
    }

    if (done == 3) {
        boss3d_util_task_anim_play(task, 100.0f);

        if (model->time >= 16.0) {
            model->time = 16.0f;
            fill->a = 0;
            fill->b = 0;
            fill->g = 0;
            fill->r = 255;

            task->BStimer = 0;
            task->BStimer2 = 0;
            task->BSbuf00I = 0;

            kashiwagi_petals_create(task, 0.3f, 1);
            kashiwagi_petals_create(task, 0.2f, 2);
            kashiwagi_petals_create(task, 0.1f, 3);

            SdSet2(0x122);
            tsk_chg(kashiwagi_sakura_main);
        }
    }
}

void kashiwagi_sakura_main(Task *task, ObjSolid *obj)
{
    float dist;
    ObjSolid *model = obj;
    Boss3dFill *fill;

    kashiwagi_set_guard_atk();
    fill = &boss3D_all_work->fill;
    dist = okutani_dist(0.0f, 0.0f, 0.0f, model->tx, model->ty, model->tz);
    task->BSsakura_alpha += 4;

    if (task->BSsakura_alpha >= 0xC0) {
        task->BSsakura_alpha = 0xC0;
    }

    boss3d_bg_flash(0, 0, 0, (unsigned short)task->BSsakura_alpha);

    if (task->BStimer2-- <= 0) {
        kashiwagi_sakura_ring_create(task, 0.4f);
        task->BStimer2 = dist * 0.25 / 2;
    }

    if (++task->BStimer >= 0x80 && !(task->BStimer & 3)) {
        if (fill->a < 0x50) {
            fill->a++;
        }
    }

    if (task->BStimer == 0x60) {
        kashiwagi_double_create(task);
    }

    if (task->BStimer == 0x380) {
        task->BStimer = 0x380;
        tsk_chg(kashiwagi_sakura_end);
    }
}

void kashiwagi_sakura_end(Task *task, ObjSolid *obj)
{
    Boss3dFill *fill = &boss3D_all_work->fill;

    if (fill->a != 0) {
        fill->a--;
    }

    if (boss3d_util_task_anim_play(task, 100.0f) == 0.0f && fill->a == 0) {
        boss3d_util_anim_set(obj, &g_kashiwagi_anim_stand);
        tsk_chg(kashiwagi_main);
    }
}

void kashiwagi_flinch_start(Task *task, ObjSolid *obj)
{
    ObjSolid *model = obj;

    task->BSkashiwagi_hover = 1;
    SdSet2(0x23E | SD_SE_FADE_OUT);
    SdSet2(0x240 | SD_SE_FADE_OUT);
    SdSet2(0x241 | SD_SE_FADE_OUT);

    if (model->ry <= 0x200) {
        boss3d_util_anim_set(model, &g_kashiwagi_anim_flinch);
    } else {
        boss3d_util_anim_set(model, &g_kashiwagi_anim_hurt);
    }

    boss3d_util_seg_anim_show(model, g_boss3d_imgs_face, 0, 1);
    tsk_chg(kashiwagi_flinch);
}

void kashiwagi_flinch(Task *task, ObjSolid *obj)
{
    Boss3dControls *state = &boss3D_all_work->controls;

    if (obj->time >= obj->Oseg_frames / 2 && task->DMG_count < 3 && state->hooked == NULL) {
        kashiwagi_set_guard_normal();
    }

    boss3d_util_knock_back_main(task);
    kashiwagi_keep_in();
    kashiwagi_fall(task);

    if (boss3d_util_anim_play(obj, 60.0f) == 0.0f) {
        boss3d_util_seg_anim_show(obj, g_boss3d_imgs_face, 0, 0);

        if (task == state->hooked) {
            task->BSboss_reaction = BOSS_REACTION_HOOKED;
            tsk_chg(kashiwagi_hooked_start);
            return;
        }

        if (task->DMG_count >= 3) {
            task->DMG_count = 0;
            kashiwagi_set_guard_atk();
            task->BSboss_reaction = BOSS_REACTION_NONE;
            tsk_chg(kashiwagi_dodge_start);

            return;
        }

        boss3d_util_anim_set(obj, &g_kashiwagi_anim_stand);
        task->BSboss_reaction = BOSS_REACTION_NONE;
        tsk_chg(kashiwagi_main);
    }
}

void kashiwagi_toss_start(Task *task, ObjSolid *obj)
{
    task->BSkashiwagi_hover = 0;
    task->BSvy = 7.0f;
    boss3d_util_anim_set(obj, &g_kashiwagi_anim_tossed);
    boss3d_util_seg_anim_show(obj, g_boss3d_imgs_face, 0, 1);
    SdSet2(0x34E);
    task->BSboss_toss_count++;
    tsk_chg(kashiwagi_toss_fly);
}

void kashiwagi_toss_high_start(Task *task, ObjSolid *obj)
{
    task->BSkashiwagi_hover = 0;
    task->BSvy = 14.0f;
    task->BSvx /= 2;
    task->BSvz /= 2;

    boss3d_util_anim_set(obj, &g_kashiwagi_anim_tossed);
    boss3d_util_seg_anim_show(obj, g_boss3d_imgs_face, 0, 1);
    SdSet2(0x34E);
    task->BSboss_toss_count++;
    tsk_chg(kashiwagi_toss_fly);
}

void kashiwagi_toss_fly(Task *task, ObjSolid *obj)
{
    Boss3dStage *stage;

    task->BSboss_reaction = BOSS_REACTION_TOSSED;

    if (boss3d_util_is_boss_hp_empty()) {
        kashiwagi_set_guard_demo();
    } else {
        kashiwagi_set_guard_hurt();
    }

    stage = &boss3D_all_work->stage;

    if (0.0f <= task->BSvy) {
        obj->time += obj->Oseg_frames / 80.0;

        if (6.0 <= obj->time) {
            obj->time = 6.0f;
        }
    } else {
        obj->time += obj->Oseg_frames / 120.0;

        if (16.0f <= obj->time) {
            obj->time = 16.0f;
        }
    }

    boss3d_util_move_xz(task);
    kashiwagi_keep_in();
    boss3d_util_fall(task, -0.3f);

    if (task->BSvy <= 0.0f && boss3d_util_put_on_floors(task, 0.0f)) {
        SdSet2(0x117);
        obj->time = 16.0f;
        task->BSvy = -(task->BSvy / 2);
        task->BSvx = task->BSvx / 2;
        task->BSvz = task->BSvz / 2;

        stage->mode = BOSS3D_ROAD_STOP;
        impact_atk_effect_fly_create(task, 7.0f, 9, IMPACT_ATK_FLY_SMOKE_WHITE, obj->sx * 3.0f,
                                     obj->tx, obj->ty + 10.0f, obj->tz);
        impact_atk_effect_fly_create(task, 7.0f, 10, IMPACT_ATK_FLY_SMOKE_WHITE, obj->sx * 3.0f,
                                     obj->tx, obj->ty + 10.0f, obj->tz);
        impact_atk_effect_fly_create(task, 7.0f, 11, IMPACT_ATK_FLY_SMOKE_WHITE, obj->sx * 3.0f,
                                     obj->tx, obj->ty + 10.0f, obj->tz);
        impact_atk_effect_fly_create(task, 7.0f, 12, IMPACT_ATK_FLY_SMOKE_WHITE, obj->sx * 3.0f,
                                     obj->tx, obj->ty + 10.0f, obj->tz);
        impact_atk_effect_fly_create(task, 7.0f, 13, IMPACT_ATK_FLY_SMOKE_WHITE, obj->sx * 3.0f,
                                     obj->tx, obj->ty + 10.0f, obj->tz);
        impact_atk_effect_fly_create(task, 7.0f, 14, IMPACT_ATK_FLY_SMOKE_WHITE, obj->sx * 3.0f,
                                     obj->tx, obj->ty + 10.0f, obj->tz);
        impact_atk_effect_fly_create(task, 7.0f, 15, IMPACT_ATK_FLY_SMOKE_WHITE, obj->sx * 3.0f,
                                     obj->tx, obj->ty + 10.0f, obj->tz);
        impact_atk_effect_fly_create(task, 7.0f, 16, IMPACT_ATK_FLY_SMOKE_WHITE, obj->sx * 3.0f,
                                     obj->tx, obj->ty + 10.0f, obj->tz);
        tsk_chg(kashiwagi_toss_bounce);
    }
}

void kashiwagi_toss_bounce(Task *task, ObjSolid *obj)
{
    obj->time += obj->Oseg_frames / 60.0;

    if (27.0f <= obj->time) {
        obj->time = 27.0f;
    }

    boss3d_util_move_xz(task);
    kashiwagi_keep_in();
    boss3d_util_fall(task, -0.2f);

    if (task->BSvy <= 0.0f && boss3d_util_put_on_floors(task, 0.0f)) {
        SdSet2(0x118);
        obj->time = 27.0f;
        task->BSvy = -(task->BSvy / 2);
        task->BSvx = task->BSvx / 2;
        task->BSvz = task->BSvz / 2;

        if (task->BSvy > 1.0) {
            obj->time = 16.0f;
        } else {
            boss3d_util_is_boss_hp_empty();
            tsk_chg(kashiwagi_toss_lie);
        }

        impact_atk_effect_fly_create(task, 5.0f, 9, IMPACT_ATK_FLY_SMOKE_WHITE, obj->sx * 2,
                                     obj->tx, obj->ty + 5.0f, obj->tz);
        impact_atk_effect_fly_create(task, 5.0f, 10, IMPACT_ATK_FLY_SMOKE_WHITE, obj->sx * 2,
                                     obj->tx, obj->ty + 5.0f, obj->tz);
        impact_atk_effect_fly_create(task, 5.0f, 11, IMPACT_ATK_FLY_SMOKE_WHITE, obj->sx * 2,
                                     obj->tx, obj->ty + 5.0f, obj->tz);
        impact_atk_effect_fly_create(task, 5.0f, 12, IMPACT_ATK_FLY_SMOKE_WHITE, obj->sx * 2,
                                     obj->tx, obj->ty + 5.0f, obj->tz);
        impact_atk_effect_fly_create(task, 5.0f, 13, IMPACT_ATK_FLY_SMOKE_WHITE, obj->sx * 2,
                                     obj->tx, obj->ty + 5.0f, obj->tz);
        impact_atk_effect_fly_create(task, 5.0f, 14, IMPACT_ATK_FLY_SMOKE_WHITE, obj->sx * 2,
                                     obj->tx, obj->ty + 5.0f, obj->tz);
        impact_atk_effect_fly_create(task, 5.0f, 15, IMPACT_ATK_FLY_SMOKE_WHITE, obj->sx * 2,
                                     obj->tx, obj->ty + 5.0f, obj->tz);
        impact_atk_effect_fly_create(task, 5.0f, 16, IMPACT_ATK_FLY_SMOKE_WHITE, obj->sx * 2,
                                     obj->tx, obj->ty + 5.0f, obj->tz);
    }
}

void kashiwagi_toss_lie(Task *task, ObjSolid *obj)
{
    if (obj->time < obj->Oseg_frames - 1.0f) {
        obj->time += obj->Oseg_frames / 60.0;

        if (obj->time >= obj->Oseg_frames - 1.0f) {
            obj->time = obj->Oseg_frames - 1.0f;
            task->BStimer = 30;
        }
    } else if (task->BStimer-- <= 0) {
        obj->time = 23.0f;

        if (boss3d_util_is_boss_hp_empty()) {
            boss3D_all_work->result = 1;
            tsk_chg(kashiwagi_defeat_wait);
        } else {
            tsk_chg(kashiwagi_get_up);
        }
    }
}

void kashiwagi_get_up(Task *task, ObjSolid *obj)
{
    Boss3dStage *stage = &boss3D_all_work->stage;

    if (obj->time > 13.0f) {
        obj->time -= obj->Oseg_frames / 60.0;
        return;
    }

    obj->time -= obj->Oseg_frames / 60.0;
    obj->ty += 4.0f;

    if (obj->time <= 0.0f) {
        obj->time = 0.0f;
        task->BSkashiwagi_hover = 1;
        stage->mode = BOSS3D_ROAD_SPEED_UP;

        if (task->BSboss_toss_count >= 3) {
            task->BSboss_toss_count = 0;
            task->BSboss_reaction = BOSS_REACTION_NONE;
            kashiwagi_set_guard_atk();
            tsk_chg(kashiwagi_dodge_start);
        } else {
            boss3d_util_anim_set(obj, &g_kashiwagi_anim_stand);
            tsk_chg(kashiwagi_main);
        }
    }
}

void kashiwagi_rushed_start(Task *task, ObjSolid *obj)
{
    boss3d_util_anim_set(obj, &g_kashiwagi_anim_hurt);
    boss3d_util_seg_anim_show(obj, g_boss3d_imgs_face, 0, 1);
    tsk_chg(kashiwagi_rushed);
    task->BSrushed_hurt = 0;
    task->BSkashiwagi_hover = 0;
}

void kashiwagi_rushed(Task *task, ObjSolid *obj)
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

    if (boss3d_util_anim_play(obj, 10.0f) == 0.0f) {
        if (task->BSrushed_hurt != 0) {
            boss3d_util_anim_set(obj, &g_kashiwagi_anim_hurt);
            task->BSrushed_hurt = 0;
        } else {
            boss3d_util_anim_set(obj, &g_kashiwagi_anim_flinch);
            task->BSrushed_hurt = 1;
        }

        if (state->busy[IMPACT_BUSY_RUSH] == 0) {
            tsk_chg(kashiwagi_rushed_end);
        }
    }
}

void kashiwagi_rushed_end(Task *task, ObjSolid *obj)
{
    Boss3d *work = boss3D_all_work;
    float yaw;
    float pitch;

    yaw = (short)(work->status.aim_yaw / 360.0f * 1024.0f) + 0x100;
    pitch = 0x400 - (short)(work->status.aim_pitch / 360.0f * 1024.0f);
    okutani_polar_to_xyz(1.0f, pitch, yaw, &task->BSvx, &task->BSvy, &task->BSvz);
    task->BSvy = 4.0f;
    boss3d_util_anim_set(obj, &g_kashiwagi_anim_tossed);
    boss3d_util_seg_anim_show(obj, g_boss3d_imgs_face, 0, 1);
    SdSet2(0x34E);
    tsk_chg(kashiwagi_toss_fly);
}

void kashiwagi_hooked_start(Task *task, ObjSolid *obj)
{
    float radius;
    int angle;

    task->BSkashiwagi_hover = 1;
    radius = _nsqrtf(obj->tx * obj->tx + obj->tz * obj->tz);
    angle = okutani_angle_to(obj->tx, obj->tz, 0.0f, 0.0f);

    task->BShooked_radius = radius;
    task->BShooked_angle = angle;
    task->BShooked_start_angle = angle;
    task->BStimer = 50;
    task->BShooked_swing = 0.0f;

    boss3d_util_anim_set(obj, &g_kashiwagi_anim_rush);
    obj->time = obj->Oseg_frames - 1.0f;
    tsk_chg(kashiwagi_hooked_pull);
}

void kashiwagi_hooked_pull(Task *task, ObjSolid *obj)
{
    float turn = 0.0f;
    Boss3d *work = boss3D_all_work;
    float step;

    task->BShooked_swing += 2.0f;
    boss3d_util_anim_play(obj, -30.0f);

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
            if (450.0f <= obj->tx) {
                step = 0.0f;
            }
            if (obj->tz <= -1800.0f) {
                step = 0.0f;
            }

            task->BShooked_radius += step;
            boss3d_util_shake_value(&turn, 3.0f);
            task->BShooked_angle += turn;
            okutani_polar_to_xy(task->BShooked_radius, task->BShooked_angle, &obj->tx, &obj->tz);
            kashiwagi_fall(task);
            task->BShooked_swing += 1.0;
        } else {
            step = 10.0f;

            if (obj->tx <= -450.0f) {
                step = 0.0f;
            }
            if (450.0f <= obj->tx) {
                step = 0.0f;
            }
            if (obj->tz <= -1800.0f) {
                step = 0.0f;
            }

            task->BShooked_radius += step;
            okutani_polar_to_xy(task->BShooked_radius, task->BShooked_angle, &obj->tx, &obj->tz);
            kashiwagi_fall(task);
            task->BShooked_swing += 0.4;
        }

        if (task->BShooked_swing >= 50.0) {
            task->BShooked_swing = 50.0f;
        }

        work->status.hook_gauge = task->BShooked_swing;
    } else {
        if (okutani_rand(4) - 2 <= 0) {
            task->BShooked_dir = -1.0f;
        } else {
            task->BShooked_dir = 1.0f;
        }

        task->BStimer = 300;
        task->BStimer2 = 0;
        task->BSvy = 4.0f;
        tsk_chg(kashiwagi_hooked_swing);
    }
}

void kashiwagi_hooked_swing(Task *task, ObjSolid *obj)
{
    Task *boss_task = task;
    ObjSolid *model = obj;
    Boss3dControls *state = &boss3D_all_work->controls;
    Boss3d *work = boss3D_all_work;
    float screen_x;
    float screen_y;
    Task *boss = boss_task;
    Task *header = boss;
    float turn = 0.0f;

    boss_task->BShooked_swing -= 0.5;

    if (g_sys->controller[boss3D_all_work->port].btn_pressed & R_TRIG) {
        boss->BStimer = 0;
    }

    if (g_sys->controller[boss3D_all_work->port].btn_pressed
        & (A_BUTTON | B_BUTTON | L_TRIG | R_TRIG)) {
        if (boss_task->BShooked_dir >= 0.0f) {
            if (g_sys->controller[boss3D_all_work->port].stick_x > 0.5) {
                boss_task->BShooked_swing += 11.0;
            } else {
                boss_task->BShooked_swing += 9.0;
            }
        } else {
            if (g_sys->controller[boss3D_all_work->port].stick_x < -0.5) {
                boss_task->BShooked_swing += 11.0;
            } else {
                boss_task->BShooked_swing += 9.0;
            }
        }
    }

    if (boss_task->BShooked_swing <= 0.0f) {
        boss_task->BShooked_swing = 0.0f;
    }

    if (boss_task->BShooked_swing >= 100.0f) {
        boss_task->BShooked_swing = 100.0f;
        boss->BStimer = 0;
    }

    work->status.hook_gauge = boss_task->BShooked_swing;
    boss3d_util_is_off_screen(model, &screen_x, &screen_y);

    if (screen_x <= 40.0f) {
        boss_task->BShooked_dir = 1.0f;
    }
    if (screen_x >= 280.0f) {
        boss_task->BShooked_dir = -1.0f;
    }
    if (model->tx <= -450.0f) {
        boss_task->BShooked_dir = 1.0f;
    }
    if (model->tx >= 450.0f) {
        boss_task->BShooked_dir = -1.0f;
    }

    boss3d_util_shake_value(&turn, 2.0f);
    boss_task->BShooked_angle += boss_task->BShooked_dir;
    boss_task->BShooked_angle += turn;

    if (--boss->BStimer2 <= 0) {
        vpak_set_duration(0, 10);
        vpak_action(0, VPAK_START, 0x22222222);
        boss->BStimer2 = 20;
    }

    okutani_polar_to_xy(boss_task->BShooked_radius, boss_task->BShooked_angle, &model->tx,
                        &model->tz);
    model->ry = okutani_solid_yaw_to(0.0f, 0.0f, model);
    boss3d_util_fall(boss, -0.3f);
    boss3d_util_clamp_abs(&boss->BSvy, 8.0f);
    kashiwagi_keep_up(header);

    if (--boss->BStimer <= 0) {
        if (boss_task->BShooked_swing >= 100.0f) {
            boss3d_util_seg_anim_show(model, g_boss3d_imgs_face, 0, 1);
            boss3d_util_anim_set(model, &g_kashiwagi_anim_hurt);
            tsk_chg(kashiwagi_hooked_throw);
            return;
        }

        state->hooked = NULL;
        work->status.hook_gauge = 0;
        boss3d_util_seg_anim_show(model, g_boss3d_imgs_face, 0, 0);
        boss_task->BShooked_radius = model->ry;
        model->ry += 0x20;
        tsk_chg(kashiwagi_hooked_free);
    }
}

void kashiwagi_hooked_throw(Task *task, ObjSolid *obj)
{
    Boss3dControls *state = &boss3D_all_work->controls;

    task->BShooked_radius -= 10.0f;
    okutani_polar_to_xy(task->BShooked_radius, task->BShooked_angle, &obj->tx, &obj->tz);
    kashiwagi_fall(task);
    obj->ry = okutani_solid_yaw_to(0.0f, 0.0f, obj);
    obj->time += obj->Oseg_frames / 60.0f;

    if (obj->time >= 13.0f) {
        obj->time = 13.0f;
    }

    if (state->hooked == NULL) {
        boss3d_util_seg_anim_show(obj, g_boss3d_imgs_face, 0, 0);
        kashiwagi_set_guard_normal();
        tsk_chg(kashiwagi_hooked_land);
    }
}

void kashiwagi_hooked_land(Task *task, ObjSolid *obj)
{
    Boss3d *work = boss3D_all_work;

    if (task->BShooked_radius >= 200.0f) {
        task->BShooked_radius -= 6.0f;
    }

    okutani_polar_to_xy(task->BShooked_radius, task->BShooked_angle, &obj->tx, &obj->tz);
    kashiwagi_fall(task);
    obj->ry = okutani_solid_yaw_to(0.0f, 0.0f, obj);

    if (boss3d_util_anim_play(obj, 140.0f) == 0.0f) {
        boss3d_util_anim_set(obj, &g_kashiwagi_anim_stand);
        work->status.hook_gauge = 0;
        tsk_chg(kashiwagi_main);
    }
}

void kashiwagi_hooked_free(Task *task, ObjSolid *obj)
{
    if (task->BShooked_radius != obj->ry) {
        obj->ry += 0x20;
    }

    if (boss3d_util_anim_play(obj, 60.0f) == 0.0f) {
        task->BSvx = 0.0f;
        task->BSvz = 0.0f;
        boss3d_util_anim_set(obj, &g_kashiwagi_anim_stand);
        tsk_chg(kashiwagi_main);
    }
}

void kashiwagi_held_start(Task *task, ObjSolid *obj)
{
    task->BSkashiwagi_hover = 0;
    boss3d_util_seg_anim_show(obj, g_boss3d_imgs_face, 0, 1);
    boss3d_util_anim_set(obj, &g_kashiwagi_anim_tossed);
    tsk_chg(kashiwagi_held);
}

void kashiwagi_held(Task *task, ObjSolid *obj)
{
    Task *held;
    ObjSolid *held_model;
    Boss3dControls *state;
    int side;
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;

    obj->time += 0.4;

    if (obj->time >= 5.0) {
        obj->time = 5.0f;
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
        kashiwagi_keep_in();
        task->BSvx = 0.0f;
        task->BSvz = 0.0f;
        task->BSvy = 10.0f;
        SdSet2(0x34E);
        tsk_chg(kashiwagi_toss_fly);
    }
}

void kashiwagi_unhook(void)
{
    Boss3dControls *state = &boss3D_all_work->controls;

    state->hooked = NULL;
}

void kashiwagi_keep_in(void)
{
    Task *boss = boss3D_all_work->BOSS_MAIN;
    ObjSolid *model = (ObjSolid *)boss->obj_head;

    if (model->tx <= -450.0f || 450.0f <= model->tx || model->tz <= -2200.0f
        || -110.0f <= model->tz) {
        boss->BSvz = boss->BSvx = 0.0f;
    }

    if (model->tx <= -450.0f) {
        model->tx = -450.0f;
    }
    if (450.0f <= model->tx) {
        model->tx = 450.0f;
    }
    if (model->tz <= -2000.0f) {
        model->tz = -2000.0f;
    }
    if (-110.0f <= model->tz) {
        model->tz = -110.0f;
    }
}

int kashiwagi_umbrella_create(unsigned char index)
{
    Task *umbrella;
    Task *boss = boss3D_all_work->BOSS_MAIN;
    ObjSolid *boss_model = (ObjSolid *)boss->obj_head;
    ObjSolid *model;
    float x;
    float y;
    float z;

    x = g_kashiwagi_umbrella_offsets[index].x * boss_model->sx;
    y = g_kashiwagi_umbrella_offsets[index].y * boss_model->sx;
    z = g_kashiwagi_umbrella_offsets[index].z * boss_model->sx;
    okutani_rotate_xyz(boss_model->rx, boss_model->ry, boss_model->rz, &x, &y, &z);
    x = boss_model->tx + x;
    y = boss_model->ty + y;

    z = boss_model->tz + z;
    umbrella = tsk_create_model_last(kashiwagi_umbrella_rise, ANIME_MODEL(g_kashiwagi_dl_F7C0),
                                     g_impact_atk_decal_dl, x, y, z, boss_model->rx, boss_model->ry,
                                     boss_model->rz, boss_model->sx, boss_model->sy, boss_model->sz,
                                     WAVE_KASHIWAGI, 0);
    if (umbrella != NULL) {
        impact_atk_effect_fly_create(umbrella, 0.0f, 0, IMPACT_ATK_FLY_SMOKE_DARK,
                                     boss_model->sx * 3.0f, x, y, z);
        model = (ObjSolid *)umbrella->obj_head;
        model->header.pri = 5;
        okutani_set_vel_to(4.0f, 0.0f, 0.0f, -10.0f, umbrella);
        okutani_align_solid(model, umbrella->BSvx, umbrella->BSvy, umbrella->BSvz, 0);

        umbrella->BSumbrella_roll = 0;
        umbrella->BSumbrella_idx = index;
        umbrella->BSvx = g_kashiwagi_umbrella_specs[index].velocity.x;
        umbrella->BSvy = g_kashiwagi_umbrella_specs[index].velocity.y;
        umbrella->BSvz = g_kashiwagi_umbrella_specs[index].velocity.z;
        umbrella->BStimer = g_kashiwagi_umbrella_specs[index].timer;
        umbrella->hit_flags = HIT_FLAG_HITTABLE | HIT_FLAG_ATK;
        umbrella->hit_ref = -1;
        umbrella->hit_kind = HIT_KIND_IMPACT_KOBAN;
        umbrella->atk_radius = 40;
        umbrella->atk_offset_y = 60;
        umbrella->atk_offset_z = 0;
        umbrella->width = 40;
        umbrella->height = 80;
        umbrella->offset_y = -40;
        sd_location_play_solid_range(0x22E, &boss3D_all_work->view, model, 1500.0f);
    }
}

void kashiwagi_umbrella_rise(Task *task, ObjSolid *obj)
{
    boss3d_util_move(task);

    if (task->BStimer-- < 0) {
        if (okutani_task_dist(boss3D_all_work->impact_task, task) >= 600.0f) {
            okutani_set_vel_to(8.0f, 0.0f, 0.0f, -10.0f, task);
        } else {
            okutani_set_vel_to(4.0f, 0.0f, 0.0f, -10.0f, task);
        }

        okutani_align_solid(obj, task->BSvx, task->BSvy, task->BSvz, 0);
        task->BStimer = 200;
        impact_atk_effect_fly_create(task, 0.0f, 0, IMPACT_ATK_FLY_SMOKE_GRAY, obj->sx * 2, obj->tx,
                                     obj->ty, obj->tz);
        tsk_chg(kashiwagi_umbrella_fly);

        return;
    }

    if (boss3d_util_get_hit_2(task) != NULL || boss3d_util_get_boss_dmg(task) != 0) {
        kashiwagi_shot_hit(task);
    }
}

void kashiwagi_umbrella_fly(Task *task, ObjSolid *obj)
{
    boss3d_util_move(task);
    task->BSumbrella_roll += 10;
    okutani_align_solid(obj, task->BSvx, task->BSvy, task->BSvz, task->BSumbrella_roll);

    if (task->BSvz < 0.0f && --task->BStimer < 0) {
        tsk_kill_self();
        return;
    }

    if (obj->tz > 0.0f) {
        tsk_kill_self();
        return;
    }

    if (boss3d_util_get_hit_2(task) != NULL || boss3d_util_get_boss_dmg(task) != 0) {
        kashiwagi_shot_hit(task);
    }

    boss3d_util_clear_hit_by(task);
}

void kashiwagi_shot_hit(Task *task)
{
    ObjSolid *model;
    Boss3dControls *state = &boss3D_all_work->controls;

    if (task != NULL && (model = (ObjSolid *)task->obj_head) != NULL) {
        if (boss3d_util_get_hit_kind(task) >= HIT_KIND_IMPACT_PUNCH) {
            boss3d_util_add_money(5);
            boss3d_util_ryo_create(5, model->tx, model->ty, model->tz);
        }

        if (boss3d_util_get_hit_2(task) == boss3D_all_work->impact_task) {
            if (state->busy[IMPACT_BUSY_NGA_HOU] == 0 && boss3D_all_work->no_damage == 0) {
                sd_location_play_solid_range(0x106, &boss3D_all_work->view, model, 1500.0f);
            }
        } else {
            sd_location_play_solid_range(0x106, &boss3D_all_work->view, model, 1500.0f);
        }

        boss3d_battle_add_gauge(4);
        impact_atk_explosion_set(task, model->sx * 3.0f, model->tx, model->ty, model->tz, 0.0f,
                                 0.0f, 0.0f);
    }
}

int kashiwagi_open_umbrella_create(Task *task)
{
    Task *umbrella;
    Task *boss = task;
    ObjSolid *model = (ObjSolid *)boss->obj_head;
    float x;
    float y;
    float z;

    x = 0.0f;
    y = model->sy * 300.0;
    z = 0.0f;
    okutani_rotate_xyz(model->rx, model->ry, model->rz, &x, &y, &z);
    x = model->tx + x;
    y = model->ty + y;

    z = model->tz + z;
    umbrella = tsk_create_model_last(kashiwagi_open_umbrella_main, ANIME_MODEL(g_kashiwagi_dl_FE80),
                                     g_impact_atk_decal_dl, x, y, z, 0, 0, 0, model->sx, model->sy,
                                     model->sz, WAVE_KASHIWAGI, 0);
    if (umbrella != NULL) {
        impact_atk_effect_fly_create(umbrella, 0.0f, 0, IMPACT_ATK_FLY_SMOKE_DARK, model->sx * 3.0f,
                                     x, y, z);
        okutani_set_vel_to(3.0f, 0.0f, 0.0f, -20.0f, umbrella);
        umbrella->hit_flags = HIT_FLAG_HITTABLE | HIT_FLAG_ATK;
        umbrella->hit_ref = -1;
        umbrella->hit_kind = HIT_KIND_IMPACT_KOBAN;
        umbrella->atk_radius = 50;
        umbrella->atk_offset_y = -10;
        umbrella->atk_offset_z = 0;
        umbrella->width = 150;
        umbrella->height = 170;
        umbrella->offset_y = -120;
        sd_location_play_solid_range(0x22E, &boss3D_all_work->view, model, 1500.0f);
    }
}

void kashiwagi_open_umbrella_main(Task *task, ObjSolid *obj)
{
    ObjSolid *model = obj;
    Boss3dControls *state = &boss3D_all_work->controls;

    model->ry += 3;
    boss3d_util_move(task);

    if (model->tz > 0.0f) {
        tsk_kill_self_and_children();
        return;
    }

    if (boss3d_util_get_hit_2(task) != NULL || boss3d_util_get_boss_dmg(task) != 0) {
        if (boss3d_util_get_hit_kind(task) >= HIT_KIND_IMPACT_PUNCH) {
            boss3d_util_add_money(5);
            boss3d_util_ryo_create(5, model->tx, model->ty, model->tz);
        }

        if (boss3d_util_get_hit_2(task) == boss3D_all_work->impact_task) {
            if (state->busy[IMPACT_BUSY_NGA_HOU] == 0 && boss3D_all_work->no_damage == 0) {
                sd_location_play_solid_range(0x106, &boss3D_all_work->view, model, 1500.0f);
            }
        } else {
            sd_location_play_solid_range(0x106, &boss3D_all_work->view, model, 1500.0f);
        }

        boss3d_battle_add_gauge(4);
        impact_atk_explosion_set(task, model->sx * 3.0f, model->tx, model->ty, model->tz, 0.0f,
                                 0.0f, 0.0f);
    }

    boss3d_util_clear_hit_by(task);
}

Task *kashiwagi_palm_create(Task *task)
{
    float x;
    float y;
    float z;
    Task *hand;
    Gfx *list;
    ObjSolid *model;
    ObjSolid *head;

    head = (ObjSolid *)task->obj_head;
    x = head->sx * -147.327;
    y = head->sy * 246.373;
    z = head->sz * 440.0;
    okutani_rotate_xyz(head->rx, head->ry, head->rz, &x, &y, &z);

    hand =
        tsk_create_model_last(kashiwagi_palm_main, ANIME_MODEL(g_kashiwagi_dl_F3B0),
                              g_impact_atk_glow_dl, head->tx, head->ty, head->tz, head->rx,
                              head->ry, head->rz, head->sx, head->sy, head->sz, WAVE_KASHIWAGI, 0);
    if (hand != NULL) {
        model = (ObjSolid *)hand->obj_head;
        hand->hit_flags = HIT_FLAG_ATK;
        hand->hit_ref = -1;
        hand->hit_kind = HIT_KIND_IMPACT_PIPE_SWING;
        hand->atk_radius = 100;
        hand->atk_offset_y = 0;
        hand->atk_offset_z = 0;
        hand->BSpalm_source = head;
        hand->BSpalm_alpha = 0;
        hand->BSpalm_glow = 0;
        hand->BStimer = 15;

        model->header.pri = 6;
        list = okutani_set_env_color(hand, g_impact_atk_xlu_dl, 0, 0, 0, 0);
        model->init_glist = (Gfx *)((unsigned int)list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
        model->tx = head->tx + x;
        model->ty = head->ty + y;
        model->tz = head->tz + z;
    }

    return hand;
}

void kashiwagi_palm_main(Task *task, ObjSolid *obj)
{
    float x;
    float y;
    float z;
    Task *boss_task;
    ObjSolid *source;
    Gfx *list;
    Boss3dControls *state = &boss3D_all_work->controls;

    boss_task = boss3D_all_work->BOSS_MAIN;
    if (boss_task->AT_KIND != KASHIWAGI_ATK_PALM) {
        tsk_kill_self_and_children();
        return;
    }

    source = task->BSpalm_source;
    x = source->sx * -147.327;
    y = source->sy * 246.373;
    z = source->sz * 440.0;
    okutani_rotate_xyz(source->rx, source->ry, source->rz, &x, &y, &z);

    obj->tx = source->tx + x;
    obj->ty = source->ty + y;
    obj->tz = source->tz + z;
    obj->rx = source->rx;
    obj->ry = source->ry;
    obj->rz = source->rz;
    task->BSpalm_alpha += 5;

    if (task->BSpalm_alpha >= 180) {
        task->BSpalm_alpha = 180;
    }

    task->BSpalm_glow += 6;

    if (task->BSpalm_glow >= 255) {
        task->BSpalm_glow = 255;
    }

    list = okutani_set_env_color(task, g_impact_atk_xlu_dl, task->BSpalm_glow, 0, 0,
                                 task->BSpalm_alpha);
    obj->init_glist = (Gfx *)((unsigned int)list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);

    if (task->BSpalm_glow == 255 && task->hit_flags != 0) {
        if (--task->BStimer == 0) {
            task->BStimer = 16;
            kashiwagi_palm_glow_create(task);
        }
    }

    if (task->hit != NULL) {
        if (task->hit == boss3D_all_work->impact_task && state->busy[IMPACT_BUSY_NGA_HOU] == 0
            && boss3D_all_work->no_damage == 0) {
            task->hit_flags = 0;
            obj->hidden = 1;
            SdSet2(0x123);
            kashiwagi_palm_print_create(task);
        }

        boss3d_util_clear_hit_2(task);
    }
}

Task *kashiwagi_palm_glow_create(Task *task)
{
    Task *glow;
    ObjSolid *head = (ObjSolid *)task->obj_head;
    ObjSolid *model;
    Gfx *list;

    glow =
        tsk_create_model_last(kashiwagi_palm_glow_main, ANIME_MODEL(g_kashiwagi_dl_F3B0),
                              g_impact_atk_glow_dl, head->tx, head->ty, head->tz, head->rx,
                              head->ry, head->rz, head->sx, head->sy, head->sz, WAVE_KASHIWAGI, 0);
    if (glow != NULL) {
        model = (ObjSolid *)glow->obj_head;
        glow->BSpalm_source = head;
        glow->BSpalm_alpha = 180;
        model->header.pri = 6;
        list = okutani_set_env_color(glow, g_impact_atk_xlu_dl, 0xFF, 0, 0, glow->BSpalm_alpha);
        model->init_glist = (Gfx *)((unsigned int)list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
    }

    return glow;
}

void kashiwagi_palm_glow_main(Task *task, ObjSolid *obj)
{
    Gfx *list;

    obj->sx += 0.03;
    obj->sy += 0.03;
    obj->sz += 0.03;
    task->BSpalm_alpha -= 15;

    if (task->BSpalm_alpha <= 0) {
        task->BSpalm_alpha = 0;
        tsk_kill_self_and_children();
        return;
    }

    list = okutani_set_env_color(task, g_impact_atk_xlu_dl, 0xFF, 0, 0, task->BSpalm_alpha);
    obj->init_glist = (Gfx *)((unsigned int)list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
}

int kashiwagi_palm_print_create(Task *task)
{
    Task *flash;
    ObjSolid *head;
    ObjSolid *model;
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
    Gfx *list;

    head = (ObjSolid *)task->obj_head;
    okutani_calc_vel_to(70.0f, head->tx, head->ty, head->tz, &x, &y, &z);

    flash = tsk_create_model_last_from(boss3D_all_work->BOSS_MAIN, kashiwagi_palm_print_main,
                                       ANIME_MODEL(g_kashiwagi_dl_F3B0), g_impact_atk_glow_dl, x, y,
                                       z, 0x8000, 0x8000, 0x8000, head->sx, head->sy, head->sz,
                                       WAVE_KASHIWAGI, 0);
    if (flash != NULL) {
        model = (ObjSolid *)flash->obj_head;
        flash->BSpalm_print_alpha = 230;
        flash->BSpalm_alpha = 0;
        model->header.pri = 9;
        list = okutani_set_env_color(flash, g_impact_atk_palm_print_dl, 0xFF, 0, 0,
                                     flash->BSpalm_print_alpha);
        model->init_glist = (Gfx *)((unsigned int)list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
    }
}

void kashiwagi_palm_print_main(Task *task, ObjSolid *obj)
{
    Gfx *list;

    if (task->BSpalm_alpha == 255) {
        task->BSpalm_print_alpha -= 5;

        if (task->BSpalm_print_alpha <= 0) {
            task->BSpalm_print_alpha = 0;
            tsk_kill_self_and_children();
        }
    } else {
        task->BSpalm_alpha += 10;

        if (task->BSpalm_alpha >= 255) {
            task->BSpalm_alpha = 255;
        }
    }

    list = okutani_set_env_color(task, g_impact_atk_palm_print_dl, 0xFF, task->BSpalm_alpha,
                                 task->BSpalm_alpha, task->BSpalm_print_alpha);
    obj->init_glist = (Gfx *)((unsigned int)list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
}

Task *kashiwagi_geta_create(Task *task, unsigned char variant)
{
    float x;
    float y;
    float z;
    unsigned char hit_kind;
    Task *geta;
    ObjSolid *head = (ObjSolid *)task->obj_head;
    unsigned int kind = variant;

    if (kind == 1) {
        x = head->sx * -166.0f;
        y = head->sy * 350.0f;
        z = head->sz * 480.0f;
        hit_kind = HIT_KIND_IMPACT_PUNCH;
    } else {
        x = head->sx * 70.0f;
        y = head->sy * 370.0f;
        z = head->sz * 480.0f;
        hit_kind = HIT_KIND_IMPACT_KICK;
    }

    okutani_rotate_xyz(head->rx, head->ry, head->rz, &x, &y, &z);
    geta = tsk_create_model_last(kashiwagi_geta_main, 0, NULL, head->tx + x, head->ty + y,
                                 head->tz + z, 0x8000, 0x8000, 0x8000, 1.0f, 1.0f, 1.0f, 0, 0);
    if (geta != NULL) {
        geta->BSgeta_kind = kind;
        geta->hit_flags = HIT_FLAG_ATK;
        geta->hit_ref = -1;
        geta->hit_kind = hit_kind;
        geta->atk_radius = 70;
        geta->atk_offset_y = 0;
        geta->atk_offset_z = 0;
        geta->BStimer = 2;
    }

    return geta;
}

void kashiwagi_geta_main(Task *task, ObjSolid *obj)
{
    Boss3dControls *state = &boss3D_all_work->controls;

    if (task->hit != NULL) {
        if (task->hit == boss3D_all_work->impact_task && state->busy[IMPACT_BUSY_NGA_HOU] == 0
            && boss3D_all_work->no_damage == 0) {
            task->hit_flags = 0;
            SdSet2(0x24A);
            kashiwagi_geta_print_create(task, task->BSgeta_base_rx);
        }

        boss3d_util_clear_hit_2(task);
    }

    if (--task->BStimer <= 0) {
        tsk_kill_self();
    }
}

int kashiwagi_geta_print_create(Task *task, unsigned char variant)
{
    ObjSolid *head;
    ObjSolid *boss_head;
    Task *print;
    ObjSolid *model;
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
    unsigned int id;
    Gfx *list;
    float vel_x;
    float vel_y;

    head = (ObjSolid *)task->obj_head;
    boss_head = (ObjSolid *)boss3D_all_work->BOSS_MAIN->obj_head;
    okutani_calc_vel_to(70.0f, head->tx, head->ty, head->tz, &x, &y, &z);

    if (variant == 1) {
        id = ANIME_MODEL(g_kashiwagi_dl_10B70);
        vel_x = 0.5f;
        vel_y = 0.15f;
    } else {
        id = ANIME_MODEL(g_kashiwagi_dl_10AB0);
        vel_x = -0.5f;
        vel_y = -0.08f;
    }

    print = tsk_create_model_last(kashiwagi_geta_print_main, id, NULL, x, y, z, 0x8000, 0x8000,
                                  0x8000, boss_head->sx * 0.7, boss_head->sy * 0.7,
                                  boss_head->sz * 0.7, WAVE_KASHIWAGI, 0);
    if (print != NULL) {
        model = (ObjSolid *)print->obj_head;
        print->BSgeta_print_alpha = 255;
        print->BSvx = vel_x;
        print->BSvy = vel_y;
        print->BStimer2 = 30;
        print->BStimer = 1;

        model->header.pri = 9;
        list = okutani_set_prim_color(print, g_impact_atk_geta_print_dl, 0xFF, 0, 0,
                                      print->BSgeta_print_alpha);
        model->init_glist = (Gfx *)((unsigned int)list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
    }
}

void kashiwagi_geta_print_main(Task *task, ObjSolid *obj)
{
    Task *copy;
    ObjSolid *copy_model;
    Gfx *list;

    boss3d_util_move_head_x(task);
    boss3d_util_move_head_y(task);
    task->BSgeta_print_alpha -= 6;
    list = okutani_set_prim_color(task, g_impact_atk_geta_print_dl, 0xFF, 0, 0,
                                  task->BSgeta_print_alpha);
    obj->init_glist = (Gfx *)((unsigned int)list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);

    if (--task->BStimer2 == 0) {
        tsk_kill_self();
        return;
    }

    if (--task->BStimer <= 0) {
        task->BStimer = 8;
        copy = tsk_create_model_last(kashiwagi_geta_print_fade, obj->AModel, NULL, obj->tx, obj->ty,
                                     obj->tz, 0x8000, 0x8000, 0x8000, obj->sx, obj->sy, obj->sz,
                                     WAVE_KASHIWAGI, 0);
        if (copy != NULL) {
            copy_model = (ObjSolid *)copy->obj_head;
            copy->BSgeta_print_alpha = 180;
            copy_model->header.pri = 9;
            list = okutani_set_prim_color(copy, g_impact_atk_geta_print_dl, 0xFF, 0, 0,
                                          copy->BSgeta_print_alpha);
            copy_model->init_glist =
                (Gfx *)((unsigned int)list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
        }
    }
}

void kashiwagi_geta_print_fade(Task *task, ObjSolid *obj)
{
    Gfx *list;

    task->BSgeta_print_alpha -= 5;

    if (task->BSgeta_print_alpha <= 0) {
        tsk_kill_self_and_children();
        return;
    }

    list = okutani_set_prim_color(task, g_impact_atk_geta_print_dl, 0xFF, 0, 0,
                                  task->BSgeta_print_alpha);
    obj->init_glist = (Gfx *)((unsigned int)list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
}

Task *kashiwagi_petals_create(Task *task, float size, unsigned char kind)
{
    float x;
    float y;
    float z;
    Gfx *list;
    ObjSolid *model = (ObjSolid *)task->obj_head;
    Task *piece;
    ObjSolid *piece_model;
    unsigned int type = kind;

    piece = tsk_create_model_last(kashiwagi_petals_grow,
                                  (unsigned int)g_kashiwagi_anim_BEC + ANIME_KIND_ANIME, NULL, 0, 0,
                                  0, model->rx, model->ry, model->rz, 0, 0, 0, WAVE_KASHIWAGI, 0);
    if (piece == NULL) {
        return NULL;
    }

    piece->BSpetals_size = size;
    piece->BSpetals_type = type;
    piece->BSpetals_alpha = 0;

    piece_model = (ObjSolid *)piece->obj_head;
    x = model->sx * 0;
    y = model->sy * 200.0f;
    z = model->sz * 120.0f;
    okutani_rotate_xyz(model->rx, model->ry, model->rz, &x, &y, &z);
    x += model->tx;
    y += model->ty;
    z += model->tz;

    piece_model->tx = 0;
    piece_model->ty = 0;
    piece_model->tz = -10.0f;

    switch (type) {
        case 0:
        default:
            piece->BStimer = 300;
            piece->BSpetals_alpha = 128.0f;
            piece_model->tx = x;
            piece_model->ty = y;
            piece_model->tz = z;

            okutani_set_vel_to(5.0f, 0, 0, -20.0f, piece);
            PRINTF(("sld->tx = %f, sld->ty = %f, sld->tz = %f, sld->ry = %08x\n", piece_model->tx,
                    piece_model->ty, piece_model->tz, piece_model->ry));
            break;

        case 1:
            piece->BStimer = 200;
            okutani_calc_vel_to(150.0f * size, x, y, z, &piece_model->tx, &piece_model->ty,
                                &piece_model->tz);
            tsk_chg_for(piece, kashiwagi_petals_orbit);
            PRINTF(("MISS0 sld->tx = %f, sld->ty = %f, sld->tz = %f, sld->ry = %08x\n",
                    piece_model->tx, piece_model->ty, piece_model->tz, piece_model->ry));
            break;

        case 2:
            piece->BStimer = 150;
            okutani_calc_vel_to(150.0f * size + 5.0f, x, y, z, &piece_model->tx, &piece_model->ty,
                                &piece_model->tz);
            tsk_chg_for(piece, kashiwagi_petals_orbit);
            PRINTF(("MISS1 sld->tx = %f, sld->ty = %f, sld->tz = %f, sld->ry = %08x\n",
                    piece_model->tx, piece_model->ty, piece_model->tz, piece_model->ry));
            break;

        case 3:
            piece->BStimer = 250;
            okutani_calc_vel_to(150.0f * size + 10.0f, x, y, z, &piece_model->tx, &piece_model->ty,
                                &piece_model->tz);
            tsk_chg_for(piece, kashiwagi_petals_orbit);
            PRINTF(("MISS2 sld->tx = %f, sld->ty = %f, sld->tz = %f, sld->ry = %08x\n",
                    piece_model->tx, piece_model->ty, piece_model->tz, piece_model->ry));
            break;

        case 4:
            piece->BStimer = 280;
            okutani_calc_vel_to(150.0f * size + 20.0f, x, y, z, &piece_model->tx, &piece_model->ty,
                                &piece_model->tz);
            tsk_chg_for(piece, kashiwagi_petals_orbit);
            PRINTF(("MISS3 sld->tx = %f, sld->ty = %f, sld->tz = %f, sld->ry = %08x\n",
                    piece_model->tx, piece_model->ty, piece_model->tz, piece_model->ry));
            break;
    }

    list = okutani_set_env_color(piece, g_impact_atk_glow_dl, 0, 0, 0, piece->BSpetals_alpha);
    piece_model->init_glist = (Gfx *)((unsigned int)list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
    piece_model->header.pri = 6;
    boss3d_util_anim_set(piece_model, &g_kashiwagi_petals_anim);

    return piece;
}

void kashiwagi_petals_grow(Task *task, ObjSolid *obj)
{
    Task *boss = boss3D_all_work->BOSS_MAIN;

    if (boss->AT_KIND != KASHIWAGI_ATK_SAKURA) {
        SdSet2(0x122 | SD_SE_FADE_OUT);
        tsk_kill_self_and_children();
        return;
    }

    if (obj->sx <= task->BSpetals_size) {
        obj->sx += task->BSpetals_size / 3.0f;
        obj->sy += task->BSpetals_size / 3.0f;
        obj->sz += task->BSpetals_size / 3.0f;
    } else {
        boss3d_util_move(task);
    }

    boss3d_util_anim_loop(obj, task->BStimer);

    if (obj->tz >= 0.0f) {
        tsk_kill_self_and_children();
    }
}

void kashiwagi_petals_orbit(Task *task, ObjSolid *obj)
{
    Task *boss = boss3D_all_work->BOSS_MAIN;
    Gfx *list;

    if (boss->AT_KIND != KASHIWAGI_ATK_SAKURA) {
        SdSet2(0x122 | SD_SE_FADE_OUT);
        tsk_kill_self_and_children();
        return;
    }

    obj->sx = task->BSpetals_size;
    obj->sy = task->BSpetals_size;
    obj->sz = task->BSpetals_size;
    boss3d_util_anim_loop(obj, task->BStimer);

    if (task->BSpetals_alpha < 128.0f) {
        task->BSpetals_alpha += 0.5;
    }

    list = okutani_set_env_color(task, g_impact_atk_glow_dl, 0, 0, 0, task->BSpetals_alpha);
    obj->init_glist = (Gfx *)((unsigned int)list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
}

Task *kashiwagi_sakura_ring_create(Task *task, float size)
{
    float x;
    float y;
    float z;
    Task *ring;
    ObjSolid *model;
    ObjSolid *ring_model;
    Gfx *list;

    model = (ObjSolid *)task->obj_head;
    x = model->sx * 0;
    y = model->sy * 200.0f;
    z = model->sz * 120.0f;
    okutani_rotate_xyz(model->rx, model->ry, model->rz, &x, &y, &z);

    ring = tsk_create_model_last(kashiwagi_sakura_ring_main, ANIME_MODEL(g_boss3d_uni_dl_BAB0),
                                 NULL, model->tx + x, model->ty + y, model->tz + z, model->sx,
                                 model->sy, model->sz, 0, 0, 0, WAVE_BOSS3D_UNI, 0);
    if (ring != NULL) {
        ring->BSbuf00_fl = size;
        okutani_set_vel_to(4.0f, 0, 0, -20.0f, ring);
        ring_model = (ObjSolid *)ring->obj_head;
        list = okutani_set_env_color(ring, g_impact_atk_glow_dl, 0xFF, 0x44, 0xDE, 0x80);
        ring_model->init_glist =
            (Gfx *)((unsigned int)list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
        ring_model->header.pri = 6;
    }

    return ring;
}

void kashiwagi_sakura_ring_main(Task *task, ObjSolid *obj)
{
    Task *boss = boss3D_all_work->BOSS_MAIN;

    if (boss->AT_KIND != KASHIWAGI_ATK_SAKURA) {
        tsk_kill_self_and_children();
        return;
    }

    if (obj->sx <= task->BSbuf00_fl) {
        obj->sx += task->BSbuf00_fl / 10.0f;
        obj->sy += task->BSbuf00_fl / 10.0f;
        obj->sz += task->BSbuf00_fl / 10.0f;
    } else {
        boss3d_util_move(task);
    }

    task->BSbuf00U = (task->BSbuf00U + 4) & 0x3FF;
    okutani_align_solid(obj, task->BSvx, task->BSvy, task->BSvz, task->BSbuf00U);

    if (obj->tz >= 0.0f) {
        tsk_kill_self_and_children();
    }
}

void kashiwagi_nop_3(void) {}

void kashiwagi_spin_shot_main(Task *task, ObjSolid *obj)
{
    boss3d_util_move(task);
    task->BSumbrella_roll += 4;
    okutani_align_solid(obj, task->BSvx, task->BSvy, task->BSvz, task->BSumbrella_roll);

    if (task->BSvz < 0.0f && --task->BStimer < 0) {
        tsk_kill_self();
        return;
    }

    if (obj->tz >= 0.0f) {
        tsk_kill_self_and_children();
        return;
    }

    if (boss3d_util_get_hit_2(task) || boss3d_util_get_boss_dmg(task)) {
        impact_atk_explosion_set(task, obj->sx * 3.0f, obj->tx, obj->ty, obj->tz, 0.0f, 0.0f, 0.0f);
    }
}

Task *kashiwagi_double_create(Task *task)
{
    ObjSolid *boss_model = (ObjSolid *)boss3D_all_work->BOSS_MAIN->obj_head;
    Task *copy = (Task *)tsk_create_model_last(kashiwagi_double_appear, 0, NULL, 0.0f, -100.0f,
                                               -300.0f, 0, 0, 0, boss_model->sx, boss_model->sy,
                                               boss_model->sz, WAVE_KASHIWAGI, 0);
    ObjSolid *model;
    Gfx *list;

    if (copy != NULL) {
        model = (ObjSolid *)copy->obj_head;
        copy->BSpart_id = 0x51;
        copy->hit_flags = HIT_FLAG_HITTABLE;
        copy->hit_ref = (unsigned int)&g_kashiwagi_hit_6590;
        copy->hit_kind = HIT_KIND_IMPACT_PUNCH;
        copy->width = 200;
        copy->height = 500;
        copy->offset_y = 0;
        copy->BSguard_flags = BOSS3D_GUARD_PUNCH_THROUGH | BOSS3D_GUARD_HIT_SE;
        copy->BSdouble_angle = 0x300;
        copy->BSdouble_hurt_time = 0;
        copy->BSdouble_hurt_count = 0;
        copy->BSbuf08I = 0;
        copy->BSdouble_slaps = 0;
        copy->BStimer = 80;
        copy->BStimer2 = 40;
        copy->BSdouble_radius = 300.0f;
        copy->BSdouble_alpha = 0.0f;
        copy->BSdouble_fade_speed = 4.0f;

        okutani_polar_to_xy(300.0f, 0x300, &model->tx, &model->tz);
        boss3d_util_anim_set(model, &g_kashiwagi_anim_swing);
        list = okutani_set_env_color(copy, g_impact_atk_double_dl, 0, 0, 0, copy->BSdouble_alpha);
        model->init_glist = (Gfx *)((unsigned int)list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
        model->header.pri = 6;
    }

    return copy;
}

void kashiwagi_double_appear(Task *task, ObjSolid *obj)
{
    Gfx *list;

    if (kashiwagi_double_check_end(task)) {
        return;
    }

    if (task->BSdouble_radius > 300.0f) {
        task->BSdouble_radius -= 4.0f;

        if (task->BSdouble_radius <= 300.0f) {
            task->BSdouble_radius = 300.0f;
        }
    }

    if (task->BSdouble_radius < 300.0f) {
        task->BSdouble_radius += 4.0f;

        if (task->BSdouble_radius >= 300.0f) {
            task->BSdouble_radius = 300.0f;
        }
    }

    task->BSdouble_alpha += task->BSdouble_fade_speed;

    if (task->BSdouble_alpha >= 176.0f) {
        task->BSdouble_alpha = 176.0f;
        task->BSdouble_fade_speed = 4.0f;

        if (task->BSdouble_radius == 300.0f) {
            if (okutani_rand(100) >= 50) {
                task->BSvx = -10.0f;
            } else {
                task->BSvx = 10.0f;
            }

            tsk_chg(kashiwagi_double_sway);
        }
    }

    okutani_polar_to_xy(task->BSdouble_radius, task->BSdouble_angle, &obj->tx, &obj->tz);
    list =
        okutani_set_env_color(task, g_impact_atk_double_dl, 0x80, 0x19, 0xA1, task->BSdouble_alpha);
    obj->init_glist = (Gfx *)((unsigned int)list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
}

void kashiwagi_double_sway(Task *task, ObjSolid *obj)
{
    if (kashiwagi_double_check_end(task)) {
        return;
    }
    if (kashiwagi_double_hit(task)) {
        return;
    }

    boss3d_util_turn_to_center(task, 100.0f, 20);
    task->BSdouble_angle += task->BSvx;

    if (task->BSdouble_angle >= 0x3A0) {
        task->BSdouble_angle = 0x3A0;
        task->BSvx = -5.0f;
    }

    if (task->BSdouble_angle <= 0x260) {
        task->BSdouble_angle = 0x260;
        task->BSvx = 5.0f;
    }

    if (--task->BStimer == 0) {
        task->BStimer = 50;
        task->BSvz = 8.0f;
        sd_location_play_solid(0x236, &boss3D_all_work->view, obj);
        tsk_chg(kashiwagi_double_close);
    }

    okutani_polar_to_xy(task->BSdouble_radius, task->BSdouble_angle, &obj->tx, &obj->tz);
}

void kashiwagi_double_close(Task *task, ObjSolid *obj)
{
    if (kashiwagi_double_check_end(task)) {
        return;
    }
    if (kashiwagi_double_hit(task)) {
        return;
    }

    boss3d_util_turn_to_center(task, 100.0f, 10);
    task->BSdouble_radius -= task->BSvz;

    if (task->BSdouble_radius <= 180.0f) {
        task->BSdouble_radius = 180.0f;
        tsk_chg(kashiwagi_double_windup);
    }

    okutani_polar_to_xy(task->BSdouble_radius, task->BSdouble_angle, &obj->tx, &obj->tz);
}

void kashiwagi_double_windup(Task *task, ObjSolid *obj)
{
    if (kashiwagi_double_check_end(task)) {
        return;
    }
    if (kashiwagi_double_hit(task)) {
        return;
    }

    boss3d_util_anim_play(obj, 60.0f);

    if (obj->time >= 22.0) {
        obj->time = 22.0f;
        task->hit_flags |= HIT_FLAG_ATK;
        boss3d_util_clear_hit_2(task);
        task->BStimer2 = 10;
        task->BSdouble_slaps = 0;
        tsk_chg(kashiwagi_double_slap_1);
    }
}

void kashiwagi_double_slap_1(Task *task, ObjSolid *obj)
{
    Boss3dControls *state = &boss3D_all_work->controls;

    if (kashiwagi_double_check_end(task)) {
        return;
    }
    if (kashiwagi_double_hit(task)) {
        return;
    }

    if (task->hit == boss3D_all_work->impact_task && state->busy[IMPACT_BUSY_NGA_HOU] == 0
        && boss3D_all_work->no_damage == 0) {
        task->hit_flags &= ~HIT_FLAG_ATK;

        if (task->BSdouble_slaps == 0) {
            task->BSdouble_slaps = 1;
            SdSet2(0x24A);
        }
    }

    if (--task->BStimer2 < 0) {
        task->hit_flags &= ~HIT_FLAG_ATK;
        task->hit_kind = HIT_KIND_IMPACT_PUNCH;
        boss3d_util_anim_play(obj, 60.0f);

        if (obj->time >= 29.0) {
            task->hit_flags |= HIT_FLAG_ATK;
            boss3d_util_clear_hit_2(task);
            obj->time = 29.0f;
            task->BStimer2 = 10;
            task->BSdouble_slaps = 0;
            tsk_chg(kashiwagi_double_slap_2);
        }
    }

    if (obj->time >= 22.0) {
        task->hit_kind = HIT_KIND_IMPACT_PUNCH;
    }
}

void kashiwagi_double_slap_2(Task *task, ObjSolid *obj)
{
    Boss3dControls *state = &boss3D_all_work->controls;

    if (kashiwagi_double_check_end(task)) {
        return;
    }
    if (kashiwagi_double_hit(task)) {
        return;
    }

    if (task->hit == boss3D_all_work->impact_task && state->busy[IMPACT_BUSY_NGA_HOU] == 0
        && boss3D_all_work->no_damage == 0) {
        task->hit_flags &= ~HIT_FLAG_ATK;

        if (task->BSdouble_slaps == 0) {
            task->BSdouble_slaps = 1;
            SdSet2(0x24A);
        }
    }

    if (--task->BStimer2 < 0) {
        task->hit_flags &= ~HIT_FLAG_ATK;

        if (boss3d_util_anim_play(obj, 60.0f) == 0.0f) {
            task->BSdouble_radius += task->BSvz;

            if (task->BSdouble_radius >= 300.0f) {
                task->BSdouble_radius = 300.0f;
                boss3d_util_anim_set(obj, &g_kashiwagi_anim_swing);
                tsk_chg(kashiwagi_double_sway);
            }
        }
    }

    okutani_polar_to_xy(task->BSdouble_radius, task->BSdouble_angle, &obj->tx, &obj->tz);
}

void kashiwagi_double_hurt_start(Task *task, ObjSolid *obj)
{
    if (kashiwagi_double_check_end(task) == 0) {
        task->BSdouble_hurt_time = 15;
        boss3d_util_anim_set(obj, &g_kashiwagi_anim_hurt);
        tsk_chg(kashiwagi_double_hurt);
    }
}

void kashiwagi_double_hurt(Task *task, ObjSolid *obj)
{
    Gfx *list;

    if (kashiwagi_double_check_end(task)) {
        return;
    }

    if (task->BSdouble_hurt_time != 0) {
        task->BSdouble_alpha -= 8.0f;
        task->BSdouble_hurt_time--;
        task->BSdouble_radius += 7.0f;
    }

    okutani_polar_to_xy(task->BSdouble_radius, task->BSdouble_angle, &obj->tx, &obj->tz);
    list =
        okutani_set_env_color(task, g_impact_atk_double_dl, 0x80, 0x19, 0xA1, task->BSdouble_alpha);
    obj->init_glist = (Gfx *)((unsigned int)list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);

    if (boss3d_util_anim_play(obj, 40.0f) == 0.0f) {
        if (task->BSdouble_hurt_count++ < 2) {
            boss3d_util_clear_hit_by(task);
            boss3d_util_anim_set(obj, &g_kashiwagi_anim_swing);
            tsk_chg(kashiwagi_double_appear);
        } else {
            task->BSdouble_fade_speed = 1.0f;
            tsk_chg(kashiwagi_double_fade);
        }
    }
}

void kashiwagi_double_fade(Task *task, ObjSolid *obj)
{
    Gfx *list;

    if (boss3D_all_work->BOSS_MAIN->AT_KIND != KASHIWAGI_ATK_SAKURA) {
        task->BSdouble_fade_speed = 8.0f;
    }

    task->BSdouble_alpha -= task->BSdouble_fade_speed;

    if (task->BSdouble_alpha <= 0.0f) {
        task->BSdouble_alpha = 0.0f;
        tsk_kill_self_and_children();

        switch (boss3D_all_work->BOSS_MAIN->AT_KIND) {
            case KASHIWAGI_ATK_SAKURA:
                kashiwagi_double_create(boss3D_all_work->BOSS_MAIN);
                break;
            default:
                break;
        }
    }

    list =
        okutani_set_env_color(task, g_impact_atk_double_dl, 0x80, 0x19, 0xA1, task->BSdouble_alpha);
    obj->init_glist = (Gfx *)((unsigned int)list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
}

int kashiwagi_double_hit(Task *task)
{
    Task *hitter = task->hit_by;

    if (hitter != NULL) {
        switch (hitter->hit_kind) {
            case HIT_KIND_IMPACT_PUNCH:
            case HIT_KIND_IMPACT_HARD_PUNCH:
            case HIT_KIND_IMPACT_RUSH:
            case HIT_KIND_IMPACT_KICK:
            case HIT_KIND_IMPACT_PIPE_SWING:
            case HIT_KIND_IMPACT_NGA_HOU:
            case HIT_KIND_IMPACT_NGA_HOU_BURST:
                PRINTF(("HAND BOMBER HIT!!!!!!! sld = %08x, IMPACT_DAMAGE = %08x\n", task,
                        hitter->hit_kind));
                boss3d_battle_add_gauge(30);
                boss3d_util_clear_hit_by(task);
                tsk_chg_for(task, kashiwagi_double_hurt_start);
                return 1;

            default:
                PRINTF(("HAND HAND HAND HITQQQQQQQQQQQQQQQ \n"));
                boss3d_util_clear_hit_by(task);
                return 0;
        }
    }

    boss3d_util_clear_hit_by(task);
}

int kashiwagi_double_check_end(Task *task)
{
    if (boss3D_all_work->BOSS_MAIN->AT_KIND != KASHIWAGI_ATK_SAKURA) {
        task->BSdouble_fade_speed = 8.0f;
        tsk_chg_for(task, kashiwagi_double_fade);
        return 1;
    }

    return 0;
}

void kashiwagi_hover_main(Task *task, ObjSolid *obj)
{
    Task *boss = boss3D_all_work->BOSS_MAIN;
    ObjSolid *model = (ObjSolid *)boss->obj_head;
    unsigned int id;
    float x;
    float z;
    float offset_x;
    float offset_y;
    float offset_z;
    float vel_x;
    float vel_y;
    float vel_z;

    if (boss->BSkashiwagi_hover & 1) {
        if (++task->BStimer >= 10) {
            task->BStimer = 0;
            okutani_polar_to_xy(30.0f, 0x400 - model->ry, &x, &z);
            id = ANIME_MODEL(g_boss3d_uni_dl_BAB0);
            tsk_create_model_last(kashiwagi_hover_init, id, g_impact_atk_decal_dl, model->tx + x,
                                  model->ty - 100.0f, model->tz + z, model->rx, model->ry,
                                  model->rz, 0.0f, model->sy, 0.0f, WAVE_BOSS3D_UNI, 0);
        } else if (task->BStimer == 1) {
            okutani_polar_to_xy(-30.0f, 0x400 - model->ry, &x, &z);
            id = ANIME_MODEL(g_boss3d_uni_dl_BAB0);
            tsk_create_model_last(kashiwagi_hover_init, id, g_impact_atk_decal_dl, model->tx + x,
                                  model->ty - 100.0f, model->tz + z, model->rx, model->ry,
                                  model->rz, 0.0f, model->sy, 0.0f, WAVE_BOSS3D_UNI, 0);
        }
    }

    if (boss->BSkashiwagi_hover & 2) {
        if (++task->BStimer2 >= 5) {
            task->BStimer2 = 0;
            offset_x = 30.0f;
            offset_y = -10.0f;
            offset_z = -20.0f;
            okutani_rotate_xyz(model->rx, model->ry, model->rz, &offset_x, &offset_y, &offset_z);
            vel_x = boss->BSvx;
            vel_y = boss->BSvy;
            vel_z = boss->BSvz;
            okutani_calc_vel_to(4.0f, 0.0f, 0.0f, 0.0f, &vel_x, &vel_y, &vel_z);
            impact_atk_smoke_create(task, model->sx * 3.0f, model->tx + offset_x,
                                    model->ty + offset_y, model->tz + offset_z, vel_x, vel_y, vel_z,
                                    0xFF, 0xFF, 0xFF);
        } else if (task->BStimer2 == 2) {
            offset_x = -30.0f;
            offset_y = -10.0f;
            offset_z = -20.0f;
            okutani_rotate_xyz(model->rx, model->ry, model->rz, &offset_x, &offset_y, &offset_z);
            vel_x = boss->BSvx;
            vel_y = boss->BSvy;
            vel_z = boss->BSvz;
            okutani_calc_vel_to(4.0f, 0.0f, 0.0f, 0.0f, &vel_x, &vel_y, &vel_z);
            impact_atk_smoke_create(task, model->sx * 3.0f, model->tx + offset_x,
                                    model->ty + offset_y, model->tz + offset_z, vel_x, vel_y, vel_z,
                                    0xFF, 0xFF, 0xFF);
        }
    }
}

void kashiwagi_hover_init(Task *task, ObjSolid *obj)
{
    Task *boss = boss3D_all_work->BOSS_MAIN;
    ObjSolid *boss_model = (ObjSolid *)boss->obj_head;
    ColHit ray;
    float scale;
    Gfx *list;

    obj->header.pri = 6;

    if (boss3d_util_put_on_floors_ray(&ray, task, 0.0f)) {
        task->BShover_normal_x = ray.normal.x;
        task->BShover_normal_y = ray.normal.y;
        task->BShover_normal_z = ray.normal.z;

        scale = (100.0f - (boss_model->ty - obj->ty)) * 2;
        if (scale <= 0.0f) {
            scale = 0.0f;
        } else if (scale >= 100.0f) {
            scale = 100.0f;
        }

        scale /= 100.0f;
        task->BShover_size = obj->sy * scale;
        task->BShover_spread = 0.0f;
        task->BShover_alpha = 255;
        task->BShover_growth = task->BShover_size / 20.0f;

        list = okutani_set_env_color(task, g_impact_atk_xlu_dl, 0xFF, 0xFF, 0xFF, 0xFF);
        obj->init_glist = (Gfx *)((unsigned int)list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
        tsk_chg(kashiwagi_hover_spread);
    } else {
        tsk_kill_self_and_children();
    }
}

void kashiwagi_hover_spread(Task *task, ObjSolid *obj)
{
    Boss3dStage *stage = &boss3D_all_work->stage;
    Gfx *list;

    obj->tz += stage->vel.z;
    task->BStimer += 0x20;
    okutani_align_solid(obj, task->BShover_normal_x, task->BShover_normal_y, task->BShover_normal_z,
                        task->BStimer);
    task->BShover_spread += task->BShover_growth;

    if (task->BShover_size < task->BShover_spread) {
        tsk_kill_self_and_children();
        return;
    }

    obj->sx = task->BShover_spread;
    obj->sz = task->BShover_spread;

    if ((task->BShover_alpha -= 12) == 0) {
        task->BShover_alpha = 0;
    }

    list = okutani_set_env_color(task, g_impact_atk_xlu_dl, 0xFF, 0xFF, 0xFF, task->BShover_alpha);
    obj->init_glist = (Gfx *)((unsigned int)list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
}

void kashiwagi_intro_main(Task *task, ObjSolid *obj)
{
    if (warp_is_same_stage() && g_sys->stage_group == STAGE_GROUP_BOSS3D) {
        SdSet2(0x28);
        tsk_chg(kashiwagi_intro_skip);
    } else if (boss3d_util_letterbox_to(1.0f, 54, 184)) {
        if (--task->BStimer == 0) {
            tsk_chg_for(boss3D_all_work->BOSS_MAIN, kashiwagi_intro_rise);
            boss3D_all_work->demo_phase = 1;
            task->BStimer = 100;
            tsk_chg(kashiwagi_intro_wait);
        }
    } else {
        task->BStimer = 40;
    }
}

void kashiwagi_intro_wait(Task *task, ObjSolid *obj)
{
    if (boss3D_all_work->demo_phase == 0) {
        if (task->BStimer-- <= 0) {
            task->BSintro_eye_step = 90.0f / 180;
            task->BSintro_at_step = 120.0f / 180;
            task->BStimer = 180;
            task->BStimer2 = 100;
            tsk_chg(kashiwagi_intro_pan);
        }
    }
}

void kashiwagi_intro_pan(Task *task, ObjSolid *obj)
{
    AnimeCamera *camera = &boss3D_all_work->view;

    if (task->BStimer != 0) {
        task->BStimer--;
        camera->eye.y += task->BSintro_eye_step;
        camera->at.y += task->BSintro_at_step;

        if (task->BStimer == 40) {
            scTalkStart(SC_BOSSNAME_665);
        }
    } else if (task->BStimer2-- <= 0) {
        task->BSintro_eye_step = 150.0f / 140;
        task->BSintro_at_step = -60.0f / 140;
        task->BStimer = 140;
        task->BStimer2 = 50;
        tsk_chg(kashiwagi_intro_dolly);
    }
}

void kashiwagi_intro_dolly(Task *task, ObjSolid *obj)
{
    AnimeCamera *camera = &boss3D_all_work->view;

    if (task->BStimer != 0) {
        task->BStimer--;
        camera->eye.z += task->BSintro_eye_step;
        camera->eye.x += task->BSintro_at_step;
    } else {
        if (task->BStimer2 == 30) {
            SdSet2(0x12E);
        }

        if (task->BStimer2-- <= 0) {
            tsk_chg_for(boss3D_all_work->BOSS_MAIN, kashiwagi_intro_pose);
            boss3D_all_work->demo_phase = 2;
            PRINTF(("DEMO_STAP 22222222222222222222222222 SET\n"));
            task->BStimer = 50;
            tsk_chg(kashiwagi_intro_end);
        }
    }
}

void kashiwagi_intro_end(Task *task, ObjSolid *obj)
{
    AnimeCamera *camera = &boss3D_all_work->view;

    if (boss3D_all_work->demo_phase == 0) {
        if (task->BStimer > 0) {
            boss3d_battle_fill_set(0xFF, 0xFF, 0xFF, task->BStimer * 5, 6);
        }

        if (task->BStimer-- <= 0) {
            boss3d_util_cam_at_to(0.5f, 0.0f, 0.0f, camera->at.z);

            if (boss3d_util_cam_eye_to(5.0f, 0.0f, 0.0f, 0.0f)
                && boss3d_util_letterbox_to(2.0f, 14, 224)) {
                boss3D_all_work->demo_phase = 0;
                boss3D_all_work->in_demo = 0;
                boss3D_all_work->lights_set = 0;
                tsk_chg_for(boss3D_all_work->BOSS_MAIN, kashiwagi_fight_start);
                tsk_kill_self_and_children();
            }
        }
    }
}

void kashiwagi_intro_skip(Task *task, ObjSolid *obj)
{
    AnimeCamera *camera = &boss3D_all_work->view;
    ObjSolid *boss_model;

    camera->eye.z = 0.0f;
    camera->eye.y = 0.0f;
    camera->eye.x = 0.0f;
    camera->at.x = 0.0f;
    camera->at.y = 0.0f;
    camera->at.z = -100.0f;

    boss3D_all_work->letterbox_x0 = 10;
    boss3D_all_work->letterbox_x1 = 310;
    boss3D_all_work->letterbox_y0 = 14;
    boss3D_all_work->letterbox_y1 = 224;

    scenario_stop();
    window_clear_all();
    boss3D_all_work->demo_phase = 0;
    boss3D_all_work->in_demo = 0;
    boss3D_all_work->lights_set = 0;

    boss_model = (ObjSolid *)boss3D_all_work->BOSS_MAIN->obj_head;
    tsk_chg_for(boss3D_all_work->BOSS_MAIN, kashiwagi_fight_ready);
    boss3d_util_task_anim_set(boss3D_all_work->BOSS_MAIN, &g_kashiwagi_anim_stand);
    boss_model->ty = -106.0f;
    tsk_kill_self_and_children();
}

void kashiwagi_defeat_cam_init(Task *task, ObjSolid *obj)
{
    AnimeCamera *camera = &boss3D_all_work->view;
    Task *boss = boss3D_all_work->BOSS_MAIN;
    ObjSolid *boss_model = (ObjSolid *)boss->obj_head;

    camera->at.x = boss_model->tx;
    camera->at.y = boss_model->ty + 70.0f;
    camera->at.z = boss_model->tz;

    if (boss3D_all_work->demo_phase != 0) {
        camera->at.x = 0.0f;
        camera->at.y = -42.0f;
        camera->at.z = -500.0f;
        camera->eye.x = 75.0f;
        camera->eye.y = -70.0f;
        camera->eye.z = -370.0f;

        SdSet2(0x4B);
        tsk_chg(kashiwagi_defeat_cam_start);
    }
}

void kashiwagi_defeat_cam_start(Task *task, ObjSolid *obj)
{
    int angle = 0xAB;
    AnimeCamera *camera = &boss3D_all_work->view;
    float x;
    float z;

    task->BSdefeat_cam_angle = angle;
    task->BSdefeat_smoke_frame = 0;
    task->BSdefeat_cam_radius = 150.0f;

    okutani_polar_to_xy(150.0f, angle, &x, &z);
    camera->eye.x = x;
    camera->eye.z = -500.0f + z;

#ifdef EUROPE
    task->BStimer = 50;
#else
    task->BStimer = 100;
#endif
    task->BSboss_toss_count = 0;
    task->BSboss_dodge_count = 0;
    tsk_chg(kashiwagi_defeat_cam_turn);
}

void kashiwagi_defeat_cam_turn(Task *header, ObjSolid *nodes)
{
    Task *task = header;
    AnimeCamera *camera = &boss3D_all_work->view;
    float x;
    float z;

    if (--task->BStimer <= 0) {
        if (++task->BSdefeat_cam_angle < 0x156) {
            task->BSdefeat_cam_tilt_step += 0.0f;
        }

        okutani_polar_to_xy(task->BSdefeat_cam_radius, task->BSdefeat_cam_angle, &x, &z);
        camera->eye.x = x;
        camera->eye.z = -500.0f + z;

        if (task->BSdefeat_cam_angle == 0x155) {
#ifdef EUROPE
            task->BStimer = 40;
#else
            task->BStimer = 80;
#endif
            task->BSdefeat_cam_tilt = 0.0f;
            task->BSdefeat_cam_tilt_step = 0.0f;
            tsk_chg(kashiwagi_defeat_cam_fall);
        }
    }

    kashiwagi_defeat_smoke(task);
}

void kashiwagi_defeat_cam_fall(Task *task, ObjSolid *obj)
{
    ObjSolid *boss_model = (ObjSolid *)boss3D_all_work->BOSS_MAIN->obj_head;

    if (--task->BStimer <= 0) {
        task->BSdefeat_cam_tilt += task->BSdefeat_cam_tilt_step;
        task->BSdefeat_cam_tilt_step += 0.0005;

        if (task->BSdefeat_cam_tilt > 2.0) {
            task->BSdefeat_cam_tilt = 2.0f;
        }

        boss_model->rx += task->BSdefeat_cam_tilt;

        if (boss_model->rx >= 0x100) {
            boss_model->rx = 0x100;
            task->BStimer = 15;
            tsk_chg(kashiwagi_defeat_cam_crash);
        }
    }

    kashiwagi_defeat_smoke(task);
}

void kashiwagi_defeat_cam_crash(Task *task, ObjSolid *obj)
{
    ObjSolid *boss_model = (ObjSolid *)boss3D_all_work->BOSS_MAIN->obj_head;

    if (--task->BStimer < -100) {
        task->BStimer = -100;
    }

    if (task->BStimer == 5) {
        vpak_set_duration(0, 40);
        vpak_action(0, VPAK_START, 0x33333333);
    }

    if (task->BStimer == 10) {
        impact_atk_effect_fly_create(task, 2.3f, 0x17, IMPACT_ATK_FLY_DUST, 0.8f,
                                     boss_model->tx - 30.0f, -70.0f, boss_model->tz);
    }

    if (task->BStimer == 9) {
        impact_atk_effect_fly_create(task, 2.1f, 0x17, IMPACT_ATK_FLY_DUST, 0.7f,
                                     boss_model->tx - 30.0f, -70.0f, boss_model->tz + 37.5);
    }

    if (task->BStimer == 8) {
        impact_atk_effect_fly_create(task, 1.5f, 0x17, IMPACT_ATK_FLY_DUST, 0.8f,
                                     boss_model->tx - 30.0f, -70.0f, boss_model->tz + 75.0);
    }

    if (task->BStimer == 7) {
        impact_atk_effect_fly_create(task, 1.8f, 0x17, IMPACT_ATK_FLY_DUST, 0.8f,
                                     boss_model->tx - 30.0f, -70.0f, boss_model->tz - 75.0);
    }

    if (task->BStimer == 6) {
        impact_atk_effect_fly_create(task, 2.0f, 0x17, IMPACT_ATK_FLY_DUST, 0.6f,
                                     boss_model->tx - 30.0f, -70.0f, boss_model->tz - 37.5);
    }

    if (task->BStimer == 5) {
        impact_atk_effect_fly_create(task, 2.0f, 0x17, IMPACT_ATK_FLY_DUST, 0.8f, boss_model->tx,
                                     -70.0f, boss_model->tz);
    }

    if (task->BStimer == 4) {
        impact_atk_effect_fly_create(task, 1.6f, 0x17, IMPACT_ATK_FLY_DUST, 0.8f, boss_model->tx,
                                     -70.0f, boss_model->tz + 37.5);
    }

    if (task->BStimer == 3) {
        impact_atk_effect_fly_create(task, 1.5f, 0x17, IMPACT_ATK_FLY_DUST, 0.7f, boss_model->tx,
                                     -70.0f, boss_model->tz + 75.0);
    }

    if (task->BStimer == 2) {
        impact_atk_effect_fly_create(task, 1.9f, 0x17, IMPACT_ATK_FLY_DUST, 0.8f, boss_model->tx,
                                     -70.0f, boss_model->tz - 75.0);
    }

    if (task->BStimer == 1) {
        impact_atk_effect_fly_create(task, 1.8f, 0x17, IMPACT_ATK_FLY_DUST, 0.6f, boss_model->tx,
                                     -70.0f, boss_model->tz - 37.5);
    }

    if (task->BStimer == -30) {
        SdSet2(0x10A);
        vpak_set_duration(0, 1000);
        vpak_action(0, VPAK_START, -1);
        task->BSdefeat_cam_effect =
            impact_atk_swell_create(0, boss_model->tx, -90.0f, boss_model->tz + 75.0f)->obj_head;
        task->BSdefeat_cam_white = 0.0f;
        tsk_chg(kashiwagi_defeat_cam_flash);
    }
}

void kashiwagi_defeat_cam_flash(Task *task, ObjSolid *obj)
{
    ObjSolid *effect = (ObjSolid *)task->BSdefeat_cam_effect;

    task->BSdefeat_cam_white += 4.0f;
    boss3d_battle_fill_set(0xFF, 0xFF, 0xFF,
                           task->BSdefeat_cam_white >= 255.0f ? 255.0f : task->BSdefeat_cam_white,
                           10);

    if (task->BSdefeat_cam_white == 240.0f) {
        SdSet2(0x181);
    }
    if (effect->sx >= 0.579999999) {
        tsk_chg(kashiwagi_defeat_cam_white);
    }
}

void kashiwagi_defeat_cam_white(Task *task, ObjSolid *obj)
{
    task->BSdefeat_cam_white += 4.0f;
    boss3d_battle_fill_set(0xFF, 0xFF, 0xFF,
                           task->BSdefeat_cam_white >= 255.0f ? 255.0f : task->BSdefeat_cam_white,
                           10);

    if (task->BSdefeat_cam_white == 240.0f) {
        SdSet2(0x181);
    }
    if (task->BSdefeat_cam_white > 550.0f) {
        tsk_chg(kashiwagi_defeat_cam_end);
    }
}

void kashiwagi_defeat_cam_end(Task *task, ObjSolid *obj)
{
    boss3d_battle_fill_set(0, 0, 0, 0, 10);
    SdSet2(0x4C);
    boss3d_battle_win_demo_start();
    tsk_kill_self_and_children();
}

void kashiwagi_defeat_smoke(Task *task)
{
    ObjSolid *boss_model;
    float y;
    float z;
    float height;

    if ((++task->BSdefeat_smoke_frame & 3) == 0) {
        boss_model = (ObjSolid *)boss3D_all_work->BOSS_MAIN->obj_head;
        height = boss_model->ty + 42.0f;
        okutani_polar_to_xy(height < 0.0f ? -height : height, boss_model->rx, &y, &z);
        impact_atk_effect_scatter_create(task, IMPACT_ATK_SCATTER_EXPLOSION, 1.0f, 1.0f, 0.0f,
                                         boss_model->ty + y, boss_model->tz + z, 100.0f, 80.0f,
                                         80.0f);
    }
}

void kashiwagi_victory_cam_main(Task *task, ObjSolid *obj)
{
    AnimeCamera *camera = &boss3D_all_work->view;

    camera->eye.x = 0.0f;
    camera->eye.y = 0.0f;
    camera->eye.z = 0.0f;

    if (camera->at.x < 0.0f) {
        camera->at.x += 1.0f;

        if (camera->at.x >= 0.0f) {
            camera->at.x = 0.0f;
        }
    }

    if (camera->at.x > 0.0f) {
        camera->at.x -= 1.0f;

        if (camera->at.x <= 0.0f) {
            camera->at.x = 0.0f;
        }
    }

    if (camera->at.y < 0.0f) {
        camera->at.y += 1.0f;

        if (camera->at.y >= 0.0f) {
            camera->at.y = 0.0f;
        }
    }

    if (camera->at.y > 0.0f) {
        camera->at.y -= 1.0f;

        if (camera->at.y <= 0.0f) {
            camera->at.y = 0.0f;
        }
    }

    if (camera->fovy < 0x1380) {
        camera->fovy += 10;

        if (camera->fovy >= 0x1380) {
            camera->fovy = 0x1380;
        }
    }

    if (camera->fovy > 0x1380) {
        camera->fovy -= 10;

        if (camera->fovy <= 0x1380) {
            camera->fovy = 0x1380;
        }
    }

    if (camera->at.y == 0.0f && camera->at.x == 0.0f && camera->fovy == 0x1380) {
        boss3D_all_work->demo_phase = 1;
        task->BStimer = 300;
        task->BSvictory_cam_alpha = 0.0f;
        tsk_chg(kashiwagi_victory_cam_wait);
    }
}

void kashiwagi_victory_cam_wait(Task *task, ObjSolid *obj)
{
    if (task->BStimer == 0) {
        SdSet2(0x108);
        SdSet2(SD_FADE_OUT_FAST);
        boss3D_all_work->demo_phase = 2;
    }

    if (--task->BStimer < 0) {
        task->BSvictory_cam_alpha += 2.0f;
        boss3d_battle_fill_set(
            0xFF, 0xFF, 0xFF,
            (task->BSvictory_cam_alpha >= 255.0f) ? 255.0f : task->BSvictory_cam_alpha, 11);

        if (task->BSvictory_cam_alpha > 350.0f) {
            tsk_chg(kashiwagi_victory_cam_end);
        }
    }
}

void kashiwagi_victory_cam_end(Task *task, ObjSolid *obj)
{
    boss3d_battle_fill_set(0xFF, 0xFF, 0xFF, 0xFF, 11);

    if (boss3d_util_letterbox_to(2.0f, 0x8B, 0x63)) {
        vpak_set_duration(0, 1);
        vpak_action(0, VPAK_STOP, 0);
        SdSet2(SD_ALL_OFF);

        if (g_sys->stage_group == STAGE_GROUP_BOSS3D) {
            boss3d_util_add_bonus();
            warp_retry_or_game_over();
        } else {
            warp_to_options();
        }

        tsk_chg(kashiwagi_nop_4);
    }
}

void kashiwagi_nop_4(Task *task, ObjSolid *obj) {}

Task *kashiwagi_create(void)
{
    unsigned char *buffer;
    Boss3d *work = boss3D_all_work;

    g_kashiwagi_buf = NULL;
    buffer = amem_alloc(g_sys->memory_blocks, 4);
    if (buffer == NULL) {
        PRINTF(("BOOOOOOOOOOOOOO malloc faild\n"));
        return NULL;
    }

    g_kashiwagi_buf = buffer;
    boss3D_all_work->hit_task =
        tsk_create_last_from(boss3D_all_work->stage_task, kashiwagi_hit_main, 0);
    boss3D_all_work->BOSS_MAIN =
        tsk_create_last_from(boss3D_all_work->stage_task, kashiwagi_init, 0);
    boss3D_all_work->demo_task =
        tsk_create_last_from(boss3D_all_work->system_task, boss3d_battle_nop, 0);

    work->status.boss_hp = 2000;
    return boss3D_all_work->BOSS_MAIN;
}

void kashiwagi_intro_start(void)
{
    Boss3d *work = boss3D_all_work;
    AnimeCamera *camera = &boss3D_all_work->view;

    work->demo_lock = 1;
    work->demo_phase = 0;
    work->in_demo = 1;
    work->lights_set = 0;
    work->letterbox_x0 = 10;
    work->letterbox_y0 = 119;
    work->letterbox_x1 = 310;
    work->letterbox_y1 = 119;

    camera->at.x = 0.0f;
    camera->at.y = -140.0f;
    camera->at.z = -500.0f;
    camera->eye.x = 60.0f;
    camera->eye.y = -130.0f;
    camera->eye.z = -420.0f;

    SdSet2(0x11B);
    tsk_create_last(kashiwagi_intro_main, 0);
}

void kashiwagi_defeat_demo_start(void)
{
    Boss3d *work = boss3D_all_work;
    AnimeCamera *camera = &boss3D_all_work->view;
    Task *boss = work->BOSS_MAIN;
    ObjSolid *model = (ObjSolid *)boss->obj_head;

    work->demo_lock = 1;
    work->demo_phase = 0;
    work->in_demo = 1;
    work->lights_set = 0;
    work->letterbox_x0 = 10;
    work->letterbox_y0 = 54;
    work->letterbox_x1 = 310;
    work->letterbox_y1 = 184;

    camera->at.x = model->tx;
    camera->at.y = model->ty + 70.0f;
    camera->at.z = model->tz;
    camera->fovy = 0x1380;
    camera->eye.x = 0.0f;
    camera->eye.y = 0.0f;
    camera->eye.z = 0.0f;

    tsk_kill_with_children(boss3D_all_work->demo_task);
    tsk_create_last(kashiwagi_defeat_cam_init, 0);
    boss3D_all_work->demo_task = NULL;
    tsk_chg_for(work->BOSS_MAIN, kashiwagi_defeat_start);
    SdSet2(SD_FADE_OUT);
}

void kashiwagi_victory_demo_start(void)
{
    Boss3d *work = boss3D_all_work;

    boss3D_all_work->demo_lock = 1;
    work->demo_phase = 0;
    work->in_demo = 0;
    work->lights_set = 0;
    work->letterbox_x0 = 10;
    work->letterbox_y0 = 14;
    work->letterbox_x1 = 310;
    work->letterbox_y1 = 224;

    SdSet2(0x113);
    tsk_kill_with_children(boss3D_all_work->demo_task);
    tsk_create_last(kashiwagi_victory_cam_main, 0);
    boss3D_all_work->demo_task = NULL;
    tsk_chg_for(work->BOSS_MAIN, kashiwagi_victory_start);
}

void kashiwagi_float(Task *task)
{
    if (boss3d_util_check_floors(task, -55.0f)) {
        boss3d_util_fall(task, 0.2f);
    } else {
        boss3d_util_fall(task, -0.2f);
    }
}

void kashiwagi_keep_up(Task *task)
{
    boss3d_util_put_on_floors(task, -45.0f);
}

int kashiwagi_fall(Task *task)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    boss3d_util_fall(task, -0.3f);
    boss3d_util_clamp_abs(&task->BSvy, 8.0f);

    if (boss3d_util_put_on_floors(task, -55.0f)) {
        return 1;
    }
    if (model->ty < -120.0f) {
        return 1;
    }

    return 0;
}

void kashiwagi_hit_main(Task *task, ObjSolid *obj)
{
    int at_kind;
    Task *hit;
    Task *boss_task;
    Boss3dControls *state = &boss3D_all_work->controls;
    TaskFunc func;

    Task *other;

    boss_task = boss3D_all_work->BOSS_MAIN;
    if (boss_task == NULL) {
        return;
    }

    other = (Task *)boss_task->obj_head;
    if (other == NULL) {
        return;
    }

    other = boss_task->hit_by;
    hit = other;

    at_kind = boss_task->BSguard_flags;
    if (at_kind & BOSS3D_GUARD_ALL) {
        hit = NULL;
    }

    if (hit != NULL) {
        boss_task->BSboss_holder = other;

        switch (hit->hit_kind) {
            default:
                if (!(at_kind & BOSS3D_GUARD_OTHERS)) {
                    boss3d_util_knock_back(boss_task);
                    kashiwagi_set_guard_hurt();
                    boss_task->BSboss_reaction = BOSS_REACTION_FLINCH;
                    tsk_chg_for(boss_task, kashiwagi_flinch_start);
                    boss3d_battle_add_gauge(5);
                } else {
                    boss3d_util_clear_hit_by(boss_task);
                    return;
                }
                break;

            case HIT_KIND_IMPACT_KOBAN:
                if (!(at_kind & (BOSS3D_GUARD_KOBAN_BOUNCE | BOSS3D_GUARD_KOBAN))) {
                    boss_task->DMG_count++;
                    boss3d_util_knock_back(boss_task);
                    kashiwagi_set_guard_hurt();
                    boss_task->BSboss_reaction = BOSS_REACTION_FLINCH;
                    tsk_chg_for(boss_task, kashiwagi_flinch_start);
                    boss3d_battle_add_gauge(3);
                } else {
                    boss3d_util_clear_hit_by(boss_task);
                    return;
                }
                break;

            case HIT_KIND_IMPACT_PIPE_HEAD:
                if (!(at_kind & (BOSS3D_GUARD_PIPE_HOOK | BOSS3D_GUARD_PIPE_HEAD))) {
                    boss_task->DMG_count++;
                    boss3d_util_knock_back(boss_task);
                    kashiwagi_set_guard_hurt();
                    boss_task->BSboss_reaction = BOSS_REACTION_FLINCH;
                    tsk_chg_for(boss_task, kashiwagi_flinch_start);
                    boss3d_battle_add_gauge(3);
                } else {
                    boss3d_util_clear_hit_by(boss_task);
                    return;
                }
                break;

            case HIT_KIND_IMPACT_HARD_PUNCH:
                boss3d_battle_add_gauge(10);

            case HIT_KIND_IMPACT_NGA_HOU_BURST:
                kashiwagi_set_guard_hurt();
                boss_task->BSboss_reaction = BOSS_REACTION_TOSSED;
                boss3d_util_knock_back(boss_task);
                tsk_chg_for(boss_task, kashiwagi_toss_start);
                break;

            case HIT_KIND_IMPACT_KICK:
                boss3d_battle_add_gauge(6);
                kashiwagi_set_guard_hurt();
                boss_task->BSboss_reaction = BOSS_REACTION_TOSSED;
                boss3d_util_knock_back(boss_task);
                tsk_chg_for(boss_task, kashiwagi_toss_high_start);
                break;

            case HIT_KIND_IMPACT_RUSH:
                if (boss_task->BSboss_reaction != BOSS_REACTION_RUSHED) {
                    boss3d_battle_add_gauge(8);
                    kashiwagi_set_guard_hurt();
                    boss_task->BSboss_reaction = BOSS_REACTION_RUSHED;
                    boss3d_util_knock_back(boss_task);
                    tsk_chg_for(boss_task, kashiwagi_rushed_start);
                }
                break;

            case HIT_KIND_IMPACT_NGA_HOU:
                if (boss_task->BSboss_reaction != BOSS_REACTION_HELD) {
                    kashiwagi_set_guard_demo();
                    boss_task->BSboss_reaction = BOSS_REACTION_HELD;
                    boss3d_util_knock_back(boss_task);
                    tsk_chg_for(boss_task, kashiwagi_held_start);
                }
                break;
        }

        if (boss3d_util_sub_boss_hp(boss3d_util_get_boss_dmg(boss_task)) == 0) {
            switch (hit->hit_kind) {
                case HIT_KIND_IMPACT_KOBAN:
                case HIT_KIND_IMPACT_MISSILE:
                case HIT_KIND_IMPACT_PUNCH:
                case HIT_KIND_IMPACT_PIPE_SWING:
                case HIT_KIND_IMPACT_PIPE_HEAD:
                    func = kashiwagi_toss_start;
                    boss3d_util_knock_back(boss_task);
                    state->hooked = NULL;
                    tsk_chg_for(boss_task, func);

                default:
                    kashiwagi_set_guard_demo();
                    break;
            }
        }

        boss_task->AT_KIND = KASHIWAGI_ATK_NONE;
    }

    boss3d_util_clear_hit_by(boss_task);
}

void kashiwagi_set_guard_normal(void)
{
    boss3D_all_work->BOSS_MAIN->BSguard_flags = BOSS3D_GUARD_KOBAN_BURST;
}

void kashiwagi_set_guard_demo(void)
{
    boss3D_all_work->BOSS_MAIN->BSguard_flags =
        BOSS3D_GUARD_PIPE_HOOK | BOSS3D_GUARD_KOBAN_BURST | BOSS3D_GUARD_ALL;
}

void kashiwagi_set_guard_fly(void)
{
    boss3D_all_work->BOSS_MAIN->BSguard_flags =
        BOSS3D_GUARD_KOBAN_BOUNCE | BOSS3D_GUARD_KOBAN | BOSS3D_GUARD_KOBAN_BURST;
}

void kashiwagi_set_guard_atk(void)
{
    boss3D_all_work->BOSS_MAIN->BSguard_flags = BOSS3D_GUARD_KOBAN_BOUNCE | BOSS3D_GUARD_PIPE_HOOK
                                              | BOSS3D_GUARD_KOBAN | BOSS3D_GUARD_PIPE_HEAD
                                              | BOSS3D_GUARD_KOBAN_BURST;
}

void kashiwagi_set_guard_hurt(void)
{
    boss3D_all_work->BOSS_MAIN->BSguard_flags = BOSS3D_GUARD_PIPE_HOOK | BOSS3D_GUARD_KOBAN
                                              | BOSS3D_GUARD_PIPE_HEAD | BOSS3D_GUARD_KOBAN_BURST;
}
