/*
 * Author: Tomoharu Okutani
 */

#include "boss3d/balberra.h"
#include "boss3d/boss3d.h"
#include "boss3d/boss3d_battle.h"
#include "boss3d/boss3d_util.h"
#include "boss3d/boss3d_vram.h"
#include "boss3d/impact_atk.h"
#include "boss3d/momo.h"
#include "boss3d/momo_objs.h"
#include "sys/anime.h"
#include "sys/okutani.h"
#include "sys/scenario.h"
#include "sys/sd_location.h"
#include "sys/sd_main.h"
#include "sys/tsk.h"
#include "sys/vpak.h"
#include "data/files/enums.h"
#include "data/gfx/marble/marble.h"
#include "data/gfx/momo/momo.h"

// clang-format off

// <<<<< data >>>>>
static Boss3dModelAnim right_launcher_anim = { (unsigned int)g_momo_anim_A4 + ANIME_KIND_ANIME, 3, FILE_MOMO };

static Boss3dModelAnim left_launcher_anim = { (unsigned int)g_momo_anim_154 + ANIME_KIND_ANIME, 3, FILE_MOMO };

#ifdef JAPAN_0
static BalberraPartSpec main_gun_specs[6] = {
    { { 24.0f, 334.9f, 330.0f }, 0x48019500, 110, { 0, 0, 0 } },
    { { 14.0f, 251.0f, 360.0f }, 0x48019A80, 111, { 0, 0, 0 } },
    { { 14.0f, 147.0f, 360.0f }, 0x480197C0, 112, { 0, 0, 0 } },
    { { -24.0f, 334.9f, 330.0f }, 0x48018C60, 113, { 0, 0, 0 } },
    { { -14.0f, 251.0f, 360.0f }, 0x48018F40, 113, { 0, 0, 0 } },
    { { -14.0f, 147.0f, 360.0f }, 0x48019220, 113, { 0, 0, 0 } },
};
#else
static BalberraPartSpec main_gun_specs[6] = {
    { { 24.0f, 334.9f, 330.0f }, ANIME_MODEL(g_momo_dl_183E0), 110, { 0, 0, 0 } },
    { { 14.0f, 251.0f, 360.0f }, ANIME_MODEL(g_momo_dl_18960), 111, { 0, 0, 0 } },
    { { 14.0f, 147.0f, 360.0f }, ANIME_MODEL(g_momo_dl_186A0), 112, { 0, 0, 0 } },
    { { -24.0f, 334.9f, 330.0f }, ANIME_MODEL(g_momo_dl_17B40), 113, { 0, 0, 0 } },
    { { -14.0f, 251.0f, 360.0f }, ANIME_MODEL(g_momo_dl_17E20), 113, { 0, 0, 0 } },
    { { -14.0f, 147.0f, 360.0f }, ANIME_MODEL(g_momo_dl_18100), 113, { 0, 0, 0 } },
};
#endif

static BalberraShotSpec mace_specs[6] = {
    { { -25.0f, 50.0f, 100.0f }, 40, 0 },
    { { -25.0f, 25.0f, 100.0f }, 40, 0 },
    { { -25.0f, 0.0f, 100.0f }, 40, 0 },
    { { 25.0f, 50.0f, 100.0f }, 40, 0 },
    { { 25.0f, 25.0f, 100.0f }, 40, 0 },
    { { 25.0f, 0.0f, 100.0f }, 40, 0 },
};

static Vec3f mace_offsets[6] = {
    { -170.0f, 400.0f, 400.0f },
    { -175.0f, 280.0f, 430.0f },
    { -180.0f, 150.0f, 450.0f },
    { 170.0f, 400.0f, 400.0f },
    { 175.0f, 280.0f, 430.0f },
    { 180.0f, 150.0f, 450.0f },
};

static Vec3f smoke_offsets[6] = {
    { -15.0f, 90.0f, 45.0f },
    { -10.0f, 50.0f, 60.0f },
    { -20.0f, 30.0f, 60.0f },
    { 15.0f, 90.0f, 45.0f },
    { 10.0f, 50.0f, 60.0f },
    { 20.0f, 30.0f, 60.0f },
};

static unsigned int marble_models[30] = {
    ANIME_MODEL(g_marble_dl_40), ANIME_MODEL(g_marble_dl_120), ANIME_MODEL(g_marble_dl_2E0),
    ANIME_MODEL(g_marble_dl_40), ANIME_MODEL(g_marble_dl_120), ANIME_MODEL(g_marble_dl_2E0),
    ANIME_MODEL(g_marble_dl_40), ANIME_MODEL(g_marble_dl_120), ANIME_MODEL(g_marble_dl_2E0),
    ANIME_MODEL(g_marble_dl_40), ANIME_MODEL(g_marble_dl_120), ANIME_MODEL(g_marble_dl_2E0),
    ANIME_MODEL(g_marble_dl_40), ANIME_MODEL(g_marble_dl_40), ANIME_MODEL(g_marble_dl_40),
    ANIME_MODEL(g_marble_dl_2E0), ANIME_MODEL(g_marble_dl_2E0), ANIME_MODEL(g_marble_dl_2E0),
    ANIME_MODEL(g_marble_dl_2E0), ANIME_MODEL(g_marble_dl_2E0), ANIME_MODEL(g_marble_dl_2E0),
    ANIME_MODEL(g_marble_dl_2E0), ANIME_MODEL(g_marble_dl_40), ANIME_MODEL(g_marble_dl_120),
    ANIME_MODEL(g_marble_dl_2E0), ANIME_MODEL(g_marble_dl_2E0), ANIME_MODEL(g_marble_dl_40),
    ANIME_MODEL(g_marble_dl_120), ANIME_MODEL(g_marble_dl_2E0), ANIME_MODEL(g_marble_dl_2E0),
};

static Vec3f marble_offsets[30] = {
    { 100.0f, 110.0f, 30.0f },
    { 20.0f, 110.0f, 30.0f },
    { -60.0f, 110.0f, 30.0f },
    { 100.0f, 110.0f, 30.0f },
    { 20.0f, 110.0f, 30.0f },
    { -60.0f, 110.0f, 30.0f },
    { -100.0f, 110.0f, 30.0f },
    { -20.0f, 110.0f, 30.0f },
    { 60.0f, 110.0f, 30.0f },
    { -100.0f, 110.0f, 30.0f },
    { -20.0f, 110.0f, 30.0f },
    { 60.0f, 110.0f, 30.0f },
    { 0.0f, -200.0f, 100.0f },
    { 0.0f, -280.0f, 100.0f },
    { 0.0f, -360.0f, 100.0f },
    { 0.0f, -200.0f, 100.0f },
    { 0.0f, -280.0f, 100.0f },
    { 0.0f, -360.0f, 100.0f },
    { 0.0f, 100.0f, 100.0f },
    { 0.0f, 100.0f, 100.0f },
    { 0.0f, 100.0f, 100.0f },
    { 0.0f, 100.0f, 100.0f },
    { 0.0f, 200.0f, 100.0f },
    { 0.0f, 200.0f, 100.0f },
    { 0.0f, 200.0f, 100.0f },
    { 0.0f, 200.0f, 100.0f },
    { 0.0f, 200.0f, 100.0f },
    { 0.0f, 200.0f, 100.0f },
    { 0.0f, 200.0f, 100.0f },
    { 0.0f, 200.0f, 100.0f },
};

static float marble_speeds[30] = {
    8.0f, 8.0f, 8.0f, 8.0f, 8.0f, 8.0f, 8.0f, 8.0f, 8.0f, 8.0f, 8.0f, 8.0f, 6.0f, 6.0f, 6.0f, 6.0f, 6.0f, 6.0f,
    4.0f, 4.0f, 4.0f, 4.0f, 5.0f, 5.0f, 5.0f, 5.0f, 8.0f, 8.0f, 8.0f, 8.0f,
};
// clang-format on

