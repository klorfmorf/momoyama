/*
 * Author: Masaru Moriwaki (likely)
 */

#include "enemy_tlb/sasuke_join_demo.h"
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
#include "sys/dracam.h"
#include "sys/flag.h"
#include "sys/scenario.h"
#include "sys/sd_main.h"
#include "sys/sys.h"
#include "sys/tsk.h"
#include "sys/wave_uty.h"
#include "waves/enums.h"

#ifdef EUROPE
#define ene_util_set_anim ene_util_2_set_anim
#endif

typedef enum SasukeJoinDemoStep {
    INIT_STEP = 0,
    GATTAI_HEAD_STEP = 3,
    SASPARTS_CL_STEP = 1,
    GATTAI_BODY_STEP = 2,
    PARTS_CLEAR_STEP = 14,
    SASUKE_LOAD_STEP = 4,
    SASUKE_LOAD_END_STEP = 15,
    SASUKE_PIKA_STEP = 16,
    CAMERA_SET_STEP = 5,
    SASUKE_STAND_STEP = 6,
    CAMERA_PAN_STEP = 7,
    SASUKE_SURPRISED_STEP = 8,
    SASUKE_TALK_STEP = 12,
    SASUKE_TALK_STEP2 = 9,
    SASUKE_TALK_STEP3 = 13,
    BLACK_OUT_STEP = 11,
    END_STEP = 10
} SasukeJoinDemoStep;

// clang-format off

// <<<<< data >>>>>
int g_sasuke_join_demo_face_point[3] = { -10, -60, 299 };

unsigned short g_sasuke_join_demo_parts_waves[] = { WAVE_SASUKE_BATTERY, 0 };

unsigned short g_sasuke_join_demo_body_waves[] = { WAVE_SASUKE_DEMO, 0 };
// clang-format on

void sasuke_join_demo_init(Task *task, ObjSolid *obj)
{
    SasukeJoinDemoWork *work;

    task->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;

    if (!(*flag_test)(SAVE_FLAG_GOT_SASUKE_BATTERY_1) || (*flag_test)(SAVE_FLAG_SASUKE_JOINED)) {
        PRINTF(("DEMO: サスケの下半身を取ってません or サスケ参入してます\n"));
        (*tsk_kill_self_and_children)();
        return;
    }

    task->Etask_work = work = (*amem_alloc)(g_sys->memory_blocks, sizeof(SasukeJoinDemoWork));
    if (work == NULL) {
        PRINTF(("サスケデモのバッファ確保に失敗しました。\n"));
        (*tsk_kill_self_and_children)();
        return;
    }

    (*tsk_chg)(sasuke_join_demo_wait_parts);
}

void sasuke_join_demo_wait_parts(Task *task, ObjSolid *obj)
{
    if (sasuke_join_demo_load_parts_step() == 0) {
        PRINTF(("サスケパーツ展開終了\n"));
        (*tsk_chg)(sasuke_join_demo_check_head);
    }
}

void sasuke_join_demo_check_head(Task *task, ObjSolid *obj)
{
    if ((*flag_test)(SAVE_FLAG_SASUKE_HEAD_OUT)) {
        PRINTF(("DEMO: サスケの首出てます！！\n"));
        (*tsk_chg)(sasuke_join_demo_set_parts);
    } else {
        PRINTF(("DEMO: シナリオトリガーの初期化\n"));
        (*flag_clear)(SAVE_FLAG_SCENARIO_TRIGGER_1);
        (*flag_clear)(SAVE_FLAG_SCENARIO_TRIGGER_2);
        (*flag_clear)(SAVE_FLAG_SCENARIO_TRIGGER_3);
        PRINTF(("DEMO: サスケの首まだです！！\n"));
        (*tsk_chg)(sasuke_join_demo_wait_photo);
    }
}

void sasuke_join_demo_nop(void) {}

void sasuke_join_demo_wait_photo(Task *task, ObjSolid *obj)
{
    PRINTF(("DEMO: カラクリカメラチェックします！！\n"));

    if (g_pl_1->hit_kind == HIT_KIND_PL_CAMERA && sasuke_join_demo_is_pl_facing(task)) {
        PRINTF(("カラクリカメラ使用しました\n"));
        (*ene_talk_lock_input)();
        task->Etimer = 30;
        (*tsk_chg)(sasuke_join_demo_wait_sound);
    }
}

void sasuke_join_demo_wait_sound(Task *task, ObjSolid *obj)
{
    if (task->Etimer == 15.0) {
        (*SdSet2)(300);
    }
    if (task->Etimer-- > 0) {
        return;
    }

    task->Etimer = 1;
    (*tsk_chg)(sasuke_join_demo_set_dracam);
}

