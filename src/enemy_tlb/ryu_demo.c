/*
 * Author: Masaru Moriwaki (likely)
 */

#include "enemy_tlb/ryu_demo.h"
#include "math_types.h"
#include "save_flags.h"
#include "enemy_tlb/ene_wact31.h"
#include "douchu/gauge.h"
#include "douchu/pl_act.h"
#include "douchu/pl_init.h"
#include "douchu/stage_setup.h"
#include "enemy/ene_talk.h"
#include "enemy/ene_util.h"
#include "enemy/ene_util_2.h"
#include "sys/amem.h"
#include "sys/dracam.h"
#include "sys/flag.h"
#include "sys/scenario.h"
#include "sys/sd_main.h"
#include "sys/sys.h"
#include "sys/tsk.h"

typedef enum RyuDemoStep {
    CAMERA_SET_STEP = 0,
    CAMERA_ZOOM_STEP = 1,
    SET_STEP = 2,
    PL_LAND_STEP = 12,
    OPEN_STEP = 13,
    TALK_WAIT_STEP = 8,
    RYU_TALK_STEP = 7,
    CONTROLLER_WAIT_STEP = 6
} RyuDemoStep;

typedef enum RyuDemoEndStep {
    END_CAMERA_SET_STEP = 0,
    END_RYU_CRY_STEP = 10,
    END_CAMERA_SET_STEP2 = 9,
    END_RYU_RISE_STEP = 11,
    END_BLACK_OUT_STEP = 12
} RyuDemoEndStep;

// clang-format off

// <<<<< data >>>>>
Vec3f g_ryu_demo_cam_path[4] = {
    { 146.0f, 920.0f, 2397.0f },
    { 293.0f, 616.0f, 1574.0f },
    { 411.0f, 58.0f, 1417.0f },
    { 336.0f, 28.0f, 1379.0f },
};

Vec3f g_ryu_demo_cam_path_2[4] = {
    { 825.0f, -243.0f, -1367.0f },
    { 257.0f, 67.0f, -1401.0f },
    { 39.0f, 258.0f, -1880.0f },
    { -283.0f, 473.0f, -1728.0f },
};

Vec3f g_ryu_demo_unused_path[4] = {
    { 91.0f, 553.0f, 192.0f },
    { -60.0f, 288.0f, 473.0f },
    { -190.0f, 130.0f, 543.0f },
    { -397.0f, 84.0f, 696.0f },
};
// clang-format on

void ryu_demo_init(Task *task, ObjSolid *obj)
{
    RyuDemoSubWork *work;

    task->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
    RYU_DEMO_WORK(task)->work = (*amem_alloc)(g_sys->memory_blocks, sizeof(RyuDemoSubWork));
    if (RYU_DEMO_WORK(task)->work == NULL) {
        PRINTF(("竜ステデモのバッファ確保に失敗しました。\n"));
        (*tsk_kill_self_and_children)();
        return;
    }

    work = RYU_DEMO_WORK(task)->work;
    work->key = (AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK);

    if ((*flag_test)(SAVE_FLAG_KORYUTA_FREED)) {
        PRINTF(("DEMO: 竜ステージクリアしているのでデモなし\n"));
        (*amem_free)(g_sys->memory_blocks, work);
        (*tsk_kill_self_and_children)();
        return;
    }

    if ((*flag_test_temp_2)(0)) {
        PRINTF(("DEMO: 一度スタートデモは行なわれてます。"));
        (*ene_talk_lock_input)();
        task->Eplayer->tx = RYU_PLAYER_X;
        task->Eplayer->ty = 280.0f;
        task->Eplayer->tz = RYU_PLAYER_Z;

        work->key->fovy = 0x1400;
        work->key->eye.x = 45.0f;
        work->key->eye.y = 242.0f;
        work->key->eye.z = -1749.0f;
        work->key->at.x = 37.0f;
        work->key->at.y = 235.0f;
        work->key->at.z = -1669.0f;
        (*tsk_chg)(ryu_demo_wait_pl_landed);
    } else {
        PRINTF(("DEMO: スタートデモ行ないます。\n"));
        PRINTF(("DEMO: プレーヤーを強制連行します\n"));
        (*ene_talk_lock_input)();

        task->Eplayer->tx = 40.0f;
        task->Eplayer->ty = 214.0f;
        task->Eplayer->tz = -1660.0f;

        g_sys->pl_event_mode = 2;
        (*tsk_chg)(ryu_demo_set_cam);
    }
}