void balberra_init(Task *task, ObjSolid *obj)
{
    Boss3d *work = boss3D_all_work;
    ObjSolid *model;
    Boss3dStage *stage = &boss3D_all_work->stage;

    model = okutani_add_solid(task, ANIME_MODEL(g_momo_dl_16730), g_impact_atk_metal_dl, 0.0f,
                              500.0f, -1000.0f, 0, 0, 0, 1.0f, 1.0f, 1.0f, FILE_MOMO, 0);
    model->cull = 0;
    boss3D_all_work->boss_model = model;

    task->BSpart_id = 0x78;
    task->hit_flags = HIT_FLAG_HITTABLE;
    task->width = 200;
    task->height = 400;
    task->offset_y = 0;
    task->BSguard_flags = BOSS3D_GUARD_PIPE_HOOK;
    task->BSbuf00U = 0;
    task->BSbuf01U = 0;
    task->BSbuf02I = 0;
    task->BSbuf03I = 0;
    task->BSboss_phase = 0;
    task->BSboss_wait = 100;
    task->AT_COUNT = 0;
    task->AT_KIND = BALBERRA_ATK_NONE;
    task->BSboss_reaction = BOSS_REACTION_NONE;
    task->BSboss_holder = NULL;
    task->DMG_count = 0;

    work->status.boss_hp = 1000;
    task->BSpart_hp = 1000;
    task->BSvy = 5.0f;

    balberra_core_create(task);
    balberra_bottom_launcher_create(task);
    balberra_wave_cannon_create(task);

    boss3d_vram_set_etoile();
    stage->floors[0] = balberra_right_half_create(task);
    stage->floors[1] = balberra_left_half_create(task);
    momo_objs_reset();
    tsk_chg(balberra_enter);
}

void balberra_check_stun(Task *task, ObjSolid *obj)
{
    switch (boss_03_all_work->stunned) {
        case 0:
            break;
        case 1:
            tsk_chg_for(boss3D_all_work->BOSS_MAIN, boss3D_MOMO_nga_dmg1_tsk);
            boss_03_all_work->stunned |= 0x50;
            break;
    }
}

void balberra_enter(Task *task, ObjSolid *obj)
{
    if (boss3D_all_work->demo_phase == 1) {
        tsk_chg(balberra_enter_rise);
        task->BSvy = -1.0f;
    }
}

void balberra_enter_rise(Task *task, ObjSolid *obj)
{
    if (obj->ty < -100.0f) {
        task->BSvy += 0.01;

        if (task->BSvy >= 0.0f) {
            scTalkStart(0x29B);
            task->BStimer = 100;
            tsk_chg(balberra_enter_talk);
        }
    }

    boss3d_util_move_y(task);
}

void balberra_enter_talk(Task *task, ObjSolid *obj)
{
    if (--task->BStimer == 0) {
        boss_03_all_work->halves_open = 1;
    }

    boss3D_all_work->demo_phase = 2;
}

void balberra_main(Task *task, ObjSolid *obj)
{
    boss_03_all_work->halves_open = 0;
    boss_03_all_work->main_guns_fire = 0;

    if (boss_03_all_work->small_peach_count <= 0) {
        tsk_chg(balberra_small_peach_start);
    }

    balberra_think(task);

    if (obj->tx > 400.0f) {
        task->BSvx = -1.0f;
    } else if (obj->tx < -400.0f) {
        task->BSvx = 1.0f;
    } else if (ABS(task->BSvx) != 1.0) {
        task->BSvx = okutani_rand_bool() ? -1.0 : 1.0;
    }

    boss3d_util_move_x(task);
    task->BSvy = 1.0f;
    boss3d_util_move_y_to(task, -260.0f);
    task->BSvz = 1.0f;
    boss3d_util_move_z_to(task, -1000.0f);
    balberra_check(task);
}

void balberra_to_main(Task *task)
{
    task->AT_KIND = BALBERRA_ATK_NONE;
    task->BSboss_reaction = BOSS_REACTION_NONE;
    tsk_chg_for(task, balberra_main);
}

void balberra_nop(Task *task, ObjSolid *obj) {}

void boss3D_MOMO_nga_dmg1_tsk(Task *task, ObjSolid *obj)
{
    PRINTF(("boss3D_MOMO_nga_dmg1_tsk   start!!! \n"));
    task->BStimer = 250;
    tsk_chg(balberra_stun_sway);
    balberra_check(task);
}

void balberra_stun_sway(Task *task, ObjSolid *obj)
{
    balberra_stop_attacks();
    boss3d_util_shake_value(&obj->tx, 4.0f);

    if (--task->BStimer == 0) {
        boss_03_all_work->stunned = 0;
        balberra_to_main(task);
    }

    balberra_check(task);
}

void balberra_nga_shake(Task *task, ObjSolid *obj)
{
    Boss3dControls *state = &boss3D_all_work->controls;

    balberra_stop_attacks();
    boss3d_util_shake_value(&obj->tx, 1.0f);

    if (state->busy[IMPACT_BUSY_NGA_HOU] != 5) {
        boss_03_all_work->stunned = 0;
        balberra_to_main(task);
    }

    balberra_check(task);
}

void balberra_nga_hit_start(Task *task, ObjSolid *obj)
{
    tsk_chg(balberra_nga_hit);
    task->BSnga_hit_x = obj->tx;
    task->BSnga_hit_z = obj->tz;
}

void balberra_nga_hit(Task *task, ObjSolid *obj)
{
    Boss3dControls *state = &boss3D_all_work->controls;
    int shake;

    if (boss3D_all_work->frame & 4) {
        shake = 3;
    } else {
        shake = -3;
    }

    obj->tx = task->BSnga_hit_x + shake;
    obj->tz = task->BSnga_hit_z + shake;
    obj->init_glist =
        (boss3D_all_work->frame & 2) ? g_impact_atk_metal_dl : g_impact_atk_shine_gold_dl;

    if (state->busy[IMPACT_BUSY_NGA_HOU] == 10) {
        task->BStimer = 80;
        tsk_chg(balberra_nga_hit_flash);
    }
}

void balberra_nga_hit_flash(Task *task, ObjSolid *obj)
{
    Boss3d *work = boss3D_all_work;
    Boss3dControls *state = &boss3D_all_work->controls;

    if (work->frame & 2) {
        obj->init_glist = g_impact_atk_metal_dl;
    } else {
        obj->init_glist = g_impact_atk_shine_gold_dl;
    }

    if (--task->BStimer < 0) {
        if (state->busy[IMPACT_BUSY_NGA_HOU] == 0) {
            balberra_to_main(task);
            balberra_check(task);
        }
    }
}

void balberra_think(Task *task)
{
    if (--task->BSboss_wait <= 0) {
        balberra_script(task);
    }
}

void balberra_script(Task *task)
{
    PRINTF(("Dp->AT_COUNT = %08x\n", task->AT_COUNT));

    switch (task->AT_COUNT) {
        case 0:
            if (boss_03_all_work->wave_cannon_broken == 0) {
                balberra_set_atk(task, BALBERRA_ATK_WAVE_CANNON, 300);
                break;
            }

            task->AT_COUNT++;

        case 1:
            if (boss_03_all_work->main_guns_broken < 6) {
                balberra_set_atk(task, BALBERRA_ATK_MAIN_GUNS, 200);
                break;
            }

            task->AT_COUNT++;

        case 2:
            if (boss_03_all_work->left_launcher_broken == 0) {
                balberra_set_atk(task, BALBERRA_ATK_LEFT_LAUNCHER, 400);
                break;
            }

            task->AT_COUNT++;

        case 3:
            if (boss_03_all_work->right_launcher_broken == 0) {
                balberra_set_atk(task, BALBERRA_ATK_RIGHT_LAUNCHER, 300);
                break;
            }

            task->AT_COUNT++;

        case 4:
            if (boss_03_all_work->bottom_launcher_broken == 0) {
                balberra_set_atk(task, BALBERRA_ATK_BOTTOM_LAUNCHER, 100);
                break;
            }

            task->AT_COUNT++;

        case 5:
        default:
            balberra_set_atk(task, BALBERRA_ATK_SMALL_PEACH, 100);
            task->AT_COUNT = 0;
            break;
    }
}

void balberra_set_atk(Task *task, unsigned char attack, int delay)
{
    task->BSboss_wait = delay;
    task->AT_COUNT++;
    task->AT_KIND = attack;

    switch (attack) {
        case BALBERRA_ATK_NONE:
        default:
            task->AT_KIND = BALBERRA_ATK_NONE;
            task->BSboss_wait = 10;
            break;
        case BALBERRA_ATK_WAVE_CANNON:
            tsk_chg_for(task, balberra_wave_cannon_start);
            break;
        case BALBERRA_ATK_MAIN_GUNS:
            tsk_chg_for(task, balberra_main_guns_start);
            break;
        case BALBERRA_ATK_LEFT_LAUNCHER:
            tsk_chg_for(task, balberra_left_launcher_start);
            break;
        case BALBERRA_ATK_RIGHT_LAUNCHER:
            tsk_chg_for(task, balberra_right_launcher_start);
            break;
        case BALBERRA_ATK_BOTTOM_LAUNCHER:
            tsk_chg_for(task, balberra_bottom_launcher_start);
            break;
        case BALBERRA_ATK_SMALL_PEACH:
            tsk_chg_for(task, balberra_small_peach_again);
            break;
    }
}

