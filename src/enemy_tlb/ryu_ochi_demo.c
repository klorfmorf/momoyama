/*
 * Author: Masaru Moriwaki (likely)
 */

#include "enemy_tlb/ryu_ochi_demo.h"
#include "math_types.h"
#include "save_flags.h"
#include "douchu/gauge.h"
#include "douchu/pl_act.h"
#include "douchu/pl_init.h"
#include "enemy/ene_common.h"
#include "enemy/ene_ctrl.h"
#include "enemy/ene_move.h"
#include "enemy/ene_talk.h"
#include "enemy/ene_util.h"
#include "enemy/ene_util_2.h"
#include "enemy/ocs_player.h"
#include "sys/amem.h"
#include "sys/anime.h"
#include "sys/dracam.h"
#include "sys/flag.h"
#include "sys/scenario.h"
#include "sys/sd_location.h"
#include "sys/sd_main.h"
#include "sys/sys.h"
#include "sys/tsk.h"
#include "sys/wave_uty.h"
#include "waves/enums.h"
#include "gfx/koryuuta/koryuuta.h"

#ifdef EUROPE
#define ene_util_set_anim ene_util_2_set_anim
#endif

typedef enum RyuOchiDemoStep {
    CAMERA_PAN_STEP = 0,
    CAMERA_PAN_STEP2 = 1,
    PL_LOOK_STEP = 2,
    RYU_FALL_STEP = 3,
    CAMERA_END_STEP = 4,
    RYU_CRUSH_STEP = 5,
    RYU_STANDUP_STEP = 6,
    RYU_WAIT_STEP = 23,
    RYU_KYORO_STEP = 17,
    RYU_TALK_STEP = 7,
    RYU_GAKKURI_STEP = 22,
    RYU_GAKKURI_TALK_STEP = 21,
    RYU_TURNBACK_STEP = 8,
    RYU_TALK_STEP2 = 9,
    RYU_TACHINAORI_STEP = 18,
    RYU_TURNFRONT_STEP = 10,
    RYU_TALK_STEP3 = 11,
    RYU_NEXT_STEP = 12,
    RYU_TALK_STEP4 = 14,
    RYU_MOVE_STEP = 13,
    RYU_ITEM1_STEP = 19,
    RYU_ITEM2_STEP = 24,
    RYU_ITEM3_STEP = 20,
    RYU_TALK_STEP5 = 16,
    RYU_RUN_STEP = 15,
    END_STEP = 25
} RyuOchiDemoStep;

// clang-format off

// <<<<< data >>>>>
Vec3f g_ryu_ochi_demo_cam_path[4] = {
    { -49.0f, -4.0f, 286.0f },
    { -60.0f, 45.0f, 250.0f },
    { -58.0f, 19.0f, 234.0f },
    { -53.0f, 29.0f, 192.0f },
};
// clang-format on

void ryu_ochi_demo_init(Task *task, ObjSolid *obj)
{
    RyuOchiDemoWork *work;

    if ((*flag_test)(SAVE_FLAG_KORYUTA_FREED)) {
        PRINTF(("DEMO: 小竜太落ちデモ終ってます。デモ終了\n"));
        (*tsk_kill_self_and_children)();
        return;
    }

    if (!(*flag_test)(SAVE_FLAG_DRAGON_BEATEN)) {
        PRINTF(("DEMO: 小竜太落ちデモフラグ立ってません。デモ終了\n"));
        (*tsk_kill_self_and_children)();
        return;
    }

    task->Eryu_ochi_demo_work = (*amem_alloc)(g_sys->memory_blocks, sizeof(RyuOchiDemoWork));
    work = task->Eryu_ochi_demo_work;
    if (work == NULL) {
        PRINTF(("サスケデモのバッファ確保に失敗しました。\n"));
        (*tsk_kill_self_and_children)();
        return;
    }

    g_sys_real.disable_graphics_tasks = 0;
    (*ene_talk_lock_input)();
    PRINTF(("DEMO: シナリオトリガーの初期化\n"));
    (*flag_clear)(SAVE_FLAG_SCENARIO_TRIGGER_1);
    (*flag_clear)(SAVE_FLAG_SCENARIO_TRIGGER_2);
    (*flag_clear)(SAVE_FLAG_SCENARIO_TRIGGER_3);

    (*SdSet2)(SD_BGM_OFF);
    (*tsk_chg)(ryu_ochi_demo_setup);
}

