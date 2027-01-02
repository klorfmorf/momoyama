/*
 * Author: Masaru Moriwaki (likely)
 */

#include "enemy_tlb/kihachi_demo.h"
#include "math_types.h"
#include "save_flags.h"
#include "enemy_tlb/door.h"
#include "enemy_tlb/pickups.h"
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
#include "sys/dracam.h"
#include "sys/flag.h"
#include "sys/scenario.h"
#include "sys/sd_main.h"
#include "sys/sys.h"
#include "sys/tsk.h"
#include "sys/wave_uty.h"
#include "waves/enums.h"

typedef enum KihachiDemoStep {
    CAMERA_SET_STEP = 0,
    CAMERA_PAN_STEP = 1,
    KIHACHI_SET_STEP = 13,
    KIHACHI_JUMP_STEP = 2,
    KIHACHI_CUCUMBER_STEP = 14,
    KIHACHI_SNOW_STEP = 15,
    KIHACHI_TALK_STEP = 3,
    KIHACHI_TALK_STEP2 = 4,
    KIHACHI_GESTURE_STEP = 5,
    KIHACHI_TURN_STEP = 6,
    KIHACHI_TALK_STEP3 = 7,
    KIHACHI_SHAKE_STEP = 16,
    KIHACHI_TALK_STEP4 = 8,
    KIHACHI_MOVE_STEP = 9,
    KIHACHI_MOVE_STEP2 = 10,
    KIHACHI_GESTURE_STEP2 = 11,
    KIHACHI_TALK_STEP5 = 17,
    KIHACHI_DIVE_STEP = 12,
    DEMO_END_STEP = 18
} KihachiDemoStep;

void kihachi_demo_init(Task *task, ObjSolid *obj)
{
    KihachiDemoSubWork *work;

    PRINTF(("Set [kihachi_demo]\n"));

    if (!(*flag_test)(SAVE_FLAG_HEARD_OF_KIHACHI)) {
        PRINTF(("キハチデモは始まりません\n"));
        (*tsk_kill_self_and_children)();
        return;
    }

    (*flag_clear)(SAVE_FLAG_SCENARIO_TRIGGER_1);
    (*flag_clear)(SAVE_FLAG_SCENARIO_TRIGGER_2);
    (*flag_clear)(SAVE_FLAG_SCENARIO_TRIGGER_3);
    PRINTF(("DEMO: シナリオトリガーの初期化\n"));

    KIHACHI_DEMO_WORK(task)->work = (*amem_alloc)(g_sys->memory_blocks, sizeof(KihachiDemoSubWork));
    work = KIHACHI_DEMO_WORK(task)->work;
    if (work == NULL) {
        PRINTF(("歌デモのバッファ確保に失敗しました。\n"));
        (*tsk_kill_self_and_children)();
        return;
    }

    (*tsk_chg_before_for)(task, ene_util_before);
    (*tsk_chg_after_for)(task, ene_util_after);
    obj->tx = -53.0f;
    obj->ty = 10.0f;
    obj->tz = -45.0f;

    task->Eflags_04 |= ENE_FLAG_ATK;
    task->Eflags_08 |= ENE_ATTR_NO_LOCK_ON;
    task->hit_kind = HIT_KIND_NONE;
    task->Estep_count = 6;

    ENE_TALK_SEQUENCE_FAR(task, kihachi_demo_wait_pl_near, kihachi_demo_wait_pl);
}

void kihachi_demo_wait_pl(Task *task, ObjSolid *obj)
{
    (*gauge_hide)();
    (*ene_talk_lock_input)();

    if (g_pl_1->Pground_kind != 0) {
        PRINTF(("プレーヤー接地\n "));

        if (!(*flag_test)(SAVE_FLAG_GOT_MIRACLE_SNOW) && !(*flag_test)(SAVE_FLAG_GOT_CUCUMBER)
            && !(*flag_test)(SAVE_FLAG_KIHACHI_HINT_READY)) {
            task->Eplayer->tx = -57.0f;
            task->Eplayer->ty = 11.0f;
            task->Eplayer->tz = -47.0f;
        }

        (*tsk_chg)(kihachi_demo_turn_pl);
    }
}

void kihachi_demo_turn_pl(Task *task, ObjSolid *obj)
{
    g_pl_1->Pcontrol->forced_move = 0;
    g_sys->pl_event_mode = 2;
    task->Eplayer->rx = 0;
    task->Eplayer->rz = 0;
    g_pl_shadow_obj->tx = g_pl_follow_obj->tx = task->Eplayer->tx;
    g_pl_shadow_obj->tz = g_pl_follow_obj->tz = task->Eplayer->tz;
    g_pl_shadow_obj->ry = g_pl_follow_obj->ry = task->Eplayer->ry;

    if ((*ene_move_turn_to_angle)(g_pl_1, 0x300, 0x20)) {
        PRINTF(("プレーヤー向き変えます\n "));
        (*pl_act_set)(g_pl_1, PL_STATE_IDLE);
        (*tsk_chg)(kihachi_demo_set_cam);
    }
}