void ryu_demo_set_cam(Task *task, ObjSolid *obj)
{
    RyuDemoSubWork *work = RYU_DEMO_WORK(task)->work;
    AnimeCamera *key;

    PRINTF(("DEMO: カメラセット\n"));

    if (!(*flag_test_temp)(0)) {
        work->cam = (*dracam_create)(task, 0);
    } else {
        PRINTF(("DEMO: ene_wact31.c からdracam_D 受け取る\n"));
        work->cam = RYU_CAM;
    }

    g_cam_obj->hidden = 1;
    key = (*dracam_get_cam)(work->cam);
    key->near = 10.0f;
    (*SdSet2)(0x11D);
    (*gauge_hide)();
    task->Etimer = 0;

    if (!(*flag_test_temp_2)(0)) {
        PRINTF(("DEMO: 竜スタートデモ\n"));
        (*dracam_set_view)(work->cam, 0xB00);
        (*dracam_set_pos)(work->cam, 293.0f, 616.0f, 1574.0f);
        (*dracam_set_ipos)(work->cam, 21.0f, 169.0f, 1208.0f);

        key->scissor0 = 8;
        key->scissor1 = 38;
        key->scissor2 = 312;
        key->scissor3 = 202;
        (*tsk_chg)(ryu_demo_start);
    } else if ((*flag_test_temp)(0)) {
        PRINTF(("DEMO: 竜エンドデモ\n"));
        key->scissor0 = 8;
        key->scissor1 = 16;
        key->scissor2 = 312;
        key->scissor3 = 224;
        (*tsk_chg)(ryu_demo_end);
    } else {
        PRINTF(("DEMO: デモフラグ何もなしデモ死ぬ\n"));
        (*amem_free)(g_sys->memory_blocks, work);
        (*tsk_kill_self_and_children)();
    }
}

void ryu_demo_wait_pl_landed(Task *task, ObjSolid *obj)
{
    RyuDemoSubWork *work = RYU_DEMO_WORK(task)->work;

    if (g_pl_1->Pground_kind == 0) {
        task->Eplayer->tx = RYU_PLAYER_X;
        task->Eplayer->tz = RYU_PLAYER_Z;
    } else {
        PRINTF((": 話しデモ待ち\n"));
        (*ene_talk_unlock_input)();
        work->step = TALK_WAIT_STEP;
        (*tsk_chg)(ryu_demo_stop_sound);
    }
}

void ryu_demo_stop_sound(Task *task, ObjSolid *obj)
{
    (*SdSet2)(0x11D);
    (*tsk_chg)(ryu_demo_start);
}