void balberra_small_peach_start(Task *task, ObjSolid *obj)
{
    boss_03_all_work->halves_open = 1;
    tsk_chg(balberra_small_peach_move);
    balberra_check(task);
}

void balberra_small_peach_move(Task *task, ObjSolid *obj)
{
    unsigned char done_y = 0;
    unsigned char done_z = 0;

    task->BSvx = task->BSvy = task->BSvz = 1.0f;

    if (obj->tx > 300.0f) {
        task->BSvx = -1.0f;
    } else if (!(obj->tx < -300.0f) && ABS(task->BSvx) != 1.0) {
        task->BSvx = okutani_rand_bool() ? -1.0 : 1.0;
    }

    boss3d_util_move_x(task);
    done_y += boss3d_util_move_y_to(task, -220.0f);
    done_z += boss3d_util_move_z_to(task, -1100.0f);

    if (done_y && done_z) {
        task->BStimer = 801;
        boss_03_all_work->small_peach_mode = 2;
        tsk_chg(balberra_small_peach_launch);
    }

    balberra_check(task);
}

void balberra_small_peach_launch(Task *task, ObjSolid *obj)
{
    if (obj->tx > 300.0f) {
        task->BSvx = -1.0f;
    } else if (obj->tx < -300.0f) {
        task->BSvx = 1.0f;
    } else if (ABS(task->BSvx) != 1.0) {
        task->BSvx = okutani_rand_bool() ? -1.0 : 1.0;
    }

    boss3d_util_move_x(task);

    if (--task->BStimer == 800) {
        if (momo_objs_small_peach_create(task, 0.0f, 400.0f, 150.0f, 0)) {
            boss_03_all_work->small_peach_count++;
        }
    }

    if (task->BStimer == 780) {
        if (momo_objs_small_peach_create(task, 0.0f, 350.0f, 200.0f, 1)) {
            boss_03_all_work->small_peach_count++;
        }
    }

    if (task->BStimer == 760) {
        if (momo_objs_small_peach_create(task, 0.0f, 300.0f, 250.0f, 2)) {
            boss_03_all_work->small_peach_count++;
        }
    }

    if (task->BStimer == 740) {
        if (momo_objs_small_peach_create(task, 0.0f, 150.0f, 250.0f, 3)) {
            boss_03_all_work->small_peach_count++;
        }
    }

    if (task->BStimer == 720) {
        if (momo_objs_small_peach_create(task, 0.0f, 100.0f, 225.0f, 4)) {
            boss_03_all_work->small_peach_count++;
        }
    }

    if (task->BStimer == 700) {
        if (momo_objs_small_peach_create(task, 0.0f, 50.0f, 200.0f, 5)) {
            boss_03_all_work->small_peach_count++;
        }
    }

    if (task->BStimer == 350) {
        boss_03_all_work->halves_open = 0;
    }

    if (task->BStimer == 340) {
        balberra_to_main(task);
        boss_03_all_work->small_peach_mode = 2;
    }

    balberra_check(task);
}

void balberra_small_peach_again(Task *task, ObjSolid *obj)
{
    task->BStimer = 801;

    if (boss_03_all_work->small_peach_count <= 0) {
        tsk_chg(balberra_small_peach_start);
    } else {
        task->BStimer = 1000;
        tsk_chg(balberra_small_peach_wait);
    }

    balberra_check(task);
}

void balberra_small_peach_wait(Task *task, ObjSolid *obj)
{
    unsigned char done_y = 0;
    unsigned char done_z = 0;

    task->BSvy = 1.0f;
    task->BSvz = 1.0f;

    if (obj->tx > 300.0f) {
        task->BSvx = -1.0f;
    } else if (obj->tx < -300.0f) {
        task->BSvx = 1.0f;
    } else if (ABS(task->BSvx) != 1.0) {
        task->BSvx = okutani_rand_bool() ? -1.0 : 1.0;
    }

    boss3d_util_move_x(task);
    done_y += boss3d_util_move_y_to(task, -230.0f);
    done_z += boss3d_util_move_z_to(task, -1200.0f);

    if (done_y && done_z) {
        boss_03_all_work->small_peach_mode = 1;
    }

    if (--task->BStimer == 0 || boss_03_all_work->small_peach_count == 0) {
        balberra_to_main(task);
        boss_03_all_work->small_peach_mode = 2;
        return;
    }

    balberra_check(task);
}

void balberra_main_guns_start(Task *task, ObjSolid *obj)
{
    if (boss_03_all_work->main_guns_broken >= 6) {
        balberra_to_main(task);
    } else {
        boss_03_all_work->main_guns_fire = 1;
        task->BStimer = 6;
        task->BSvx = 0.0f;
        task->BSvy = 0.0f;
        task->BSvz = -8.0f;
        okutani_rotate_xyz(obj->rx, obj->ry, obj->rz, &task->BSvx, &task->BSvy, &task->BSvz);
        tsk_chg(balberra_main_guns_lunge);
        balberra_check(task);
    }
}

void balberra_main_guns_lunge(Task *task, ObjSolid *obj)
{
    boss_03_all_work->main_guns_fire = 0;
    boss3d_util_move(task);

    if (--task->BStimer == 0) {
        task->BStimer = 48;
        task->BSvx = 0.0f;
        task->BSvy = 0.0f;
        task->BSvz = 1.0f;
        okutani_rotate_xyz(obj->rx, obj->ry, obj->rz, &task->BSvx, &task->BSvy, &task->BSvz);
        tsk_chg(balberra_main_guns_back);
    } else {
        balberra_check(task);
    }
}

void balberra_main_guns_back(Task *task, ObjSolid *obj)
{
    boss_03_all_work->main_guns_fire = 0;
    boss3d_util_move(task);

    if (--task->BStimer == 0) {
        balberra_to_main(task);
    } else {
        balberra_check(task);
    }
}

void balberra_wave_cannon_start(Task *task, ObjSolid *obj)
{
    task->BStimer = 200;
    tsk_chg(balberra_wave_cannon_move);

    if (boss_03_all_work->wave_cannon_broken) {
        balberra_to_main(task);
    } else {
        balberra_check(task);
    }
}

void balberra_wave_cannon_move(Task *task, ObjSolid *obj)
{
    unsigned char done_x = 0;
    unsigned char done_y = 0;
    unsigned char done_z = 0;

    task->BSvx = task->BSvy = task->BSvz = 1.0f;

    if (obj->tx >= 0.0f) {
        done_x += boss3d_util_move_x_to(task, 230.0f);
    } else {
        done_x += boss3d_util_move_x_to(task, -230.0f);
    }

    done_y += boss3d_util_move_y_to(task, -210.0f);
    done_z += boss3d_util_move_z_to(task, -800.0f);

    if (boss_03_all_work->wave_cannon_broken) {
        balberra_to_main(task);
        boss_03_all_work->boss_03_MOMO_TAME_FIRE = 0;
        return;
    }

    if (done_x && done_y && done_z) {
        task->BSvx = (obj->tx >= 0.0f) ? -1.0 : 1.0;
        boss_03_all_work->boss_03_MOMO_TAME_FIRE = 1;
        tsk_chg(balberra_wave_cannon_fire);
        return;
    }

    balberra_check(task);
}

void balberra_wave_cannon_fire(Task *task, ObjSolid *obj)
{
    float x;

    boss3d_util_move_x(task);
    x = obj->tx;
    if (230.0f <= x || x <= -230.0f) {
        boss_03_all_work->boss_03_MOMO_TAME_FIRE = 0;
        balberra_to_main(task);
    } else {
        balberra_check(task);
    }
}

void balberra_left_launcher_start(Task *task, ObjSolid *obj)
{
    task->BStimer = 200;
    tsk_chg(balberra_left_launcher);

    if (boss_03_all_work->left_launcher_broken) {
        balberra_to_main(task);
    } else {
        balberra_check(task);
    }
}

void balberra_left_launcher(Task *task, ObjSolid *obj)
{
    unsigned char done_x = 0;
    unsigned char done_y = 0;
    unsigned char done_z = 0;

    task->BSvx = task->BSvy = task->BSvz = 1.0f;
    done_x += boss3d_util_move_x_to(task, 500.0f);
    done_y += boss3d_util_move_y_to(task, 81.0f);
    done_z += boss3d_util_move_z_to(task, -400.0f);

    if (boss_03_all_work->left_launcher_broken) {
        balberra_to_main(task);
        boss_03_all_work->left_launcher_open = 0;
        return;
    }

    if (done_y) {
        boss_03_all_work->left_launcher_open = 1;
    }

    if (done_x && done_y && done_z && --task->BStimer == 0) {
        balberra_to_main(task);
        boss_03_all_work->left_launcher_open = 0;
    }

    balberra_check(task);
}