void sasuke_join_demo_set_dracam(Task *task, ObjSolid *obj)
{
    SasukeJoinDemoWork *work = task->Etask_work;
    AnimeCamera *key;

    if (task->Etimer-- > 0) {
        return;
    }

    PRINTF(("DEMO: ドラカムセット\n"));
    work->key = (AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK);
    work->cam = (*dracam_create)(task, 0);
    work->light = (*dralig_create)(task, 0);

    (*dracam_set_pos)(work->cam, -8.0f, 217.0f, -654.0f);
    (*dracam_set_ipos)(work->cam, -9.0f, 175.0f, -468.0f);
    g_cam_obj->hidden = 1;

    key = (*dracam_get_cam)(work->cam);
    key->scissor0 = 8;
    key->scissor1 = 16;
    key->scissor2 = 312;
    key->scissor3 = 224;

    (*gauge_hide)();
    task->Etimer = 0;

    if (!(*flag_test)(SAVE_FLAG_SASUKE_HEAD_OUT)) {
        (*dracam_set_view)(work->cam, 0xB00);
        (*dracam_set_pos)(work->cam, -8.0f, 217.0f, -654.0f);
        (*dracam_set_ipos)(work->cam, -9.0f, 175.0f, -468.0f);

        (*dralig_set_dir)(work->light, 100.0f, 0.0f, 0.0f);
        (*dralig_set_color)(work->light, 0xFF, 0xFF, 0xFF);
        (*dralig_set_ambient)(work->light, 0x60, 0x60, 0x60);

        PRINTF(("首セット & カメラパンセット\n"));
        (*tsk_chg)(sasuke_join_demo_pan_cam);
    } else {
        key->near = 10.0f;
        (*dracam_set_view)(work->cam, 0xA00);
        (*dracam_set_pos)(work->cam, 97.0f, -60.0f, 330.0f);
        (*dracam_set_ipos)(work->cam, 60.0f, -28.0f, 170.0f);

        (*dralig_set_dir)(work->light, 0.0f, 0.0f, 100.0f);
        (*dralig_set_color)(work->light, 0xFF, 0xFF, 0xFF);
        (*dralig_set_ambient)(work->light, 0x60, 0x60, 0x60);

        PRINTF(("サスケ参入シーンへ\n"));
        (*tsk_chg)(sasuke_join_demo_main);
    }
}

void sasuke_join_demo_pan_cam(Task *task, ObjSolid *obj)
{
    SasukeJoinDemoWork *work = task->Etask_work;

    if (task->Etimer == 0) {
        PRINTF(("DEMO: カメラ首に向かってパン\n"));
#ifdef EUROPE
        (*dracam_set_steps)(work->cam, 41.0f);
#else
        (*dracam_set_steps)(work->cam, 50.0f);
#endif
        (*dracam_move_pos)(work->cam, -9.0f, 324.0f, 247.0f);
        (*dracam_move_ipos)(work->cam, -2.0f, 301.0f, 322.0f);
    }

    if (!(*dracam_is_moving)(work->cam)) {
        PRINTF(("DEMO: カメラ首セット\n"));
        task->Etimer = 0;
        (*tsk_chg)(sasuke_join_demo_set_parts);
    } else {
        task->Etimer++;
    }
}

void sasuke_join_demo_set_parts(Task *task, ObjSolid *obj)
{
    Task *part;
    SasukeJoinDemoWork *work = task->Etask_work;

    if (task->Etimer == 0) {
        part = (*ene_util_2_effect_create)(task, sasuke_join_demo_battery_black_init, -3.0f, 301.0f,
                                           305.0f, 0x1CF);
        work->battery_black = part;
        if (work->battery_black != NULL) {
            work->battery_black->wave.wave_no = WAVE_SASUKE_JOIN_DEMO_TLB;
            work->battery_black->wave.data = (*wave_uty_get_addr)(WAVE_SASUKE_JOIN_DEMO_TLB);
        }

        part =
            (*ene_util_2_effect_create)(task, sasuke_join_demo_body_init, 8.0f, -7.0f, -166.0f, 0);
        work->body = part;
        if (work->body != NULL) {
            work->body->wave.wave_no = WAVE_SASUKE_JOIN_DEMO_TLB;
            work->body->wave.data = (*wave_uty_get_addr)(WAVE_SASUKE_JOIN_DEMO_TLB);
        }

        part = (*ene_util_2_effect_create)(task, sasuke_join_demo_battery_red_init, 8.0f, -7.0f,
                                           -166.0f, 0);
        work->battery_red = part;
        if (work->battery_red != NULL) {
            work->battery_red->wave.wave_no = WAVE_SASUKE_JOIN_DEMO_TLB;
            work->battery_red->wave.data = (*wave_uty_get_addr)(WAVE_SASUKE_JOIN_DEMO_TLB);
        }

        (*flag_set)(SAVE_FLAG_SASUKE_HEAD_OUT);
    }

    ((ObjSolid *)work->battery_black->obj_head)->tx += 0;
    ((ObjSolid *)work->battery_black->obj_head)->ty += 0;
    ((ObjSolid *)work->battery_black->obj_head)->tz += 0;
    ((ObjSolid *)work->battery_black->obj_head)->rx =
        (((ObjSolid *)work->battery_black->obj_head)->rx + 0) & 0x3FF;
    ((ObjSolid *)work->battery_black->obj_head)->ry =
        (((ObjSolid *)work->battery_black->obj_head)->ry + 1) & 0x3FF;
    ((ObjSolid *)work->battery_black->obj_head)->rz =
        (((ObjSolid *)work->battery_black->obj_head)->rz + 0) & 0x3FF;
    ((ObjSolid *)work->battery_black->obj_head)->sx *= 1.0;
    ((ObjSolid *)work->battery_black->obj_head)->sy *= 1.0;
    ((ObjSolid *)work->battery_black->obj_head)->sz *= 1.0;

    if (task->Etimer == 60) {
        g_cam_obj->hidden = 0;

        if (work->cam != NULL) {
            g_cam_task->Ctarget_blend_frames = 90;
            PRINTF(("DEMO: ドラカム死ぬ\n"));
            (*dracam_destroy)(work->cam);
            work->cam = NULL;
        }

        if (work->light != NULL) {
            (*tsk_kill_with_children)(work->light);
            work->light = NULL;
        }

        (*gauge_show)();
        (*ene_talk_unlock_input)();
        (*tsk_chg)(sasuke_join_demo_wait_head_touch);
    } else {
        task->Etimer++;
    }
}