void ryu_ochi_demo_setup(Task *task, ObjSolid *obj)
{
    RyuOchiDemoWork *work = task->Eryu_ochi_demo_work;
    AnimeCamera *key;

    PRINTF(("Set [Ryu_ochi_demo]\n"));
    (*SdSet2)(SD_BGM_OFF);
    work->key = (AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK);

    work->cam = (*dracam_create)(task, 0);
    (*dracam_set_view)(work->cam, 0xC80);
    (*dracam_set_pos)(work->cam, -111.0f, -115.0f, 388.0f);
    (*dracam_set_ipos)(work->cam, -30.0f, -33.0f, 241.0f);

    g_cam_obj->hidden = 1;
    key = (*dracam_get_cam)(work->cam);
    key->scissor0 = 8;
    key->scissor1 = 16;
    key->scissor2 = 312;
    key->scissor3 = 224;

    work->ryu = (*ene_util_2_effect_create)(task, ryu_ochi_demo_koryuuta_init, -57.0f, 478.0f,
                                            262.0f, 0x40);
    if (work->ryu != NULL) {
        work->ryu->wave.wave_no = WAVE_RYU_OCHI_DEMO_TLB;
        work->ryu->wave.data = (*wave_uty_get_addr)(WAVE_RYU_OCHI_DEMO_TLB);
    }

    (*gauge_hide)();
    task->Etimer = 0;
    (*tsk_chg)(ryu_ochi_demo_main);
}

