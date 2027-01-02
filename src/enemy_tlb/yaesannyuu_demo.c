/*
 * Author: Masaru Moriwaki (likely)
 */

#include "enemy_tlb/yaesannyuu_demo.h"
#include "save_flags.h"
#include "douchu/gauge.h"
#include "douchu/pl_init.h"
#include "enemy/ene_common.h"
#include "enemy/ene_ctrl.h"
#include "enemy/ene_move.h"
#include "enemy/ene_talk.h"
#include "enemy/ene_util.h"
#include "enemy/ene_util_2.h"
#include "enemy/ocs_player.h"
#include "sys/dracam.h"
#include "sys/flag.h"
#include "sys/scenario.h"
#include "sys/sd_main.h"
#include "sys/sys.h"
#include "sys/tsk.h"
#include "sys/wave_uty.h"
#include "waves/enums.h"

typedef enum YaesannyuuDemoStep {
    PL_WALK_STEP = 0,
    YAE_LAND_STEP = 1,
    CAMERA_SET_STEP2 = 2,
    YAE_TURN_STEP = 3,
    YAE_TALK_STEP = 5,
    CAMERA_SET_STEP3 = 6,
    CAMERA_PAN_STEP = 4,
    YAE_POSE_STEP = 7,
    YAE_POSE_END_STEP = 8,
    PL_WALK_STEP2 = 22,
    CAMERA_SET_STEP4 = 23,
    YAE_TALK_STEP2 = 10,
    PL_TALK_STEP = 11,
    YAE_TALK_STEP3 = 12,
    CAMERA_FAR_STEP = 13,
    CAMERA_WAIT_STEP = 14,
    PL_TALK_STEP2 = 15,
    YAE_TALK_STEP4 = 16,
    PL_TALK_STEP3 = 17,
    YAE_TALK_STEP5 = 18,
    PL_TALK_STEP4 = 19,
    YAE_TALK_STEP6 = 20,
    YAE_POSE_END_STEP2 = 24,
    TALK_END_STEP = 21,
    BLACK_OUT_STEP = 26,
    END_STEP = 25
} YaesannyuuDemoStep;

void yaesannyuu_demo_nop(void) {}

void yaesannyuu_demo_init(Task *task, ObjSolid *obj)
{
    int joined;

    joined = (*flag_test)(SAVE_FLAG_YAE_DEMO_DONE);
    if (joined) {
        PRINTF(("DEMO: ヤエは既に参入している\n"));
        (*tsk_kill_self_and_children)();
        return;
    }

    PRINTF(("DEMO: シナリオトリガーの初期化\n"));
    (*flag_clear)(SAVE_FLAG_SCENARIO_TRIGGER_1);
    (*flag_clear)(SAVE_FLAG_SCENARIO_TRIGGER_2);
    (*flag_clear)(SAVE_FLAG_SCENARIO_TRIGGER_3);

    obj->tx = 5.0f;
    obj->ty = 18.0f;
    obj->tz = -27.0f;

    (*tsk_chg_before_for)(task, ene_util_before);
    (*tsk_chg_after_for)(task, ene_util_after);
    task->Estep_count = 2600;

    ENE_TALK_SEQUENCE_FAR(task, ene_talk_wait_touch_init, yaesannyuu_demo_start);
}

void yaesannyuu_demo_start(Task *task, ObjSolid *obj)
{
    YaesannyuuDemoWork *L = YAESANNYUU_DEMO_WORK(task);

    PRINTF(("DEMO: ヤエ参入デモスタート!!\n"));
    L->yae = (*ene_util_2_effect_create)(task, yaesannyuu_demo_yae_init, 2.0f, 88.0f, -9.0f, 0x200);
    if (L->yae != NULL) {
        L->yae->wave.wave_no = WAVE_YAESANNYUU_DEMO_TLB;
        L->yae->wave.data = (*wave_uty_get_addr)(WAVE_YAESANNYUU_DEMO_TLB);
    }

    task->Eplayer->tx = 13.0f;
    task->Eplayer->ty = 0.0f;
    task->Eplayer->tz = -25.0f;
    task->Eplayer->ry = 0x200;

    g_pl_1->Pangle = 0x200;
    (*ene_talk_lock_input)();
    g_cam_obj->hidden = 1;
    L->key = (AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK);

    L->cam = (*dracam_create)(task, 0);
    (*dracam_set_cam)(L->cam, L->key);
    (*dracam_set_view)(L->cam, 0x1840);
    (*dracam_set_pos)(L->cam, 80.0f, 114.0f, -8.0f);
    (*dracam_set_ipos)(L->cam, 45.0f, 75.0f, -41.0f);

    (*gauge_hide)();
    task->Etimer = 0;
    (*tsk_chg)(yaesannyuu_demo_main);
}

