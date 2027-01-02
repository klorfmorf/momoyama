/*
 * Author: Tomoharu Okutani
 */

#include "boss3d/boss3d_battle.h"
#include "math_types.h"
#include "boss3d/boss3d.h"
#include "boss3d/boss3d_bg.h"
#include "boss3d/boss3d_congrats.h"
#include "boss3d/boss3d_demo_keys.h"
#include "boss3d/boss3d_imgs.h"
#include "boss3d/boss3d_util.h"
#include "boss3d/boss3d_vram.h"
#include "boss3d/impact_atk.h"
#include "boss3d/kashiwagi.h"
#include "boss3d/momo.h"
#include "boss3d/momo_objs.h"
#include "boss3d/taisanba.h"
#include "boss3d/taisanba_objs.h"
#include "sys/amem.h"
#include "sys/anime.h"
#include "sys/demo.h"
#include "sys/joypad.h"
#include "sys/obj.h"
#include "sys/okutani.h"
#include "sys/ripple.h"
#include "sys/scenario.h"
#include "sys/sd_main.h"
#include "sys/solid_atari.h"
#include "sys/stage.h"
#include "sys/sys.h"
#include "sys/trig.h"
#include "sys/tsk.h"
#include "sys/vpak.h"
#include "sys/warp.h"
#include "sys/wave_uty.h"
#include "sys/yamamoto.h"
#include "waves/enums.h"
#include "gfx/boss3d_uni/boss3d_uni.h"
#include "gfx/impact_bust/impact_bust.h"
#include "gfx/stage_road/stage_road.h"
#include "gfx/stage_sea/stage_sea.h"

// clang-format off

// <<<<< data >>>>>
unsigned short g_boss3d_battle_waves_congratulations[5] = {
    WAVE_BOSS3D_UNI, WAVE_HAIKEI_CONGRATULATIONS, WAVE_LOGO, WAVE_SC_BOSSNAME_TLB, 0,
};

unsigned short g_boss3d_battle_waves_kashiwagi[14] = {
    WAVE_BOSS3D_UNI, WAVE_KSMOKE, WAVE_BSPARK, WAVE_BURST, WAVE_KASHIWAGI, WAVE_STAGE_ROAD,
    WAVE_HAIKEI_SUNSET, WAVE_SC_BOSSNAME_TLB, WAVE_ROCK, WAVE_IMPACT_BUST, WAVE_KIRAKIRA, WAVE_LOGO,
    WAVE_RYO, 0,
};

unsigned short g_boss3d_battle_waves_taisanba[16] = {
    WAVE_BOSS3D_UNI, WAVE_KSMOKE, WAVE_BSPARK, WAVE_BURST, WAVE_SPRAY, WAVE_TAISANBA, WAVE_MARBLE,
    WAVE_STAGE_SEA, WAVE_HAIKEI_SKY, WAVE_SC_BOSSNAME_TLB, WAVE_ROCK, WAVE_IMPACT_BUST,
    WAVE_KIRAKIRA, WAVE_LOGO, WAVE_RYO, 0,
};

unsigned short g_boss3d_battle_waves_momo[22] = {
    WAVE_BOSS3D_UNI, WAVE_KSMOKE, WAVE_BSPARK, WAVE_BURST, WAVE_MOMO, WAVE_MOMO_EF, WAVE_MARBLE,
    WAVE_IMPACT_GLOW, WAVE_HAIKEI_SPACE, WAVE_SC_BOSSNAME_TLB, WAVE_SC_IMPACT_TLB, WAVE_SC_FACE_DANSHIN,
    WAVE_SC_FACE_RANKO, WAVE_SC_FACE_PLAYER, WAVE_ROCK, WAVE_IMPACT_BUST, WAVE_KIRAKIRA, WAVE_LOGO,
    WAVE_LBALL,
    WAVE_IMPACT, WAVE_RYO, 0,
};

unsigned short *g_boss3d_battle_room_waves[5] = {
    g_boss3d_battle_waves_congratulations,
    g_boss3d_battle_waves_kashiwagi,
    g_boss3d_battle_waves_taisanba,
    g_boss3d_battle_waves_momo,
    g_boss3d_battle_waves_momo,
};

unsigned short g_boss3d_battle_waves_staff_roll[9] = {
    WAVE_BOSS3D_UNI, WAVE_KSMOKE, WAVE_BSPARK, WAVE_SPRAY, WAVE_TAISANBA, WAVE_STAGE_SEA,
    WAVE_HAIKEI_SKY, WAVE_SC_BOSSNAME_TLB, 0,
};

Boss3dStatus g_boss3d_battle_status_init = {
    NULL, 0.0f, 0.0f, NULL, 0.0f, 0.0f, NULL, NULL, NULL, 0, NULL, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL, 64, 200, 500, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 78.0f, 0.0f, { 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0 }, { 255, 255, 255 }, { 0 },
};

Vp g_boss3d_battle_viewport = { { { 640, 480, 511, 0 }, { 640, 480, 511, 0 } } };

AnimeCamera g_boss3d_battle_cam_init = {
    { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, -10.0f }, 0, 5120, 11.0f, 2710.0f, { 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f },
    32, 32, 0, 0, &g_boss3d_battle_viewport, 3, 0, 0, 320, 240, -160.0f, -120.0f, 160.0f, 120.0f,
};

AnimeLight g_boss3d_battle_light_init = { { 100, 100, 100 }, { 255, 255, 255 } };

AnimeLight g_boss3d_battle_light_sunset = { { 30, 30, 30 }, { 255, 173, 104 } };

AnimeLight g_boss3d_battle_light_sky = { { -30, 30, 30 }, { 255, 255, 255 } };

AnimeLight g_boss3d_battle_light_space = { { 30, 30, 30 }, { 255, 255, 255 } };

AnimeLight g_boss3d_battle_win_light_0 = { { 62, -16, -48 }, { 255, 255, 255 } };

AnimeLight g_boss3d_battle_win_light_2 = { { 10, -20, -30 }, { 255, 255, 255 } };

AnimeAmbient g_boss3d_battle_ambient0 = { { 80, 80, 80 }, 1 };

AnimeAmbient g_boss3d_battle_ambient1 = { { 48, 48, 48 }, 1 };

AnimeAmbient g_boss3d_battle_win_ambient = { { 0, 0, 0 }, 1 };

Boss3dControls g_boss3d_battle_controls_init = {
    0, 0, 0, 0, 0, 0, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0, 0 }, 0, 0, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, 0, 0, 0, 0,
    0, 0, { 0, 0, 0 }, 0, 0, 0, 0, 0, 0, { 0, 0, 0, 0 }, NULL,
};