void ryu_ochi_demo_main(Task *task, ObjSolid *obj)
{
    RyuOchiDemoWork *work = task->Eryu_ochi_demo_work;
    ObjSolid *ryu_node = (ObjSolid *)work->ryu->obj_head;
    ObjSolid hand;
    ObjSolid *flute_node;

    switch (work->step) {
        case CAMERA_PAN_STEP:
            PRINTF(("CAMERA_PAN_STEP\n"));
            task->Eplayer->tx = -45.0f;
            task->Eplayer->ty = 125.0f;
            task->Eplayer->tz = 302.0f;

            if (task->Etimer == 80) {
                (*dracam_set_steps)(work->cam, 20.0f);
                (*dracam_move_pos)(work->cam, -117.0f, 1.0f, 163.0f);
                (*dracam_move_ipos)(work->cam, task->Eplayer->tx + 10.0f, task->Eplayer->ty + 20.0f,
                                    task->Eplayer->tz);
                (*SdSet2)(0x2AC);
            }

            if (task->Etimer >= 100 && !(*dracam_is_moving)(work->cam)) {
                task->Etimer = 0;
                work->step = CAMERA_PAN_STEP2;
            }

#if !defined(JAPAN_0) && !defined(JAPAN_1)
            (*ene_talk_lock_input)();
#endif
            break;

        case CAMERA_PAN_STEP2:
            PRINTF(("CAMERA_PAN_STEP2\n"));
            (*dracam_set_ipos)(work->cam, task->Eplayer->tx + 10.0f, task->Eplayer->ty + 20.0f,
                               task->Eplayer->tz);

            if (g_pl_1->Pground_kind != 0) {
                g_sys->pl_event_mode = 2;
                task->Etimer = 0;
                work->step = PL_LOOK_STEP;
            }

#if !defined(JAPAN_0) && !defined(JAPAN_1)
            (*ene_talk_lock_input)();
#endif
            break;

        case PL_LOOK_STEP:
            if (task->Etimer == 30) {
                g_sys->pl_event_mode = 2;
                (*pl_act_set)(g_pl_1, PL_STATE_LOOK_UP);
            }

            if (task->Etimer == 80) {
                task->Etimer = 0;
                work->step = RYU_FALL_STEP;
            }
            break;

        case RYU_FALL_STEP:
            PRINTF(("RYU_FALL_STEP\n"));

            if (task->Etimer == 1) {
                work->ryu->Eflags_04 |= ENE_FLAG_VISIBLE;
                ryu_node->rx = 0x200;
                (*pl_act_set)(g_pl_1, PL_STATE_IDLE);
                (*dracam_set_view)(work->cam, 0x1400);
                (*dracam_set_pos)(work->cam, -60.0f, 45.0f, 250.0f);
                (*dracam_set_ipos)(work->cam, -56.0f, 104.0f, 263.0f);
            }

            task->Etimer = 0;
            work->step = CAMERA_END_STEP;
            break;

        case CAMERA_END_STEP:
            if (task->Etimer == 1) {
#ifdef EUROPE
                (*dracam_set_steps)(work->cam, 90.0f);
#else
                (*dracam_set_steps)(work->cam, 108.0f);
#endif
                (*dracam_move_ipos)(work->cam, -53.0f, 82.0f, 278.0f);
                (*dracam_set_steps)(work->cam, 5.0f);
#ifdef EUROPE
                (*dracam_move_pos_path)(work->cam, 2, g_ryu_ochi_demo_cam_path, 1.0f, 90);
                work->ryu->Egravity = 24;
#else
                (*dracam_move_pos_path)(work->cam, 2, g_ryu_ochi_demo_cam_path, 1.0f, 108);
                work->ryu->Egravity = 20;
#endif
                (*SdSet2)(0x174);
            }

            if (task->Etimer % 3) {
                (*ryu_ochi_demo_dust_create)(work->ryu, 2.0f, 0);
            }

            if (!(*dracam_is_moving)(work->cam)) {
                PRINTF(("カメラ終了\n"));
                task->Etimer = 0;
                work->step = RYU_CRUSH_STEP;
            }
            break;

        case RYU_CRUSH_STEP:
            PRINTF(("RYU_CRUSH_STEP\n"));

            if (task->Etimer == 1) {
                (*dracam_set_view)(work->cam, 0x1400);
                (*dracam_set_pos)(work->cam, -88.0f, -76.0f, 331.0f);
                (*dracam_set_ipos)(work->cam, -47.0f, -73.0f, 292.0f);

                (*pl_act_set)(g_pl_1, PL_STATE_GASP);
                work->ryu->Egravity = 0;
                (*ene_move_stop)(work->ryu);

                ryu_node->rx = 0;
                ryu_node->tx = -57.0f;
                ryu_node->ty = -86.0f;
                ryu_node->tz = 262.0f;

                work->ryu->Eflags_04 &= ~ENE_FLAG_ANIMATE;
                (*ene_util_set_anim)(work->ryu, 6, 0.1f, 0);
                ryu_ochi_demo_explode(work->ryu);
            }

#ifdef EUROPE
            if (task->Etimer <= 40) {
#else
            if (task->Etimer <= 50) {
#endif
                switch (task->Etimer & 3) {
                    case 0:
                        (*dracam_set_pos)(work->cam, -88.0f, -76.0f, 331.2f);
                        (*dracam_set_ipos)(work->cam, -47.0f, -73.0f, 292.2f);
                        break;
                    case 1:
                        break;
                    case 2:
                        (*dracam_set_pos)(work->cam, -88.0f, -76.0f, 330.8f);
                        (*dracam_set_ipos)(work->cam, -47.0f, -73.0f, 291.8f);
                        break;
                    case 3:
                        break;
                }
            }

#ifdef EUROPE
            if (task->Etimer == 25) {
#else
            if (task->Etimer == 30) {
#endif
                (*pl_act_set)(g_pl_1, PL_STATE_IDLE);
            }

#ifdef EUROPE
            if (task->Etimer == 65) {
#else
            if (task->Etimer == 80) {
#endif
                task->Etimer = 0;
                work->step = RYU_STANDUP_STEP;
            }
            break;

        case RYU_STANDUP_STEP:
            PRINTF(("RYU_STANDUP_STEP\n"));

            if (task->Etimer == 1) {
                (*dracam_set_view)(work->cam, 0x1400);
                (*dracam_set_pos)(work->cam, -48.0f, -75.0f, 305.0f);
                (*dracam_set_ipos)(work->cam, -64.0f, -73.0f, 228.0f);
#ifdef EUROPE
                (*dracam_set_steps)(work->cam, 195.0f);
#else
                (*dracam_set_steps)(work->cam, 234.0f);
#endif
                (*dracam_move_pos)(work->cam, -62.0f, -77.0f, 286.0f);
                (*dracam_move_ipos)(work->cam, -54.0f, -71.0f, 242.0f);

                (*pl_act_set)(g_pl_1, PL_STATE_IDLE);
                (*SdSet2)(0x57);
            }

#ifdef EUROPE
            if (task->Etimer == 50) {
#else
            if (task->Etimer == 60) {
#endif
                work->ryu->Eflags_04 |= ENE_FLAG_ANIMATE;
            }

#ifdef EUROPE
            if (task->Etimer >= 50 && (ryu_node->ani_fg & ANI_FG_END)
#else
            if (task->Etimer >= 60 && (ryu_node->ani_fg & ANI_FG_END)
#endif
                && !(*dracam_is_moving)(work->cam)) {
                (*ene_util_set_anim)(work->ryu, 0, 0.1f, 0);
                task->Etimer = 0;
                work->step = RYU_WAIT_STEP;
            }
            break;

        case RYU_WAIT_STEP:
#ifdef EUROPE
            if (task->Etimer >= 15) {
#else
            if (task->Etimer >= 20) {
#endif
                task->Etimer = 0;
                work->step = RYU_KYORO_STEP;
            }
            break;

        case RYU_KYORO_STEP:
            PRINTF(("RYU_KYORO_STEP\n"));

            if (task->Etimer == 1) {
                (*dracam_set_view)(work->cam, 0xDFC);
                (*dracam_set_pos)(work->cam, -82.0f, -82.0f, 335.0f);
                (*dracam_set_ipos)(work->cam, 30.0f, -16.0f, 149.0f);
            }

#ifdef EUROPE
            if (task->Etimer == 25) {
#else
            if (task->Etimer == 30) {
#endif
                (*ene_ctrl_set)(work->ryu, 0x3E);
            }

#ifdef EUROPE
            if (task->Etimer >= 25 && (*enemy_control)(work->ryu) == 1) {
#else
            if (task->Etimer >= 30 && (*enemy_control)(work->ryu) == 1) {
#endif
                (*scTalkStartPl)(SC_DOUTYU_494, 1);
                task->Etimer = 0;
                work->step = RYU_TALK_STEP;
            }
            break;

        case RYU_TALK_STEP:
            PRINTF(("RYU_TALK_STEP\n"));
            (*ene_util_2_lip_sync)(work->ryu, 1);

            if ((*flag_test)(SAVE_FLAG_SCENARIO_TRIGGER_3)) {
                task->Etimer = 0;
                work->step = RYU_GAKKURI_STEP;
                (*flag_clear)(SAVE_FLAG_SCENARIO_TRIGGER_3);
            }
            break;

        case RYU_GAKKURI_STEP:
            PRINTF(("RYU_GAKKURI_STEP\n"));

            if (task->Etimer == 1) {
                (*ene_util_set_anim)(work->ryu, 2, 0.5f, 0);
            }

            if (ryu_node->ani_fg & ANI_FG_END) {
                (*ene_util_set_anim)(work->ryu, 3, 0.5f, 1);
                task->Etimer = 0;
                work->step = RYU_GAKKURI_TALK_STEP;
            }
            break;

        case RYU_GAKKURI_TALK_STEP:
            (*ene_util_2_lip_sync)(work->ryu, 1);

            if ((*flag_test)(SAVE_FLAG_SCENARIO_TRIGGER_1)) {
                task->Etimer = 0;
                work->step = RYU_TURNBACK_STEP;
                (*flag_clear)(SAVE_FLAG_SCENARIO_TRIGGER_1);
            }
            break;

        case RYU_TURNBACK_STEP:
            PRINTF(("RYU_TURNBACK_STEP\n"));

            if (task->Etimer == 1) {
                (*ene_ctrl_set)(work->ryu, 0x3A);
            }

            if ((*enemy_control)(work->ryu) == 1) {
                task->Etimer = 0;
                work->step = RYU_TALK_STEP2;
            }
            break;

        case RYU_TALK_STEP2:
            PRINTF(("RYU_TALK_STEP2\n"));
            (*ene_util_2_lip_sync)(work->ryu, 1);

            if ((*flag_test)(SAVE_FLAG_SCENARIO_TRIGGER_2)) {
                task->Etimer = 0;
                work->step = RYU_TACHINAORI_STEP;
                (*flag_clear)(SAVE_FLAG_SCENARIO_TRIGGER_2);
            }
            break;

        case RYU_TACHINAORI_STEP:
            PRINTF(("RYU_TACHINAORI_STEP\n"));

            if (task->Etimer == 1) {
                work->ryu->Eflags_04 |= ENE_FLAG_ANIMATE | ENE_FLAG_ANIMATE_BACKWARDS;
                (*ene_util_set_anim)(work->ryu, 2, 0.5f, 0);
            }

            if (ryu_node->ani_fg & ANI_FG_END) {
                work->ryu->Eflags_04 &= ~ENE_FLAG_ANIMATE_BACKWARDS;
                (*ene_util_set_anim)(work->ryu, 0, 0.25f, 0);
                task->Etimer = 0;
                work->step = RYU_TURNFRONT_STEP;
            }
            break;

        case RYU_TURNFRONT_STEP:
            PRINTF(("RYU_TURNFRONT_STEP\n"));

            if (task->Etimer == 1) {
                (*ene_ctrl_set)(work->ryu, 0x3B);
            }

            if ((*enemy_control)(work->ryu) == 1) {
                task->Etimer = 0;
                work->step = RYU_TALK_STEP3;
            }
            break;

        case RYU_TALK_STEP3:
            (*ene_util_2_lip_sync)(work->ryu, 1);

            if ((*flag_test)(SAVE_FLAG_SCENARIO_TRIGGER_3)) {
                task->Etimer = 0;
                work->step = RYU_NEXT_STEP;
                (*flag_clear)(SAVE_FLAG_SCENARIO_TRIGGER_3);
            }
            break;

        case RYU_NEXT_STEP:
            task->Etimer = 0;
            work->step = RYU_TALK_STEP4;
            break;

        case RYU_TALK_STEP4:
            (*ene_util_2_lip_sync)(work->ryu, 1);

            if (!(*scenario_is_running)()) {
                task->Etimer = 0;
                work->step = RYU_MOVE_STEP;
            }
            break;

        case RYU_MOVE_STEP:
            PRINTF(("RYU_MOVE_STEP\n"));

            if (task->Etimer == 1) {
                (*dracam_set_pos)(work->cam, 2.0f, -80.0f, 317.0f);
                (*dracam_set_ipos)(work->cam, -264.0f, -32.0f, 131.0f);
            }

#ifdef EUROPE
            if (task->Etimer == 12) {
                (*ene_ctrl_set)(work->ryu, 0x3C);
                (*dracam_set_steps)(work->cam, 87.5f);
#else
            if (task->Etimer == 15.0) {
                (*ene_ctrl_set)(work->ryu, 0x3C);
                (*dracam_set_steps)(work->cam, 105.0f);
#endif
                (*dracam_move_ipos)(work->cam, -266.0f, -32.0f, 185.0f);
            }

#ifdef EUROPE
            if (task->Etimer >= 12 && (*enemy_control)(work->ryu) == 1
#else
            if (task->Etimer >= 15.0 && (*enemy_control)(work->ryu) == 1
#endif
                && !(*dracam_is_moving)(work->cam)) {
                task->Etimer = 0;
                work->step = RYU_ITEM1_STEP;
            }
            break;

        case RYU_ITEM1_STEP:
            PRINTF(("RYU_ITEM1_STEP\n"));

            if (task->Etimer == 1) {
                (*ene_util_set_anim)(work->ryu, 4, 0.25f, 0);
                work->flute = (*ene_util_2_effect_create)(task, ryu_ochi_demo_flute_init, 101.0f,
                                                          -64.0f, 20.0f, 0x138);
                if (work->flute != NULL) {
                    work->flute->wave.wave_no = WAVE_RYU_OCHI_DEMO_TLB;
                    work->flute->wave.data = (*wave_uty_get_addr)(WAVE_RYU_OCHI_DEMO_TLB);
                }
            }

            if (task->Etimer >= 24) {
                (*anime_locate_joint)(&hand, ryu_node, (unsigned int)g_koryuuta_dl_4698);
                flute_node = (ObjSolid *)work->flute->obj_head;
                flute_node->tx = hand.tx;
                flute_node->ty = hand.ty;
                flute_node->tz = hand.tz + 2.0;

                work->flute->Eflags_04 |= ENE_FLAG_VISIBLE;
                PRINTF(("B [%f]\n", flute_node->tx));
                PRINTF(("C [%f]\n", flute_node->ty));
                PRINTF(("D [%f]\n", flute_node->tz));
                PRINTF(("DD [%d][%d][%d]\n", hand.rx, hand.ry, hand.rz));
            }

            if (ryu_node->ani_fg & ANI_FG_END) {
                (*scTalkStartPl)(SC_DOUTYU_495, 1);
                task->Etimer = 0;
                work->step = RYU_ITEM2_STEP;
            }
            break;

        case RYU_ITEM2_STEP:
            PRINTF(("RYU_ITEM2_STEP\n"));

            if (task->Etimer == 45.0) {
                (*ene_util_sparkle_create)(work->flute, 0);
                (*tsk_kill_with_children)(work->flute);
                task->Etimer = 0;
                work->step = RYU_ITEM3_STEP;
            }
            break;

        case RYU_ITEM3_STEP:
            if (task->Etimer == 1) {
                (*ene_util_set_anim)(work->ryu, 5, 0.25f, 0);
            }

            if (ryu_node->ani_fg & ANI_FG_END) {
                (*ene_util_set_anim)(work->ryu, 0, 0.5f, 1);
                task->Etimer = 0;
                work->step = RYU_TALK_STEP5;
            }
            break;

        case RYU_TALK_STEP5:
            (*ene_util_2_lip_sync)(work->ryu, 1);

            if (!(*scenario_is_running)()) {
                task->Etimer = 0;
                work->step = RYU_RUN_STEP;
            }
            break;

        case RYU_RUN_STEP:
            PRINTF(("RYU_RUN_STEP\n"));

            if (task->Etimer == 1) {
                (*ene_ctrl_set)(work->ryu, 0x3D);
            }

            if (++task->Etimer % 7 == 0) {
                (*sd_location_play_pos_yaw_range)(0x217, work->key, ryu_node->tx, ryu_node->ty,
                                                  ryu_node->tz, 150.0f);
            }

            if ((*enemy_control)(work->ryu) == 1) {
                task->Etimer = 0;
                work->step = END_STEP;
            }
            break;

        case END_STEP:
            if (task->Etimer == 1) {
                (*dracam_set_steps)(work->cam, 60.0f);
                (*dracam_move_view)(work->cam, 5120.0f);

#ifdef JAPAN_0
                (*dracam_move_pos)(work->cam, 2.0f, -75.0f, 308.0f);
                (*dracam_move_ipos)(work->cam, -43.0f, -66.0f, 291.0f);
#else
                (*dracam_move_pos)(work->cam, 2.0f, -72.0f, 294.0f);
                (*dracam_move_ipos)(work->cam, -45.0f, -65.0f, 290.0f);
#endif
            }

            if (task->Etimer == 15.0) {
                (*SdSet2)(0x175);
            }

#ifdef JAPAN_0
            if (task->Etimer == 60.0) {
                (*dracam_copy_cam)(work->cam, work->key);
                (*tsk_kill_with_children)(work->ryu);
                work->key->fovy = 0x1400;
                work->key->eye.x = 2.0f;
                work->key->eye.y = -75.0f;
                work->key->eye.z = 308.0f;
                work->key->at.x = -43.0f;
                work->key->at.y = -66.0f;
                work->key->at.z = 291.0f;
                (*gauge_show)();
                (*ene_talk_unlock_input)();
                g_sys->pl_event_mode = 0;
                work->key->fovy = 0x1400;
                work->key->eye.x = 2.0f;
                work->key->eye.y = -75.0f;
                work->key->eye.z = 308.0f;
                work->key->at.x = -43.0f;
                work->key->at.y = -66.0f;
                work->key->at.z = 291.0f;
                (*dracam_destroy)(work->cam);
                work->cam = NULL;
                g_cam_obj->hidden = 0;
                work->key->fovy = 0x1400;
                work->key->eye.x = 2.0f;
                work->key->eye.y = -75.0f;
                work->key->eye.z = 308.0f;
                work->key->at.x = -43.0f;
                work->key->at.y = -66.0f;
                work->key->at.z = 291.0f;
            }
            if (task->Etimer == 61.0) {
                work->key->fovy = 0x1400;
                work->key->eye.x = 2.0f;
                work->key->eye.y = -75.0f;
                work->key->eye.z = 308.0f;
                work->key->at.x = -43.0f;
                work->key->at.y = -66.0f;
                work->key->at.z = 291.0f;
                (*amem_free)(g_sys->memory_blocks, work);
                (*tsk_kill_self_and_children)();
                return;
            }
#else
            if (task->Etimer == 61.0) {
                (*dracam_copy_cam)(work->cam, work->key);
                (*tsk_kill_with_children)(work->ryu);
                (*gauge_show)();
                (*ene_talk_unlock_input)();
                g_sys->pl_event_mode = 0;
                (*dracam_destroy)(work->cam);
                g_cam_obj->hidden = 0;
                work->cam = NULL;
                g_cam_task->Ctarget_blend_frames = 60;
                (*amem_free)(g_sys->memory_blocks, work);
                (*tsk_kill_self_and_children)();
                return;
            }
#endif
            break;
    }

    if (work->cam != NULL) {
        (*dracam_copy_cam)(work->cam, work->key);
    }

    task->Etimer++;
}

void ryu_ochi_demo_koryuuta_init(Task *task, ObjSolid *obj)
{
    PRINTF(("Set [Koryuuta]\n"));
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_GRAVITY
                    | ENE_FLAG_STAGE_PUSH;
    task->Ecol_mask = ENE_COL_GROUND | ENE_COL_WALL_FRONT | ENE_COL_WALL_LEFT | ENE_COL_WALL_RIGHT
                    | ENE_COL_CEILING;
    task->Egravity = 0;
    task->Etype2 = 853;

    (*ene_util_shadow_create)(task, 8, 10);
    (*ene_util_set_col_size)(task, 5, 5, 5, -5);
    (*tsk_chg_before_for)(task, ene_util_before);
    (*tsk_chg_after_for)(task, ene_util_after);
    task->Eid = g_ene_mgr.next_id;
    g_ene_mgr.next_id++;
    task->Etalk_speed = 0x2A;
    (*ene_util_set_anim)(task, 0, 1.0f / 6, 1);
    (*tsk_chg)(ryu_ochi_demo_koryuuta_idle);
}

void ryu_ochi_demo_koryuuta_idle(Task *task, ObjSolid *obj) {}

void ryu_ochi_demo_flute_init(Task *task, ObjSolid *obj)
{
    PRINTF(("小竜太の笛をセットします。\n"));
    task->Eflags_04 = ENE_FLAG_MOVE;
    task->Etype2 = 1001;

    (*ene_util_set_model_scaled)(task, 0);
    obj->rz = 0x80;
    obj->sx = obj->sy = obj->sz = 0.1f;
    (*tsk_chg_before_for)(task, ene_util_before);
    (*tsk_chg_after_for)(task, ene_util_after);
    task->Eid = g_ene_mgr.next_id;
    g_ene_mgr.next_id++;
    (*tsk_chg)(ryu_ochi_demo_flute_idle);
}

void ryu_ochi_demo_flute_idle(Task *task, ObjSolid *obj) {}

Task *ryu_ochi_demo_explode(Task *task)
{
    Task *smoke;
    Task *piece;
    int i;

    smoke = (*ene_util_create_child)(task, ene_common_explosion_init, ENE_CATEGORY_EFFECT);
    if (smoke != NULL) {
        (*SdSet2)(0x119);
        (*ene_util_scale_by)(smoke, 3.0f);

        for (i = 0; i < 4; i++) {
            piece = (*ene_util_create_child)(task, ene_common_smoke_init, ENE_CATEGORY_EFFECT);
            if (piece != NULL) {
                (*ene_util_scale_by)(piece, 8.0f);
                (*ene_move_set_vel)(piece, 0.1f, 0, i * 170);
            }
        }

        for (i = 0; i < 2; i++) {
            piece = (*ene_util_create_child)(task, ene_common_debris_init, ENE_CATEGORY_EFFECT);
            if (piece != NULL) {
                (*ene_move_set_vel)(piece, 3.5f, 0x301, i * 0x60);
                piece->Etimer = 6;
            }
        }

        return smoke;
    }

    return NULL;
}

int ryu_ochi_demo_dust_create(Task *task, float scale, int unused)
{
    Task *dust;
    ObjSolid *model;

    dust = (*ene_util_create_child)(task, ryu_ochi_demo_dust_init, ENE_CATEGORY_EFFECT);
    if (dust != NULL) {
        dust->wave.wave_no = WAVE_RYU_OCHI_DEMO_TLB;
        dust->wave.data = (*wave_uty_get_addr)(WAVE_RYU_OCHI_DEMO_TLB);
        model = (ObjSolid *)dust->obj_head;
        model->ty -= 30.0;
        dust->Evy = 0.5f;
        (*ene_util_scale_by)(dust, 2.0f);
    }
}

void ryu_ochi_demo_dust_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_TEX_ANIMATE | ENE_FLAG_TEX_WAVE_2 | ENE_FLAG_VISIBLE | ENE_FLAG_MOVE;
    task->Etype2 = 1;
    task->Eryu_ochi_dust_alpha = 160;
    obj->init_glist = (Gfx *)((unsigned int)(*ene_util_env_color_dl)(
                                  task, task->Eryu_ochi_dust_alpha, 250, 250, 250)
                              | ANIME_GLIST_COPY);
    (*ene_util_set_model)(task, 6);
    (*ene_util_face_cam)(task);
    (*ocs_player_tex_anim_set)(task, 2, 1.0f, 1);
    (*tsk_chg)(ryu_ochi_demo_dust_fade);
}

void ryu_ochi_demo_dust_fade(Task *task, ObjSolid *obj)
{
    int alpha = task->Eryu_ochi_dust_alpha - 16;

    if (alpha < 2) {
        alpha = 1;
    }

    task->Eryu_ochi_dust_alpha = alpha;
    (*ene_util_env_color_dl)(task, task->Eryu_ochi_dust_alpha, 250, 250, 250);
    (*ene_util_scale_add)(task, 0.02f);

    if (task->Eryu_ochi_dust_alpha == 1) {
        (*tsk_kill_self_and_children)();
    }
}