void yaesannyuu_demo_main(Task *task, ObjSolid *obj)
{
    YaesannyuuDemoWork *L = YAESANNYUU_DEMO_WORK(task);
    ObjSolid *yae = (ObjSolid *)L->yae->obj_head;
    unsigned short yaw;

    switch (L->step) {
        case PL_WALK_STEP:
            if (task->Etimer == 10) {
                (*dracam_set_steps)(L->cam, 84.0f);
                (*dracam_move_pos)(L->cam, 1.0f, 107.0f, -20.0f);
                (*dracam_move_ipos)(L->cam, 0.0f, 58.0f, -59.0f);
                L->walk_done = 0;
                L->walk = (*ocs_player_set)(g_pl_1, 0x6B, &L->walk_done);
            }

            if (L->walk_done && (*dracam_is_moving)(L->cam) == 0) {
                task->Etimer = 0;
                L->walk_done = 0;
                L->step = YAE_LAND_STEP;
            }
            break;

        case YAE_LAND_STEP:
            if (task->Etimer == 1) {
                (*ene_ctrl_set)(L->yae, 0x5E);
                task->Eplayer->tx = 13.0f;
                task->Eplayer->ty = 0.0f;
                task->Eplayer->tz = -35.0f;
                (*dracam_set_view)(L->cam, 0x1480);
                (*dracam_set_pos)(L->cam, 5.0f, 29.0f, -49.0f);
                (*dracam_set_ipos)(L->cam, yae->tx, yae->ty, yae->tz);
            }

            (*dracam_set_ipos)(L->cam, yae->tx, yae->ty, yae->tz);

            if (task->Etimer >= 10 && (*enemy_control)(L->yae) == 1) {
                PRINTF(("着地\n"));
                task->Etimer = 0;
                L->step = CAMERA_SET_STEP2;
            }
            break;

        case CAMERA_SET_STEP2:
            if (task->Etimer == 28) {
                yae->ry = 0x100;
                g_pl_1->Pcontrol->forced_move = 0;
                g_sys->pl_event_mode = 2;

                task->Eplayer->ry = 0x200;
                task->Eplayer->rx = 0;
                task->Eplayer->rz = 0;

                g_pl_1->Pangle = 0x200;
                PRINTF(("PL MUKI[0x%x]\n", task->Eplayer->ry));
                PRINTF(("Pctrl_flag [%d]\n", g_sys->pl_event_mode));
                PRINTF(("CAMERA_SET_STEP2\n"));
                (*dracam_set_view)(L->cam, 0x8EA);
                (*dracam_set_pos)(L->cam, 10.0f, 20.0f, -161.0f);
                (*dracam_set_ipos)(L->cam, 3.0f, 21.0f, -54.0f);
                L->step = YAE_TURN_STEP;
            }
            break;

        case YAE_TURN_STEP:
#ifdef EUROPE
            yaw = (yae->ry - 0x13) & 0x3FF;
            if (yaw >= 0x300) {
#else
            yaw = yae->ry - 0x10;
            if (yaw == 0) {
#endif
                yae->ry = 0;
                (*scTalkStartPl)(SC_ZAZEN_330, 1);
                task->Etimer = 0;
                L->step = YAE_TALK_STEP;
            } else {
                yae->ry = yaw;
            }
            break;

        case YAE_TALK_STEP:
            (*ene_util_2_lip_sync)(L->yae, 6);

            if ((*flag_test)(SAVE_FLAG_SCENARIO_TRIGGER_1)) {
                L->step = CAMERA_SET_STEP3;
                (*flag_clear)(SAVE_FLAG_SCENARIO_TRIGGER_1);
            }
            break;

        case CAMERA_SET_STEP3:
            PRINTF(("CAMERA_SET_STEP3\n"));
            (*dracam_set_view)(L->cam, 0xB00);
            (*dracam_set_view)(L->cam, 0x6A2);
            (*dracam_set_pos)(L->cam, 4.0f, 8.0f, -78.0f);
            (*dracam_set_ipos)(L->cam, 0.0f, 13.0f, -184.0f);
            L->step = CAMERA_PAN_STEP;
            break;

        case CAMERA_PAN_STEP:
            L->yae->Eflags_04 &= ~ENE_FLAG_ANIMATE;
#ifdef EUROPE
            (*dracam_set_steps)(L->cam, 37.0f);
#else
            (*dracam_set_steps)(L->cam, 45.0f);
#endif
            (*dracam_move_pos)(L->cam, 4.0f, 10.0f, -78.0f);
            (*dracam_move_ipos)(L->cam, 0.0f, 38.0f, -182.0f);
            L->step = YAE_POSE_STEP;
            break;

        case YAE_POSE_STEP:
            if ((*dracam_is_moving)(L->cam) == 0) {
                L->yae->Eflags_04 |= ENE_FLAG_ANIMATE;
                (*ene_util_set_anim)(L->yae, 3, 0.25f, 0);
                L->step = YAE_POSE_END_STEP;
            }
            break;

        case YAE_POSE_END_STEP:
            if ((yae->ani_fg & ANI_FG_END) && (*scenario_is_running)() == 0) {
                task->Etimer = 0;
                L->step = PL_WALK_STEP2;
            }
            break;

        case PL_WALK_STEP2:
            if (task->Etimer == 20) {
                (*ene_util_set_anim)(L->yae, 0, 0.25f, 1);
                (*dracam_set_view)(L->cam, 0xB00);
                (*dracam_set_pos)(L->cam, 25.0f, 23.0f, -192.0f);
                (*dracam_set_ipos)(L->cam, 0.0f, 21.0f, -79.0f);
            }

            if (task->Etimer == 40) {
                g_sys->pl_event_mode = 0;
                L->walk_done = 0;
                L->walk = (*ocs_player_set)(g_pl_1, 0x6A, &L->walk_done);
            }

            if (L->walk_done && task->Etimer >= 120) {
                task->Etimer = 0;
                L->step = CAMERA_SET_STEP4;
            }
            break;

        case CAMERA_SET_STEP4:
            yae->ry = 0x40;
            g_pl_1->Pcontrol->forced_move = 0;
            g_sys->pl_event_mode = 2;

            task->Eplayer->tx = 1.0f;
            task->Eplayer->ty = 6.0f;
            task->Eplayer->tz = -105.0f;
            task->Eplayer->ry = 0x200;
            task->Eplayer->rx = 0;
            task->Eplayer->rz = 0;

            g_pl_1->Pangle = 0x200;
            PRINTF(("PL MUKI[0x%x]\n", task->Eplayer->ry));
            PRINTF(("Pctrl_flag [%d]\n", g_sys->pl_event_mode));
            g_pl_shadow_obj->tx = g_pl_follow_obj->tx = task->Eplayer->tx;
            g_pl_shadow_obj->ty = g_pl_follow_obj->ty = task->Eplayer->ty;
            g_pl_shadow_obj->tz = g_pl_follow_obj->tz = task->Eplayer->tz;
            g_pl_shadow_obj->ry = g_pl_follow_obj->ry = task->Eplayer->ry;

            PRINTF(("CAMERA_SET_STEP3\n"));
            (*dracam_set_view)(L->cam, 0x89E);
            (*dracam_set_pos)(L->cam, 47.0f, 11.0f, -67.0f);
            (*dracam_set_ipos)(L->cam, -35.0f, 34.0f, -152.0f);

            (*scTalkStartPl)(SC_ZAZEN_331, 1);
            task->Etimer = 0;
            L->step = YAE_TALK_STEP2;
            break;

        case YAE_TALK_STEP2:
            (*ene_util_2_lip_sync)(L->yae, 7);

            if ((*flag_test)(SAVE_FLAG_SCENARIO_TRIGGER_2)) {
                (*flag_clear)(SAVE_FLAG_SCENARIO_TRIGGER_2);
                (*ene_util_set_anim)(L->yae, 0, 0.25f, 1);
                task->Etimer = 0;
                L->step = PL_TALK_STEP;
            }
            break;

        case PL_TALK_STEP:
            if ((*flag_test)(SAVE_FLAG_SCENARIO_TRIGGER_3)) {
                task->Etimer = 0;
                L->step = YAE_TALK_STEP3;
                (*flag_clear)(SAVE_FLAG_SCENARIO_TRIGGER_3);
            }
            break;

        case YAE_TALK_STEP3:
            if (task->Etimer == 1) {
                (*ene_util_set_anim)(L->yae, 5, 1.0f / 3, 0);
            }
            if (((ObjSolid *)L->yae->obj_head)->ani_fg & ANI_FG_END) {
                (*ene_util_set_anim)(L->yae, 0, 0.25f, 1);
            }

            (*ene_util_2_lip_sync)(L->yae, 7);

            if ((*flag_test)(SAVE_FLAG_SCENARIO_TRIGGER_1)) {
                task->Etimer = 0;
                L->step = CAMERA_FAR_STEP;
                (*flag_clear)(SAVE_FLAG_SCENARIO_TRIGGER_1);
            }
            break;

        case CAMERA_FAR_STEP:
            if (task->Etimer == 1) {
                (*ene_util_set_anim)(L->yae, 0, 0.25f, 1);
                (*dracam_set_view)(L->cam, 0xB00);
                (*dracam_set_pos)(L->cam, 189.0f, 265.0f, 132.0f);
                (*dracam_set_ipos)(L->cam, 1.0f, 0.0f, -48.0f);

                g_pl_shadow_obj->tx = g_pl_follow_obj->tx = task->Eplayer->tx;
                g_pl_shadow_obj->ty = g_pl_follow_obj->ty = task->Eplayer->ty + 2.0f;
                g_pl_shadow_obj->tz = g_pl_follow_obj->tz = task->Eplayer->tz;
                g_pl_shadow_obj->ry = g_pl_follow_obj->ry = task->Eplayer->ry;
            }

            if (task->Etimer == 10) {
                (*dracam_set_steps)(L->cam, 250.0f);
                (*dracam_move_view)(L->cam, 2206.0f);
                (*dracam_move_pos)(L->cam, 47.0f, 11.0f, -67.0f);
                (*dracam_set_steps)(L->cam, 250.0f);
                (*dracam_move_ipos)(L->cam, -35.0f, 34.0f, -152.0f);
                L->step = CAMERA_WAIT_STEP;
            }
            break;

        case CAMERA_WAIT_STEP:
            if (task->Etimer >= 30 && (*dracam_is_moving)(L->cam) == 0
                && (*scenario_is_running)() == 0) {
                (*scTalkStartPl)(SC_ZAZEN_332, 1);
                task->Etimer = 0;
                L->step = PL_TALK_STEP2;
            }
            break;

        case PL_TALK_STEP2:
            if ((*flag_test)(SAVE_FLAG_SCENARIO_TRIGGER_2)) {
                L->step = YAE_TALK_STEP4;
                (*flag_clear)(SAVE_FLAG_SCENARIO_TRIGGER_2);
            }
            break;

        case YAE_TALK_STEP4:
            (*ene_util_2_lip_sync)(L->yae, 7);

            if ((*flag_test)(SAVE_FLAG_SCENARIO_TRIGGER_3)) {
                task->Etimer = 0;
                L->step = PL_TALK_STEP3;
                (*flag_clear)(SAVE_FLAG_SCENARIO_TRIGGER_3);
            }
            break;

        case PL_TALK_STEP3:
            if ((*flag_test)(SAVE_FLAG_SCENARIO_TRIGGER_1)) {
                L->step = YAE_TALK_STEP5;
                (*flag_clear)(SAVE_FLAG_SCENARIO_TRIGGER_1);
            }
            break;

        case YAE_TALK_STEP5:
            (*ene_util_2_lip_sync)(L->yae, 7);

            if ((*flag_test)(SAVE_FLAG_SCENARIO_TRIGGER_2)) {
                L->step = PL_TALK_STEP4;
                (*flag_clear)(SAVE_FLAG_SCENARIO_TRIGGER_2);
            }
            break;

        case PL_TALK_STEP4:
            if ((*flag_test)(SAVE_FLAG_SCENARIO_TRIGGER_3)) {
                task->Etimer = 0;
                L->step = YAE_TALK_STEP6;
                (*flag_clear)(SAVE_FLAG_SCENARIO_TRIGGER_3);
            }
            break;

        case YAE_TALK_STEP6:
            if (task->Etimer == 1) {
                (*ene_util_set_anim)(L->yae, 5, 1.0f / 3, 0);
            }
            if (((ObjSolid *)L->yae->obj_head)->ani_fg & ANI_FG_END) {
                (*ene_util_set_anim)(L->yae, 0, 0.25f, 1);
            }

            (*ene_util_2_lip_sync)(L->yae, 7);

            if ((*flag_test)(SAVE_FLAG_SCENARIO_TRIGGER_1)) {
                (*ene_util_set_anim)(L->yae, 3, 1.0f / 6, 0);
                task->Etimer = 0;
                L->step = YAE_POSE_END_STEP2;
                (*flag_clear)(SAVE_FLAG_SCENARIO_TRIGGER_1);
            }
            break;

        case YAE_POSE_END_STEP2:
            if (yae->ani_fg & ANI_FG_END) {
                (*ene_util_set_anim)(L->yae, 0, 0.25f, 1);
                task->Etimer = 0;
                L->step = TALK_END_STEP;
            }
            break;

        case TALK_END_STEP:
            if ((*scenario_is_running)() == 0) {
                (*ene_util_set_anim)(L->yae, 0, 0.25f, 1);
                (*flag_set)(SAVE_FLAG_YAE_DEMO_DONE);
                task->Etimer = 0;
                L->step = BLACK_OUT_STEP;
            }
            break;

        case BLACK_OUT_STEP:
            PRINTF(("BLACK_OUT_STEP\n"));

            if (task->Etimer == 1) {
                (*ene_util_2_fade_create)(task, 0, 0, 0);
            }

            if ((*ene_util_2_fade_out)(task) == 0) {
                task->Etimer = 0;
                L->step = END_STEP;
            }
            break;

        case END_STEP:
            PRINTF(("BLACK_OUT_STEP\n"));

            if (task->Etimer == 1) {
                task->Eplayer->tx = 8.0f;
                task->Eplayer->ty = 2.0f;
                task->Eplayer->tz = -52.0f;

                (*tsk_kill_with_children)(L->yae);
                (*dracam_set_view)(L->cam, 0xB00);
                (*dracam_set_pos)(L->cam, 2.0f, 22.0f, -59.0f);
                (*dracam_set_ipos)(L->cam, 68.0f, 36.0f, -174.0f);
                (*dracam_copy_cam)(L->cam, L->key);
            }

            if (task->Etimer == 2) {
                g_cam_obj->hidden = 0;
            }

            if (task->Etimer == 3) {
                g_sys->pl_event_mode = 0;
                (*dracam_destroy)(L->cam);
            }

            if (task->Etimer >= 10 && (*ene_util_2_fade_in)(task) == 0) {
                (*SdSet2)(0x6B);
                g_sys_real.bgm = 0x6B;
                (*tsk_chg)(yaesannyuu_demo_end);
            }
            break;
    }

    if (g_cam_obj->hidden == 1) {
        (*dracam_copy_cam)(L->cam, L->key);
    }

    task->Etimer++;
}

void yaesannyuu_demo_end(Task *task, ObjSolid *obj)
{
    (*ene_talk_unlock_input)();
    PRINTF(("Eyaesannyuu_demo_end\n"));
    (*gauge_show)();
    (*tsk_kill_self_and_children)();
}

void yaesannyuu_demo_yae_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_STAGE_COLLIDE
                    | ENE_FLAG_MOVE | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH | ENE_FLAG_SHADOW;
    PRINTF(("Set [E_yae]\n"));
    task->Ecol_mask = ENE_COL_GROUND | ENE_COL_WALL_FRONT | ENE_COL_WALL_LEFT | ENE_COL_WALL_RIGHT;
    task->Etype2 = 726;

    (*ene_util_shadow_create)(task, 5, 1);
    (*ene_util_set_col_size)(task, 5, 5, 5, 0);
    (*ene_util_set_anim)(task, 0, 0.25f, 1);

    (*tsk_chg_before_for)(task, ene_util_before);
    (*tsk_chg_after_for)(task, ene_util_after);
    task->Eid = g_ene_mgr.next_id++;
    task->Etalk_speed = 0x2A;
    (*tsk_chg)(yaesannyuu_demo_yae_idle);
}

void yaesannyuu_demo_yae_idle(Task *task, ObjSolid *obj) {}