void sasuke_join_demo_wait_head_touch(Task *task, ObjSolid *obj)
{
    SasukeJoinDemoWork *work = task->Etask_work;

    if (work->battery_black->Eflags_0c & ENE_STATE_TOUCHED) {
        PRINTF(("サスケの首に当たった!!\n"));
        (*ene_talk_lock_input)();
        (*ene_talk_stop_enemies)();

        if (work->battery_black->Epart_child != NULL) {
            (*tsk_kill_with_children)(&(*(work->battery_black->Epart_child)));
        }

        task->Etimer = 0;
        (*tsk_chg)(sasuke_join_demo_take_head);
    }
}

void sasuke_join_demo_take_head(Task *task, ObjSolid *obj)
{
    SasukeJoinDemoWork *work = task->Etask_work;
    Task *child;

    PRINTF(("サスケの首を得た!!\n"));
    (*scTalkStart)(SC_KYOTU_129);

    child = (*ene_util_sparkle_create)(&(*(work->battery_black)), 0);
    if (child != NULL) {
        child->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
    }

    (*ene_util_2_fade_create)(task, 0, 0, 0);
    work->battery_black->Eflags_04 &= ~ENE_FLAG_VISIBLE;
    (*tsk_chg)(sasuke_join_demo_wait_fade);
}

void sasuke_join_demo_wait_fade(Task *task, ObjSolid *obj)
{
    if ((*scenario_is_running)()) {
        return;
    }

    (*pl_act_set)(g_pl_1, PL_STATE_IDLE);

    if ((*ene_util_2_fade_out)(task)) {
        return;
    }

    PRINTF(("フェードアウトOK!!\n"));
    (*gauge_hide)();
    task->Etimer = 30;
    (*tsk_chg)(sasuke_join_demo_set_dracam);
}