void kihachi_demo_set_cam(Task *task, ObjSolid *obj)
{
    KihachiDemoSubWork *work = KIHACHI_DEMO_WORK(task)->work;
    Task *kihachi;
    AnimeCamera *key;

    kihachi = (*ene_util_2_effect_create)(task, kihachi_demo_kihachi_init, -149.0f, -14.0f, -53.0f,
                                          0x100);
    work->kihachi = kihachi;
    PRINTF(("DEMO: [FIRST CONTACT]位置固定!!!\n"));

    if (work->kihachi != NULL) {
        work->kihachi->wave.wave_no = WAVE_KIHACHI_DEMO_TLB;
        work->kihachi->wave.data = (*wave_uty_get_addr)(WAVE_KIHACHI_DEMO_TLB);
    }

    (*flag_clear_temp)(0);
    work->key = (AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK);
    KIHACHI_DEMO_WORK(task)->fov_angle = work->key->fovy;
    work->cam = (*dracam_create)(task, 0);

    work->light = (*dralig_create)(task, 0);
    (*dralig_set_dir)(work->light, 0.0f, 0.0f, -100.0f);
    (*dralig_set_color)(work->light, 0x60, 0x60, 0x60);
    (*dralig_set_ambient)(work->light, 0x60, 0x60, 0x60);

    key = (*dracam_get_cam)(work->cam);
    key->scissor0 = 8;
    key->scissor1 = 16;
    key->scissor2 = 312;
    key->scissor3 = 224;
    key->near = 10.0f;
    g_cam_obj->hidden = 1;

    if ((*flag_test)(SAVE_FLAG_GOT_MIRACLE_SNOW) || (*flag_test)(SAVE_FLAG_GOT_CUCUMBER)
        || (*flag_test)(SAVE_FLAG_KIHACHI_HINT_READY)) {
        PRINTF(("DEMO: [SECOND CONTACT]!!!\n"));
        (*dracam_set_cam)(work->cam, work->key);
        (*tsk_kill_with_children)(work->light);
        work->light = NULL;
        (*tsk_chg)(kihachi_demo_second_contact);
        work->step = CAMERA_SET_STEP;
    } else {
        PRINTF(("DEMO: [FIRST CONTACT]!!!\n"));
        (*dracam_set_view)(work->cam, 0xB92);
        (*dracam_set_pos)(work->cam, -30.0f, 27.0f, -48.0f);
        (*dracam_set_ipos)(work->cam, -143.0f, -13.0f, -52.0f);
        (*tsk_chg)(kihachi_demo_first_contact);
        work->step = CAMERA_SET_STEP;
    }

    task->Etimer = 0;
}