void balberra_right_launcher_start(Task *task, ObjSolid *obj)
{
    task->BStimer = 200;
    tsk_chg(balberra_right_launcher);

    if (boss_03_all_work->right_launcher_broken) {
        balberra_to_main(task);
    }

    balberra_check(task);
}

void balberra_right_launcher(Task *task, ObjSolid *obj)
{
    unsigned char done_x = 0;
    unsigned char done_y = 0;
    unsigned char done_z = 0;

    task->BSvx = task->BSvy = task->BSvz = 1.0f;
    done_x += boss3d_util_move_x_to(task, -500.0f);
    done_y += boss3d_util_move_y_to(task, 81.0f);
    done_z += boss3d_util_move_z_to(task, -400.0f);

    if (boss_03_all_work->right_launcher_broken) {
        balberra_to_main(task);
        boss_03_all_work->right_launcher_open = 0;
        return;
    }

    if (done_y) {
        boss_03_all_work->right_launcher_open = 1;
    }

    if (done_x && done_y && done_z && --task->BStimer == 0) {
        balberra_to_main(task);
        boss_03_all_work->right_launcher_open = 0;
    }

    balberra_check(task);
}

void balberra_bottom_launcher_start(Task *task, ObjSolid *obj)
{
    task->BStimer = 350;
    tsk_chg(balberra_bottom_launcher);

    if (boss_03_all_work->bottom_launcher_broken) {
        balberra_to_main(task);
    }

    balberra_check(task);
}

void balberra_bottom_launcher(Task *task, ObjSolid *obj)
{
    unsigned char sway = 0;
    unsigned char risen = 0;
    unsigned char arrived = 0;

    task->BSvy = 1.0f;
    task->BSvz = 1.5f;

    if (obj->tx > 250.0f) {
        task->BSvx = -2.0f;
    } else if (obj->tx < -250.0f) {
        task->BSvx = 2.0f;
    } else {
        sway = 1;

        if (ABS(task->BSvx) != 1.0) {
            task->BSvx = okutani_rand_bool() ? -1.0 : 1.0;
        }
    }

    boss3d_util_move_x(task);
    risen += boss3d_util_move_y_to(task, 240.0f);
    arrived += boss3d_util_move_z_to(task, -600.0f);

    if (boss_03_all_work->bottom_launcher_broken) {
        balberra_to_main(task);
        boss_03_all_work->bottom_launcher_open = 0;
        return;
    }

    if (risen) {
        boss_03_all_work->bottom_launcher_open = 1;
    }

    if (sway && risen && arrived && --task->BStimer == 0) {
        balberra_to_main(task);
        boss_03_all_work->bottom_launcher_open = 0;
    }

    balberra_check(task);
}

void balberra_defeat_start(Task *task, ObjSolid *obj)
{
    task->BStimer = 100;
    task->BStimer2 = 1;
    tsk_chg(balberra_defeat);
    SdSet2(0x169);
    vpak_set_duration(0, 100);
    vpak_action(0, VPAK_START, 0x11111111);
}

void balberra_defeat(Task *task, ObjSolid *obj)
{
    int height;
    Task *effect;
    Boss3dControls *state = &boss3D_all_work->controls;

    if (--task->BStimer2 == 0) {
        task->BStimer2 = 4;
        height = okutani_rand(400);

        effect =
            impact_atk_explosion_create(task, 2.0f, obj->tx, obj->ty, obj->tz, 0.0f, 0.0f, 0.0f);
        if (effect != NULL) {
            boss3d_util_attach_offset(effect, task, 0.0f, height, 250.0f);
        }
    }

    if (--task->BStimer <= 0 && state->busy[IMPACT_BUSY_NGA_HOU] == 0) {
        obj->rx = 0;
        obj->ry = 0;
        obj->rz = 0;
        obj->tx = 0.0f;
        obj->ty = 0.0f;
        obj->tz = -1000.0f;

        boss3D_all_work->result = 1;
        tsk_chg(balberra_defeat_burn);
        vpak_set_duration(0, 10000);
        vpak_action(0, VPAK_START, 0x33333333);
    }
}

void balberra_defeat_burn(Task *task, ObjSolid *obj)
{
    int height;
    Task *effect;
    Boss3dStage *stage = &boss3D_all_work->stage;
    Boss3d *work = boss3D_all_work;

    if (--task->BStimer2 == 0) {
        task->BStimer2 = 4;
        height = okutani_rand(400);

        effect =
            impact_atk_explosion_create(task, 2.0f, obj->tx, obj->ty, obj->tz, 0.0f, 0.0f, 0.0f);
        if (effect != NULL) {
            boss3d_util_attach_offset(effect, task, 0.0f, height, 250.0f);
        }
    }

    if (boss3D_all_work->demo_phase == 1) {
        boss3D_all_work->demo_phase = 2;
        impact_atk_ring_create(task, obj->tx, obj->ty + 100.0f, obj->tz);
        vpak_set_duration(0, 10000);
        vpak_action(0, VPAK_START, -1);
    }

    if (boss3D_all_work->demo_phase == 3) {
        boss3D_all_work->demo_phase = 4;
        boss_03_all_work->small_peach_mode = 0;
        SdSet2(0x10A);
        impact_atk_swell_create(4, obj->tx, obj->ty + 200.0f * obj->sy, obj->tz);
    }

    if (boss3D_all_work->demo_phase == 5) {
        momo_objs_intro_start_after_balberra();
        work->status.cam_pitch = work->status.cam_yaw = 0;
        boss3d_vram_clear();
        stage->floors[0] = NULL;
        stage->floors[1] = NULL;
        tsk_kill_own_children();
        tsk_chg(momo_init);
        vpak_set_duration(0, 1);
        vpak_action(0, VPAK_START, -1);
    }

    if (boss3D_all_work->demo_phase == 6) {
        work->status.cam_yaw = 0.0f;
        work->status.cam_pitch = 0;
        boss3d_vram_clear();
        stage->floors[0] = NULL;
        stage->floors[1] = NULL;
        tsk_kill_own_children();
        obj->hidden = 1;
        tsk_chg(balberra_end);
        PRINTF(("komomo attack end\n"));
        boss3d_battle_win_demo_start();
        SdSet2(0x4C);
    }
}

void balberra_end(Task *task, ObjSolid *obj) {}

void balberra_victory(Task *task, ObjSolid *obj)
{
    PRINTF(("IGA IGA IGA\n"));
    tsk_chg(balberra_victory_drift);
    balberra_stop_attacks();
}

void balberra_victory_drift(Task *task, ObjSolid *obj)
{
    task->BSvx = task->BSvy = task->BSvz = 1.0f;

    if (obj->tx > 200.0f) {
        task->BSvx = -1.0f;
    } else if (obj->tx < -200.0f) {
        task->BSvx = 1.0f;
    } else if (ABSF(task->BSvx) != 1.0) {
        task->BSvx = okutani_rand_bool() ? -1.0 : 1.0;
    }

    boss3d_util_move_x(task);
    boss3d_util_move_y_to(task, -240.0f);
    boss3d_util_move_z_to(task, -1000.0f);
}

int balberra_core_create(Task *task)
{
    Task *part;
    ObjSolid *anchor;
    ObjSolid *model;

    anchor = (ObjSolid *)task->obj_head;
    part = tsk_create_model_last_from(task, balberra_core_main, ANIME_MODEL(g_momo_dl_159B0),
                                      g_impact_atk_metal_dl, anchor->tx, anchor->ty, anchor->tz,
                                      anchor->rx, anchor->ry, anchor->rz, anchor->sx, anchor->sy,
                                      anchor->sz, FILE_MOMO, 0);
    if (part != NULL) {
        model = (ObjSolid *)part->obj_head;
        model->cull = 0;
        model->header.pri = anchor->header.pri;

        part->BSpart_id = 0x97;
        part->hit_flags = HIT_FLAG_HITTABLE;
        part->width = 100;
        part->height = 200;
        part->offset_y = 500;

        balberra_part_attach(part, task, 0.0f, 0.0f, 0.0f);
        balberra_part_place(part);
    }
}

void balberra_core_main(Task *task, ObjSolid *obj)
{
    balberra_part_place(task);
    boss3d_util_clear_hit_by(task);
}