void sasuke_join_demo_main(Task *task, ObjSolid *obj)
{
    SasukeJoinDemoWork *work = task->Etask_work;
    Task *sparkle;
    unsigned short facing;
    int alpha = task->Etask_alpha;
    int control;

    switch (work->step) {
        case INIT_STEP:
            PRINTF(("サスケ合体デモ初期化ステップ\n"));
            (*scTalkStartPl)(SC_DOUTYU_496, 1);
            task->Eplayer->tx = 6.0f;
            task->Eplayer->ty = -62.0f;
            task->Eplayer->tz = 375.0f;

            g_sys->color_fade->header.pri = 10;
            work->battery_black->Eflags_04 |= ENE_FLAG_VISIBLE;
            work->body->Eflags_04 |= ENE_FLAG_VISIBLE;
            work->battery_red->Eflags_04 |= ENE_FLAG_VISIBLE;

            OBJ_SOLID_SET(((ObjSolid *)work->battery_black->obj_head), 39.0f, -57.0f, -408.0f,
                          0x100, 0, 0, 0.8f);
            ((ObjSolid *)work->battery_black->obj_head)->header.pri = 11;
            OBJ_SOLID_SET(((ObjSolid *)work->body->obj_head), -15.0f, 5.0f, -400.0f, 0x100, 0, 0,
                          0.5f);
            ((ObjSolid *)work->body->obj_head)->header.pri = 11;
            OBJ_SOLID_SET(((ObjSolid *)work->battery_red->obj_head), -46.0f, -57.0f, -413.0f, 0x100,
                          0, 0, 0.8f);
            ((ObjSolid *)work->battery_red->obj_head)->header.pri = 11;

            (*dracam_set_view)(work->cam, 0x1400);
            (*dracam_set_pos)(work->cam, -16.0f, -51.0f, -417.0f);
            (*dracam_set_ipos)(work->cam, -16.0f, -51.0f, -328.0f);

            (*SdSet2)(0x4E);
            task->Etimer = 0;
            work->step = GATTAI_HEAD_STEP;
            break;

        case GATTAI_HEAD_STEP:
            PRINTF(("GATTAI_HEAD_STEP\n"));

            if (task->Etimer == 1) {
                (*SdSet2)(0x145);
            }

            if (((ObjSolid *)work->battery_red->obj_head)->tz < 50.0f) {
#ifdef EUROPE
                OBJ_SOLID_STEP(((ObjSolid *)work->battery_red->obj_head), 0, 0, 21.6, 0, 0, -0x30,
                               -0.012);
#else
                OBJ_SOLID_STEP(((ObjSolid *)work->battery_red->obj_head), 0, 0, 18.0, 0, 0, -0x30,
                               -0.01);
#endif
            } else {
                ((ObjSolid *)work->battery_red->obj_head)->rx = 0;
                ((ObjSolid *)work->battery_red->obj_head)->rz = 0;
#ifdef EUROPE
                OBJ_SOLID_STEP(((ObjSolid *)work->battery_red->obj_head), 0, 21.6, 0, 0, -0x30, 0,
                               0);
#else
                OBJ_SOLID_STEP(((ObjSolid *)work->battery_red->obj_head), 0, 18.0, 0, 0, -0x30, 0,
                               0);
#endif
            }

            sparkle = (*ene_util_2_effect_create)(
                task, sasuke_join_demo_sparkle_init, ((ObjSolid *)work->battery_red->obj_head)->tx,
                ((ObjSolid *)work->battery_red->obj_head)->ty,
                ((ObjSolid *)work->battery_red->obj_head)->tz, 0x8000);
            if (sparkle != NULL) {
                sparkle->wave.wave_no = WAVE_SASUKE_JOIN_DEMO_TLB;
                sparkle->wave.data = (*wave_uty_get_addr)(WAVE_SASUKE_JOIN_DEMO_TLB);
                sparkle->Etimer = task->Etimer;
                sparkle->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
            }

            if (((ObjSolid *)work->battery_red->obj_head)->ty >= 367.0f) {
                (*tsk_kill_with_children)(work->battery_red);
                task->Etimer = 0;
                work->step = SASPARTS_CL_STEP;
            }
            break;

        case SASPARTS_CL_STEP:
            PRINTF(("SASPARTS_CL_STEP\n"));

            if (task->Etimer == 1) {
                (*SdSet2)(0x146);
            }

            if (((ObjSolid *)work->battery_black->obj_head)->tz <= 50.0f) {
#ifdef EUROPE
                OBJ_SOLID_STEP(((ObjSolid *)work->battery_black->obj_head), 0, 0, 21.6, 0, 0, 0x30,
                               -0.012);
#else
                OBJ_SOLID_STEP(((ObjSolid *)work->battery_black->obj_head), 0, 0, 18.0, 0, 0, 0x30,
                               -0.01);
#endif
            } else {
                ((ObjSolid *)work->battery_black->obj_head)->rx = 0;
                ((ObjSolid *)work->battery_black->obj_head)->rz = 0;
#ifdef EUROPE
                OBJ_SOLID_STEP(((ObjSolid *)work->battery_black->obj_head), 0, 21.6, 0, 0, 0x30, 0,
                               0);
#else
                OBJ_SOLID_STEP(((ObjSolid *)work->battery_black->obj_head), 0, 18.0, 0, 0, 0x30, 0,
                               0);
#endif
            }

            sparkle = (*ene_util_2_effect_create)(task, sasuke_join_demo_sparkle_init,
                                                  ((ObjSolid *)work->battery_black->obj_head)->tx,
                                                  ((ObjSolid *)work->battery_black->obj_head)->ty,
                                                  ((ObjSolid *)work->battery_black->obj_head)->tz,
                                                  0x8000);
            if (sparkle != NULL) {
                sparkle->wave.wave_no = WAVE_SASUKE_JOIN_DEMO_TLB;
                sparkle->wave.data = (*wave_uty_get_addr)(WAVE_SASUKE_JOIN_DEMO_TLB);
                sparkle->Etimer = task->Etimer;
                sparkle->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
            }

            if (((ObjSolid *)work->battery_black->obj_head)->ty >= 367.0f) {
                (*tsk_kill_with_children)(work->battery_black);
                task->Etimer = 0;
                work->step = GATTAI_BODY_STEP;
            }
            break;

        case GATTAI_BODY_STEP:
            if (task->Etimer == 1) {
                (*SdSet2)(0x147);
            }

            if (((ObjSolid *)work->body->obj_head)->tz <= 50.0f) {
#ifdef EUROPE
                OBJ_SOLID_STEP(((ObjSolid *)work->body->obj_head), 0, -1.2, 21.6, 0, 0, 0, -0.012);
#else
                OBJ_SOLID_STEP(((ObjSolid *)work->body->obj_head), 0, -1.0, 18.0, 0, 0, 0, -0.01);
#endif
            } else {
                ((ObjSolid *)work->body->obj_head)->rx = 0;
#ifdef EUROPE
                OBJ_SOLID_STEP(((ObjSolid *)work->body->obj_head), 0, 21.6, 0, 0, 0, 0, 0);
#else
                OBJ_SOLID_STEP(((ObjSolid *)work->body->obj_head), 0, 18.0, 0, 0, 0, 0, 0);
#endif
            }

            sparkle = (*ene_util_2_effect_create)(task, sasuke_join_demo_sparkle_init,
                                                  ((ObjSolid *)work->body->obj_head)->tx,
                                                  ((ObjSolid *)work->body->obj_head)->ty,
                                                  ((ObjSolid *)work->body->obj_head)->tz, 0x8000);
            if (sparkle != NULL) {
                sparkle->wave.wave_no = WAVE_SASUKE_JOIN_DEMO_TLB;
                sparkle->wave.data = (*wave_uty_get_addr)(WAVE_SASUKE_JOIN_DEMO_TLB);
                sparkle->Etimer = task->Etimer;
                sparkle->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
            }

            if (((ObjSolid *)work->body->obj_head)->ty >= 367.0f) {
                (*tsk_kill_with_children)(work->body);
                task->Etimer = 0;
                work->step = PARTS_CLEAR_STEP;
            }
            break;

        case PARTS_CLEAR_STEP:
            PRINTF(("DEMO: サスケのパーツウェーブクリア\n"));
            sasuke_join_demo_clear_parts();
            task->Etimer = 0;
            work->step = SASUKE_LOAD_STEP;
            break;

        case SASUKE_LOAD_STEP:
            PRINTF(("DEMO: サスケ本体ウェーブ展開\n"));

            if (!sasuke_join_demo_load_body_step()) {
                task->Etimer = 0;
                work->step = SASUKE_LOAD_END_STEP;
            }
            break;

        case SASUKE_LOAD_END_STEP:
            PRINTF(("サスケ展開終了\n"));
            task->Etimer = 0;
            work->step = SASUKE_PIKA_STEP;
            break;

        case SASUKE_PIKA_STEP:
            PRINTF(("サスケ姿現す\n"));
            PRINTF(("SASUKE_PIKA_STEP\n"));

            if (task->Etimer == 1) {
                (*ene_util_2_fade_set_color)(task, 0, 0, 0xFF, 0xFF);
            }

#ifdef EUROPE
            if (task->Etimer < 12 && !(task->Etimer % 2)) {
#else
            if (task->Etimer < 16 && !(task->Etimer % 2)) {
#endif
                (*ene_util_2_fade_set_color)(task, 0, 0, 0xFF, 0xFF);
            } else {
                (*ene_util_2_fade_set_color)(task, 0, 0, 0, 0xFF);
            }

#ifdef EUROPE
            if (task->Etimer == 11) {
#else
            if (task->Etimer == 15) {
#endif
                (*ene_util_2_fade_set_color)(task, 0xFF, 0xFF, 0xFF, 0xFF);
                alpha = task->Etask_alpha = 0xFF;

                work->sasuke = (*ene_util_2_effect_create)(task, sasuke_join_demo_sasuke_init,
                                                           -14.0f, -59.0f, -364.0f, 0);
                if (work->sasuke != NULL) {
                    work->sasuke->wave.wave_no = WAVE_SASUKE_JOIN_DEMO_TLB;
                    work->sasuke->wave.data = (*wave_uty_get_addr)(WAVE_SASUKE_JOIN_DEMO_TLB);
                    work->sasuke->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
                    ((ObjSolid *)work->sasuke->obj_head)->header.pri = 11;
                    (*SdSet2)(0x148);
                }
            }

#ifdef EUROPE
            if (task->Etimer >= 20 && alpha >= 2) {
                alpha -= 6;
#else
            if (task->Etimer >= 25 && alpha >= 2) {
                alpha -= 5;
#endif

                if (alpha < 2) {
                    alpha = 1;
                }

                task->Etask_alpha = alpha;
                (*ene_util_2_fade_set_color)(task, alpha, alpha, alpha, 0xFF);
            }

#ifdef EUROPE
            if (task->Etimer >= 20 && alpha < 2) {
#else
            if (task->Etimer >= 25 && alpha < 2) {
#endif
                work->sasuke->Eflags_04 &= ~ENE_FLAG_VISIBLE;
                (*ene_util_2_fade_set_color)(task, 0, 0, 0, 0xFF);
                task->Etimer = 0;
                work->step = CAMERA_SET_STEP;
            }
            break;

        case CAMERA_SET_STEP:
            PRINTF(("CAMERA_SET_STEP\n"));

            if (task->Etimer == 1) {
                g_pl_1->Pcontrol->forced_move = 0;
                g_sys->pl_event_mode = 2;
                g_pl_1->Pcontrol->forced_move = 0;

                task->Eplayer->tx = 73.0f;
                task->Eplayer->ty = -62.0f;
                task->Eplayer->tz = 313.0f;
                task->Eplayer->ry = 0x200;
                task->Eplayer->rx = 0;
                task->Eplayer->rz = 0;

                g_pl_1->Pangle = 0x200;
                g_pl_shadow_obj->tx = g_pl_follow_obj->tx = task->Eplayer->tx;
                g_pl_shadow_obj->ty = g_pl_follow_obj->ty = task->Eplayer->ty;
                g_pl_shadow_obj->tz = g_pl_follow_obj->tz = task->Eplayer->tz;
                g_pl_shadow_obj->ry = g_pl_follow_obj->ry = task->Eplayer->ry;

                (*pl_act_set)(g_pl_1, PL_STATE_IDLE);
                work->sasuke->Eflags_04 |= ENE_FLAG_VISIBLE;
                work->sasuke->Eflags_04 &= ~ENE_FLAG_ANIMATE;
                (*ene_util_set_anim)(work->sasuke, 1, 0.25f, 0);
                ((ObjSolid *)work->sasuke->obj_head)->header.pri = 5;
                OBJ_SOLID_SET((ObjSolid *)work->sasuke->obj_head, 89.0f, -60.8f, 286.0f, 0, 0, 0,
                              0.1f);

                (*dracam_set_view)(work->cam, 0x1400);
                (*dracam_set_pos)(work->cam, 96.0f, -56.0f, 305.0f);
                (*dracam_set_ipos)(work->cam, 80.0f, -50.0f, 270.0f);
            }

#ifdef EUROPE
            if (task->Etimer >= 25 && !(*ene_util_2_fade_in)(task)) {
#else
            if (task->Etimer >= 30 && !(*ene_util_2_fade_in)(task)) {
#endif
                task->Etimer = 0;
                work->step = SASUKE_STAND_STEP;
            }
            break;

        case SASUKE_STAND_STEP:
            PRINTF(("SASUKE_STAND_STEP\n"));

            if (task->Etimer == 1) {
                work->sasuke->Eflags_04 |= ENE_FLAG_ANIMATE;
                (*ene_ctrl_set)(work->sasuke, 0x40);
            }

            if ((*enemy_control)(work->sasuke) == 1) {
                task->Etimer = 0;
                work->step = SASUKE_SURPRISED_STEP;
            }
            break;

        case CAMERA_PAN_STEP:
            PRINTF(("CAMERA_PAN_STEP\n"));

            if (task->Etimer == 1) {
                g_pl_1->Pcontrol->forced_move = 0;
                g_sys->pl_event_mode = 2;
                task->Eplayer->tx = 73.0f;
                task->Eplayer->ty = -62.0f;
                task->Eplayer->tz = 313.0f;
                task->Eplayer->ry = 0x200;
                task->Eplayer->rx = 0;
                task->Eplayer->rz = 0;

                (*dracam_set_pos)(work->cam, 78.0f, -46.0f, 273.0f);
                (*dracam_set_ipos)(work->cam, 78.0f, -53.0f, 356.0f);
                g_sys->color_fade->r = 0xFF;
                g_sys->color_fade->a = 0xA0;

                (*dracam_set_steps)(work->cam, 75.0f);
                (*dracam_move_pos)(work->cam, 78.0f, -63.0f, 277.0f);
                (*dracam_move_ipos)(work->cam, 78.0f, -32.0f, 351.0f);
            }

            if (!(*dracam_is_moving)(work->cam)) {
                g_sys->color_fade->r = 0;
                g_sys->color_fade->a = 0;
                task->Etimer = 0;
                work->step = SASUKE_SURPRISED_STEP;
            }
            break;

        case SASUKE_SURPRISED_STEP:
            PRINTF((" サスケ驚く\n"));

            if (task->Etimer == 1) {
#ifdef EUROPE
                (*dracam_set_steps)(work->cam, 62.0f);
#else
                (*dracam_set_steps)(work->cam, 75.0f);
#endif
                (*dracam_move_pos)(work->cam, 108.0f, -54.0f, 328.0f);
                (*dracam_move_ipos)(work->cam, 88.0f, -50.0f, 307.0f);
            }

            if (!(*dracam_is_moving)(work->cam)) {
                (*scTalkStartPl)(SC_DOUTYU_497, 1);
                (*ene_util_set_anim)(work->sasuke, 0, 0.25f, 1);
                task->Etimer = 0;
                work->step = SASUKE_TALK_STEP;
            }
            break;

        case SASUKE_TALK_STEP:
            if ((*flag_test)(SAVE_FLAG_SCENARIO_TRIGGER_1)) {
                (*flag_clear)(SAVE_FLAG_SCENARIO_TRIGGER_1);
                (*ene_util_set_anim)(work->sasuke, 6, 1.0f / 6, 0);
                task->Etimer = 0;
                work->step = SASUKE_TALK_STEP2;
            }
            break;

        case SASUKE_TALK_STEP2:
            if (((ObjSolid *)work->sasuke->obj_head)->ani_fg & ANI_FG_END) {
                (*ene_util_set_anim)(work->sasuke, 0, 0.25f, 1);
                task->Etimer = 0;
                work->step = SASUKE_TALK_STEP3;
            }
            break;

        case SASUKE_TALK_STEP3:
            if ((*flag_test)(SAVE_FLAG_SCENARIO_TRIGGER_2)) {
                (*flag_clear)(SAVE_FLAG_SCENARIO_TRIGGER_2);
                (*ene_util_set_anim)(work->sasuke, 14, 0.5f, 1);
            }

            if (!(*scenario_is_running)()) {
                task->Etimer = 0;
                work->step = BLACK_OUT_STEP;
            }
            break;

        case BLACK_OUT_STEP:
            PRINTF(("BLACK_OUT_STEP\n"));

            if (task->Etimer == 1) {
                (*ene_util_2_fade_create)(task, 0, 0, 0);
            }

            if (!(*ene_util_2_fade_out)(task)) {
                PRINTF(("BLACK_OUT_STEP\n"));
                task->Etimer = 0;
                work->step = END_STEP;
            }
            break;

        case END_STEP:
            if (task->Etimer == 1) {
                task->Eplayer->tx = 7.0f;
                task->Eplayer->ty = -55.0f;
                task->Eplayer->tz = 199.0f;
                task->Eplayer->ry = 0x200;
                task->Eplayer->rx = 0;
                task->Eplayer->rz = 0;

                g_pl_1->Pangle = 0x200;
                g_pl_shadow_obj->tx = g_pl_follow_obj->tx = task->Eplayer->tx;
                g_pl_shadow_obj->ty = g_pl_follow_obj->ty = task->Eplayer->ty;
                g_pl_shadow_obj->tz = g_pl_follow_obj->tz = task->Eplayer->tz;
                g_pl_shadow_obj->ry = g_pl_follow_obj->ry = task->Eplayer->ry;

                facing = g_pl_1->Pangle;
                PRINTF(("PL MUKI[0x%x]\n", facing));
                (*tsk_kill_with_children)(work->sasuke);

                work->key->eye.x = -18.0f;
                work->key->eye.y = -54.0f;
                work->key->eye.z = 152.0f;
                work->key->at.x = 10.0f;
                work->key->at.y = -36.0f;
                work->key->at.z = 196.0f;
                work->key->near = 35.0f;

                g_sys->pl_event_mode = 0;
                control = g_sys->pl_event_mode;
                PRINTF(("Pctrl_flag [%d]\n", control));
                g_cam_obj->hidden = 0;

                work->key->eye.x = -18.0f;
                work->key->eye.y = -54.0f;
                work->key->eye.z = 152.0f;
                work->key->at.x = 10.0f;
                work->key->at.y = -36.0f;
                work->key->at.z = 196.0f;
                work->key->near = 35.0f;
            }

            if (task->Etimer == 3) {
                (*dracam_destroy)(work->cam);
                (*tsk_kill_with_children)(work->light);
                g_cam_obj->hidden = 0;

                work->key->eye.x = -18.0f;
                work->key->eye.y = -54.0f;
                work->key->eye.z = 152.0f;
                work->key->at.x = 10.0f;
                work->key->at.y = -36.0f;
                work->key->at.z = 196.0f;
                work->key->near = 35.0f;
            }

            if (task->Etimer >= 10 && !(*ene_util_2_fade_in)(task)) {
                PRINTF(("Esasuke_join_demo_end\n"));
                (*tsk_chg)(sasuke_join_demo_end);
            }
            break;
    }

    if (g_cam_obj->hidden == 1) {
        (*dracam_copy_cam)(work->cam, work->key);
    }

    task->Etimer++;
}

void sasuke_join_demo_end(Task *task, ObjSolid *obj)
{
    (*ene_talk_unlock_input)();
    (*ene_talk_resume_enemies)();
    (*gauge_show)();
    (*tsk_chg)(tsk_nop);
}

void sasuke_join_demo_battery_black_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80 | ENE_FLAG_MOVE
                    | ENE_FLAG_FALL_OUT | ENE_FLAG_NO_DMG;
    task->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
    task->Etype2 = 963;

    PRINTF(("Set [サスケの電池黒]\n"));
    (*ene_util_set_atk_sphere)(task, 300, 0, 0);
    (*ene_util_shadow_create)(task, 7, 0);

    task->hit_kind = HIT_KIND_NONE;
    task->Epart_child = (*ene_util_sparkle_create)(task, 1);
    task->Epart_child->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;

    (*ene_util_set_model_scaled)(task, 1);
    (*tsk_chg_before_for)(task, ene_util_before);
    (*tsk_chg_after_for)(task, ene_util_after);
    task->Eid = g_ene_mgr.next_id;
    g_ene_mgr.next_id++;

    OBJ_SET_ROT3(obj, 0x3D8, 0x24F, 0);
    obj->sx = obj->sy = obj->sz = 0.2f;
    (*tsk_chg)(sasuke_join_demo_part_idle);
}

void sasuke_join_demo_part_idle(Task *task, ObjSolid *obj) {}

void sasuke_join_demo_body_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_MOVE;
    task->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
    task->Etype2 = 963;

    PRINTF(("Set [サスケの本体]\n"));
    (*ene_util_set_model_scaled)(task, 0);
    (*tsk_chg_before_for)(task, ene_util_before);
    (*tsk_chg_after_for)(task, ene_util_after);
    task->Eid = g_ene_mgr.next_id;
    g_ene_mgr.next_id++;
    obj->rx = 0xC9;
    obj->header.pri = 5;
    (*tsk_chg)(sasuke_join_demo_part_idle);
}

void sasuke_join_demo_nop_2(void) {}

void sasuke_join_demo_battery_red_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_MOVE;
    task->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
    task->Etype2 = 963;

    (*ene_util_set_model_scaled)(task, 2);
    PRINTF(("Set [サスケの電池赤]\n"));
    (*tsk_chg_before_for)(task, ene_util_before);
    (*tsk_chg_after_for)(task, ene_util_after);

    task->Eid = g_ene_mgr.next_id;
    g_ene_mgr.next_id++;
    obj->sx = obj->sy = obj->sz = 0.6f;
    obj->header.pri = 5;
    (*tsk_chg)(sasuke_join_demo_battery_red_idle);
}

void sasuke_join_demo_battery_red_idle(Task *task, ObjSolid *obj) {}

void sasuke_join_demo_sasuke_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE
                    | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH;
    task->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
    task->Ecol_mask = ENE_COL_GROUND;
    task->Etype2 = 812;

    PRINTF(("Set [Sasuke]\n"));
    (*ene_util_shadow_create)(task, 7, 0);
    (*ene_util_set_anim)(task, 0, 0.25f, 0);
    (*ene_util_set_col_size)(task, 5, 5, 10, 0);

    (*tsk_chg_before_for)(task, ene_util_before);
    (*tsk_chg_after_for)(task, ene_util_after);
    task->Eid = g_ene_mgr.next_id;
    g_ene_mgr.next_id++;
    task->Etalk_speed = 42;
    (*tsk_chg)(sasuke_join_demo_sasuke_idle);
}

void sasuke_join_demo_sasuke_idle(Task *task, ObjSolid *obj) {}

void sasuke_join_demo_sparkle_init(Task *task, ObjSolid *obj)
{
    task->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
    task->Eflags_04 = ENE_FLAG_TEX_ANIMATE | ENE_FLAG_TEX_WAVE_2 | ENE_FLAG_VISIBLE | ENE_FLAG_MOVE;
    task->Etype2 = 1;

    (*ene_util_set_model)(task, 5);
    task->Esparkle_alpha = 252;
    (*ene_util_face_cam)(task);
    (*ene_util_scale_by)(task, 0.7f);
    (*ocs_player_tex_anim_set)(task, 1, 1.0f, 1);
    obj->init_glist =
        (Gfx *)((unsigned int)(*ene_util_env_color_dl)(task, 0xB4, 0xFF, task->Esparkle_alpha,
                                                       0xFF - task->Esparkle_alpha)
                | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
    obj->header.pri = 11;

    if (task->Etimer == 0) {
        task->Esparkle_dir = 0;
    } else {
        switch (task->Etimer % 3) {
            case 0:
                task->Esparkle_dir = 0;
                break;
            case 1:
                task->Esparkle_dir = 1;
                break;
            case 2:
                task->Esparkle_dir = 2;
                break;
        }
    }

    (*tsk_chg_before_for)(task, ene_util_before);
    (*tsk_chg_after_for)(task, ene_util_after);
    (*tsk_chg)(sasuke_join_demo_sparkle_main);
}

void sasuke_join_demo_sparkle_main(Task *task, ObjSolid *obj)
{
    int alpha = task->Esparkle_alpha;

    (*ene_util_scale_add)(task, -0.0012f);
    alpha -= 12;

    if (alpha < 2) {
        alpha = 1;
    }

    task->Esparkle_alpha = alpha;
    (*ene_util_env_color_dl)(task, task->Esparkle_alpha, task->Esparkle_alpha, task->Esparkle_alpha,
                             0xFF - task->Esparkle_alpha);
    obj->header.pri = 11;
    obj->ty -= 1.0 + (float)(*ene_util_rand)(100) / 100.0;

    if (task->Esparkle_dir == 1) {
        obj->tx -= 1.0 + (float)(*ene_util_rand)(100) / 100.0;
    } else if (task->Esparkle_dir == 2) {
        obj->tx += 1.0 + (float)(*ene_util_rand)(100) / 100.0;
    }

    if (task->Esparkle_alpha < 2) {
        (*tsk_kill_self_and_children)();
    }
}

void sasuke_join_demo_kahanshin_init(Task *task, ObjSolid *obj)
{
    if ((*flag_test)(SAVE_FLAG_GOT_SASUKE_BATTERY_1)) {
        (*tsk_kill_self_and_children)();
        return;
    }

    PRINTF(("Set [sasuke_kahanshin]\n"));
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80 | ENE_FLAG_MOVE
                    | ENE_FLAG_FALL_OUT | ENE_FLAG_NO_DMG;
    task->hit_kind = HIT_KIND_PICKUP;
    task->Etype2 = 963;

    (*ene_util_set_atk_sphere)(task, 300, 40, 0);
    (*ene_util_shadow_create)(task, 7, 0);
    task->Epart_child = (*ene_util_sparkle_create)(task, 1);
    (*ene_util_set_model_scaled)(task, 2);
    (*ene_move_ground_set)(task);

    obj->sx = obj->sy = obj->sz = 0.2f;
    task->Eid = g_ene_mgr.next_id;
    g_ene_mgr.next_id++;
    (*tsk_chg)(sasuke_join_demo_kahanshin_turn);
}

void sasuke_join_demo_kahanshin_turn(Task *task, ObjSolid *obj)
{
    obj->ry = (obj->ry + 1) & 0x3FF;

    if (task->Eflags_0c & ENE_STATE_TOUCHED) {
        PRINTF(("OKOKOK!!\n"));
        (*scTalkStart)(SC_KYOTU_128);
        (*tsk_chg)(sasuke_join_demo_kahanshin_end);
    }
}

void sasuke_join_demo_kahanshin_end(Task *task, ObjSolid *obj)
{
    (*ene_util_sparkle_create)(task, 0);

    if (task->Epart_child != NULL) {
        task->Epart_child->Eitem_sparkle_end = 1;
    }

    (*tsk_kill_self_and_children)();
}

int sasuke_join_demo_is_pl_facing(Task *task)
{
    unsigned short yaw = (*ene_move_atan2)(g_sasuke_join_demo_face_point[0] - task->Eplayer->tx,
                                           g_sasuke_join_demo_face_point[2] - task->Eplayer->tz);
    unsigned short max = (yaw + 0x50) & 0x3FF;
    unsigned short min = (yaw - 0x50) & 0x3FF;

    if (g_pl_1->Pangle < max || min < g_pl_1->Pangle) {
        return 1;
    }

    return 0;
}

int sasuke_join_demo_load_parts_step(void)
{
    if ((*wave_uty_load_step_by)(g_sasuke_join_demo_parts_waves, 1) == 0) {
        return 1;
    }

    return 0;
}

void sasuke_join_demo_clear_parts(void)
{
    (*wave_uty_clear)(WAVE_SASUKE_BATTERY);
}

int sasuke_join_demo_load_body_step(void)
{
    if ((*wave_uty_load_step_by)(g_sasuke_join_demo_body_waves, 1) == 0) {
        return 1;
    }

    return 0;
}

void sasuke_join_demo_idle(Task *task, ObjSolid *obj) {}