void ryu_demo_start(Task *header, ObjSolid *model)
{
    Task *task = header;
    RyuDemoSubWork *work = RYU_DEMO_WORK(task)->work;
    Task *head = RYU_HEAD;
    Task *dragon = RYU_DRAGON;
    int level;
    AnimeCamera *key;

    if (work->cam != NULL) {
        key = (*dracam_get_cam)(work->cam);
    }

    switch (work->step) {
        case CAMERA_SET_STEP:
            PRINTF(("DEMO: CAMERA_SET_STEP\n"));
            work->phase = 0;
            (*ene_util_set_pl)(task);
            task->Etimer = 0;
            work->step = CAMERA_ZOOM_STEP;
            break;

        case CAMERA_ZOOM_STEP:
            if (task->Etimer == 20) {
                PRINTF(("DEMO: CAMERA_ZOOM_STEP\n"));
                task->Etimer = 0;
                work->step = SET_STEP;
            }
            break;

        case SET_STEP:
            if (task->Etimer == 1) {
                (*dracam_set_steps)(work->cam, 90.0f);
                (*dracam_move_ipos)(work->cam, 40.0f, 183.0f, 1048.0f);
                (*dracam_set_steps)(work->cam, 5.0f);
                (*dracam_move_pos_path)(work->cam, 2, g_ryu_demo_cam_path, 1.0f, 90);
                PRINTF(("DEMO: SET_STEP\n"));
            }

            if (task->Etimer == 24.0) {
                PRINTF(("DEMO: 竜なきます\n"));
                (*ene_util_set_anim)(dragon, 1, 0.3f, 0);
                (*SdSet2)(0x28D);
            }

            if (!(*dracam_is_moving)(work->cam) && work->phase == 0) {
                work->phase = 1;
                (*dracam_set_steps)(work->cam, 255.0f);
                (*dracam_move_pos)(work->cam, 257.0f, 67.0f, -1401.0f);
                (*dracam_move_ipos)(work->cam, 138.0f, 146.0f, -1528.0f);
                PRINTF(("DEMO: SIDE_PAN_STEP\n"));
            }

            if (work->phase == 1 && RYU_DEMO_WORK(task)->risen == 0.0f) {
                level = RYU_RISE + 0x101;
                if (level >= 0x10000) {
                    level = 0x10000;
                    RYU_DEMO_WORK(task)->risen = 1.0f;
                }

                RYU_RISE = level;
            }

            if (!(*dracam_is_moving)(work->cam) && work->phase == 1) {
                work->phase = 2;
                (*dracam_set_steps)(work->cam, 60.0f);
                (*dracam_move_ipos)(work->cam, 43.0f, 214.0f, -1668.0f);
                (*dracam_set_steps)(work->cam, 5.0f);
                (*dracam_move_pos_path)(work->cam, 2, g_ryu_demo_cam_path_2, 1.0f, 60);
                PRINTF(("DEMO: BACK_PAN_STEP\n"));
            }

            if (!(*dracam_is_moving)(work->cam) && work->phase == 2) {
                work->phase = 3;
                PRINTF(("DEMO: PAN_END_STEP\n"));
                g_sys->pl_event_mode = 0;
                task->Etimer = 0;
                work->step = PL_LAND_STEP;
            }

            task->Eplayer->tx = RYU_PLAYER_X;
            task->Eplayer->tz = RYU_PLAYER_Z;

            if (work->phase == 3) {
                task->Eplayer->ty = 280.0f;
            } else {
                task->Eplayer->ty = 500.0f;
            }
            break;

        case PL_LAND_STEP:
            if (g_pl_1->Pground_kind == 0) {
                task->Eplayer->tx = RYU_PLAYER_X;
                task->Eplayer->tz = RYU_PLAYER_Z;
            }

            if (g_pl_1->Pground_kind != 0 && task->Etimer >= 60.0) {
                task->Etimer = 0;
                work->step = OPEN_STEP;
            }
            break;

        case OPEN_STEP:
            task->Eplayer->tx = RYU_PLAYER_X;
            task->Eplayer->tz = RYU_PLAYER_Z;
            key->scissor1--;
            key->scissor3++;

            if (task->Etimer >= 22) {
                g_cam_obj->hidden = 0;
                g_cam_task->Ctarget_blend_frames = 30;
                (*flag_set_temp_2)(0);
                (*dracam_copy_cam)(work->cam, work->key);
                (*dracam_destroy)(work->cam);
                work->cam = NULL;
                (*ene_talk_unlock_input)();
                (*gauge_show)();
                task->Etimer = 0;
                work->step = TALK_WAIT_STEP;
            }
            break;

        case TALK_WAIT_STEP:
            if ((*flag_test)(SAVE_FLAG_DRAGON_FLUTE_REACHED)) {
                (*gauge_hide)();
                (*flag_clear)(SAVE_FLAG_DRAGON_FLUTE_REACHED);
                task->Etimer = 0;
                work->step = RYU_TALK_STEP;
            }
            break;

        case RYU_TALK_STEP:
            if (task->Etimer == 1) {
                (*ene_talk_lock_input)();
                (*ene_talk_stop_enemies)();
                (*scTalkStartPl)(SC_DRAGON_535, 1);
            }

            if (!(*scenario_is_running)()) {
                PRINTF(("RYU_TALK_STEP シナリオエンド\n"));
                (*ene_talk_unlock_input)();
                (*ene_talk_resume_enemies)();
                (*gauge_show)();
                task->Etimer = 0;
                work->step = CONTROLLER_WAIT_STEP;
            }
            break;

        case CONTROLLER_WAIT_STEP:
            if ((*flag_test_temp)(0)) {
                PRINTF(("コントローラ破壊されました\n"));
                g_sys->event_input_locked = 1;
                (*ene_talk_lock_input)();
                task->Etimer = 0;
                work->step = END_CAMERA_SET_STEP;
                (*tsk_chg)(ryu_demo_set_cam);
            }
            break;
    }

    task->Etimer++;

    if (work->cam != NULL) {
        (*dracam_copy_cam)(work->cam, work->key);
    }
}