Boss3dStage g_boss3d_battle_stage_init = {
    { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0, 0, { NULL, NULL, NULL }, NULL, NULL, { 0, 0, 0, 0 },
};

Boss3dFill g_boss3d_battle_fill_init = { 0, 200, 0, 0, 0, 0, 7 };

// <<<<< bss >>>>>
Boss3d *boss3D_all_work;
int     g_boss3d_battle_debug_cam;
int     g_boss3d_battle_debug_dist;
// clang-format on

void boss3d_battle_staff_roll_init(Task *task, ObjSolid *obj)
{
    osViSetSpecialFeatures(OS_VI_DITHER_FILTER_ON);
    wave_uty_init();
    PRINTF(("3D BOSS SYSTEM START\n"));
    tsk_chg(boss3d_battle_staff_roll_load);
}

void boss3d_battle_staff_roll_load(Task *task, ObjSolid *obj)
{
    if (wave_uty_load_step(g_boss3d_battle_waves_staff_roll)) {
        PRINTF(("WAVE SYSTEM END\n"));
        g_sys->disable_graphics_tasks = 0;
        tsk_chg(boss3d_battle_init);
    }
}

void boss3d_battle_init(Task *task, ObjSolid *obj)
{
    Boss3d *work;
    Boss3dStatus *status;
    Boss3dControls *controls;
    AnimeCamera *camera;
    AnimeLight *lights;
    AnimeLight *light_goals;
    AnimeAmbient *ambient;
    AnimeAmbient *ambient_goals;
    Boss3dStage *stage;
    Boss3dFill *fill;
    unsigned short *waves;
    AmemBlock *heap;
    Task *room;
    Task *scene;

    g_boss3d_battle_debug_cam = 0;

    if (g_sys->demo_mode != DEMO_MODE_STAFF_ROLL) {
        osViSetSpecialFeatures(OS_VI_DITHER_FILTER_ON);
        wave_uty_init();
        SdSet2(SD_ALL_OFF);
        waves = g_boss3d_battle_room_waves[g_sys->stage_nai_no];
        wave_uty_load_list(waves);
        anime_set_default_ambient(0x80, 0x80, 0x80);
    }

    heap = g_sys->memory_blocks;
    work = (Boss3d *)amem_alloc(heap, sizeof(Boss3d));
    if (work == NULL) {
        tsk_kill_self_and_children();
        return;
    }

    boss3D_all_work = work;
    boss3d_vram_clear();
    cube_all_work = NULL;
    status = &boss3D_all_work->status;
    *status = g_boss3d_battle_status_init;
    controls = &boss3D_all_work->controls;
    *controls = g_boss3d_battle_controls_init;
    camera = &boss3D_all_work->view;
    *camera = g_boss3d_battle_cam_init;
    lights = boss3D_all_work->lights;
    lights[0] = lights[1] = lights[2] = lights[3] = g_boss3d_battle_light_init;
    light_goals = boss3D_all_work->light_goals;
    light_goals[0] = light_goals[1] = light_goals[2] = light_goals[3] = g_boss3d_battle_light_init;

    ambient = boss3D_all_work->ambients;
    ambient[0] = g_boss3d_battle_ambient0;
    ambient[1] = g_boss3d_battle_ambient1;

    ambient_goals = boss3D_all_work->ambient_goals;
    ambient_goals[0] = g_boss3d_battle_ambient0;
    ambient_goals[1] = g_boss3d_battle_ambient1;

    stage = &boss3D_all_work->stage;
    *stage = g_boss3d_battle_stage_init;
    fill = &boss3D_all_work->fill;
    *fill = g_boss3d_battle_fill_init;

    work->system_task = task;
    work->scene_task = NULL;
    work->stage_task = NULL;
    work->effect_task = NULL;
    work->impact_task = NULL;
    work->hit_task = NULL;
    work->BOSS_MAIN = NULL;
    work->demo_task = NULL;
    work->bubble_task = NULL;
    work->boss_model = NULL;
    work->port = 0;
    work->port2 = 0;
    work->demo_lock = 0;
    work->demo_phase = 0;
    work->in_demo = 0;
    work->lights_set = 0;
    work->result = 0;
    work->no_damage = 0;
    work->transformed = 0;
    work->unk_2c7 = 0;
    work->frame = 0;
    work->letterbox_x0 = 10;
    work->letterbox_y0 = 14;
    work->letterbox_x1 = 310;
    work->letterbox_y1 = 224;
    work->letterbox_y1_limit = 224;

    if (g_stats.pl_count >= 2) {
        if (g_sys->controller[1].btn_held_down & START_BUTTON) {
            work->port = 1;
            work->port2 = 0;
        } else {
            work->port = 0;
            work->port2 = 1;
        }
    } else {
        work->port = 0;
        work->port2 = 0;
    }

    g_sys->retraces_per_game_step = 1;
    g_sys->layers[6].sort_flags &= LAYER_SORT_REVERSE;

    if (g_sys->demo_mode == DEMO_MODE_STAFF_ROLL) {
        joypad_clear_demo_keys();
        g_okutani_rand_state[0] = 0;
        g_save.inpact_oil = 400;
        g_save.inpact_money = 200;
        joypad_set_demo_keys(0, g_boss3d_demo_keys_staff_roll);
        connect_magicfix();
    } else if (g_sys->demo_mode != DEMO_MODE_OFF) {
        joypad_clear_demo_keys();
        g_okutani_rand_state[0] = 0;
        g_save.inpact_oil = 400;
        g_save.inpact_money = 200;
        joypad_set_demo_keys(0, g_boss3d_demo_keys);
    } else {
        joypad_clear_demo_keys();
    }

    if (g_sys->stage_group == STAGE_GROUP_BOSS3D) {
        status->oil = g_save.inpact_oil;
        status->money = g_save.inpact_money;
    } else if (g_sys->stage_nai_no == BOSS3D_ROOM_KASHIWAGI) {
        status->oil = 500;
        status->money = 200;
        g_save.inpact_oil = 500;
        g_save.inpact_money = 200;
    } else {
        status->oil = g_save.inpact_oil;
        status->money = g_save.inpact_money;
    }

    tsk_create_last(boss3d_battle_cam_init, 0);
    tsk_create_last(scenario_task_init, 0);
    scene = tsk_create_last(boss3d_battle_cockpit_init, 0);
    work->scene_task = scene;
    room = tsk_create_last(boss3d_battle_stage_init, 0);
    work->stage_task = room;
    tsk_create_last(boss3d_battle_check_hits, 0);

    switch (g_sys->stage_nai_no) {
        case BOSS3D_ROOM_CONGRATULATIONS:
            boss3d_congrats_start();
            break;
        case BOSS3D_ROOM_KASHIWAGI:
            kashiwagi_intro_start();
            break;
        case BOSS3D_ROOM_TAISANBA:
            taisanba_objs_intro_start();
            break;
        case BOSS3D_ROOM_BALBERRA:
            ZUKA_DEMO_set();
            break;
        case BOSS3D_ROOM_MOMO:
            momo_objs_intro_start();
            break;
    }

    tsk_create_last(boss3d_battle_fill_init, 0);
    tsk_chg(boss3d_battle_main);
}

void boss3d_battle_main(Task *task, ObjSolid *obj)
{
    okutani_rand(4535);
    boss3D_all_work->frame++;

    if (boss3D_all_work->demo_lock) {
        return;
    }

    if (boss3D_all_work->result == 1) {
        switch (g_sys->stage_nai_no) {
            case BOSS3D_ROOM_CONGRATULATIONS:
                break;
            case BOSS3D_ROOM_KASHIWAGI:
                kashiwagi_defeat_demo_start();
                tsk_chg(boss3d_battle_wait_result);
                break;
            case BOSS3D_ROOM_TAISANBA:
                taisanba_objs_defeat_demo_start();
                tsk_chg(boss3d_battle_wait_result);
                break;
            case BOSS3D_ROOM_BALBERRA:
                momo_objs_balberra_defeat_demo_start();
                tsk_chg(boss3d_battle_wait_result);
                break;
            case BOSS3D_ROOM_MOMO:
                momo_objs_defeat_demo_start();
                tsk_chg(boss3d_battle_wait_result);
                break;
        }
    }

    if (boss3D_all_work->result == 2) {
        switch (g_sys->stage_nai_no) {
            case BOSS3D_ROOM_CONGRATULATIONS:
                break;
            case BOSS3D_ROOM_KASHIWAGI:
                kashiwagi_victory_demo_start();
                tsk_chg(boss3d_battle_wait_result);
                break;
            case BOSS3D_ROOM_TAISANBA:
                taisanba_objs_victory_demo_start();
                tsk_chg(boss3d_battle_wait_result);
                break;
            case BOSS3D_ROOM_BALBERRA:
                momo_objs_balberra_victory_demo_start();
                tsk_chg(boss3d_battle_wait_result);
                break;
            case BOSS3D_ROOM_MOMO:
                momo_objs_victory_demo_start();
                tsk_chg(boss3d_battle_wait_result);
                break;
        }
    }
}

void boss3d_battle_wait_result(Task *task, ObjSolid *obj)
{
    if (boss3D_all_work->result == 0) {
        tsk_chg(boss3d_battle_main);
    }

    okutani_rand(4535);
    boss3D_all_work->frame++;
}

void boss3d_battle_nop(Task *task, ObjSolid *obj) {}

void boss3d_battle_cam_init(Task *task, ObjSolid *obj)
{
    AnimeCamera *camera = &boss3D_all_work->view;
    ObjSolid *model = okutani_add_solid(task, (unsigned int)camera + ANIME_KIND_CAMERA, NULL, 0.0f,
                                        0.0f, 0.0f, 0, 0, 0, 1.0f, 1.0f, 1.0f, 0, 0);

    boss3d_battle_clear_screen(task);
    model->header.pri = 0;
    tsk_chg(boss3d_battle_cam_main);
}

void boss3d_battle_cam_main(Task *task, ObjSolid *obj)
{
    Boss3d *all = boss3D_all_work;
    Boss3dControls *state = &boss3D_all_work->controls;
    float dist;
    float step_x;
    float step_y;
    AnimeCamera *camera = &boss3D_all_work->view;
    Boss3dStatus *status = &boss3D_all_work->status;

    boss3d_battle_clear_screen(task);

    if (boss3D_all_work->demo_lock) {
        return;
    }

    if (g_boss3d_battle_debug_cam == 0) {
        if (status->impact_model != NULL) {
            status->impact_model->AModel = ANIME_MODEL(g_boss3d_uni_dl_8F50);
            all->in_demo = 0;
        }

        if (boss3D_all_work->boss_model != NULL && status->impact_model != NULL) {
            dist = okutani_solid_dist_xz(boss3D_all_work->boss_model, status->impact_model);
        } else {
            dist = 440.0f;
        }

        if (dist < 160.0f) {
            dist = 160.0f;
        }

        dist = (dist - 160.0f) / 10.0f + 50.0f;
        if (status->fov < dist) {
            status->fov += 2.0;

            if (status->fov >= dist) {
                status->fov = dist;
            }
        }

        if (status->fov > dist) {
            status->fov -= 2.0;

            if (status->fov <= dist) {
                status->fov = dist;
            }
        }

        if (status->fov > 78.0f) {
            status->fov = 78.0f;
        }
        if (status->fov < 50.0f) {
            status->fov = 50.0f;
        }

        camera->fovy = (status->fov + status->fov_kick) * 64.0f;

        if (!(state->busy[IMPACT_BUSY_KICK] | state->busy[IMPACT_BUSY_RUSH])) {
            if (status->fov_kick < 0.0) {
                status->fov_kick += 1.0;

                if (status->fov_kick >= 0.0) {
                    status->fov_kick = 0.0f;
                }
            }

            if (status->fov_kick > 0.0) {
                status->fov_kick -= 1.0;

                if (status->fov_kick <= 0.0) {
                    status->fov_kick = 0.0f;
                }
            }
        }

        step_x = (status->aim_yaw - status->cam_yaw) / 15.0;
        step_y = (status->aim_pitch - status->cam_pitch) / 15.0;
        status->cam_yaw += step_x;
        status->cam_pitch += step_y;

        if (status->cam_yaw > 70.0) {
            status->cam_yaw = 70.0f;
        }
        if (status->cam_yaw < -70.0) {
            status->cam_yaw = -70.0f;
        }
        if (status->cam_pitch > 19.0) {
            status->cam_pitch = 19.0f;
        }
        if (status->cam_pitch < -16.0) {
            status->cam_pitch = -16.0f;
        }

        status->cam_y = __sinf(status->cam_pitch * M_PI / 180.0) * -100.0;
        status->cam_z = __cosf(status->cam_pitch * M_PI / 180.0) * -100.0;
        status->cam_x = __sinf(status->cam_yaw * M_PI / 180.0) * status->cam_z;
        status->cam_z = __cosf(status->cam_yaw * M_PI / 180.0) * status->cam_z;

        camera->at.x = status->cam_x;
        camera->at.y = status->cam_y;
        camera->at.z = status->cam_z;
        camera->eye.x = 0.0f;
        camera->eye.y = 0.0f;
        camera->eye.z = 0.0f;
    } else {
        if (g_sys->controller[3].btn_held_down & U_JPAD) {
            g_boss3d_battle_debug_dist -= 2.0;
        }
        if (g_sys->controller[3].btn_held_down & D_JPAD) {
            g_boss3d_battle_debug_dist += 2.0;
        }
        if (g_boss3d_battle_debug_dist > 2000) {
            g_boss3d_battle_debug_dist = 2000;
        }
        if (g_boss3d_battle_debug_dist < 100) {
            g_boss3d_battle_debug_dist = 100;
        }

        camera->fovy = 0xA00;
        step_x = g_sys->controller[3].stick_raw_x / 60.0f;
        step_y = g_sys->controller[3].stick_raw_y / 60.0f;

        status->cam_yaw += step_x;
        status->cam_pitch += step_y;
        status->cam_y = __sinf(status->cam_pitch * M_PI / 180.0) * g_boss3d_battle_debug_dist;
        status->cam_z = __cosf(status->cam_pitch * M_PI / 180.0) * g_boss3d_battle_debug_dist;
        status->cam_x = __sinf(status->cam_yaw * M_PI / 180.0) * status->cam_z;
        status->cam_z = __cosf(status->cam_yaw * M_PI / 180.0) * status->cam_z;

        camera->at.x = 0.0f;
        camera->at.y = 0.0f;
        camera->at.z = 0.0f;
        camera->eye.x = status->cam_x;
        camera->eye.y = status->cam_y;
        camera->eye.z = status->cam_z;
    }
}

void boss3d_battle_cockpit_init(Task *task, ObjSolid *obj)
{
    Boss3d *all = boss3D_all_work;
    Boss3dStatus *status = &boss3D_all_work->status;
    AnimeLight *lights = boss3D_all_work->lights;
    AnimeLight *goals = boss3D_all_work->light_goals;
    AnimeAmbient *ambient = boss3D_all_work->ambients;
    ObjSolid *model;

    if (all->in_demo) {
        return;
    }

    model =
        okutani_add_solid(task, (unsigned int)ambient + ANIME_KIND_AMBIENT, g_impact_atk_decal_dl,
                          0.0f, 0.0f, 0.0f, 0, 0, 0, 1.0f, 1.0f, 1.0f, 0, 0);
    model->header.pri = 9;
    model = okutani_add_solid(task, (unsigned int)lights + ANIME_KIND_LIGHT, g_impact_atk_decal_dl,
                              0.0f, 0.0f, 0.0f, 0, 0, 0, 1.0f, 1.0f, 1.0f, 0, 0);
    model->header.pri = 9;

    lights->col[0] = goals->col[0] = status->light_color[0];
    lights->col[1] = goals->col[1] = status->light_color[1];
    lights->col[2] = goals->col[2] = status->light_color[2];

    all->impact_task = tsk_create_model_last(
        boss3d_battle_cockpit_model_init, ANIME_MODEL(g_boss3d_uni_dl_8F50),
        g_impact_atk_tex_edge_dl, 0.0f, 0.0f, 7.0f, 0, 0, 0, 0.2f, 0.2f, 0.2f, WAVE_BOSS3D_UNI, 0);
    status->impact_task = all->impact_task;
    model = (ObjSolid *)status->impact_task->obj_head;
    status->impact_model = model;
    model->header.pri = 10;
    tsk_chg(boss3d_battle_cockpit_enter);
}

void boss3d_battle_cockpit_enter(Task *task, ObjSolid *obj)
{
    ObjSolid *model;
    Task *impact;
    Boss3d *work = boss3D_all_work;
    Task *second;

    if (boss3D_all_work->in_demo) {
        return;
    }

    impact = work->status.impact_task;
    impact->BSvx = 0.0f;
    impact->BSvy = 0.0f;
    impact->BSvz = -0.2f;
    boss3d_util_move(impact);
    model = work->status.impact_model;
    model->hidden = 0;

    if (model->tz <= -1.2) {
        model->tz = -1.2f;

        if (work->status.sight2_task == NULL) {
            work->status.sight_task = tsk_create_model_last(
                boss3d_battle_sight_init, ANIME_MODEL(g_boss3d_uni_dl_A1E0), g_impact_atk_scene_dl,
                0.0f, 0.0f, 0.0f, 0, 0, 0, 0.2f, 0.2f, 0.2f, WAVE_BOSS3D_UNI, 0);
        }

        second = work->status.sight_task;

        if (g_stats.pl_count == 2 && work->status.sight2_task == NULL) {
            second = tsk_create_model_last(
                boss3d_battle_sight2_init, ANIME_MODEL(g_boss3d_uni_dl_A2B0), g_impact_atk_scene_dl,
                0.0f, 0.0f, 0.0f, 0, 0, 0, 0.2f, 0.2f, 0.2f, WAVE_BOSS3D_UNI, 0);
        }

        work->status.sight2_task = second;
        boss3D_all_work->demo_lock = 0;
        tsk_chg(boss3d_battle_cockpit_main);
    }

    boss3d_battle_set_scissor(task);
}

void boss3d_battle_cockpit_main(Task *task, ObjSolid *obj)
{
    static int light_angle = 0;
    Boss3d *all = boss3D_all_work;
    Boss3dStatus *status = &boss3D_all_work->status;
    ObjSolid *model0 = NULL;
    ObjSolid *model_c = NULL;
    AnimeAmbient *ambient;
    AnimeLight *lights;
    AnimeLight *goals;

    lights = all->lights;
    goals = all->light_goals;
    ambient = all->ambients;

    if (status->sight_task != NULL) {
        model0 = (ObjSolid *)status->sight_task->obj_head;
    }
    if (status->sight2_task != NULL) {
        model_c = (ObjSolid *)status->sight2_task->obj_head;
    }

    boss3d_battle_set_scissor(task);

    if (all->in_demo) {
        status->impact_model->hidden = 1;

        if (model0 != NULL) {
            model0->hidden = 1;
        }
        if (model_c != NULL) {
            model_c->hidden = 1;
        }
    } else {
        status->impact_model->hidden = 0;

        if (model0 != NULL) {
            model0->hidden = 0;
        }
        if (model_c != NULL) {
            model_c->hidden = 0;
        }
    }

    if (boss3d_util_is_oil_empty()) {
        if (model0 != NULL) {
            model0->hidden = 1;
        }
        if (model_c != NULL) {
            model_c->hidden = 1;
        }
    }

    lights->col[0] = goals->col[0] = status->light_color[0];
    lights->col[1] = goals->col[1] = status->light_color[1];
    lights->col[2] = goals->col[2] = status->light_color[2];

    if (status->oil <= 50) {
        light_angle += 5;

        if (light_angle >= 360) {
            light_angle -= 360;
        }

        lights->dir[0] = __cosf(light_angle * M_PI / 180.0) * 100.0f;
        lights->dir[2] = __sinf(light_angle * M_PI / 180.0) * 100.0f;
        lights->dir[1] = 0;
        ambient->col[0] = ambient->col[1] = ambient->col[2] = 0x40;
        lights->col[0] = goals->col[0] = 0xFF;
        lights->col[1] = goals->col[1] = 0x40;
        lights->col[2] = goals->col[2] = 0x40;
    }
}

void boss3d_battle_cockpit_leave(Task *task, ObjSolid *obj)
{
    Boss3d *work = boss3D_all_work;
    ObjSolid *model;
    Task *impact = work->status.impact_task;

    impact->BSvx = 0.0f;
    impact->BSvy = 0.0f;
    impact->BSvz = 0.2f;
    boss3d_util_move(impact);
    model = work->status.impact_model;

    if (work->status.sight_task != NULL) {
        tsk_kill_with_children(work->status.sight_task);

        if (g_stats.pl_count == 2) {
            tsk_kill_with_children(work->status.sight2_task);
        }

        work->status.sight_task = NULL;
        work->status.sight2_task = NULL;
    }

    if (model->tz <= -8.0) {
        tsk_kill_own_children();
        tsk_chg(boss3d_battle_cockpit_init);
    }
}

void boss3d_battle_sight_init(Task *task, ObjSolid *obj)
{
    obj->header.pri = 9;
    tsk_chg(boss3d_battle_sight_main);
}

void boss3d_battle_sight_main(Task *task, ObjSolid *obj)
{
    float yaw;
    float pitch;
    float stick_x;
    float stick_y;
    Boss3d *work = boss3D_all_work;

    if (obj->hidden == 0) {
        if (boss3d_util_get_busy_flags()) {
            return;
        }

        stick_x = g_sys->controller[boss3D_all_work->port].stick_raw_x / 60.0f;
        stick_y = g_sys->controller[boss3D_all_work->port].stick_raw_y / 60.0f;

        if (stick_x < 0.15 && stick_x > -0.15) {
            stick_x = 0.0f;
        }
        if (stick_y < 0.15 && stick_y > -0.15) {
            stick_y = 0.0f;
        }

        work->status.aim_yaw -= stick_x;
        work->status.aim_pitch -= stick_y;

        if (work->status.aim_yaw > 66.0f) {
            work->status.aim_yaw = 66.0f;
        }
        if (work->status.aim_yaw < -66.0f) {
            work->status.aim_yaw = -66.0f;
        }
        if (work->status.aim_pitch > 17.0f) {
            work->status.aim_pitch = 17.0f;
        }
        if (work->status.aim_pitch < -15.0f) {
            work->status.aim_pitch = -15.0f;
        }

        yaw = work->status.aim_yaw * 1024.0f / 360.0f;
        pitch = work->status.aim_pitch * 1024.0f / 360.0f;

        if (yaw < 0.0f) {
            yaw += 1024.0f;
        }
        if (yaw >= 1024.0f) {
            yaw -= 1024.0f;
        }
        if (pitch < 0.0f) {
            pitch += 1024.0f;
        }
        if (pitch >= 1024.0f) {
            pitch -= 1024.0f;
        }

        obj->ry = yaw + 512.0f;
        obj->rx = pitch;
    } else {
        work->status.aim_yaw = 0.0f;
        work->status.aim_pitch = 0.0f;
        obj->ry = 0x200;
        obj->rx = 0;
    }
}

void boss3d_battle_sight2_init(Task *task, ObjSolid *obj)
{
    obj->header.pri = 9;
    tsk_chg(boss3d_battle_sight2_main);
}

void boss3d_battle_sight2_main(Task *task, ObjSolid *obj)
{
    Boss3d *work = boss3D_all_work;
    int other = boss3D_all_work->port ^ 1;
    float stick_x;
    float stick_y;
    float yaw;
    float pitch;

    if (obj->hidden == 0) {
        stick_x = g_sys->controller[other].stick_raw_x / 40.0f;
        stick_y = g_sys->controller[other].stick_raw_y / 40.0f;

        if (stick_x < 0.15 && stick_x > -0.15) {
            stick_x = 0.0f;
        }
        if (stick_y < 0.15 && stick_y > -0.15) {
            stick_y = 0.0f;
        }

        work->status.sight2_yaw -= stick_x;
        work->status.sight2_pitch -= stick_y;

        if (work->status.sight2_yaw > 28.0f + work->status.cam_yaw) {
            work->status.sight2_yaw = 28.0f + work->status.cam_yaw;
        }
        if (work->status.sight2_yaw < -28.0f + work->status.cam_yaw) {
            work->status.sight2_yaw = -28.0f + work->status.cam_yaw;
        }
        if (work->status.sight2_pitch > 24.0f + work->status.cam_pitch) {
            work->status.sight2_pitch = 24.0f + work->status.cam_pitch;
        }
        if (work->status.sight2_pitch < -20.0f + work->status.cam_pitch) {
            work->status.sight2_pitch = -20.0f + work->status.cam_pitch;
        }
        if (work->status.sight2_yaw > 66.0f) {
            work->status.sight2_yaw = 66.0f;
        }
        if (work->status.sight2_yaw < -66.0f) {
            work->status.sight2_yaw = -66.0f;
        }
        if (work->status.sight2_pitch > 17.0f) {
            work->status.sight2_pitch = 17.0f;
        }
        if (work->status.sight2_pitch < -15.0f) {
            work->status.sight2_pitch = -15.0f;
        }

        yaw = work->status.sight2_yaw * 1024.0f / 360.0f;
        pitch = work->status.sight2_pitch * 1024.0f / 360.0f;

        if (yaw < 0.0f) {
            yaw += 1024.0f;
        }
        if (yaw >= 1024.0f) {
            yaw -= 1024.0f;
        }
        if (pitch < 0.0f) {
            pitch += 1024.0f;
        }
        if (pitch >= 1024.0f) {
            pitch -= 1024.0f;
        }

        obj->ry = yaw + 512.0f;
        obj->rx = pitch;
    } else {
        work->status.sight2_yaw = 0.0f;
        work->status.sight2_pitch = 0.0f;
        obj->ry = 0x200;
        obj->rx = 0;
    }
}

void boss3d_battle_cockpit_model_init(Task *task, ObjSolid *obj)
{
    Boss3d *work = boss3D_all_work;
    ObjSolid *part;

    task->hit_flags = HIT_FLAG_HITTABLE;
    task->width = 140;
    task->height = 120;
    task->offset_y = -60;

    part = okutani_add_solid(task, ANIME_MODEL(g_boss3d_uni_dl_9E30), g_impact_atk_tex_edge_dl,
                             obj->tx, obj->ty, obj->tz, 0, 0x300, 0, 0.15f, 0.15f, 0.15f,
                             WAVE_BOSS3D_UNI, 0);
    work->status.right_arm = part;
    part->header.pri = 9;
    part = okutani_add_solid(task, ANIME_MODEL(g_boss3d_uni_dl_A0E0), g_impact_atk_tex_edge_dl,
                             obj->tx, obj->ty, obj->tz, 0, 0x100, 0, 0.15f, 0.15f, 0.15f,
                             WAVE_BOSS3D_UNI, 0);
    work->status.left_arm = part;
    part->header.pri = 9;

    part = okutani_add_solid(task, ANIME_MODEL(g_boss3d_uni_dl_BE40), g_impact_atk_opa_dl, obj->tx,
                             obj->ty, obj->tz, obj->rx, obj->ry, obj->rz, obj->sx / 10.0,
                             obj->sy / 10.0, obj->sz / 10.0, WAVE_BOSS3D_UNI, 0);
    okutani_init_tex_anim(part, g_boss3d_imgs_digit, 0);
    okutani_init_tex_anim(part, g_boss3d_imgs_digit, 1);
    okutani_init_tex_anim(part, g_boss3d_imgs_digit, 2);

    part->header.pri = 10;
    work->status.money_digits = part;
    part = okutani_add_solid(task, ANIME_MODEL(g_boss3d_uni_dl_BC40), g_impact_atk_opa_dl, obj->tx,
                             obj->ty, obj->tz, obj->rx, obj->ry, obj->rz, obj->sx, obj->sy, obj->sz,
                             WAVE_BOSS3D_UNI, 0);
    okutani_init_tex_anim(part, g_boss3d_imgs_digit, 0);
    okutani_init_tex_anim(part, g_boss3d_imgs_digit, 1);
    okutani_init_tex_anim(part, g_boss3d_imgs_digit, 2);

    part->header.pri = 10;
    work->status.oil_digits = part;
    part = okutani_add_solid(task, ANIME_MODEL(g_boss3d_uni_dl_C000), g_impact_atk_opa_dl, obj->tx,
                             obj->ty, obj->tz, obj->rx, obj->ry, obj->rz, obj->sx, obj->sy, obj->sz,
                             WAVE_BOSS3D_UNI, 0);
    okutani_init_tex_anim(part, g_boss3d_imgs_digit, 0);
    okutani_init_tex_anim(part, g_boss3d_imgs_digit, 1);

    part->header.pri = 10;
    work->status.hp_high = part;
    part = okutani_add_solid(task, ANIME_MODEL(g_boss3d_uni_dl_C170), g_impact_atk_opa_dl, obj->tx,
                             obj->ty, obj->tz, obj->rx, obj->ry, obj->rz, obj->sx, obj->sy, obj->sz,
                             WAVE_BOSS3D_UNI, 0);
    okutani_init_tex_anim(part, g_boss3d_imgs_digit, 0);
    okutani_init_tex_anim(part, g_boss3d_imgs_digit, 1);

    part->header.pri = 10;
    work->status.hp_low = part;
    part = okutani_add_solid(task, (unsigned int)g_boss3d_uni_anim_8E8 + ANIME_KIND_ANIME,
                             g_impact_atk_gauge_green_dl, obj->tx, obj->ty, obj->tz, obj->rx,
                             obj->ry, obj->rz, obj->sx / 12.0, obj->sy / 12.0, obj->sz / 12.0,
                             WAVE_BOSS3D_UNI, 0);
    part->header.pri = 10;
    work->status.gauge_meter = part;
    part = okutani_add_solid(task, (unsigned int)g_boss3d_uni_anim_828 + ANIME_KIND_ANIME,
                             g_impact_atk_decal_dl, obj->tx, obj->ty - 4.65, obj->tz - 12.8,
                             obj->rx, obj->ry, obj->rz, obj->sx / 4, obj->sy / 4, obj->sz / 4,
                             WAVE_BOSS3D_UNI, 0);
    part->header.pri = 10;
    work->status.radar = part;
    part = okutani_add_solid(task, (unsigned int)g_boss3d_uni_anim_878 + ANIME_KIND_ANIME,
                             g_impact_atk_decal_dl, obj->tx, obj->ty - 4.6, obj->tz - 15.8, obj->rx,
                             obj->ry, obj->rz, obj->sx / 4, obj->sy / 4, obj->sz / 4,
                             WAVE_BOSS3D_UNI, 0);
    part->header.pri = 10;
    work->status.radar_blip = part;

    switch (g_sys->stage_nai_no) {
        case BOSS3D_ROOM_CONGRATULATIONS:
            break;
        case BOSS3D_ROOM_KASHIWAGI:
            break;
        case BOSS3D_ROOM_TAISANBA:
            boss3D_all_work->bubble_task = tsk_create_last(taisanba_objs_bubbles_main, 0);
            break;
        case BOSS3D_ROOM_BALBERRA:
            break;
        case BOSS3D_ROOM_MOMO:
            break;
    }

    tsk_chg(boss3d_battle_cockpit_model_main);
}

void boss3d_battle_cockpit_model_main(Task *task, ObjSolid *obj)
{
    Boss3d *work = boss3D_all_work;
    Boss3dControls *state = &boss3D_all_work->controls;
    Task *header = task;
    float gauge;
    Task *boss = work->BOSS_MAIN;
    ObjSolid *right;
    ObjSolid *left;
    int beaten;
    Task *blast;
    ObjSolid *boss_model;
    unsigned int digit0;
    unsigned int digit1;
    unsigned int digit2;
    unsigned int digit3;

    if (boss != NULL) {
        boss_model = (ObjSolid *)boss->obj_head;
    }
    if (work->status.reaction < IMPACT_REACTION_EXPLODE_START) {
        boss3d_battle_impact_hit(header);
    }

    switch (work->status.reaction) {
        case IMPACT_REACTION_NGA_HOU_SWAY:
            if (work->status.sway_dir != -1.0f && work->status.sway_dir != 1.0f) {
                work->status.sway_dir = -1.0f;
            }

            obj->ty += 0.035 * work->status.sway_dir;

            if (obj->ty >= 0.05) {
                work->status.sway_dir = -1.0f;
                obj->ty = 0.05f;
            } else if (obj->ty <= -0.05) {
                work->status.sway_dir = 1.0f;
                obj->ty = -0.05f;
            }

            obj->rx = 0;
            obj->ry = 0;
            obj->rz = 0;
            obj->tx = 0.0f;
            work->status.sway = 0.0f;
            break;

        case IMPACT_REACTION_RUSH_SWAY:
            if (work->status.sway_dir != -1.0f && work->status.sway_dir != 1.0f) {
                work->status.sway_dir = -1.0f;
            }

            work->status.sway += 0.3 * work->status.sway_dir;

            if (work->status.sway >= 0.6) {
                work->status.sway_dir = -1.0f;
                work->status.sway = 0.6f;
            } else if (work->status.sway <= -0.6) {
                work->status.sway_dir = 1.0f;
                work->status.sway = -0.6f;
            }

            work->status.fov_kick = work->status.sway;
            obj->rx = 0;
            obj->ry = 0;
            obj->rz = 0;
            obj->tx = 0.0f;
            obj->ty = 0.0f;
            break;

        case IMPACT_REACTION_PUNCH:
            boss3d_battle_hit_flash();
            obj->ry += 0x3FD;

            if (obj->ry >= 0x400) {
                obj->ry -= 0x400;
            }

            if (obj->ry >= 0x200 && obj->ry <= 0x3E8) {
                obj->ry = 0x3E8;
                beaten = boss3d_util_is_oil_empty();
                if (beaten) {
                    work->status.reaction = IMPACT_REACTION_EXPLODE_START;
                } else {
                    work->status.reaction = IMPACT_REACTION_SHAKE;
                }
            }

            work->status.reacting = 1;
            break;

        case IMPACT_REACTION_KICK:
            boss3d_battle_hit_flash();
            obj->ry += 3;

            if (obj->ry >= 0x400) {
                obj->ry -= 0x400;
            }

            if (obj->ry < 0x200 && obj->ry >= 0x18) {
                obj->ry = 0x18;
                beaten = boss3d_util_is_oil_empty();
                if (beaten) {
                    work->status.reaction = IMPACT_REACTION_EXPLODE_START;
                } else {
                    work->status.reaction = IMPACT_REACTION_SHAKE;
                }
            }

            work->status.reacting = 1;
            break;

        case IMPACT_REACTION_HEAD:
            boss3d_battle_hit_flash();
            obj->rx += 2;

            if (obj->rx >= 0x400) {
                obj->rx -= 0x400;
            }

            if (obj->rx < 0x200 && obj->rx >= 0x10) {
                obj->rx = 0x10;
                beaten = boss3d_util_is_oil_empty();
                if (beaten) {
                    work->status.reaction = IMPACT_REACTION_EXPLODE_START;
                } else {
                    work->status.reaction = IMPACT_REACTION_SHAKE;
                }
            }

            work->status.reacting = 1;
            break;

        case IMPACT_REACTION_KOBAN:
            boss3d_battle_hit_flash();
            obj->rx += 0x3FE;

            if (obj->rx >= 0x400) {
                obj->rx -= 0x400;
            }

            if (obj->rx >= 0x200 && obj->rx <= 0x3F0) {
                obj->rx = 0x3F0;
                beaten = boss3d_util_is_oil_empty();
                if (beaten) {
                    work->status.reaction = IMPACT_REACTION_EXPLODE_START;
                } else {
                    work->status.reaction = IMPACT_REACTION_SHAKE;
                }
            }

            work->status.reacting = 1;
            break;

        case IMPACT_REACTION_NGA_HOU:
            boss3d_battle_hit_flash();
            obj->rz += 0x3FE;

            if (obj->rz >= 0x400) {
                obj->rz -= 0x400;
            }

            if (obj->rz >= 0x200 && obj->rz <= 0x3F0) {
                obj->rz = 0x3F0;
                beaten = boss3d_util_is_oil_empty();
                if (beaten) {
                    work->status.reaction = IMPACT_REACTION_EXPLODE_START;
                } else {
                    work->status.reaction = IMPACT_REACTION_SHAKE;
                }
            }

            work->status.reacting = 1;
            break;

        case IMPACT_REACTION_NGA_HOU_2:
            boss3d_battle_hit_flash();
            obj->rz += 2;

            if (obj->rz >= 0x400) {
                obj->rz -= 0x400;
            }

            if (obj->rz < 0x200 && obj->rz >= 0x10) {
                obj->rz = 0x10;
                beaten = boss3d_util_is_oil_empty();
                if (beaten) {
                    work->status.reaction = IMPACT_REACTION_EXPLODE_START;
                } else {
                    work->status.reaction = IMPACT_REACTION_SHAKE;
                }
            }

            work->status.reacting = 1;
            break;

        case IMPACT_REACTION_GUARD:
            obj->rx += 0x3FF;

            if (obj->rx >= 0x400) {
                obj->rx -= 0x400;
            }

            if (obj->rx >= 0x200 && obj->rx <= 0x3F8) {
                obj->rx = 0x3F8;
                beaten = boss3d_util_is_oil_empty();
                if (beaten) {
                    work->status.reaction = IMPACT_REACTION_EXPLODE_START;
                } else {
                    work->status.reaction = IMPACT_REACTION_SHAKE;
                }
            }

            work->status.reacting = 1;
            break;

        case IMPACT_REACTION_SHAKE:
        case IMPACT_REACTION_EXPLODE:
            boss3d_battle_hit_flash();

            if (work->status.sway_dir != -1.0f && work->status.sway_dir != 1.0f) {
                work->status.sway_dir = -1.0f;
            }

            work->status.sway += 0.3 * work->status.sway_dir;

            if (work->status.sway >= 0.6) {
                work->status.sway_dir = -1.0f;
                work->status.sway = 0.6f;
            } else if (work->status.sway <= -0.6) {
                work->status.sway_dir = 1.0f;
                work->status.sway = -0.6f;
            }

            work->status.fov_kick = work->status.sway;

            if (obj->rx != 0) {
                if (obj->rx >= 0x200) {
                    obj->rx++;
                } else {
                    obj->rx--;
                }
            }

            if (obj->ry != 0) {
                if (obj->ry >= 0x200) {
                    obj->ry++;
                } else {
                    obj->ry--;
                }
            }

            if (obj->rz != 0) {
                if (obj->rz >= 0x200) {
                    obj->rz++;
                } else {
                    obj->rz--;
                }
            }

            if (obj->rx == 0 && obj->ry == 0 && obj->rz == 0) {
                if (work->status.reaction == IMPACT_REACTION_EXPLODE) {
                    work->status.reaction = IMPACT_REACTION_EXPLODE_SWAY;
                    work->status.hit_flash = 0.0f;
                } else {
                    work->status.reaction = IMPACT_REACTION_NONE;
                    work->status.reacting = 0;
                    work->status.hit_flash = 0.0f;
                }
            }
            break;

        case IMPACT_REACTION_EXPLODE_START:
            boss3d_battle_hit_flash();
            blast = boss3d_battle_explosions_create(header);
            task->BScockpit_explosions = blast;
            work->status.reaction = IMPACT_REACTION_EXPLODE;
            break;

        case IMPACT_REACTION_EXPLODE_SWAY:
            if (work->status.sway_dir != -1.0f && work->status.sway_dir != 1.0f) {
                work->status.sway_dir = -1.0f;
            }

            obj->ty += 0.04 * work->status.sway_dir;

            if (obj->ty >= 0.08) {
                work->status.sway_dir = -1.0f;
                obj->ty = 0.08f;
            } else if (obj->ty <= -0.08) {
                work->status.sway_dir = 1.0f;
                obj->ty = -0.08f;
            }
            break;

        case IMPACT_REACTION_EXPLODE_END:
            tsk_kill_with_children(task->BScockpit_explosions);
            work->status.reaction = IMPACT_REACTION_NONE;
            work->status.hit_flash = 0.0f;
            break;

        case IMPACT_REACTION_NONE:
        default:
            obj->rx = 0;
            obj->ry = 0;
            obj->rz = 0;
            obj->tx = 0.0f;
            obj->ty = 0.0f;

            work->status.reacting = 0;
            work->status.sway = 0.0f;
            work->status.sway_dir = 0.0f;
            work->status.unk_38 = 0.0f;
            work->status.hit_flash = 0.0f;
            break;
    }

    right = work->status.right_arm;
    left = work->status.left_arm;

    if (right->ry != 0x300) {
        if (work->status.right_turn < 4) {
            work->status.right_turn++;
        }
    } else if (work->status.right_turn > 0) {
        work->status.right_turn--;
    }

    if (left->ry != 0x100) {
        if (work->status.left_turn < 4) {
            work->status.left_turn++;
        }
    } else if (work->status.left_turn > 0) {
        work->status.left_turn--;
    }

    if (work->status.reaction != IMPACT_REACTION_PUNCH
        && work->status.reaction != IMPACT_REACTION_KICK
        && work->status.reaction != IMPACT_REACTION_SHAKE) {
        obj->ry = (work->status.right_turn - work->status.left_turn) & 0x3FF;
    }

    right->tx = obj->tx;
    right->ty = obj->ty;
    right->tz = obj->tz;
    right->hidden = obj->hidden;

    left->tx = obj->tx;
    left->ty = obj->ty;
    left->tz = obj->tz;
    left->hidden = obj->hidden;

    okutani_copy_solid_transform(obj, work->status.money_digits);

    if (work->status.money >= 1000) {
        work->status.money = 0;
    }

    digit2 = work->status.money % 10;
    digit1 = work->status.money % 100;
    digit1 /= 10;
    digit0 = work->status.money % 1000;
    digit0 /= 100;

    okutani_set_tex_anim_frame(work->status.money_digits, g_boss3d_imgs_digit, 0, digit0);
    okutani_set_tex_anim_frame(work->status.money_digits, g_boss3d_imgs_digit, 1, digit1);
    okutani_set_tex_anim_frame(work->status.money_digits, g_boss3d_imgs_digit, 2, digit2);

    if (work->status.reacting >= 2) {
        work->status.money_digits->hidden = 1;
    }

    okutani_copy_solid_transform(obj, work->status.oil_digits);

    if (work->status.oil >= 1000) {
        work->status.oil = 0;
    }

    digit2 = work->status.oil % 10;
    digit1 = work->status.oil % 100;
    digit1 /= 10;
    digit0 = work->status.oil % 1000;
    digit0 /= 100;

    okutani_set_tex_anim_frame(work->status.oil_digits, g_boss3d_imgs_digit, 0, digit0);
    okutani_set_tex_anim_frame(work->status.oil_digits, g_boss3d_imgs_digit, 1, digit1);
    okutani_set_tex_anim_frame(work->status.oil_digits, g_boss3d_imgs_digit, 2, digit2);

    if (work->status.reacting >= 2) {
        work->status.oil_digits->hidden = 1;
    }

    if (work->status.boss_hp >= 10000) {
        work->status.boss_hp = 0;
    }

    digit3 = work->status.boss_hp % 10;
    digit2 = work->status.boss_hp % 100;
    digit2 /= 10;
    digit1 = work->status.boss_hp % 1000;
    digit1 /= 100;
    digit0 = work->status.boss_hp % 10000;
    digit0 /= 1000;

    okutani_copy_solid_transform(obj, work->status.hp_high);
    okutani_set_tex_anim_frame(work->status.hp_high, g_boss3d_imgs_digit, 0, digit0);
    okutani_set_tex_anim_frame(work->status.hp_high, g_boss3d_imgs_digit, 1, digit1);
    okutani_copy_solid_transform(obj, work->status.hp_low);
    okutani_set_tex_anim_frame(work->status.hp_low, g_boss3d_imgs_digit, 0, digit2);
    okutani_set_tex_anim_frame(work->status.hp_low, g_boss3d_imgs_digit, 1, digit3);

    if (work->status.reacting >= 2) {
        work->status.hp_high->hidden = 1;
        work->status.hp_low->hidden = 1;
    }

    okutani_copy_solid_transform(obj, work->status.gauge_meter);

    if (work->status.reacting > 0) {
        work->status.gauge_meter->hidden = 1;
    }

    if (state->busy[IMPACT_BUSY_PIPE] == 1) {
        gauge = work->status.hook_gauge;
    } else {
        gauge = work->status.gauge;
    }

    if (gauge >= 100.0f) {
        gauge = 100.0f;
    }

    work->status.gauge_meter->tz += 0.2;
    work->status.gauge_meter->sx /= 12;
    work->status.gauge_meter->sy /= 12;
    work->status.gauge_meter->sz /= 12;
    work->status.gauge_meter->time = gauge / 100.0;

    if (state->busy[IMPACT_BUSY_PIPE] != 1) {
        if (gauge == 100.0f) {
            if (g_sys->cur_graphics_pool != 0) {
                work->status.gauge_meter->init_glist = g_impact_atk_gauge_green_dl;
            } else {
                work->status.gauge_meter->init_glist = g_impact_atk_gauge_red_dl;
            }
        } else {
            work->status.gauge_meter->init_glist = g_impact_atk_gauge_green_dl;
        }
    } else {
        if (gauge == 100.0f) {
            if (g_sys->cur_graphics_pool != 0) {
                work->status.gauge_meter->init_glist = g_impact_atk_gauge_blue_dl;
            } else {
                work->status.gauge_meter->init_glist = g_impact_atk_gauge_yellow_dl;
            }
        } else {
            work->status.gauge_meter->init_glist = g_impact_atk_gauge_blue_dl;
        }
    }

    okutani_copy_solid_transform(obj, work->status.radar);

    work->status.radar->tx += 0.0f;
    work->status.radar->ty -= 4.65;
    work->status.radar->tz -= 12.8;
    work->status.radar->sx /= 4;
    work->status.radar->sy /= 4;
    work->status.radar->sz /= 4;
    work->status.radar->time += 0.1;

    if (work->status.radar->time > 3.0f) {
        work->status.radar->time = 0.0f;
    }
    if (work->status.reacting > 0) {
        work->status.radar->hidden = 1;
    }

    okutani_copy_solid_transform(obj, work->status.radar_blip);
    work->status.radar_blip->time += 0.1;

    if (work->status.radar_blip->time > 3.0f) {
        work->status.radar_blip->time = 0.0f;
    }

    if (boss == NULL) {
        work->status.radar_blip->hidden = 1;
    } else {
        work->status.radar_blip->hidden = work->status.impact_model->hidden;
        work->status.radar_blip->tx += boss_model->tx / 200;
        work->status.radar_blip->ty += -4.6;
        work->status.radar_blip->tz += boss_model->tz / 200 - 12.8;
        work->status.radar_blip->sx /= 4;
        work->status.radar_blip->sy /= 4;
        work->status.radar_blip->sz /= 4;

        if (work->status.radar_blip->tz < -16.3 + obj->tz) {
            work->status.radar_blip->tz = -16.3 + obj->tz;
        }
        if (work->status.radar_blip->tz > -12.8 + obj->tz) {
            work->status.radar_blip->tz = -12.8 + obj->tz;
        }
        if (work->status.radar_blip->tx < -2.0f + obj->tx) {
            work->status.radar_blip->tx = -2.0f + obj->tx;
        }
        if (work->status.radar_blip->tx > 2.0f + obj->tx) {
            work->status.radar_blip->tx = 2.0f + obj->tx;
        }
    }

    if (work->status.reacting > 0) {
        work->status.radar_blip->hidden = 1;
    }
}

int boss3d_battle_add_gauge(int amount)
{
    Boss3d *work = boss3D_all_work;

    work->status.gauge += amount;

    if (work->status.gauge > 100) {
        work->status.gauge = 100;
    }
    if (work->status.gauge < 0) {
        work->status.gauge = 0;
    }
}

unsigned short boss3d_battle_hit_flash(void)
{
    Boss3d *work = boss3D_all_work;
    unsigned short alpha;

    if (work->status.hit_flash > 0.0f) {
        work->status.hit_flash -= 32.0f;
    } else {
        work->status.hit_flash = 0.0f;
    }

    alpha = work->status.hit_flash;
    if (alpha > 224) {
        alpha = 224;
    }

    boss3d_battle_fill_noise(alpha, 7);
    return alpha;
}

Task *boss3d_battle_sparks_create(Task *task, unsigned char variant)
{
    Task *burst = tsk_create_last_from(task, boss3d_battle_sparks_main, 0);

    if (burst != NULL) {
        burst->BSsparks_parent = task;
        burst->BSsparks_variant = variant;
        burst->BStimer = 12;
    }

    return burst;
}

void boss3d_battle_sparks_main(Task *task, ObjSolid *obj)
{
    Task *parent = task->BSsparks_parent;
    ObjSolid *model = (ObjSolid *)parent->obj_head;
    float scale = model->sx;
    float x = model->tx;
    float y = model->ty;
    float z = model->tz;

    if (task->BStimer == 9) {
        impact_atk_effect_fly_create(parent, 0.1f, 0x18, IMPACT_ATK_FLY_FLASH_FRONT, 0.05f,
                                     -15.0f * scale + x, -28.0f * scale + y, -60.0f * scale + z);
    }

    if (task->BStimer == 8) {
        impact_atk_effect_fly_create(parent, 0.3f, 0x14, IMPACT_ATK_FLY_FLASH_FRONT, 0.05f,
                                     -25.0f * scale + x, 30.0f * scale + y, -65.0f * scale + z);
    }

    if (task->BStimer == 7) {
        impact_atk_effect_fly_create(parent, 0.3f, 0x14, IMPACT_ATK_FLY_FLASH_FRONT, 0.05f,
                                     -50.0f * scale + x, 24.0f * scale + y, -40.0f * scale + z);
    }

    if (task->BStimer == 6) {
        impact_atk_effect_fly_create(parent, 0.25f, 0x14, IMPACT_ATK_FLY_FLASH_FRONT, 0.05f,
                                     55.0f * scale + x, 30.0f * scale + y, -35.0f * scale + z);
    }

    if (task->BStimer == 5) {
        impact_atk_effect_fly_create(parent, 0.2f, 0x1B, IMPACT_ATK_FLY_FLASH_FRONT, 0.035f,
                                     -70.0f * scale + x, -30.0f * scale + y, -25.0f * scale + z);
    }

    if (task->BStimer == 4) {
        impact_atk_effect_fly_create(parent, 0.06f, 0x16, IMPACT_ATK_FLY_FLASH_FRONT, 0.04f,
                                     28.0f * scale + x, -27.0f * scale + y, -60.0f * scale + z);
    }

    if (task->BStimer == 3) {
        impact_atk_effect_fly_create(parent, 0.2f, 0x1C, IMPACT_ATK_FLY_FLASH_FRONT, 0.04f,
                                     70.0f * scale + x, -30.0f * scale + y, -25.0f * scale + z);
    }

    if (task->BStimer == 2) {
        impact_atk_effect_fly_create(parent, 0.25f, 0x14, IMPACT_ATK_FLY_FLASH_FRONT, 0.05f,
                                     15.0f * scale + x, 30.0f * scale + y, -65.0f * scale + z);
    }

    if (task->BStimer-- == 0) {
        tsk_kill_self_and_children();
    }
}

Task *boss3d_battle_debris_create(Task *task, unsigned char variant)
{
    Task *burst = tsk_create_last_from(task, boss3d_battle_debris_main, 0);

    if (burst != NULL) {
        burst->BSdebris_parent = task;
        burst->BSdebris_variant = variant;
        burst->BStimer = 12;
    }

    return burst;
}

void boss3d_battle_debris_main(Task *task, ObjSolid *obj)
{
    Task *parent = (Task *)task->BSdebris_parent;
    ObjSolid *model = (ObjSolid *)parent->obj_head;
    float scale = model->sx;
    float x = model->tx;
    float y = model->ty;
    float z = model->tz;

    if (task->BStimer == 12) {
        impact_atk_effect_scatter_create(parent, IMPACT_ATK_SCATTER_EXPLOSION_FRONT, 0.08f, 0.03f,
                                         0 * scale + x, -25.0f * scale + y, -60.0f * scale + z,
                                         40.0f * scale, 30.0f * scale, 0);
    }

    if (task->BStimer == 11) {
        impact_atk_effect_scatter_create(parent, IMPACT_ATK_SCATTER_EXPLOSION_FRONT, 0.08f, 0.03f,
                                         40.0f * scale + x, 25.0f * scale + y, -45.0f * scale + z,
                                         20.0f * scale, 30.0f * scale, 10.0f * scale);
    }

    if (task->BStimer == 10) {
        impact_atk_effect_scatter_create(parent, IMPACT_ATK_SCATTER_EXPLOSION_FRONT, 0.08f, 0.03f,
                                         0 * scale + x, 25.0f * scale + y, -60.0f * scale + z,
                                         40.0f * scale, 30.0f * scale, 0.0f);
    }

    if (task->BStimer == 9) {
        impact_atk_effect_scatter_create(parent, IMPACT_ATK_SCATTER_EXPLOSION_FRONT, 0.08f, 0.03f,
                                         -40.0f * scale + x, -25.0f * scale + y, -45.0f * scale + z,
                                         20.0f * scale, 30.0f * scale, 10.0f * scale);
    }

    if (task->BStimer == 8) {
        impact_atk_effect_scatter_create(parent, IMPACT_ATK_SCATTER_EXPLOSION_FRONT, 0.08f, 0.03f,
                                         70.0f * scale + x, -25.0f * scale + y, -30.0f * scale + z,
                                         10.0f * scale, 30.0f * scale, 20.0f * scale);
    }

    if (task->BStimer == 7) {
        impact_atk_effect_scatter_create(parent, IMPACT_ATK_SCATTER_EXPLOSION_FRONT, 0.08f, 0.03f,
                                         70.0f * scale + x, 25.0f * scale + y, -30.0f * scale + z,
                                         10.0f * scale, 30.0f * scale, 20.0f * scale);
    }

    if (task->BStimer == 6) {
        impact_atk_effect_scatter_create(parent, IMPACT_ATK_SCATTER_EXPLOSION_FRONT, 0.08f, 0.03f,
                                         -40.0f * scale + x, 25.0f * scale + y, -45.0f * scale + z,
                                         20.0f * scale, 30.0f * scale, 10.0f * scale);
    }

    if (task->BStimer == 5) {
        impact_atk_effect_scatter_create(parent, IMPACT_ATK_SCATTER_EXPLOSION_FRONT, 0.08f, 0.03f,
                                         -70.0f * scale + x, -25.0f * scale + y, -30.0f * scale + z,
                                         10.0f * scale, 30.0f * scale, 20.0f * scale);
    }

    if (task->BStimer == 4) {
        impact_atk_effect_scatter_create(parent, IMPACT_ATK_SCATTER_EXPLOSION_FRONT, 0.08f, 0.03f,
                                         40.0f * scale + x, -25.0f * scale + y, -45.0f * scale + z,
                                         20.0f * scale, 30.0f * scale, 10.0f * scale);
    }

    if (task->BStimer == 3) {
        impact_atk_effect_scatter_create(parent, IMPACT_ATK_SCATTER_EXPLOSION_FRONT, 0.08f, 0.03f,
                                         -70.0f * scale + x, 25.0f * scale + y, -30.0f * scale + z,
                                         10.0f * scale, 30.0f * scale, 20.0f * scale);
    }

    if (task->BStimer-- == 0) {
        tsk_kill_self_and_children();
    }
}

Task *boss3d_battle_explosions_create(Task *task)
{
    Task *blast = tsk_create_last_from(task, boss3d_battle_explosions_main, 0);

    if (blast != NULL) {
        blast->BSexplosions_target = task;
        blast->BStimer = 6;
        blast->BStimer2 = 40;
        blast->BSexplosions_debris_wait = 8;
        blast->BSexplosions_sd_wait = 8;
        blast->BSexplosions_shake_wait = 20;
    }

    return blast;
}

void boss3d_battle_explosions_main(Task *task, ObjSolid *obj)
{
    Task *target = task->BSexplosions_target;
    ObjSolid *model;
    float scale;
    float x;
    float y;
    float z;

    model = (ObjSolid *)target->obj_head;
    scale = model->sx;
    x = model->tx;
    y = model->ty;
    z = model->tz;

    if (task->BStimer == 2) {
        impact_atk_effect_fly_create(target, 0.2f, 0x17, IMPACT_ATK_FLY_SMOKE_FRONT_DARK, 0.04f,
                                     20.0f * scale + x, -25.0f * scale + y, -60.0f * scale + z);
    }

    if (task->BStimer == 8) {
        impact_atk_effect_fly_create(target, 0.2f, 0x17, IMPACT_ATK_FLY_SMOKE_DARK, 0.05f,
                                     -40.0f * scale + x, -30.0f * scale + y, -60.0f * scale + z);
    }

    if (task->BStimer == 5) {
        impact_atk_effect_fly_create(target, 0.23f, 0x17, IMPACT_ATK_FLY_SMOKE_FRONT_DARK, 0.03f,
                                     -20.0f * scale + x, -30.0f * scale + y, -56.0f * scale + z);
    }

    if (task->BStimer == 1) {
        impact_atk_effect_fly_create(target, 0.28f, 0x17, IMPACT_ATK_FLY_SMOKE_GRAY, 0.1f,
                                     60.0f * scale + x, -30.0f * scale + y, -50.0f * scale + z);
    }

    if (task->BStimer == 4) {
        impact_atk_effect_fly_create(target, 0.28f, 0x17, IMPACT_ATK_FLY_SMOKE_GRAY, 0.1f,
                                     -60.0f * scale + x, -30.0f * scale + y, -40.0f * scale + z);
    }

    if (--task->BStimer == 0) {
        task->BStimer = 10;
    }

    if (task->BStimer2 == 80) {
        impact_atk_effect_fly_create(target, 0.3f, 0x14, IMPACT_ATK_FLY_FLASH_FRONT, 0.05f,
                                     -25.0f * scale + x, 30.0f * scale + y, -65.0f * scale + z);
    }

    if (task->BStimer2 == 70) {
        impact_atk_effect_fly_create(target, 0.1f, 0x18, IMPACT_ATK_FLY_FLASH_FRONT, 0.05f,
                                     -15.0f * scale + x, -28.0f * scale + y, -60.0f * scale + z);
    }

    if (task->BStimer2 == 60) {
        impact_atk_effect_fly_create(target, 0.25f, 0x14, IMPACT_ATK_FLY_FLASH_FRONT, 0.05f,
                                     55.0f * scale + x, 30.0f * scale + y, -35.0f * scale + z);
    }

    if (task->BStimer2 == 50) {
        impact_atk_effect_fly_create(target, 0.25f, 0x14, IMPACT_ATK_FLY_FLASH_FRONT, 0.05f,
                                     15.0f * scale + x, 30.0f * scale + y, -65.0f * scale + z);
    }

    if (task->BStimer2 == 40) {
        impact_atk_effect_fly_create(target, 0.06f, 0x16, IMPACT_ATK_FLY_FLASH_FRONT, 0.04f,
                                     28.0f * scale + x, -27.0f * scale + y, -60.0f * scale + z);
    }

    if (task->BStimer2 == 30) {
        impact_atk_effect_fly_create(target, 0.3f, 0x14, IMPACT_ATK_FLY_FLASH_FRONT, 0.05f,
                                     -50.0f * scale + x, 24.0f * scale + y, -40.0f * scale + z);
    }

    if (task->BStimer2 == 20) {
        impact_atk_effect_fly_create(target, 0.2f, 0x1C, IMPACT_ATK_FLY_FLASH_FRONT, 0.04f,
                                     70.0f * scale + x, -30.0f * scale + y, -25.0f * scale + z);
    }

    if (task->BStimer2 == 10) {
        impact_atk_effect_fly_create(target, 0.2f, 0x1B, IMPACT_ATK_FLY_FLASH_FRONT, 0.035f,
                                     -70.0f * scale + x, -30.0f * scale + y, -25.0f * scale + z);
    }

    if (--task->BStimer2 == 0) {
        task->BStimer2 = okutani_rand(400) / 10 + 80;
    }

    if (--task->BSexplosions_debris_wait == 0) {
        boss3d_battle_debris_create(target, 0);
        task->BSexplosions_debris_wait = okutani_rand(100) / 10 + 20;
    }

    if (boss3D_all_work->demo_phase < 2) {
        if (--task->BSexplosions_sd_wait == 0) {
            task->BSexplosions_sd_wait = okutani_rand(400) / 10 + 20;
            SdSet2(0x242);
        }

        if (--task->BSexplosions_shake_wait == 0) {
            vpak_set_duration(0, 10);
            vpak_action(0, VPAK_START, 0x33333333);
            task->BSexplosions_shake_wait = 30;
        }
    } else if (--task->BSexplosions_shake_wait == 0) {
        vpak_set_duration(0, 20);
        vpak_action(0, VPAK_START, 0xAAAAAAAA);
        task->BSexplosions_shake_wait = 20;
    }
}

void boss3d_battle_stage_init(Task *task, ObjSolid *obj)
{
    Boss3d *work = boss3D_all_work;
    AnimeAmbient *ambient = boss3D_all_work->ambients;
    Task *boss;
    AnimeLight *lights = boss3D_all_work->lights;
    AnimeLight *goals = boss3D_all_work->light_goals;
    ObjSolid *ambient_node;
    ObjSolid *model;

    if (!work->lights_set) {
        ambient_node = okutani_add_solid(task, (unsigned int)&ambient[1] + ANIME_KIND_AMBIENT, NULL,
                                         0.0f, 0.0f, 0.0f, 0, 0, 0, 1.0f, 1.0f, 1.0f, 0, 0);
        ambient_node->header.pri = 4;
        model = okutani_add_solid(task, (unsigned int)&lights[2] + ANIME_KIND_LIGHT, NULL, 0.0f,
                                  0.0f, 0.0f, 0, 0, 0, 1.0f, 1.0f, 1.0f, 0, 0);
        model->header.pri = 4;

        switch (g_sys->stage_nai_no) {
            case BOSS3D_ROOM_CONGRATULATIONS:
                // clang-format off
                model->init_glist = g_impact_atk_fog_sunset_dl; lights[2] = goals[2] = g_boss3d_battle_light_sunset;
                // clang-format on
                boss3d_bg_create(BOSS3D_BG_STILL);
                break;
            case BOSS3D_ROOM_KASHIWAGI:
                // clang-format off
                model->init_glist = g_impact_atk_fog_sunset_dl; lights[2] = goals[2] = g_boss3d_battle_light_sunset;
                // clang-format on
                boss3d_bg_create(BOSS3D_BG_SUNSET);
                break;
            case BOSS3D_ROOM_TAISANBA:
                // clang-format off
                model->init_glist = g_impact_atk_fog_sky_dl; lights[2] = goals[2] = g_boss3d_battle_light_sky;
                // clang-format on
                boss3d_bg_create(BOSS3D_BG_SKY);
                break;
            case BOSS3D_ROOM_BALBERRA:
                // clang-format off
                model->init_glist = g_impact_atk_fog_space_dl; lights[2] = goals[2] = g_boss3d_battle_light_space;
                // clang-format on
                boss3d_bg_create(BOSS3D_BG_SPACE);
                break;
            case BOSS3D_ROOM_MOMO:
                // clang-format off
                model->init_glist = g_impact_atk_fog_space_glass_dl; lights[2] = goals[2] = g_boss3d_battle_light_space;
                // clang-format on
                boss3d_bg_create(BOSS3D_BG_SPACE);
                break;
        }

        tsk_create_last(boss3d_battle_ground_init, 0);
        work->effect_task = tsk_create_last(boss3d_battle_ctrl_main, 0);

        switch (g_sys->stage_nai_no) {
            case BOSS3D_ROOM_CONGRATULATIONS:
                boss = boss3d_congrats_oni_create();
                work->BOSS_MAIN = boss;
                break;
            case BOSS3D_ROOM_KASHIWAGI:
                kashiwagi_create();
                break;
            case BOSS3D_ROOM_TAISANBA:
                boss = taisanba_create();
                work->BOSS_MAIN = boss;
                break;
            case BOSS3D_ROOM_BALBERRA:
                boss = momo_create_balberra();
                work->BOSS_MAIN = boss;
                break;
            case BOSS3D_ROOM_MOMO:
                boss = momo_create();
                work->BOSS_MAIN = boss;
                break;
            default:
                work->BOSS_MAIN = NULL;
                work->boss_model = NULL;
                break;
        }
    } else {
        return;
    }

    tsk_chg(boss3d_battle_stage_main);
}

void boss3d_battle_stage_main(Task *task, ObjSolid *obj)
{
    if (cube_all_work == NULL) {
        boss3d_battle_set_view_scissor(task);
    } else {
        boss3d_battle_set_view_scissor(cube_all_work->task);
    }
}

void boss3d_battle_ctrl_main(Task *task, ObjSolid *obj)
{
    Boss3dControls *state = &boss3D_all_work->controls;

    if (boss3D_all_work->demo_lock == 0) {
        if (!boss3d_util_is_oil_empty() && !boss3d_util_is_boss_hp_empty()
            && boss3D_all_work->no_damage == 0) {
            impact_atk_ctrl(boss3D_all_work->port, boss3D_all_work->port2);
        } else {
            state->hooked = NULL;
            state->next = 0;
            state->time = 0;
        }
    }
}

void boss3d_battle_ground_init(Task *task, ObjSolid *obj)
{
    switch (g_sys->stage_nai_no) {
        case BOSS3D_ROOM_CONGRATULATIONS:
            tsk_chg(boss3d_battle_still_road_init);
            break;
        case BOSS3D_ROOM_KASHIWAGI:
            tsk_chg(boss3d_battle_road_init);
            break;
        case BOSS3D_ROOM_TAISANBA:
            tsk_chg(boss3d_battle_sea_init);
            break;
        case BOSS3D_ROOM_BALBERRA:
        case BOSS3D_ROOM_MOMO:
            break;
        default:
            tsk_kill_self_and_children();
            break;
    }
}

void boss3d_battle_still_road_init(Task *task, ObjSolid *obj)
{
    Task *floor;
    Boss3dStage *stage;
    Task *next_floor;

    boss3d_vram_set_road0();
    stage = &boss3D_all_work->stage;
    stage->vel.x = 0.0f;
    stage->vel.y = 0.0f;
    stage->vel.z = 0.0f;
    stage->x = 0.0f;
    stage->y = -60.0f;
    stage->z = -550.0f;
    stage->mode = BOSS3D_ROAD_STOP;
    stage->count = 0;

    floor = tsk_create_last(boss3d_battle_road_piece_init, 0);
    floor->BSroad_z = 0;
    stage->floors[0] = floor;
    next_floor = tsk_create_last(boss3d_battle_road_piece_init, 0);
    next_floor->BSroad_z = -1100;
    stage->floors[1] = next_floor;
    tsk_chg(boss3d_battle_still_road_idle);
}

void boss3d_battle_still_road_idle(Task *task, ObjSolid *obj) {}

void boss3d_battle_road_init(Task *task, ObjSolid *obj)
{
    Task *floor;
    Boss3dStage *stage;
    Task *next_floor;

    boss3d_vram_set_road1();
    stage = &boss3D_all_work->stage;
    stage->vel.x = 0.0f;
    stage->vel.y = 0.0f;
    stage->vel.z = 4.0f;
    stage->x = 0.0f;
    stage->y = -60.0f;
    stage->z = -550.0f;
    stage->mode = BOSS3D_ROAD_SPEED_UP;
    stage->count = 0;

    floor = tsk_create_last(boss3d_battle_road_piece_init, 0);
    floor->BSroad_z = 0;
    stage->floors[0] = floor;
    next_floor = tsk_create_last(boss3d_battle_road_piece_init, 0);
    next_floor->BSroad_z = -1100;
    stage->floors[1] = next_floor;
    floor = tsk_create_last(boss3d_battle_road_piece_init, 0);
    floor->BSroad_z = -2200;
    stage->floors[2] = floor;
    tsk_chg(boss3d_battle_road_main);
}

void boss3d_battle_road_main(Task *task, ObjSolid *obj)
{
    Boss3dStage *stage = &boss3D_all_work->stage;

    switch (stage->mode) {
        case BOSS3D_ROAD_SPEED_UP:
            if (stage->vel.z >= 4.0f) {
                stage->vel.z = 4.0f;
            } else {
                stage->vel.z += 0.1;
            }

            return;

        case BOSS3D_ROAD_REVERSE:
            if (stage->vel.z <= -4.0f) {
                stage->vel.z = -4.0f;
            } else {
                stage->vel.z -= 0.1;
            }

            return;

        case BOSS3D_ROAD_STOP:
            if (stage->vel.z <= 0.0f) {
                stage->vel.z = 0.0f;
            } else {
                stage->vel.z -= 0.1;
            }

            return;
    }

    stage->vel.z = 4.0f;
}

void boss3d_battle_road_piece_init(Task *task, ObjSolid *obj)
{
    okutani_add_solid(task, ANIME_MODEL(g_stage_road_dl_430), g_impact_atk_fog_sunset_dl, 0.0f,
                      -60.0f, task->BSroad_z, 0, 0, 0, 0.2f, 0.2f, 0.2f, WAVE_STAGE_ROAD, 0);
    tsk_chg(boss3d_battle_road_piece_main);
}

void boss3d_battle_road_piece_main(Task *task, ObjSolid *obj)
{
    Boss3dStage *stage = &boss3D_all_work->stage;

    obj->tz += stage->vel.z;

    if (obj->tz > 500.0) {
        obj->tz -= 3300.0;
        stage->count++;
    }

    if (obj->tz < -2800.0) {
        obj->tz += 3300.0;
    }
}

void boss3d_battle_sea_init(Task *task, ObjSolid *obj)
{
    Boss3dStage *stage;

    boss3d_vram_set_sea();
    stage = &boss3D_all_work->stage;
    stage->count = 0;
    stage->vel.x = 0.0f;
    stage->vel.y = 0.0f;
    stage->vel.z = 0.0f;
    stage->x = 0.0f;
    stage->y = 0.0f;
    stage->z = 0.0f;

    stage->floors[0] = tsk_create_last(boss3d_battle_sea_model_init, 0);
    stage->ripple = tsk_create_last(TAI_ripple, 0);
    stage->sea_task = tsk_create_last(boss3d_battle_sea_model_2_init, 0);
    tsk_chg(boss3d_battle_sea_main);
}

void boss3d_battle_sea_main(Task *task, ObjSolid *obj)
{
    Boss3dStage *stage = &boss3D_all_work->stage;

    if (stage->y < 0.0f) {
        stage->y = 0.0f;
        stage->vel.y = 0.0f;
    }

    if (stage->y >= 400.0) {
        stage->vel.y = 0.0f;
        stage->y = 400.0f;

        if (stage->ripple != NULL) {
            ripple_kill(stage->ripple);
            stage->ripple = NULL;
        }
    }

    stage->x += stage->vel.x;
    stage->vel.x = 0.0f;
    stage->y += stage->vel.y;
    stage->vel.y = 0.0f;
    stage->z += stage->vel.z;
    stage->vel.z = 0.0f;
}

void boss3d_battle_ripple_update(Task *task)
{
    RippleSurface *surface = task->Eripple_surface;
    int i;
    int j;
    float wave;

    for (i = 0; i < surface->rows + 2; i++) {
        for (j = 0; j < surface->cols + 2; j++) {
            wave = trig_sin(
                (int)((g_sys->game_loops_count * 0.7 * 2 + j * 5 + ((surface->rows - i) * 5 + 5))
                      * 9.0)
                & 0x3FF);
            surface->heights[RIPPLE_CELL(surface, j, i)] =
                (trig_sin((int)((g_sys->game_loops_count * 0.7 * 2 + j * 8
                                 + ((surface->rows - i) * 8 + 8))
                                * 14.0)
                          & 0x3FF)
                 + wave)
                * 6.0f;
        }
    }
}

void TAI_ripple(Task *task, ObjSolid *obj)
{
    RippleSurface *surface = ripple_create_surface();
    ObjSolid *model;

    PRINTF(("TAI_ripple: in \n"));

    if (surface == NULL) {
        PRINTF(("Eripple_temp: no memory\n"));
        tsk_kill_self();
        return;
    }

    task->Eripple_surface = surface;
    surface->cols = 15;
    surface->rows = 15;
    surface->width = 2000;
    surface->depth = 2000;
    surface->flags = 0x4000 | 0x1000 | 0x400 | 0x200 | 0x40 | 0x2;
    surface->texture = (unsigned short *)GetAddress((int)g_stage_sea_tex_1, WAVE_STAGE_SEA);
    surface->tex_scale_s = 5.0f;
    surface->damping = 0.02f;
    surface->time_step = 0.04f;
    surface->r = 0x20;
    surface->g = 0x20;
    surface->b = 0xFF;
    surface->a = 0xC0;

    model =
        okutani_add_solid(task, 0, NULL, 0.0f, -30.0f, -640.0f, 0, 0, 0, 0.7f, 0.7f, 0.7f, 0, 0);
    model->header.pri = 6;
    task->Etimer = 0;
    surface->exec = NULL;
    surface->update = boss3d_battle_ripple_update;

    tsk_chg(ripple_start);
    tsk_create(boss3d_battle_ripple_follow, 0);
    PRINTF(("TAI_ripple: out \n"));
}

void boss3d_battle_ripple_follow(Task *task, ObjSolid *obj)
{
    Boss3dStage *state = &boss3D_all_work->stage;
    ObjSolid *model;

    if (state->ripple == NULL) {
        tsk_kill_self_and_children();
    } else {
        model = (ObjSolid *)state->ripple->obj_head;
        model->ty = state->y - 30.0f;
    }
}

void boss3d_battle_sea_model_init(Task *task, ObjSolid *obj)
{
    ObjSolid *model =
        okutani_add_solid(task, ANIME_MODEL(g_stage_sea_dl_2FC0), g_impact_atk_fog_dl, 0.0f,
                          -400.0f, -850.0f, 0, 0, 0, 0.3f, 0.3f, 0.3f, WAVE_STAGE_SEA, 0);

    model->cull = 0;
    tsk_chg(boss3d_battle_sea_model_main);
}

void boss3d_battle_sea_model_2_init(Task *task, ObjSolid *obj)
{
    ObjSolid *model = okutani_add_solid(task, (unsigned int)g_stage_sea_anim_41C + ANIME_KIND_ANIME,
                                        g_impact_atk_fog_dl, 0.0f, -400.0f, -850.0f, 0, 0, 0, 3.0f,
                                        3.0f, 3.0f, WAVE_STAGE_SEA, 0);

    model->cull = 0;
    tsk_chg(boss3d_battle_sea_model_main);
}

void boss3d_battle_sea_model_main(Task *task, ObjSolid *obj)
{
    Boss3dStage *stage = &boss3D_all_work->stage;

    obj->tx = stage->x;
    obj->ty = stage->y - 400.0f;
    obj->tz = stage->z - 850.0f;
}

void boss3d_battle_ground_reset(Task *task, ObjSolid *obj)
{
    Boss3dStage *state = &boss3D_all_work->stage;

    state->x = 0.0f;
    state->vel.z = 0.0f;
    state->vel.y = 0.0f;
    state->vel.x = 0.0f;
    state->y = -60.0f;
    state->z = -550.0f;
    state->count = 0;
    tsk_chg(boss3d_battle_ground_nop);
}

void boss3d_battle_ground_nop(Task *task, ObjSolid *obj) {}

void boss3d_battle_fill_init(Task *task, ObjSolid *obj)
{
    Gfx *list;
    ObjSolid *model;
    Boss3dFill *fill;

    model = okutani_add_solid(task, ANIME_MODEL(g_boss3d_uni_dl_99F0), g_impact_atk_flash_dl, 0.0f,
                              0.0f, -800.0f, 0x8000, 0x8000, 0x8000, 1.0f, 1.0f, 1.0f,
                              WAVE_BOSS3D_UNI, 0);
    fill = &boss3D_all_work->fill;
    list = okutani_set_env_color(task, g_impact_atk_flash_dl, fill->r, fill->g, fill->b, fill->a);
    model->init_glist = (Gfx *)((unsigned int)list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
    model->header.pri = fill->priority;
    boss3d_util_seg_anim_reset(model, g_boss3d_imgs_fill, 0);
    tsk_chg(boss3d_battle_fill_main);
}

void boss3d_battle_fill_main(Task *task, ObjSolid *obj)
{
    Gfx *list;
    AnimeCamera *camera = &boss3D_all_work->view;
    Boss3d *work = boss3D_all_work;
    Boss3dFill *fill = &work->fill;

    if (fill->set) {
        fill->set = 0;
    } else {
        *fill = g_boss3d_battle_fill_init;
    }

    obj->header.pri = fill->priority;
    obj->tx = camera->eye.x;
    obj->ty = camera->eye.y;
    obj->tz = camera->eye.z;
    okutani_calc_vel_to(240.0f, camera->at.x, camera->at.y, camera->at.z, &obj->tx, &obj->ty,
                        &obj->tz);

    obj->tx += camera->eye.x;
    obj->ty += camera->eye.y;
    obj->tz += camera->eye.z;

    if (fill->noise == 0) {
        list =
            okutani_set_env_color(task, g_impact_atk_flash_dl, fill->r, fill->g, fill->b, fill->a);
    } else {
        boss3d_util_seg_anim_loop(obj, g_boss3d_imgs_fill, 0, 4);
        list = okutani_set_env_color(task, g_impact_atk_noise_dl, 0, 0, 0, fill->a);
    }

    obj->init_glist = (Gfx *)((unsigned int)list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
}

void boss3d_battle_fill_set(unsigned short r, unsigned short g, unsigned short b, unsigned short a,
                            unsigned char mode)
{
    Boss3dFill *fill = &boss3D_all_work->fill;

    fill->r = r;
    fill->g = g;
    fill->b = b;
    fill->a = a;
    fill->noise = 0;
    fill->priority = mode;
    fill->set = 1;
}

void boss3d_battle_fill_noise(unsigned short a, unsigned char mode)
{
    Boss3dFill *fill = &boss3D_all_work->fill;

    fill->r = 0;
    fill->g = 0;
    fill->b = 0;
    fill->a = a;
    fill->noise = 1;
    fill->priority = mode;
    fill->set = 1;
}

void boss3d_battle_check_hits(Task *task, ObjSolid *obj)
{
    Boss3d *work = boss3D_all_work;

    if (work->effect_task != NULL && work->BOSS_MAIN != NULL) {
        solid_atari_check_hits(work->effect_task, work->BOSS_MAIN);
        solid_atari_check_hits(work->BOSS_MAIN, work->effect_task);
    }

    if (work->BOSS_MAIN != NULL && work->impact_task != NULL) {
        solid_atari_check_hits(work->BOSS_MAIN, work->impact_task);
    }
}

// clang-format off
// Defined here to match the order of .data
Boss3dModelAnim g_boss3d_battle_win_impact_anim = {
    (unsigned int)g_impact_bust_anim_190 + ANIME_KIND_ANIME, 10, WAVE_IMPACT_BUST,
};

Boss3dModelAnim g_boss3d_battle_win_impact_anim2 = {
    (unsigned int)g_impact_bust_anim_1E0 + ANIME_KIND_ANIME, 10, WAVE_IMPACT_BUST,
};
// clang-format on

void boss3d_battle_win_demo_start(void)
{
    Boss3d *work = boss3D_all_work;
    AnimeCamera *camera = &boss3D_all_work->view;
    AnimeLight *lights = boss3D_all_work->lights;
    AnimeAmbient *ambient = boss3D_all_work->ambients;
    Task *demo;
    AnimeLight *goals = boss3D_all_work->light_goals;
    Task *task;
    ObjSolid *model;

    work->demo_lock = 1;
    work->demo_phase = 0;
    work->in_demo = 1;
    work->lights_set = 0;

    camera->fovy = 0x1380;
    camera->at.y = 14.0f;
    camera->eye.x = 39.0f;
    camera->eye.y = -2.0f;
    camera->at.x = 0.0f;
    camera->at.z = 0.0f;
    camera->eye.z = -48.0f;

    lights[0] = g_boss3d_battle_win_light_0;
    lights[2] = g_boss3d_battle_win_light_2;
    goals[2].dir[0] = 0;
    goals[2].dir[1] = 10;
    goals[2].dir[2] = -30;
    ambient[1] = g_boss3d_battle_win_ambient;

    demo = tsk_create_last_from(work->stage_task, IMPACT_WINING_DEMO0_tsk, 0);
    if (demo != NULL) {
        demo->BStimer = 200;
        demo->BStimer2 = 0;
        demo->BSwin_eye_x = camera->eye.x;
        demo->BSwin_light_x = goals[2].dir[0];
        demo->BSwin_fill_a = 0;
        vpak_set_duration(0, 200);
        vpak_action(0, VPAK_START, 0x11111111);
    }

    task = tsk_create_model_last_from(work->scene_task, boss3d_battle_win_model_main,
                                      (unsigned int)g_impact_bust_anim_190 + ANIME_KIND_ANIME,
                                      g_impact_atk_win_dl, 0.0f, 0.0f, 0.0f, 0, 0x200, 0, 0.1f,
                                      0.1f, 0.1f, WAVE_IMPACT_BUST, 0);
    if (task != NULL) {
        model = (ObjSolid *)task->obj_head;
        model->header.pri = 5;
        boss3d_util_anim_set(model, &g_boss3d_battle_win_impact_anim);
    }

    task = tsk_create_model_last_from(work->scene_task, boss3d_battle_win_model_2_main,
                                      (unsigned int)g_impact_bust_anim_1E0 + ANIME_KIND_ANIME,
                                      g_impact_atk_decal_dl, 0.0f, 0.0f, 0.0f, 0, 0x200, 0, 0.1f,
                                      0.1f, 0.1f, WAVE_IMPACT_BUST, 0);
    if (task != NULL) {
        model = (ObjSolid *)task->obj_head;
        model->header.pri = 5;
        boss3d_util_anim_set(model, &g_boss3d_battle_win_impact_anim2);
    }
}

void IMPACT_WINING_DEMO0_tsk(Task *task, ObjSolid *obj)
{
    AnimeLight *lights = boss3D_all_work->lights;
    int flicker;

    impact_atk_effect_scatter_create(task, IMPACT_ATK_SCATTER_SMOKE_GRAY, 0.3f, 0.1f, -10.0f,
                                     -25.0f, -50.0f, 50.0f, 50.0f, 20.0f);
    PRINTF(("IMPACT_WINING_DEMO0_tsk START\n"));

    if ((task->BStimer & 0xF) == 0) {
        impact_atk_effect_scatter_create(task, IMPACT_ATK_SCATTER_DEBRIS, 0.3f, 0.1f, 0.0f, 10.0f,
                                         -40.0f, 40.0f, 40.0f, 20.0f);
    }

    flicker = (boss3D_all_work->frame & 4) - 2;
    lights[2].dir[0] = flicker * 3 - 5;
    PRINTF(("tiratira = %d\n", flicker));

    if (--task->BStimer == 0) {
        task->BStimer = 80;
        tsk_chg(boss3d_battle_win_demo_1);
    }

    PRINTF(("IMPACT_WINING_DEMO0_tsk END\n"));
}

void boss3d_battle_win_demo_1(Task *task, ObjSolid *obj)
{
    Boss3d *work = boss3D_all_work;
    AnimeCamera *camera = &boss3D_all_work->view;
    AnimeLight *lights = boss3D_all_work->lights;

    boss3d_util_light_color_to(2, 6);
    boss3d_util_ambient_color_to(1, 6);
    boss3d_util_light_dir_to(2, 1);

    if (--task->BStimer <= 0) {
        task->BSwin_eye_x += (62.0 - 39.0) / 80;

        if (task->BSwin_eye_x >= 62.0) {
            task->BSwin_eye_x = 62.0f;
        }

        camera->eye.x = task->BSwin_eye_x;
        task->BSwin_light_x += 30.0 / 80;

        if (task->BSwin_light_x >= 30.0) {
            task->BSwin_light_x = 30.0f;
        }

        lights[2].dir[0] = task->BSwin_light_x;
        boss3D_all_work->demo_phase = 1;

        if (task->BStimer == -120) {
            SdSet2(0x274);
            okutani_create_kiran(task, 20.0f, 16.0f, -8.4f, 0.5f, 1.0f, 11, 10);
        }

        if (task->BStimer < -199) {
            task->BSwin_fill_a += 4;

            if (task->BSwin_fill_a >= 0xC0) {
                task->BSwin_fill_a = 0xC0;
            }

            boss3d_battle_fill_set(0x1F, 10, 0, task->BSwin_fill_a, 6);
        }

        if (task->BStimer == -200) {
            SdSet2(0x13);

#ifndef USA_0
            boss3d_util_logo_create(task, 0.1f, 7, 0.0f, 80.0f, 0.0f, 14.0f, -4.0f);
#else
            boss3d_util_logo_create(task, 0.1f, 7, 0.0f, 80.0f, 0.0f, 10.0f, -4.0f);
#endif
        }

        if (task->BStimer < -419 && boss3d_util_letterbox_to(2.0f, 0x8B, 0x63)) {
            if (g_sys->stage_group == STAGE_GROUP_BOSS3D) {
                g_save.inpact_oil = 400;
                g_save.inpact_money = 200;
                warp_after_boss();
                SdSet2(SD_ALL_OFF);
            } else {
                g_save.inpact_oil = work->status.oil;
                g_save.inpact_money = work->status.money;
                warp_to_next_boss3d_op();
                SdSet2(SD_ALL_OFF);
            }
        }
    }
}

void boss3d_battle_win_model_main(Task *task, ObjSolid *obj)
{
    if (boss3D_all_work->demo_phase == 0xFF) {
        tsk_kill_self_and_children();
        return;
    }

    if (boss3D_all_work->demo_phase != 0) {
        boss3d_util_anim_play(obj, 80.0f);
    }

    if (g_sys->stage_nai_no == BOSS3D_ROOM_TAISANBA && !(boss3D_all_work->frame & 3)) {
        impact_atk_effect_scatter_create(task, IMPACT_ATK_SCATTER_BUBBLE, 0.4f, 0.1f, obj->tx,
                                         obj->ty + 15.0f, obj->tz, 50.0f, 80.0f, 50.0f);
    }
}

void boss3d_battle_win_model_2_main(Task *task, ObjSolid *obj)
{
    if (boss3D_all_work->demo_phase == 0xFF) {
        tsk_kill_self_and_children();
    } else if (boss3D_all_work->demo_phase != 0) {
        boss3d_util_anim_play(obj, 80.0f);
    }
}

void boss3d_battle_closeup_start(void)
{
    Boss3d *work = boss3D_all_work;
    AnimeCamera *camera = &boss3D_all_work->view;
    Task *task;

    work->demo_lock = 1;
    work->demo_phase = 0;
    work->in_demo = 1;
    work->lights_set = 0;
    work->letterbox_x0 = 10;
    work->letterbox_y0 = 54;
    work->letterbox_x1 = 310;
    work->letterbox_y1 = 184;

    camera->eye.x = -40.0f;
    camera->at.x = 0.0f;
    camera->at.y = 0.0f;
    camera->at.z = 0.0f;
    camera->eye.y = -10.0f;
    camera->eye.z = 70.0f;

    task = tsk_create_last_from(work->scene_task, boss3d_battle_closeup_nop, 0);
    if (task != NULL) {
        Obj *head = task->obj_head;

        head->pri = 5;
    }
}

void boss3d_battle_closeup_nop(Task *task, ObjSolid *obj) {}

void boss3d_battle_clear_screen(Task *task)
{
    AnimeCamera *camera = &boss3D_all_work->view;
    Gfx *fill;
    ObjSolid *head;
    unsigned int left;
    unsigned int top;
    unsigned int right;
    unsigned int bottom;
    unsigned int cut;
    Gfx *list;
    Gfx *gfx;

    if (camera != NULL && task != NULL) {
        switch (g_sys->stage_nai_no) {
            case BOSS3D_ROOM_CONGRATULATIONS:
                fill = g_impact_atk_fill_sunset_dl;
                break;
            case BOSS3D_ROOM_KASHIWAGI:
                fill = g_impact_atk_fill_sunset_dl;
                break;
            case BOSS3D_ROOM_TAISANBA:
                fill = g_impact_atk_fill_sky_dl;
                break;
            case BOSS3D_ROOM_BALBERRA:
                fill = g_impact_atk_fill_space_dl;
                break;
            case BOSS3D_ROOM_MOMO:
                fill = g_impact_atk_fill_space_dl;
                break;
            default:
                fill = g_impact_atk_fill_sunset_dl;
                break;
        }

        head = (ObjSolid *)task->obj_head;
        if (head != NULL) {
            if (boss3D_all_work->demo_lock) {
                left = boss3D_all_work->letterbox_x0;
                top = boss3D_all_work->letterbox_y0;
                right = boss3D_all_work->letterbox_x1;
                bottom = boss3D_all_work->letterbox_y1;

                cut = boss3D_all_work->letterbox_y1_limit;
                if (cut >= bottom) {
                    cut = bottom;
                }
            } else {
                left = 10;
                top = 14;
                right = 310;
                bottom = 224;
                cut = boss3D_all_work->letterbox_y1_limit;
            }

            if (left < 10) {
                left = 10;
            }
            if (left > 310) {
                left = 310;
            }
            if (top < 14) {
                top = 14;
            }
            if (top > 224) {
                top = 224;
            }
            if (right < 10) {
                right = 10;
            }
            if (right > 310) {
                right = 310;
            }
            if (bottom < 14) {
                bottom = 14;
            }
            if (bottom > 224) {
                bottom = 224;
            }
            if (cut < 14) {
                cut = 14;
            }
            if (cut > 224) {
                cut = 224;
            }

            camera->scissor0 = left;
            camera->scissor1 = top;
            camera->scissor2 = right;
            camera->scissor3 = cut;

            list = gfx = boss3D_all_work->viewport_glist;
            gSPDisplayList(gfx++, fill);
            gDPFillRectangle(gfx++, left, top, right, bottom - 1);
            gSPDisplayList(gfx++, g_impact_atk_clear_dl);
            gSPEndDisplayList(gfx++);
            head->init_glist = (Gfx *)((unsigned int)list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
        }
    }
}

void boss3d_battle_set_scissor(Task *task)
{
    unsigned int left;
    unsigned int top;
    unsigned int right;
    unsigned int bottom;
    ObjSolid *head;
    Gfx *list;
    Gfx *gfx;

    if (task != NULL) {
        head = (ObjSolid *)task->obj_head;
        if (head != NULL) {
            if (boss3D_all_work->demo_lock) {
                left = boss3D_all_work->letterbox_x0;
                top = boss3D_all_work->letterbox_y0;
                right = boss3D_all_work->letterbox_x1;
                bottom = boss3D_all_work->letterbox_y1;
            } else {
                left = 10;
                top = 14;
                right = 310;
                bottom = 224;
            }

            if (left < 10) {
                left = 10;
            }
            if (left > 310) {
                left = 310;
            }
            if (top < 14) {
                top = 14;
            }
            if (top > 224) {
                top = 224;
            }
            if (right < 10) {
                right = 10;
            }
            if (right > 310) {
                right = 310;
            }
            if (bottom < 14) {
                bottom = 14;
            }
            if (bottom > 224) {
                bottom = 224;
            }

            list = gfx = boss3D_all_work->scissor_glist;
            gDPPipeSync(gfx++);
            gDPSetScissor(gfx++, G_SC_NON_INTERLACE, left, top, right, bottom);
            gSPDisplayList(gfx++, g_impact_atk_tex_edge_dl);
            gSPEndDisplayList(gfx++);
            head->init_glist = (Gfx *)((unsigned int)list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
        }
    }
}

void boss3d_battle_set_view_scissor(Task *task)
{
    Boss3dStatus *status = &boss3D_all_work->status;
    unsigned short mode;
    unsigned int left;
    unsigned int top;
    unsigned int right;
    unsigned int bottom;
    ObjSolid *head;
    Gfx *list;
    Gfx *gfx;
    float band_top;
    float band_bottom;
    float middle;
    float reach;

    if (task != NULL) {
        head = (ObjSolid *)task->obj_head;
        if (head != NULL) {
            mode = status->reaction;

            if (boss3D_all_work->demo_lock) {
                left = boss3D_all_work->letterbox_x0;
                top = boss3D_all_work->letterbox_y0;
                right = boss3D_all_work->letterbox_x1;
                bottom = boss3D_all_work->letterbox_y1;
            } else {
                if (mode == IMPACT_REACTION_HEAD || mode == IMPACT_REACTION_KOBAN
                    || mode == IMPACT_REACTION_NGA_HOU || mode == IMPACT_REACTION_NGA_HOU_2
                    || mode == IMPACT_REACTION_SHAKE) {
                    band_top = 14.0f;
                    band_bottom = 224.0f;
                } else if (g_boss3d_battle_debug_cam == 1) {
                    band_top = 14.0f;
                    band_bottom = 224.0f;
                } else {
                    reach = 78.0f - status->fov - status->fov_kick + 90.0f;
                    middle = 125.0 - status->cam_pitch * 3.3;
                    band_top = middle - reach - 1.0f;
                    if (band_top < 14.0f) {
                        band_top = 14.0f;
                    }
                    if (band_top > 224.0f) {
                        band_top = 224.0f;
                    }

                    band_bottom = middle + reach + 1.0f;
                    if (band_bottom < 14.0f) {
                        band_bottom = 14.0f;
                    }
                    if (band_bottom > 224.0f) {
                        band_bottom = 224.0f;
                    }
                }

                left = 10;
                top = band_top;
                right = 310;
                bottom = band_bottom;
            }

            if (left < 10) {
                left = 10;
            }
            if (left > 310) {
                left = 310;
            }
            if (top < 14) {
                top = 14;
            }
            if (top > 224) {
                top = 224;
            }
            if (right < 10) {
                right = 10;
            }
            if (right > 310) {
                right = 310;
            }
            if (bottom < 14) {
                bottom = 14;
            }
            if (bottom > 224) {
                bottom = 224;
            }

            list = gfx = boss3D_all_work->scissor_dl;
            gDPPipeSync(gfx++);
            gDPSetScissor(gfx++, G_SC_NON_INTERLACE, left, top, right, bottom);
            gSPEndDisplayList(gfx++);
            head->init_glist = (Gfx *)((unsigned int)list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
        }
    }
}

int boss3d_battle_impact_hit(Task *task)
{
    int damage;
    Boss3d *work = boss3D_all_work;
    Boss3dControls *state = &boss3D_all_work->controls;
    Task *hitter;

    hitter = task->hit_by;

    if (state->busy[IMPACT_BUSY_NGA_HOU]) {
        hitter = NULL;
    }
    if (boss3D_all_work->no_damage) {
        hitter = NULL;
    }

#ifndef JAPAN_0
    if (boss3d_util_is_boss_hp_empty()) {
        hitter = NULL;
    }
#endif
    if (hitter != NULL) {
        if (state->busy[IMPACT_BUSY_GUARD] == 2) {
            state->busy[IMPACT_BUSY_GUARD_HIT] = 1;
            work->status.reaction = IMPACT_REACTION_GUARD;
            vpak_set_duration(0, 10);
            vpak_action(0, VPAK_START, 0xAAAAAAAA);
        } else {
            switch (hitter->hit_kind) {
                case HIT_KIND_IMPACT_KOBAN:
                default:
                    if (work->status.hit_flash == 0.0f) {
                        work->status.hit_flash = 320.0f;
                        boss3d_battle_sparks_create(task, 3);
                        boss3d_battle_debris_create(task, 0);
                        boss3d_battle_add_gauge(5);
                    }

                    work->status.reaction = IMPACT_REACTION_KOBAN;
                    SdSet2(0x119);
                    vpak_set_duration(0, 10);
                    vpak_action(0, VPAK_START, -1);
                    break;

                case HIT_KIND_IMPACT_PUNCH:
                case HIT_KIND_IMPACT_HARD_PUNCH:
                case HIT_KIND_IMPACT_RUSH:
                    if (work->status.hit_flash == 0.0f) {
                        work->status.hit_flash = 320.0f;
                        boss3d_battle_sparks_create(task, 0);
                        boss3d_battle_debris_create(task, 0);
                        boss3d_battle_add_gauge(10);
                    }

                    work->status.reaction = IMPACT_REACTION_PUNCH;
                    SdSet2(0x119);
                    vpak_set_duration(0, 30);
                    vpak_action(0, VPAK_START, -1);
                    break;

                case HIT_KIND_IMPACT_KICK:
                case 71:
                case 72:
                    if (work->status.hit_flash == 0.0f) {
                        work->status.hit_flash = 320.0f;
                        boss3d_battle_sparks_create(task, 1);
                        boss3d_battle_debris_create(task, 0);
                        boss3d_battle_add_gauge(10);
                    }

                    work->status.reaction = IMPACT_REACTION_KICK;
                    SdSet2(0x119);
                    vpak_set_duration(0, 30);
                    vpak_action(0, VPAK_START, -1);
                    break;

                case HIT_KIND_IMPACT_PIPE_SWING:
                case HIT_KIND_IMPACT_PIPE_HEAD:
                case HIT_KIND_BOSS_TAIL:
                case 83:
                case HIT_KIND_BOSS_HEADBUTT:
                case 85:
                case 86:
                    if (work->status.hit_flash == 0.0f) {
                        work->status.hit_flash = 320.0f;
                        boss3d_battle_sparks_create(task, 2);
                        boss3d_battle_debris_create(task, 0);
                        boss3d_battle_add_gauge(15);
                    }

                    work->status.reaction = IMPACT_REACTION_HEAD;
                    SdSet2(0x119);
                    vpak_set_duration(0, 30);
                    vpak_action(0, VPAK_START, -1);
                    break;

                case HIT_KIND_IMPACT_NGA_HOU:
                case HIT_KIND_IMPACT_NGA_HOU_BURST:
                case 92:
                    if (work->status.hit_flash == 0.0f) {
                        work->status.hit_flash = 320.0f;
                        boss3d_battle_sparks_create(task, 2);
                        boss3d_battle_debris_create(task, 0);
                        boss3d_battle_add_gauge(20);
                    }

                    work->status.reaction = IMPACT_REACTION_NGA_HOU;
                    SdSet2(0x119);
                    vpak_set_duration(0, 30);
                    vpak_action(0, VPAK_START, -1);
                    break;
            }
        }

        damage = boss3d_util_get_impact_dmg(task);

        if (state->busy[IMPACT_BUSY_GUARD] == 2) {
            damage /= 5;
        }

        if (boss3d_util_sub_oil(damage) == 0) {
            boss3D_all_work->result = 2;
            boss3d_util_clear_hit_by_2(task);
            return 1;
        }

        switch (g_sys->stage_nai_no) {
            case BOSS3D_ROOM_CONGRATULATIONS:
                break;

            case BOSS3D_ROOM_KASHIWAGI:
                break;

            case BOSS3D_ROOM_TAISANBA:
                if (boss3d_util_get_oil() <= 200 && taisanba_is_underwater() == 0) {
                    boss3D_all_work->no_damage = 1;
                }
                break;

            case BOSS3D_ROOM_BALBERRA:
                break;

            case BOSS3D_ROOM_MOMO:
                break;
        }

        boss3d_util_clear_hit_by_2(task);
        return 1;
    }

    boss3d_util_clear_hit_by_2(task);
    return 0;
}