int balberra_bottom_launcher_create(Task *task)
{
    Task *part;
    ObjSolid *anchor;
    ObjSolid *model;

    anchor = (ObjSolid *)task->obj_head;
    part = tsk_create_model_last_from(task, balberra_bottom_launcher_main,
                                      ANIME_MODEL(g_momo_dl_17330), g_impact_atk_metal_dl,
                                      anchor->tx, anchor->ty, anchor->tz, anchor->rx, anchor->ry,
                                      anchor->rz, anchor->sx, anchor->sy, anchor->sz, FILE_MOMO, 0);
    if (part != NULL) {
        model = (ObjSolid *)part->obj_head;
        model->cull = 0;
        model->header.pri = anchor->header.pri;

        part->BSpart_id = 0x98;
        part->hit_flags = HIT_FLAG_HITTABLE;
        part->width = 200;
        part->height = 450;
        part->offset_y = -450;
        part->BSpart_hp = 150;

        balberra_part_attach(part, task, 0.0f, 0.0f, 0.0f);
        balberra_part_place(part);
    }
}

void balberra_bottom_launcher_main(Task *task, ObjSolid *obj)
{
    balberra_part_place(task);

    if (boss_03_all_work->bottom_launcher_open && --task->BStimer <= 0) {
        switch (task->BSbottom_launcher_step) {
            case 0:
            default:
                MARBLE_set_sub(task, 12);
                // clang-format off
                task->BSbottom_launcher_step = 1; task->BStimer = 8;
                // clang-format on
                break;
            case 1:
                MARBLE_set_sub(task, 13);
                // clang-format off
                task->BSbottom_launcher_step++; task->BStimer = 8;
                // clang-format on
                break;
            case 2:
                MARBLE_set_sub(task, 14);
                // clang-format off
                task->BSbottom_launcher_step++; task->BStimer = 80;
                // clang-format on
                break;
            case 3:
                MARBLE_set_sub(task, 15);
                // clang-format off
                task->BSbottom_launcher_step++; task->BStimer = 8;
                // clang-format on
                break;
            case 4:
                MARBLE_set_sub(task, 16);
                // clang-format off
                task->BSbottom_launcher_step++; task->BStimer = 8;
                // clang-format on
                break;
            case 5:
                MARBLE_set_sub(task, 17);
                // clang-format off
                task->BSbottom_launcher_step = 0; task->BStimer = 80;
                // clang-format on
                break;
        }
    }

    if (balberra_check_part(task)) {
        task->BStimer = 8;
        task->hit_flags = 0;
        obj->AModel = 0;
        boss_03_all_work->bottom_launcher_broken = 1;
        tsk_chg(balberra_bottom_launcher_broken);
    }
}

void balberra_bottom_launcher_broken(Task *task, ObjSolid *obj)
{
    balberra_part_place(task);

    if (--task->BStimer == 0) {
        impact_atk_effect_scatter_create(task, IMPACT_ATK_SCATTER_EXPLOSION, 2.0f, 0.1f, obj->tx,
                                         obj->ty - 70.0f, obj->tz, 140.0f, 140.0f, 40.0f);
        task->BStimer = 8;
    }
}

int balberra_wave_cannon_create(Task *task)
{
    Task *part;
    ObjSolid *anchor;
    ObjSolid *model;

    anchor = (ObjSolid *)task->obj_head;
    part = tsk_create_model_last_from(task, balberra_wave_cannon_main, ANIME_MODEL(g_momo_dl_17870),
                                      g_impact_atk_metal_dl, anchor->tx, anchor->ty, anchor->tz,
                                      anchor->rx, anchor->ry, anchor->rz, anchor->sx, anchor->sy,
                                      anchor->sz, FILE_MOMO, 0);
    if (part != NULL) {
        model = (ObjSolid *)part->obj_head;
        model->cull = 0;
        model->header.pri = anchor->header.pri;

        part->BSpart_id = 0x98;
        part->BStimer = 1;
        part->BStimer2 = 1;
        part->hit_flags = HIT_FLAG_HITTABLE;
        part->width = 100;
        part->height = 150;
        part->offset_y = 0;
        part->BSpart_hp = 150;

        balberra_part_attach(part, task, 0.0f, 142.6644f, 343.195f);
        balberra_part_place(part);
    }
}

void balberra_wave_cannon_main(Task *task, ObjSolid *obj)
{
    balberra_part_place(task);

    if (boss_03_all_work->boss_03_MOMO_TAME_FIRE) {
        if (--task->BStimer2 == 0) {
            task->BStimer2 = 46;
            sd_location_play_solid(0x151, &boss3D_all_work->view, obj);
        }

        if (--task->BStimer == 0) {
            task->BStimer = 60;
            momo_objs_charged_fire_create(task, 0.0f, 75.0f, 130.0f, 0);
        }
    } else {
        task->BStimer = 1;
        task->BStimer2 = 1;
    }

    if (balberra_check_part(task)) {
        task->hit_flags = 0;
        task->BStimer = 80;
        task->BStimer2 = 8;
        obj->AModel = 0;
        boss_03_all_work->wave_cannon_broken = 1;
        boss_03_all_work->boss_03_MOMO_TAME_FIRE = 0;
        tsk_chg(balberra_wave_cannon_broken);
    }
}

void balberra_wave_cannon_broken(Task *task, ObjSolid *obj)
{
    balberra_part_place(task);

    if (--task->BStimer > 0) {
        if ((task->BStimer & 7) == 0) {
            impact_atk_effect_scatter_create(task, IMPACT_ATK_SCATTER_EXPLOSION, 2.0f, 0.1f,
                                             obj->tx, obj->ty + 40.0f, obj->tz + 50.0f, 30.0f,
                                             30.0f, 20.0f);
        }
    } else {
        task->BStimer = 0;
    }

    if (--task->BStimer2 == 0) {
        impact_atk_effect_fly_create(task, 2.0f, 0, IMPACT_ATK_FLY_SMOKE_GRAY, 2.0f, obj->tx,
                                     obj->ty + 40.0f, obj->tz + 60.0f);
        task->BStimer2 = 16;
    }
}

Task *balberra_right_half_create(Task *task)
{
    ObjSolid *model;
    ObjSolid *anchor;
    Task *part;

    anchor = (ObjSolid *)task->obj_head;
    part = tsk_create_model_last_from(task, balberra_right_half_main, ANIME_MODEL(g_momo_dl_137C0),
                                      g_impact_atk_fog_dl, anchor->tx, anchor->ty, anchor->tz,
                                      anchor->rx, anchor->ry, anchor->rz, anchor->sx, anchor->sy,
                                      anchor->sz, FILE_MOMO, 0);
    if (part != NULL) {
        model = (ObjSolid *)part->obj_head;
        model->cull = 0;
        model->header.pri = anchor->header.pri;

        part->BSpart_id = 0x9A;
        balberra_part_attach(part, task, 174.0f, -36.0f, 0.0f);
        balberra_part_place(part);
        balberra_right_launcher_create(part);
        balberra_main_gun_create(part, 3);
        balberra_main_gun_create(part, 4);
        balberra_main_gun_create(part, 5);

        momo_objs_engine_glow_create(part, -50.0f, 200.0f, -450.0f, 0);
        momo_objs_engine_glow_create(part, -52.0f, 10.0f, -400.0f, 0);
    }

    return part;
}

void balberra_right_half_main(Task *task, ObjSolid *obj)
{
    balberra_part_place(task);

    if (task->BSpart_x == 174.0) {
        boss_03_all_work->halves_closed |= 1;
    } else {
        boss_03_all_work->halves_closed &= 2;
    }

    if (boss_03_all_work->halves_open) {
        task->BSpart_x += 1.0f;

        if (task->BSpart_x >= 270.0) {
            task->BSpart_x = 270.0f;
        }
    } else {
        task->BSpart_x -= 1.0f;

        if (task->BSpart_x <= 174.0) {
            task->BSpart_x = 174.0f;
        }
    }
}

void balberra_right_half_fall(Task *task, ObjSolid *obj)
{
    ObjSolid *model = obj;

    model->rz = (model->rz - 16) & 0x3FF;
    if (model->rz == 0x3B0) {
        tsk_chg(balberra_right_half_drop);
    }
}

void balberra_right_half_drop(Task *task, ObjSolid *obj)
{
    ObjSolid *model = obj;

    model->tx += 0.5;
    model->ty -= 1.0;
}

Task *balberra_left_half_create(Task *task)
{
    ObjSolid *model;
    ObjSolid *anchor;
    Task *part;

    anchor = (ObjSolid *)task->obj_head;
    part = tsk_create_model_last_from(task, balberra_left_half_main, ANIME_MODEL(g_momo_dl_14540),
                                      g_impact_atk_fog_dl, anchor->tx, anchor->ty, anchor->tz,
                                      anchor->rx, anchor->ry, anchor->rz, anchor->sx, anchor->sy,
                                      anchor->sz, FILE_MOMO, 0);
    if (part != NULL) {
        model = (ObjSolid *)part->obj_head;
        model->cull = 0;
        model->header.pri = anchor->header.pri;

        part->BSpart_id = 0x9B;
        balberra_part_attach(part, task, -174.0f, -36.0f, 0.0f);
        balberra_part_place(part);
        balberra_left_launcher_create(part);
        balberra_main_gun_create(part, 0);
        balberra_main_gun_create(part, 1);
        balberra_main_gun_create(part, 2);

        momo_objs_engine_glow_create(part, 50.0f, 200.0f, -450.0f, 0);
        momo_objs_engine_glow_create(part, 52.0f, 10.0f, -400.0f, 0);
    }

    return part;
}