void ryu_demo_end(Task *task, ObjSolid *obj)
{
    RyuDemoSubWork *work = RYU_DEMO_WORK(task)->work;
    AnimeCamera *key = (*dracam_get_cam)(work->cam);
    Task *head = RYU_HEAD;
    ObjSolid *node = (ObjSolid *)head->obj_head;
    Task *dragon = RYU_DRAGON;

    switch (work->step) {
        case END_CAMERA_SET_STEP:
            if (task->Etimer == 0) {
                g_cam_obj->hidden = 1;
            }

            if (task->Etimer == 45.0) {
                PRINTF(("CAMERA_SET_STEP\n"));
                (*dracam_set_view)(work->cam, 0x1400);
                (*dracam_set_pos)(work->cam, -128.0f, 284.0f, 1054.0f);
                (*dracam_set_ipos)(work->cam, 43.0f, 250.0f, 762.0f);

                key->scissor0 = 8;
                key->scissor1 = 38;
                key->scissor2 = 312;
                key->scissor3 = 202;
                g_sys->pl_event_mode = 2;
            }

            if (task->Etimer == 90.0) {
                task->Etimer = 0;
                work->step = END_RYU_CRY_STEP;
            }
            break;

        case END_RYU_CRY_STEP:
            if (task->Etimer == 1) {
                (*dracam_set_steps)(work->cam, 75.0f);
                (*dracam_move_pos)(work->cam, -408.0f, 176.0f, 1195.0f);
                (*dracam_move_ipos)(work->cam, 100.0f, 227.0f, 1026.0f);
            }

            if (task->Etimer >= 30.0) {
                (*ene_util_set_anim)(dragon, 1, 0.3f, 0);
                (*SdSet2)(0x28D);
            }

            if (!(*dracam_is_moving)(work->cam) && task->Etimer >= 90.0) {
                task->Etimer = 0;
                work->step = END_CAMERA_SET_STEP2;
            }
            break;

        case END_CAMERA_SET_STEP2:
            if (task->Etimer == 1) {
                (*dracam_set_view)(work->cam, 0x1400);
                (*dracam_set_pos)(work->cam, -408.0f, 176.0f, 1195.0f);
                (*dracam_set_ipos)(work->cam, 100.0f, 227.0f, 1026.0f);
            }

            (*flag_set)(SAVE_FLAG_DRAGON_BEATEN);
            task->Etimer = 0;
            work->step = END_RYU_RISE_STEP;
            break;

        case END_RYU_RISE_STEP:
            if (task->Etimer == 1) {
                (*dracam_set_steps)(work->cam, 120.0f);
                (*dracam_move_pos)(work->cam, -29.0f, 700.0f, 971.0f);
                (*dracam_move_ipos)(work->cam, 33.0f, 340.0f, 974.0f);
                RYU_DEMO_WORK(task)->eye_y = 700.0f;
            }

            if (task->Etimer == 150.0) {
                (*ene_util_set_anim)(dragon, 1, 0.3f, 0);
                (*SdSet2)(0x28D);
            }

            RYU_DEMO_WORK(task)->rise_speed += 0.008;
            node->ty += RYU_DEMO_WORK(task)->rise_speed;

            if (!(*dracam_is_moving)(work->cam)) {
                RYU_DEMO_WORK(task)->eye_y += 2.5;
                (*dracam_set_pos)(work->cam, -29.0f, RYU_DEMO_WORK(task)->eye_y, 971.0f);
            }

            if (node->ty >= 400.0f) {
                task->Etimer = 0;
                work->step = END_BLACK_OUT_STEP;
            }
            break;

        case END_BLACK_OUT_STEP:
            if (task->Etimer == 1) {
                (*ene_util_2_fade_create)(task, 0, 0, 0);
                (*SdSet2)(0x11D | SD_SE_FADE_OUT);
            }

            if (!(*ene_util_2_fade_out)(task)) {
                g_sys_real.disable_graphics_tasks = 1;
                (*flag_set)(SAVE_FLAG_DRAGON_BEATEN);
                (*pl_act_set)(g_pl_1, PL_STATE_IDLE);
                g_sys->pl_event_mode = 0;
                (*stage_setup_set_pos_cam)(0x13C, -45, 125, 302, 0x200, 80, 0);
                g_cam_obj->hidden = 0;
                (*dracam_destroy)(work->cam);
                (*ene_talk_unlock_input)();
                (*amem_free)(g_sys->memory_blocks, work);
                (*tsk_kill_self_and_children)();

                return;
            }
            break;
    }

    task->Etimer++;

#ifndef JAPAN_0
    if (work->step != END_CAMERA_SET_STEP)
#endif

    {
        task->Eplayer->tx = 47.0f;
        task->Eplayer->ty = 209.0f;
        task->Eplayer->tz = 126.0f;
    }
}