void kihachi_demo_first_contact(Task *task, ObjSolid *obj)
{
    KihachiDemoSubWork *work = KIHACHI_DEMO_WORK(task)->work;
    ObjSolid *kihachi = (ObjSolid *)work->kihachi->obj_head;
    Task *splash;

    switch (work->step) {
        case CAMERA_SET_STEP:
            if (task->Etimer == 1) {
                (*SdSet2)(SD_FADE_OUT_FAST);
            }
#ifdef EUROPE
            if (task->Etimer == 25) {
#else
            if (task->Etimer == 30) {
#endif
                (*SdSet2)(0x2C);
            }

#ifdef EUROPE
            if (task->Etimer == 50) {
#else
            if (task->Etimer == 60) {
#endif
                task->Etimer = 0;
                work->step = CAMERA_PAN_STEP;
            }
            break;

        case CAMERA_PAN_STEP:
            PRINTF(("CAMERA_PAN_STEP\n"));

            if (task->Etimer == 1) {
#ifdef EUROPE
                (*dracam_set_steps)(work->cam, 166.0f);
#else
                (*dracam_set_steps)(work->cam, 200.0f);
#endif
                (*dracam_move_pos)(work->cam, -8.0f, 83.0f, -51.0f);
                (*dracam_move_ipos)(work->cam, -80.0f, 43.0f, -53.0f);

                work->bubbles = (*ene_util_2_effect_create)(
                    task, kihachi_demo_bubbles_init, kihachi->tx, -14.0f, kihachi->tz, 0x8000);
                if (work->bubbles != NULL) {
                    work->bubbles->wave.wave_no = WAVE_KIHACHI_DEMO_TLB;
                    work->bubbles->wave.data = (*wave_uty_get_addr)(WAVE_KIHACHI_DEMO_TLB);
                }
            }

            if ((*dracam_is_moving)(work->cam) == 0) {
                task->Etimer = 0;
                work->step = KIHACHI_JUMP_STEP;
            }
            break;

        case KIHACHI_JUMP_STEP:
            PRINTF(("KIHACHI_JUMP_STEP\n"));

            if (task->Etimer == 1) {
                work->kihachi->Eflags_04 |= ENE_FLAG_VISIBLE;
                (*dracam_set_view)(work->cam, 0xB00);
                (*dracam_set_pos)(work->cam, -118.0f, 7.0f, -62.0f);
                (*dracam_set_ipos)(work->cam, -193.0f, 15.0f, -39.0f);
            }

            if (work->bubbles != NULL && task->Etimer % 6 == 0) {
                switch ((*ene_util_rand)(5)) {
                    case 1:
                        (*SdSet2)(0x279);
                        break;
                    case 2:
                        (*SdSet2)(0x27A);
                        break;
                    case 3:
                        (*SdSet2)(0x27B);
                        break;
                    case 4:
                        (*SdSet2)(0x27C);
                        break;
                    default:
                        (*SdSet2)(0x279);
                        break;
                }
            }

#ifdef EUROPE
            if (task->Etimer == 50) {
#else
            if (task->Etimer == 60) {
#endif
                (*tsk_kill_with_children)(work->bubbles);
                work->bubbles = NULL;
                PRINTF(("KIHACHI_JUMP\n"));
                (*ene_ctrl_set)(work->kihachi, 0x66);

                splash = (*ene_util_2_effect_create)(task, kihachi_demo_mizupasha_init, kihachi->tx,
                                                     3.0f, kihachi->tz, 0x8000);
                if (splash != NULL) {
                    splash->wave.wave_no = WAVE_KIHACHI_DEMO_TLB;
                    splash->wave.data = (*wave_uty_get_addr)(WAVE_KIHACHI_DEMO_TLB);
                }

                (*SdSet2)(0x297);
            }

#ifdef EUROPE
            if (task->Etimer == 55.0) {
#else
            if (task->Etimer == 66.0) {
#endif
                work->mizuyura = (*ene_util_2_effect_create)(task, kihachi_demo_mizuyura_init,
                                                             kihachi->tx, 3.0f, kihachi->tz, 0);
                if (work->mizuyura != NULL) {
                    work->mizuyura->wave.wave_no = WAVE_KIHACHI_DEMO_TLB;
                    work->mizuyura->wave.data = (*wave_uty_get_addr)(WAVE_KIHACHI_DEMO_TLB);
                }
            }

#ifdef EUROPE
            if (task->Etimer >= 51 && (*enemy_control)(work->kihachi) == 1) {
#else
            if (task->Etimer >= 61 && (*enemy_control)(work->kihachi) == 1) {
#endif
                (*scTalkStartPl)(SC_ZAZEN_354, 1);
                (*flag_set_temp)(0);
                task->Etimer = 0;
                work->step = KIHACHI_TALK_STEP;
            }
            break;

        case KIHACHI_TALK_STEP:
            PRINTF(("KIHACHI_TALK_STEP\n"));
            (*ene_util_2_lip_sync)(work->kihachi, 0);

            if ((*flag_test)(SAVE_FLAG_SCENARIO_TRIGGER_1)) {
                (*flag_clear)(SAVE_FLAG_SCENARIO_TRIGGER_1);
                (*dracam_set_view)(work->cam, 0xB00);
                (*dracam_set_pos)(work->cam, -21.0f, 34.0f, -59.0f);
                (*dracam_set_ipos)(work->cam, -93.0f, 22.0f, -44.0f);
                task->Etimer = 0;
                work->step = KIHACHI_TALK_STEP2;
                PRINTF(("PL_TALK_STEP CAM SET\n"));
            }
            break;

        case KIHACHI_TALK_STEP2:
            (*ene_util_2_lip_sync)(work->kihachi, 1);

            if ((*flag_test)(SAVE_FLAG_SCENARIO_TRIGGER_2)) {
                (*flag_clear)(SAVE_FLAG_SCENARIO_TRIGGER_2);
                (*ene_ctrl_set)(work->kihachi, 0x6A);
                task->Etimer = 0;
                work->step = KIHACHI_GESTURE_STEP;
            }
            break;

        case KIHACHI_GESTURE_STEP:
            if ((*enemy_control)(work->kihachi) == 1) {
                (*flag_set_temp)(0);
            }

            (*ene_util_2_lip_sync)(work->kihachi, 1);

            if ((*flag_test)(SAVE_FLAG_SCENARIO_TRIGGER_3)) {
                (*flag_clear)(SAVE_FLAG_SCENARIO_TRIGGER_3);
                task->Etimer = 0;
                work->step = KIHACHI_TURN_STEP;
            }
            break;

        case KIHACHI_TURN_STEP:
            if (task->Etimer == 1) {
                (*ene_ctrl_set)(work->kihachi, 0x67);
            }

            if ((*enemy_control)(work->kihachi) == 1) {
                (*flag_set_temp)(0);
                task->Etimer = 0;
                work->step = KIHACHI_TALK_STEP3;
            }
            break;

        case KIHACHI_TALK_STEP3:
            PRINTF(("KIHACHI_TALK_STEP3\n"));
            (*ene_util_2_lip_sync)(work->kihachi, 1);

            if ((*flag_test)(SAVE_FLAG_SCENARIO_TRIGGER_1)) {
                (*flag_clear)(SAVE_FLAG_SCENARIO_TRIGGER_1);
                (*flag_clear_temp)(0);
                (*ene_move_stop)(work->kihachi);
                task->Etimer = 0;
                work->step = KIHACHI_SHAKE_STEP;
            }
            break;

        case KIHACHI_SHAKE_STEP:
            switch (task->Etimer & 3) {
                case 0:
#ifdef EUROPE
                    kihachi->ty += 0.24;
#else
                    kihachi->ty += 0.2;
#endif
                    break;
                case 1:
                    break;
                case 2:
#ifdef EUROPE
                    kihachi->ty -= 0.24;
#else
                    kihachi->ty -= 0.2;
#endif
                    break;
                case 3:
                    break;
            }

#ifdef EUROPE
            if (task->Etimer >= 51) {
#else
            if (task->Etimer >= 61) {
#endif
                (*flag_set_temp)(0);
                task->Etimer = 0;
                work->step = KIHACHI_TALK_STEP4;
            }
            break;

        case KIHACHI_TALK_STEP4:
            (*ene_util_2_lip_sync)(work->kihachi, 1);

            if ((*scenario_is_running)() == 0) {
                (*flag_clear_temp)(0);
                (*ene_move_stop)(work->kihachi);
                task->Etimer = 0;
                work->step = KIHACHI_MOVE_STEP;
            }
            break;

        case KIHACHI_MOVE_STEP:
            PRINTF(("KIHACHI_MOVE_STEP\n"));

            if (task->Etimer == 1) {
                splash = (*ene_util_2_effect_create)(task, kihachi_demo_mizupasha_init, kihachi->tx,
                                                     3.0f, kihachi->tz, 0x8000);
                if (splash != NULL) {
                    splash->wave.wave_no = WAVE_KIHACHI_DEMO_TLB;
                    splash->wave.data = (*wave_uty_get_addr)(WAVE_KIHACHI_DEMO_TLB);
                }

                (*SdSet2)(0x297);
                (*ene_ctrl_set)(work->kihachi, 0x68);
            }

            if ((*enemy_control)(work->kihachi) == 1) {
                work->kihachi->Eflags_04 &= ~ENE_FLAG_VISIBLE;

                if (work->mizuyura != NULL) {
                    (*tsk_kill_with_children)(work->mizuyura);
                    work->mizuyura = NULL;
                }
            }

            if (task->Etimer >= 100) {
                task->Etimer = 0;
                work->step = KIHACHI_MOVE_STEP2;
            }
            break;

        case KIHACHI_MOVE_STEP2:
            PRINTF(("KIHACHI_MOVE_STEP!!!\n"));

            if (task->Etimer == 1) {
                (*dracam_set_steps)(work->cam, 10.0f);
                (*dracam_move_view)(work->cam, 2816.0f);
                (*dracam_move_pos)(work->cam, -67.0f, 23.0f, -62.0f);
                (*dracam_move_ipos)(work->cam, -244.0f, -21.0f, -3.0f);

                work->kihachi->Eflags_04 |= ENE_FLAG_VISIBLE;
                kihachi->tx = -114.0f;
                kihachi->ty = -14.0f;
                kihachi->tz = -47.0f;
                kihachi->ry = 0x100;

                splash = (*ene_util_2_effect_create)(task, kihachi_demo_mizupasha_init, kihachi->tx,
                                                     3.0f, kihachi->tz, 0x8000);
                if (splash != NULL) {
                    splash->wave.wave_no = WAVE_KIHACHI_DEMO_TLB;
                    splash->wave.data = (*wave_uty_get_addr)(WAVE_KIHACHI_DEMO_TLB);
                }

                (*SdSet2)(0x297);
                (*ene_ctrl_set)(work->kihachi, 0x69);
            }

            if ((*enemy_control)(work->kihachi) == 1) {
                (*flag_set_temp)(0);
                task->Etimer = 0;
                work->step = KIHACHI_GESTURE_STEP2;
            }
            break;

        case KIHACHI_GESTURE_STEP2:
            if (task->Etimer == 1) {
                (*scTalkStartPl)(SC_ZAZEN_355, 1);
                (*ene_ctrl_set)(work->kihachi, 0x6A);

                work->mizuyura = (*ene_util_2_effect_create)(task, kihachi_demo_mizuyura_init,
                                                             kihachi->tx, 3.0f, kihachi->tz, 0);
                if (work->mizuyura != NULL) {
                    work->mizuyura->wave.wave_no = WAVE_KIHACHI_DEMO_TLB;
                    work->mizuyura->wave.data = (*wave_uty_get_addr)(WAVE_KIHACHI_DEMO_TLB);
                }
            }

            if ((*enemy_control)(work->kihachi) == 1) {
                task->Etimer = 0;
                work->step = KIHACHI_TALK_STEP5;
            }
            break;

        case KIHACHI_TALK_STEP5:
            (*ene_util_2_lip_sync)(work->kihachi, 1);

            if ((*scenario_is_running)() == 0) {
                (*flag_clear_temp)(0);
                (*ene_move_stop)(work->kihachi);
                task->Etimer = 0;
                work->step = KIHACHI_DIVE_STEP;
            }
            break;

        case KIHACHI_DIVE_STEP:
            if (task->Etimer == 1) {
                (*ene_ctrl_set)(work->kihachi, 0x68);
                splash = (*ene_util_2_effect_create)(task, kihachi_demo_mizupasha_init, kihachi->tx,
                                                     3.0f, kihachi->tz, 0x8000);
                if (splash != NULL) {
                    splash->wave.wave_no = WAVE_KIHACHI_DEMO_TLB;
                    splash->wave.data = (*wave_uty_get_addr)(WAVE_KIHACHI_DEMO_TLB);
                }

                (*SdSet2)(0x297);
                (*tsk_kill_with_children)(work->mizuyura);
                work->mizuyura = NULL;
            }

            if ((*enemy_control)(work->kihachi) == 1) {
                task->Etimer = 0;
                work->step = DEMO_END_STEP;
            }
            break;

        case DEMO_END_STEP:
            PRINTF(("DEMO_END STEP\n"));

            if (task->Etimer == 1) {
                (*tsk_kill_with_children)(work->kihachi);
#ifdef EUROPE
                (*dracam_set_steps)(work->cam, 25.0f);
#else
                (*dracam_set_steps)(work->cam, 30.0f);
#endif
                (*dracam_move_view)(work->cam, KIHACHI_DEMO_WORK(task)->fov_angle);
                (*dracam_move_pos)(work->cam, -11.0f, 25.0f, -53.0f);
                (*dracam_move_ipos)(work->cam, -59.0f, 26.0f, -50.0f);
                (*SdSet)(SD_FADE_OUT_FAST);
            }

            if ((*dracam_is_moving)(work->cam) == 0) {
                (*tsk_chg)(kihachi_demo_end);
            }
            break;
    }

    if (work->cam != NULL) {
        (*dracam_copy_cam)(work->cam, work->key);
    }

    task->Etimer++;
}

void kihachi_demo_second_contact(Task *task, ObjSolid *obj)
{
    KihachiDemoSubWork *work = KIHACHI_DEMO_WORK(task)->work;
    ObjSolid *kihachi = (ObjSolid *)work->kihachi->obj_head;
    Task *splash;
    int moving;

    switch (work->step) {
        case CAMERA_SET_STEP:
            PRINTF(("CAMERA_SET_STEP\n"));

            if (task->Etimer == 1) {
                (*dracam_set_steps)(work->cam, 25.0f);
                (*dracam_move_view)(work->cam, 2816.0f);
                (*dracam_move_pos)(work->cam, 7.0f, 45.0f, -83.0f);
                (*dracam_move_ipos)(work->cam, -84.0f, 26.0f, -49.0f);
                (*pl_act_set)(g_pl_1, PL_STATE_IDLE);
                (*SdSet2)(SD_FADE_OUT_FAST);
            }

            if (task->Etimer >= 30 && (*dracam_is_moving)(work->cam) == 0) {
                (*SdSet2)(0x2D);
                task->Etimer = 0;
                work->step = KIHACHI_SET_STEP;
            }
            break;

        case KIHACHI_SET_STEP:
            PRINTF(("KIHACHI_SET_STEP\n"));

            if ((*flag_test)(SAVE_FLAG_GOT_CUCUMBER) || (*flag_test)(SAVE_FLAG_GOT_MIRACLE_SNOW)) {
                kihachi->tx = -104.0f;
                kihachi->ty = -14.0f;
                kihachi->tz = -53.0f;
            }

            task->Etimer = 0;
            work->step = KIHACHI_JUMP_STEP;
            break;

        case KIHACHI_JUMP_STEP:
            if (task->Etimer == 1) {
                work->kihachi->Eflags_04 |= ENE_FLAG_VISIBLE;

                if ((*flag_test)(SAVE_FLAG_GOT_MIRACLE_SNOW)) {
                    (*ene_ctrl_set)(work->kihachi, 0x6C);
                } else {
                    (*ene_ctrl_set)(work->kihachi, 0x69);
                }
            }

            if (task->Etimer >= 2 && (*enemy_control)(work->kihachi) == 1) {
                splash = (*ene_util_2_effect_create)(task, kihachi_demo_mizupasha_init, kihachi->tx,
                                                     3.0f, kihachi->tz, 0x8000);
                if (splash != NULL) {
                    splash->wave.wave_no = WAVE_KIHACHI_DEMO_TLB;
                    splash->wave.data = (*wave_uty_get_addr)(WAVE_KIHACHI_DEMO_TLB);
                }

                (*SdSet2)(0x297);
                work->mizuyura = (*ene_util_2_effect_create)(task, kihachi_demo_mizuyura_init,
                                                             kihachi->tx, 3.0f, kihachi->tz, 0);
                if (work->mizuyura != NULL) {
                    work->mizuyura->wave.wave_no = WAVE_KIHACHI_DEMO_TLB;
                    work->mizuyura->wave.data = (*wave_uty_get_addr)(WAVE_KIHACHI_DEMO_TLB);
                }

                if ((*flag_test)(SAVE_FLAG_KIHACHI_HINT_READY)) {
                    (*flag_set_temp)(0);
                    work->step = KIHACHI_TALK_STEP;
                }

                if ((*flag_test)(SAVE_FLAG_GOT_CUCUMBER)
                    && !(*flag_test)(SAVE_FLAG_GOT_MIRACLE_SNOW)) {
                    (*dracam_set_steps)(work->cam, 10.0f);
                    (*dracam_move_pos)(work->cam, -69.0f, 17.0f, -69.0f);
                    (*dracam_move_ipos)(work->cam, -122.0f, 8.0f, -44.0f);
                    (*ene_util_set_anim)(work->kihachi, 2, 1.0f / 6, 0);
                    work->step = KIHACHI_CUCUMBER_STEP;
                }

                if ((*flag_test)(SAVE_FLAG_GOT_MIRACLE_SNOW)) {
                    (*dracam_set_steps)(work->cam, 10.0f);
                    (*dracam_move_pos)(work->cam, -69.0f, 17.0f, -69.0f);
                    (*dracam_move_ipos)(work->cam, -122.0f, 8.0f, -44.0f);
                    work->step = KIHACHI_SNOW_STEP;
                }

                (*scTalkStartPl)(SC_ZAZEN_354, 1);
            }
            break;

        case KIHACHI_CUCUMBER_STEP:
            if (kihachi->ani_fg & ANI_FG_END) {
                (*flag_set_temp)(1);
                (*ene_util_set_anim)(work->kihachi, 0, 1.0f / 3, 1);
                (*flag_set_temp)(0);
                work->step = KIHACHI_TALK_STEP;
            }
            break;

        case KIHACHI_SNOW_STEP:
            (*flag_set_temp)(0);
            work->step = KIHACHI_TALK_STEP;
            break;

        case KIHACHI_TALK_STEP:
            (*ene_util_2_lip_sync)(work->kihachi, 1);

            if ((*scenario_is_running)() == 0) {
                (*flag_clear_temp)(0);
                (*ene_move_stop)(work->kihachi);
                task->Etimer = 0;
                work->step = KIHACHI_DIVE_STEP;
            }
            break;

        case KIHACHI_DIVE_STEP:
            if (task->Etimer == 1) {
                if ((*flag_test)(SAVE_FLAG_GOT_MIRACLE_SNOW) && !(*flag_test_temp)(1)) {
                    (*ene_ctrl_set)(work->kihachi, 0x6D);
                } else {
                    (*ene_ctrl_set)(work->kihachi, 0x68);
                }

                splash = (*ene_util_2_effect_create)(task, kihachi_demo_mizupasha_init, kihachi->tx,
                                                     3.0f, kihachi->tz, 0x8000);
                if (splash != NULL) {
                    splash->wave.wave_no = WAVE_KIHACHI_DEMO_TLB;
                    splash->wave.data = (*wave_uty_get_addr)(WAVE_KIHACHI_DEMO_TLB);
                }

                (*SdSet2)(0x297);
            }

            if ((*enemy_control)(work->kihachi) == 1) {
                (*tsk_kill_with_children)(work->mizuyura);
                work->mizuyura = NULL;
                task->Etimer = 0;
                work->step = DEMO_END_STEP;
            }
            break;

        case DEMO_END_STEP:
            PRINTF(("DEMO_END STEP\n"));

            if (task->Etimer == 1) {
                (*tsk_kill_with_children)(work->kihachi);
                (*dracam_set_steps)(work->cam, 30.0f);
                (*dracam_move_view)(work->cam, KIHACHI_DEMO_WORK(task)->fov_angle);
                (*dracam_move_pos)(work->cam, -11.0f, 25.0f, -53.0f);
                (*dracam_move_ipos)(work->cam, -59.0f, 26.0f, -50.0f);
                (*SdSet)(SD_FADE_OUT_FAST);
            }

            moving = (*dracam_is_moving)(work->cam);
            if (moving == 0) {
                (*tsk_chg)(kihachi_demo_end);
            }
            break;
    }

    if (work->cam != NULL) {
        (*dracam_copy_cam)(work->cam, work->key);
    }

    task->Etimer++;
}

void kihachi_demo_end(Task *task, ObjSolid *obj)
{
    KihachiDemoSubWork *work = KIHACHI_DEMO_WORK(task)->work;
    AnimeCamera *key = (*dracam_get_cam)(work->cam);

    PRINTF(("DEMO_END\n"));
    (*gauge_show)();
    work->key = key;
    task->Eplayer->rx = 0;
    task->Eplayer->rz = 0;
    g_pl_1->Pangle = task->Eplayer->ry;
    g_sys->pl_event_mode = 0;

#ifndef JAPAN_0
    (*ene_talk_unlock_input)();
#else
    g_sys->event_input_locked = 0;
#endif

    g_cam_obj->hidden = 0;
    g_cam_task->Ctarget_blend_frames = 30;

    if (work->cam != NULL) {
        (*dracam_destroy)(work->cam);
        work->cam = NULL;
    }

    if (work->light != NULL) {
        (*tsk_kill_with_children)(work->light);
        work->light = NULL;
    }

    (*SdSet2)(0x6B);
    task->Estep_count = 30;
    PRINTF(("DEMO: プレーヤー距離チェック[離れて]\n"));

    ENE_TALK_SEQUENCE_FAR(task, kihachi_demo_wait_pl_far, kihachi_demo_wait_again);
}

void kihachi_demo_wait_again(Task *task, ObjSolid *obj)
{
    PRINTF(("DEMO: プレーヤー距離チェック[来て]\n"));
    task->Estep_count = 6;
    ENE_TALK_SEQUENCE_FAR(task, kihachi_demo_wait_pl_near, kihachi_demo_wait_pl);
}

void kihachi_demo_kihachi_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_MOVE;
    PRINTF(("Set [Kihachi]\n"));
    task->Etype2 = 789;

    (*ene_util_shadow_create)(task, 5, 0);
    (*tsk_chg_before_for)(task, ene_util_before);
    (*tsk_chg_after_for)(task, ene_util_after);
    task->Eid = g_ene_mgr.next_id;
    g_ene_mgr.next_id++;
    task->Etalk_speed = 0x2A;
    (*ene_util_set_anim)(task, 0, 1.0f / 3, 1);
    obj->header.pri = 3;
    (*tsk_chg)(kihachi_demo_kihachi_hover);
}

void kihachi_demo_kihachi_hover(Task *task, ObjSolid *obj)
{
    if ((*flag_test_temp)(0)) {
        (*ene_move_hover)(task, 0.05f, 16.0f);
    }
}

void kihachi_demo_mizupasha_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_VISIBLE;
    PRINTF(("Set [Mizupasha]\n"));
    task->Etype2 = 269;

    (*tsk_chg_before_for)(task, ene_util_before);
    (*tsk_chg_after_for)(task, ene_util_after);
    task->Eid = g_ene_mgr.next_id;
    g_ene_mgr.next_id++;
    (*ene_util_set_model_scaled)(task, 0);

    obj->sx = obj->sz = 0.005f;
    obj->sy = 0.03f;
    obj->header.pri = 6;
    obj->init_glist = (Gfx *)((unsigned int)(*ene_util_env_color_dl)(task, 0x80, 0xFF, 0xFF, 0xFF)
                              | ANIME_GLIST_COPY);

    task->Etimer = 0;
    (*tsk_chg)(kihachi_demo_mizupasha_main);
}

void kihachi_demo_mizupasha_main(Task *task, ObjSolid *obj)
{
    if (task->Etimer < 9.0) {
        obj->sx += 0.001;
        obj->sz += 0.001;
        obj->sy += 0.005;
    }

    if (task->Etimer > 9.0) {
        obj->sx += 0.001;
        obj->sz += 0.001;
        obj->sy -= 0.005;
    }

    if (obj->sy <= 0.0) {
        (*tsk_kill_self_and_children)();
    } else {
        task->Etimer++;
    }
}

void kihachi_demo_mizuyura_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_TEX_ANIMATE | ENE_FLAG_TEX_WAVE_2 | ENE_FLAG_VISIBLE;
    PRINTF(("Set [Mizuyura]\n"));
    task->Etype2 = 1;

    (*tsk_chg_before_for)(task, ene_util_before);
    (*tsk_chg_after_for)(task, ene_util_after);
    task->Eid = g_ene_mgr.next_id;
    g_ene_mgr.next_id++;
    (*ene_util_set_model_scaled)(task, 8);
    (*ocs_player_tex_anim_set)(task, 4, 0.001f, 1);

    obj->sy = obj->sx = obj->sz = 0.1f;
    obj->header.pri = 6;
    obj->init_glist =
        (Gfx *)((unsigned int)(*kihachi_demo_env_color_dl)(task, 0x80, 0xFF, 0xFF, 0xFF)
                | ANIME_GLIST_COPY);
    (*tsk_chg)(kihachi_demo_mizuyura_idle);
}

void kihachi_demo_mizuyura_idle(Task *task, ObjSolid *obj) {}

void kihachi_demo_bubbles_init(Task *task, ObjSolid *obj)
{
    ObjSolid *bubble;
    Gfx *gfx;
    int i;

    task->Eflags_04 = ENE_FLAG_VISIBLE;
    PRINTF(("泡セット\n"));
    task->Etype2 = 1;
    (*ene_util_face_cam)(task);

    for (i = 0; i < 20; i++) {
        bubble = (*ene_util_add_model)(task, 9);
        bubble->tx = obj->tx + (*ene_util_rand)(100) / 10;
        bubble->ty = obj->ty + i * 0.8;
        bubble->tz = obj->tz + (*ene_util_rand)(100) / 10;
        bubble->rx = ANGLE_BILLBOARD;
        bubble->ry = ANGLE_BILLBOARD;
        bubble->rz = ANGLE_BILLBOARD;
        bubble->sx = 0.007f;
        bubble->sy = 0.007f;
        bubble->sz = 0.007f;
        bubble->header.pri = 6;

        gfx = (*ene_util_2_env_color_dl)(bubble, 0x80, 0xFF, 0xFF, 0xFF);
        bubble->init_glist = (Gfx *)((unsigned int)gfx | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
    }

    (*tsk_chg_before_for)(task, ene_util_before);
    (*tsk_chg_after_for)(task, ene_util_after);
    task->Eid = g_ene_mgr.next_id;
    g_ene_mgr.next_id++;
    (*tsk_chg)(kihachi_demo_bubbles_main);
}

void kihachi_demo_bubbles_main(Task *task, ObjSolid *obj)
{
    ObjSolid *bubble = (ObjSolid *)obj->header.next;
    int i;

    for (i = 0; i < 20; i++) {
        bubble->ty += 0.1;
        bubble->tx = (*ene_util_rand)(5) / 10 + bubble->tx;
        bubble->tz = (*ene_util_rand)(5) / 10 + bubble->tz;

        if (bubble->ty >= 4.0f) {
            bubble->tx = obj->tx + (*ene_util_rand)(50) / 10;
            bubble->ty = obj->ty;
            bubble->tz = obj->tz + (*ene_util_rand)(50) / 10;
        }

        bubble = (ObjSolid *)bubble->header.next;
        if (bubble == NULL) {
            break;
        }
    }
}

void kihachi_demo_sisiodosi_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_UNK_80 | ENE_FLAG_MOVE
                    | ENE_FLAG_HITTABLE | ENE_FLAG_NO_DMG | ENE_FLAG_ANIMATE_BACKWARDS;
    PRINTF(("ししおどしセット\n"));
    task->Etype2 = 982;
    task->Ehealth = 100;

    (*ene_util_set_anim)(task, 0, 1.0f / 30, 0);
    (*ene_util_set_hit_cylinder)(task, 100, 100, 0);
    task->Esisiodosi_state = 0;
    (*tsk_chg)(kihachi_demo_sisiodosi_wait_hit);
}

void kihachi_demo_sisiodosi_wait_hit(Task *task, ObjSolid *obj)
{
    Task *hitter;

    if (task->Eflags_0c & ENE_STATE_GOT_HIT) {
        hitter = task->hit_by;
        if (hitter != NULL) {
            PRINTF(("攻撃を受けました\n"));
            (*SdSet2)(0x24F);
            task->Ehealth = 100;
            (*tsk_chg)(kihachi_demo_sisiodosi_tip);
        }
    }
}

void kihachi_demo_sisiodosi_tip(Task *task, ObjSolid *obj)
{
    obj->rx = (obj->rx + 8) & 0x3FF;
    if (obj->rx >= 70) {
        obj->rx = 70;
        (*tsk_chg)(kihachi_demo_sisiodosi_drop_ginneko);
    }
}

void kihachi_demo_sisiodosi_drop_ginneko(Task *task, ObjSolid *obj)
{
    Task *child;

    if ((*flag_test)(SAVE_FLAG_SILVER_CAT_WATERING_HOLE) || (*flag_test_temp)(2)) {
        PRINTF(("銀猫取ってます or 銀猫既にセットしてます\n"));
        (*tsk_chg)(kihachi_demo_sisiodosi_tip_back);
    } else {
        PRINTF(("銀猫落とす管理をします\n"));
        child = (*ene_util_2_effect_create)(task, kihachi_demo_ginneko_init, -6.0f, 125.0f, -102.0f,
                                            0x8000);
        if (child != NULL) {
            child->wave.wave_no = WAVE_KIHACHI_DEMO_TLB;
            child->wave.data = (*wave_uty_get_addr)(WAVE_KIHACHI_DEMO_TLB);
        }

        (*tsk_chg)(kihachi_demo_sisiodosi_tip_back);
    }
}

void kihachi_demo_sisiodosi_tip_back(Task *task, ObjSolid *obj)
{
    obj->rx = (obj->rx - 16) & 0x3FF;
    if (obj->rx > 0x300) {
        obj->rx = 0;
    }

    if (obj->rx == 0) {
        (*SdSet2)(0x273);
        (*tsk_chg)(kihachi_demo_sisiodosi_wait_hit);
    }
}

void kihachi_demo_ginneko_init(Task *task, ObjSolid *obj)
{
    Task *object;

    object = (*ene_util_create_child)(task, pickups_maneki_gin_init, ENE_CATEGORY_ITEM);
    if (object != NULL) {
        PRINTF(("銀猫落ちる\n"));
        (*flag_set_temp)(2);
        object->wave.wave_no = WAVE_PICKUPS_TLB;
        object->wave.data = (*wave_uty_get_addr)(WAVE_PICKUPS_TLB);
        object->Eid = g_ene_mgr.next_id;
        g_ene_mgr.next_id++;
        (*tsk_chg_before_for)(object, ene_util_before);
        (*tsk_chg_after_for)(object, ene_util_after);

        ((ObjSolid *)object->obj_head)->tx = -6.0f;
        ((ObjSolid *)object->obj_head)->ty = 125.0f;
        ((ObjSolid *)object->obj_head)->tz = -102.0f;
        object->Ebuf00I = 0xEE << 16;

        task->Eginneko_object = object;
        (*tsk_chg)(kihachi_demo_ginneko_fall);
    } else {
        PRINTF(("銀猫発生失敗しました\n"));
        (*tsk_kill_self_and_children)();
    }
}

void kihachi_demo_ginneko_fall(Task *task, ObjSolid *obj)
{
    Task *object = task->Eginneko_object;
    ObjSolid *node = (ObjSolid *)object->obj_head;

    node->ty -= 1.0f;

    if (node->ty < 35.0f) {
        (*tsk_kill_self)();
    }
}

void kihachi_demo_wait_pl_near(Task *task, ObjSolid *obj)
{
    if ((*ene_move_is_pl_within_xz)(task, task->Estep_count)) {
        (*tsk_chg)(task->Enext_exec);
        task->exec[1](task, task->obj_head);
    }
}

void kihachi_demo_wait_pl_far(Task *task, ObjSolid *obj)
{
    if (!(*ene_move_is_pl_within_xz)(task, task->Estep_count)) {
        (*tsk_chg)(task->Enext_exec);
        task->exec[1](task, task->obj_head);
    }
}

Gfx *kihachi_demo_env_color_dl(Task *task, int alpha, int r, int g, int b)
{
    ObjSolid *head = (ObjSolid *)task->obj_head;
    Gwords *start = head->work;
    Gwords *dl = start;
    int size;

    head->header.pri = 7;
    gSPDisplayList(dl++, g_ene_move_decal_dl);
    gDPSetEnvColor(dl++, r, g, b, alpha);
    gSPEndDisplayList(dl++);
    size = (unsigned int)start - (unsigned int)dl;
    (*osWritebackDCache)(start, size);

    return (Gfx *)start;
}