void balberra_left_half_main(Task *task, ObjSolid *obj)
{
    balberra_part_place(task);

    if (task->BSpart_x == -174.0) {
        boss_03_all_work->halves_closed |= 2;
    } else {
        boss_03_all_work->halves_closed &= 1;
    }

    if (boss_03_all_work->halves_open) {
        task->BSpart_x -= 1.0f;

        if (task->BSpart_x <= -270.0) {
            task->BSpart_x = -270.0f;
        }
    } else {
        task->BSpart_x += 1.0f;

        if (task->BSpart_x >= -174.0) {
            task->BSpart_x = -174.0f;
        }
    }
}

void balberra_left_half_fall(Task *task, ObjSolid *obj)
{
    ObjSolid *model = obj;

    model->rz = (model->rz + 16) & 0x3FF;
    if (model->rz == 0x50) {
        tsk_chg(balberra_left_half_drop);
    }
}

void balberra_left_half_drop(Task *task, ObjSolid *obj)
{
    obj->tx -= 0.5;
    obj->ty -= 1.0;
}

Task *balberra_right_launcher_create(Task *task)
{
    ObjSolid *model;
    ObjSolid *anchor;
    Task *part;

    anchor = (ObjSolid *)task->obj_head;
    part = tsk_create_model_last_from(
        task, balberra_right_launcher_main, (unsigned int)g_momo_anim_A4 + ANIME_KIND_ANIME,
        g_impact_atk_metal_dl, anchor->tx, anchor->ty, anchor->tz, anchor->rx, anchor->ry,
        anchor->rz, anchor->sx, anchor->sy, anchor->sz, FILE_MOMO, 0);
    if (part != NULL) {
        model = (ObjSolid *)part->obj_head;
        model->cull = 0;
        model->header.pri = anchor->header.pri;

        part->BSpart_id = 0x9C;
        part->BSlauncher_shots = 0;
        part->BStimer = 0;
        part->hit_flags = HIT_FLAG_HITTABLE;
        part->width = 200;
        part->height = 200;
        part->offset_y = 0;
        part->BSpart_hp = 100;

        balberra_part_attach(part, task, 220.0f, -94.0f, -238.0f);
        balberra_part_place(part);
        boss3d_util_task_anim_set(part, &right_launcher_anim);
    }

    return part;
}

void balberra_right_launcher_main(Task *task, ObjSolid *obj)
{
    balberra_part_place(task);

    if (boss_03_all_work->right_launcher_open) {
        if (boss3d_util_task_anim_play(task, 80.0f) == 0.0f && --task->BStimer <= 0) {
            MARBLE_set_sub(task, task->BSlauncher_shots);

            if (++task->BSlauncher_shots >= 6) {
                task->BSlauncher_shots = 0;
            }

            task->BStimer = 30;
        }
    } else {
        boss3d_util_task_anim_play(task, -80.0f);
    }

    if (balberra_check_part(task)) {
        task->hit_flags = 0;
        obj->AModel = 0;
        task->BStimer = 8;
        boss_03_all_work->right_launcher_broken = 1;
        tsk_chg(balberra_right_launcher_broken);
    }
}

void balberra_right_launcher_broken(Task *task, ObjSolid *obj)
{
    balberra_part_place(task);

    if (--task->BStimer == 0) {
        impact_atk_effect_scatter_create(task, IMPACT_ATK_SCATTER_EXPLOSION, 2.0f, 1.0f, obj->tx,
                                         obj->ty + 30.0f, obj->tz, 140.0f, 100.0f, 30.0f);
        task->BStimer = 16;
    }
}

Task *balberra_left_launcher_create(Task *task)
{
    ObjSolid *model;
    ObjSolid *anchor;
    Task *part;

    anchor = (ObjSolid *)task->obj_head;
    part = tsk_create_model_last_from(
        task, balberra_left_launcher_main, (unsigned int)g_momo_anim_154 + ANIME_KIND_ANIME,
        g_impact_atk_metal_dl, anchor->tx, anchor->ty, anchor->tz, anchor->rx, anchor->ry,
        anchor->rz, anchor->sx, anchor->sy, anchor->sz, FILE_MOMO, 0);
    if (part != NULL) {
        model = (ObjSolid *)part->obj_head;
        model->cull = 0;
        model->header.pri = anchor->header.pri;

        part->BSpart_id = 0x9D;
        part->BSlauncher_shots = 0;
        part->BStimer = 0;
        part->hit_flags = HIT_FLAG_HITTABLE;
        part->width = 200;
        part->height = 200;
        part->offset_y = 0;
        part->BSpart_hp = 100;

        balberra_part_attach(part, task, -220.0f, -94.0f, -238.0f);
        balberra_part_place(part);
        boss3d_util_task_anim_set(part, &left_launcher_anim);
    }

    return part;
}

void balberra_left_launcher_main(Task *task, ObjSolid *obj)
{
    balberra_part_place(task);

    if (boss_03_all_work->left_launcher_open) {
        if (boss3d_util_task_anim_play(task, 80.0f) == 0.0f && --task->BStimer <= 0) {
            MARBLE_set_sub(task, task->BSlauncher_shots + 6);

            if (++task->BSlauncher_shots >= 6) {
                task->BSlauncher_shots = 0;
            }

            task->BStimer = 30;
        }
    } else {
        boss3d_util_task_anim_play(task, -80.0f);
    }

    if (balberra_check_part(task)) {
        task->hit_flags = 0;
        obj->AModel = 0;
        task->BStimer = 8;
        boss_03_all_work->left_launcher_broken = 1;
        tsk_chg(balberra_left_launcher_broken);
    }
}

void balberra_left_launcher_broken(Task *task, ObjSolid *obj)
{
    balberra_part_place(task);

    if (--task->BStimer == 0) {
        impact_atk_effect_scatter_create(task, IMPACT_ATK_SCATTER_EXPLOSION, 2.0f, 1.0f, obj->tx,
                                         obj->ty + 30.0f, obj->tz, 140.0f, 100.0f, 30.0f);
        task->BStimer = 16;
    }
}

Task *balberra_main_gun_create(Task *task, unsigned char index)
{
    Task *part;
    ObjSolid *anchor = (ObjSolid *)task->obj_head;
    ObjSolid *model;

    part = tsk_create_model_last_from(task, balberra_main_gun_main, main_gun_specs[index].model,
                                      g_impact_atk_metal_dl, anchor->tx, anchor->ty, anchor->tz,
                                      anchor->rx, anchor->ry, anchor->rz, anchor->sx, anchor->sy,
                                      anchor->sz, FILE_MOMO, 0);
    if (part != NULL) {
        model = (ObjSolid *)part->obj_head;
        model->cull = 0;
        model->header.pri = anchor->header.pri;

        part->BSpart_id = main_gun_specs[index].part_id;
        part->BSmain_gun_idx = index;
        part->BSmain_gun_side = index + 1;
        part->hit_flags = HIT_FLAG_HITTABLE;
        part->width = 50;
        part->height = 100;
        part->offset_y = 0;
        part->BSpart_hp = 50;

        balberra_part_attach(part, task, main_gun_specs[index].offset.x,
                             main_gun_specs[index].offset.y, main_gun_specs[index].offset.z);
        balberra_part_place(part);
    }

    return part;
}

void balberra_main_gun_main(Task *task, ObjSolid *obj)
{
    balberra_part_place(task);

    if (boss_03_all_work->main_guns_fire) {
        balberra_mace_create(task, task->BSmain_gun_idx);
        balberra_main_gun_smoke(task, task->BSmain_gun_idx);
    }

    if (balberra_check_part(task)) {
        task->hit_flags = 0;
        obj->AModel = 0;
        task->BStimer = 80;
        task->BStimer2 = 1;
        boss_03_all_work->main_guns_broken++;
        tsk_chg(balberra_main_gun_broken);
    }
}

void balberra_main_gun_broken(Task *task, ObjSolid *obj)
{
    balberra_part_place(task);

    if (--task->BStimer > 0) {
        if (!(task->BStimer & 7)) {
            impact_atk_effect_scatter_create(task, IMPACT_ATK_SCATTER_EXPLOSION, 1.0f, 0.1f,
                                             obj->tx, obj->ty + 20.0f, obj->tz + 20.0f, 20.0f,
                                             20.0f, 20.0f);
        }
    } else {
        task->BStimer = 0;
    }

    if (--task->BStimer2 == 0) {
        impact_atk_effect_fly_create(task, 3.0f, 0, IMPACT_ATK_FLY_SMOKE_DARK, 1.5f, obj->tx,
                                     obj->ty + 30.0f, obj->tz + 40.0f);
        task->BStimer2 = 16;
    }
}

void balberra_mace_create(Task *task, unsigned char index)
{
    Task *boss = boss3D_all_work->BOSS_MAIN;
    ObjSolid *anchor = (ObjSolid *)boss->obj_head;
    ObjSolid *model = (ObjSolid *)task->obj_head;
    ObjSolid *shot_model;
    Task *shot;
    float x;
    float y;
    float z;

    x = mace_offsets[index].x * anchor->sx;
    y = mace_offsets[index].y * anchor->sy;
    z = mace_offsets[index].z * anchor->sz;
    okutani_rotate_xyz(model->rx, model->ry, model->rz, &x, &y, &z);
    x = anchor->tx + x;
    y = anchor->ty + y;

    z = anchor->tz + z;
    shot = tsk_create_model_last(balberra_mace_fly, ANIME_MODEL(g_momo_dl_19350),
                                 g_impact_atk_decal_dl, x, y, z, 0x8000, 0x8000, 0x8000, model->sx,
                                 model->sy, model->sz, FILE_MOMO, 0);
    if (shot != NULL) {
        impact_atk_effect_fly_create(shot, 0.0f, 0, IMPACT_ATK_FLY_SMOKE_DARK, model->sx * 4.0f, x,
                                     y, z);
        shot_model = (ObjSolid *)shot->obj_head;
        shot_model->header.pri = 5;

        shot->BStimer = 2;
        shot->BSbalberra_shot_idx = index;
        shot->BSvx = mace_specs[index].velocity.x / 25.0;
        shot->BSvy = mace_specs[index].velocity.y / 25.0;
        shot->BSvz = mace_specs[index].velocity.z / 25.0;
        okutani_rotate_xyz(anchor->rx, anchor->ry, anchor->rz, &shot->BSvx, &shot->BSvy,
                           &shot->BSvz);

        shot->hit_flags = HIT_FLAG_HITTABLE | HIT_FLAG_ATK;
        shot->hit_ref = -1;
        shot->hit_kind = HIT_KIND_IMPACT_KOBAN;
        shot->atk_radius = 40;
        shot->atk_offset_y = 0;
        shot->atk_offset_z = 0;
        shot->width = 40;
        shot->height = 80;
        shot->offset_y = -40;
        sd_location_play_solid_range(0x22E, &boss3D_all_work->view, shot_model, 1500.0f);
    }
}

void balberra_main_gun_smoke(Task *task, unsigned char index)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;
    float x;
    float y;
    float z;

    x = smoke_offsets[index].x * model->sx;
    y = smoke_offsets[index].y * model->sy;
    z = smoke_offsets[index].z * model->sz;
    okutani_rotate_xyz(model->rx, model->ry, model->rz, &x, &y, &z);
    x = model->tx + x;
    y = model->ty + y;
    z = model->tz + z;
    impact_atk_effect_fly_create(task, 0.0f, 0, IMPACT_ATK_FLY_EXPLOSION, model->sx, x, y, z);
}

void balberra_mace_fly(Task *task, ObjSolid *obj)
{
    float x;
    float y;
    float z;

    boss3d_util_move(task);

    if (task->BStimer-- < 0) {
        x = 0.0f;
        y = 0.0f;
        z = 10.0f;
        okutani_rotate_xyz(obj->rx, 0, 0, &x, &y, &z);
        okutani_set_vel_to(4.0f, x, y, z, task);
        impact_atk_effect_fly_create(task, 0.0f, 0, IMPACT_ATK_FLY_SMOKE_GRAY, obj->sx, obj->tx,
                                     obj->ty, obj->tz);
        tsk_chg(balberra_mace_fall);
    } else {
        balberra_mace_hit(task);
    }
}

void balberra_mace_fall(Task *task, ObjSolid *obj)
{
    boss3d_util_move(task);

    if (task->BSvz < 0.0f && --task->BStimer < 0) {
        tsk_kill_self();
        return;
    }

    if (obj->tz > 0.0f) {
        tsk_kill_self();
    } else {
        balberra_mace_hit(task);
    }
}

void balberra_mace_hit(Task *task)
{
    ObjSolid *head = (ObjSolid *)task->obj_head;

    if (boss3d_util_get_hit_2(task) != NULL || boss3d_util_get_boss_dmg(task) != 0) {
        if (boss3d_util_get_hit_kind(task) >= HIT_KIND_IMPACT_PUNCH) {
            boss3d_util_add_money(10);
            boss3d_util_ryo_create(10, head->tx, head->ty, head->tz);
        }

        sd_location_play_solid_range(0x106, &boss3D_all_work->view, head, 1500.0f);
        boss3d_battle_add_gauge(4);
        impact_atk_explosion_set(task, head->sx * 3.0f, head->tx, head->ty, head->tz, 0.0f, 0.0f,
                                 0.0f);
    }
}

void MARBLE_set_sub(Task *task, unsigned char index)
{
    Vec3f *point = &marble_offsets[index];
    Gfx *list;
    ObjSolid *model = (ObjSolid *)task->obj_head;
    ObjSolid *shot_model;
    Task *shot;
    float x;
    float y;
    float z;

    PRINTF(("MARBLE_set_sub data = %d\n", index));

    x = point->x * model->sx;
    y = point->y * model->sy;
    z = point->z * model->sz;
    okutani_rotate_xyz(model->rx, model->ry, model->rz, &x, &y, &z);
    x = model->tx + x;
    y = model->ty + y;
    z = model->tz + z;

    list = g_impact_atk_decal_dl;
    shot = tsk_create_model_last(balberra_marble_main, marble_models[index], list, x, y, z, 0x8000,
                                 0x8000, 0x8000, model->sx / 2, model->sy / 2, model->sz / 2,
                                 FILE_MARBLE, 0);
    if (shot != NULL) {
        impact_atk_effect_fly_create(shot, 0.0f, 0, IMPACT_ATK_FLY_SMOKE_WHITE, model->sx, x, y, z);
        shot_model = (ObjSolid *)shot->obj_head;
        shot_model->header.pri = 5;
        shot->BSbalberra_shot_idx = index;
        okutani_set_vel_to(marble_speeds[index], 0.0f, 0.0f, 10.0f, shot);

        shot->hit_flags = HIT_FLAG_HITTABLE | HIT_FLAG_ATK;
        shot->hit_ref = -1;
        shot->hit_kind = HIT_KIND_IMPACT_KOBAN;
        shot->atk_radius = 40;
        shot->atk_offset_y = 0;
        shot->atk_offset_z = 0;
        shot->width = 40;
        shot->height = 80;
        shot->offset_y = -40;
        sd_location_play_solid_range(0x22E, &boss3D_all_work->view, shot_model, 1500.0f);
    }
}

void balberra_marble_main(Task *task, ObjSolid *obj)
{
    ObjSolid *model = obj;
    Task *hit;
    Boss3dControls *state = &boss3D_all_work->controls;

    boss3d_util_move(task);

    if (model->tz > 0.0f) {
        tsk_kill_self();
        return;
    }

    if (boss3d_util_get_hit_2(task) != NULL || boss3d_util_get_boss_dmg(task) != 0) {
        if (boss3d_util_get_hit_kind(task) >= HIT_KIND_IMPACT_PUNCH) {
            boss3d_util_add_money(5);
            boss3d_util_ryo_create(5, model->tx, model->ty, model->tz);
        }

        hit = boss3d_util_get_hit_2(task);
        if (hit == boss3D_all_work->impact_task) {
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

void balberra_part_attach(Task *part, Task *owner, float x, float y, float z)
{
    ObjSolid *anchor = (ObjSolid *)owner->obj_head;

    part->BSpart_owner = owner;
    part->BSpart_anchor = anchor;
    part->BSpart_x = x;
    part->BSpart_y = y;
    part->BSpart_z = z;
    part->BSpart_flash = 0;
}

void balberra_part_place(Task *task)
{
    Vec3f *offset = (Vec3f *)&task->BSpart_x;
    ObjSolid *anchor = task->BSpart_anchor;
    ObjSolid *model = (ObjSolid *)task->obj_head;
    float x;
    float y;
    float z;

    x = offset->x * anchor->sx;
    y = offset->y * anchor->sy;
    z = offset->z * anchor->sz;
    okutani_rotate_xyz(anchor->rx, anchor->ry, anchor->rz, &x, &y, &z);

    model->tx = anchor->tx + x;
    model->ty = anchor->ty + y;
    model->tz = anchor->tz + z;
    model->header.pri = anchor->header.pri;
    model->rx = anchor->rx;
    model->ry = anchor->ry;
    model->rz = anchor->rz;
    model->sx = anchor->sx;
    model->sy = anchor->sy;
    model->sz = anchor->sz;
}

int balberra_check(Task *task)
{
    Boss3d *work = boss3D_all_work;
    Task *boss = task;
    ObjSolid *model;
    Boss3dControls *state = &boss3D_all_work->controls;
    Task *effect;

    model = (ObjSolid *)task->obj_head;

    if (boss_03_all_work->halves_closed != 3) {
        if (boss->BSpart_flash != 0) {
            boss->BSpart_flash--;
            if (boss->BSpart_flash & 2) {
                model->init_glist = g_impact_atk_metal_dl;
            } else {
                model->init_glist = g_impact_atk_shine_gold_dl;
            }

            if (boss->BSpart_flash >= 39) {
                balberra_set_guard_hurt(boss);
            } else {
                balberra_set_guard(boss);
            }
        } else {
            balberra_set_guard(boss);
            boss->BSpart_flash = 0;
            model->init_glist = g_impact_atk_metal_dl;
        }
    } else {
        balberra_set_guard_demo(boss);
        boss->BSpart_flash = 0;
        model->init_glist = g_impact_atk_metal_dl;
    }

    if (balberra_part_hit(boss) == HIT_KIND_IMPACT_NGA_HOU) {
        tsk_chg(balberra_nga_hit_start);
        work->status.boss_hp = boss->BSpart_hp;
        return 0;
    }

    if (boss_03_all_work->stunned == 1) {
        tsk_chg(boss3D_MOMO_nga_dmg1_tsk);
        boss_03_all_work->stunned |= 0x50;
        return 0;
    }

    if (state->busy[IMPACT_BUSY_NGA_HOU] == 5 && boss_03_all_work->stunned == 0) {
        tsk_chg(balberra_nga_shake);
        boss_03_all_work->stunned |= 0x50;
        return 0;
    }

    work->status.boss_hp = boss->BSpart_hp;

    if (boss->BSpart_hp == 0) {
        model->init_glist = g_impact_atk_metal_dl;
        boss->BStimer = 80;

        effect = impact_atk_explosion_create(task, 3.0f, model->tx, model->ty, model->tz, 0.0f,
                                             0.0f, 0.0f);
        if (effect != NULL) {
            boss3d_util_attach_offset(effect, task, 0.0f, 0.0f, 200.0f);
        }

        effect = impact_atk_explosion_create(task, 3.0f, model->tx, model->ty, model->tz, 0.0f,
                                             0.0f, 0.0f);
        if (effect != NULL) {
            boss3d_util_attach_offset(effect, task, 0.0f, 100.0f, 220.0f);
        }

        effect = impact_atk_explosion_create(task, 3.0f, model->tx, model->ty, model->tz, 0.0f,
                                             0.0f, 0.0f);
        if (effect != NULL) {
            boss3d_util_attach_offset(effect, task, 0.0f, 200.0f, 240.0f);
        }

        effect = impact_atk_explosion_create(task, 3.0f, model->tx, model->ty, model->tz, 0.0f,
                                             0.0f, 0.0f);
        if (effect != NULL) {
            boss3d_util_attach_offset(effect, task, 0.0f, 300.0f, 260.0f);
        }

        effect = impact_atk_explosion_create(task, 3.0f, model->tx, model->ty, model->tz, 0.0f,
                                             0.0f, 0.0f);
        if (effect != NULL) {
            boss3d_util_attach_offset(effect, task, 0.0f, 400.0f, 250.0f);
        }

        tsk_chg_for(task, balberra_defeat_start);
        return 1;
    }

    return 0;
}

int balberra_check_part(Task *task)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    if (task->BSpart_flash != 0) {
        task->BSpart_flash--;
        if (task->BSpart_flash & 2) {
            model->init_glist = g_impact_atk_metal_dl;
        } else {
            model->init_glist = g_impact_atk_shine_dl;
        }

        if (task->BSpart_flash >= 39) {
            balberra_set_guard_part_hurt(task);
        } else {
            balberra_set_guard_part(task);
        }
    } else {
        balberra_set_guard_part(task);
        task->BSpart_flash = 0;
        model->init_glist = g_impact_atk_metal_dl;
    }

    if (balberra_part_hit(task) == HIT_KIND_IMPACT_NGA_HOU) {
        boss_03_all_work->stunned = 1;
    }

    if (task->BSpart_hp == 0) {
        impact_atk_explosion_create(task, 2.0f, model->tx, model->ty + 20.0f, model->tz, 0.0f, 0.0f,
                                    0.0f);
        sd_location_play_solid_range(0x106, &boss3D_all_work->view, model, 1500.0f);
        return 1;
    }

    return 0;
}

unsigned char balberra_part_hit(Task *task)
{
    Task *hit;
    int at_kind = task->BSguard_flags;

    hit = task->hit_by;

    if (at_kind & BOSS3D_GUARD_ALL) {
        hit = NULL;
    }

    if (hit != NULL) {
        switch (hit->hit_kind) {
            case HIT_KIND_IMPACT_KOBAN:
            case HIT_KIND_IMPACT_MISSILE:
            case HIT_KIND_IMPACT_PUNCH:
            case HIT_KIND_IMPACT_HARD_PUNCH:
            case HIT_KIND_IMPACT_RUSH:
            case HIT_KIND_IMPACT_KICK:
            case HIT_KIND_IMPACT_PIPE_SWING:
            case HIT_KIND_IMPACT_PIPE_HEAD:
            case HIT_KIND_IMPACT_NGA_HOU_BURST:
                task->BSpart_flash = 40;
                break;
            case 100:
                boss3d_util_clear_hit_by(task);
                return 0;
            case HIT_KIND_IMPACT_NGA_HOU:
                task->BSpart_flash = 200;
                break;
        }

        task->BSpart_hp -= boss3d_util_get_boss_dmg(task);

        if (task->BSpart_hp <= 0) {
            task->BSpart_hp = 0;
        }

        boss3d_util_clear_hit_by(task);
        return hit->hit_kind;
    }

    boss3d_util_clear_hit_by(task);
    return 0;
}

void balberra_set_guard(Task *task)
{
    task->BSguard_flags = BOSS3D_GUARD_PIPE_HOOK | BOSS3D_GUARD_KOBAN_BURST;
}

void balberra_set_guard_hurt(Task *task)
{
    task->BSguard_flags = BOSS3D_GUARD_PIPE_HOOK | BOSS3D_GUARD_KOBAN | BOSS3D_GUARD_PIPE_HEAD
                        | BOSS3D_GUARD_KOBAN_BURST;
}

void balberra_set_guard_demo(Task *task)
{
    task->BSguard_flags = BOSS3D_GUARD_PIPE_HOOK | BOSS3D_GUARD_KOBAN_BURST | BOSS3D_GUARD_ALL;
}

void balberra_set_guard_part(Task *task)
{
    task->BSguard_flags = BOSS3D_GUARD_PIPE_HOOK | BOSS3D_GUARD_KOBAN_BURST
                        | BOSS3D_GUARD_NGA_HOU_PART | BOSS3D_GUARD_NGA_HOU;
}

void balberra_set_guard_part_hurt(Task *task)
{
    task->BSguard_flags = BOSS3D_GUARD_PIPE_HOOK | BOSS3D_GUARD_KOBAN | BOSS3D_GUARD_PIPE_HEAD
                        | BOSS3D_GUARD_KOBAN_BURST | BOSS3D_GUARD_NGA_HOU_PART
                        | BOSS3D_GUARD_NGA_HOU;
}

void balberra_stop_attacks(void)
{
    boss_03_all_work->main_guns_fire = 0;
    boss_03_all_work->left_launcher_open = 0;
    boss_03_all_work->right_launcher_open = 0;
    boss_03_all_work->bottom_launcher_open = 0;
    boss_03_all_work->boss_03_MOMO_TAME_FIRE = 0;
    boss_03_all_work->small_peach_mode = 2;
}

int balberra_smoke(Task *task, float spread, float scale)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    if (--task->BStimer > 0) {
        if (!(task->BStimer & 7)) {
            impact_atk_effect_scatter_create(task, IMPACT_ATK_SCATTER_EXPLOSION, scale, 0.1f,
                                             model->tx, model->ty, model->tz, spread, spread,
                                             spread);
        }

        return 0;
    }

    task->BStimer = 0;
    return 1;
}
