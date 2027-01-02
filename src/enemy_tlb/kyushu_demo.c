/*
 * Author: Noriyuki Gonda (likely)
 */

#include "enemy_tlb/kyushu_demo.h"
#include "save_flags.h"
#include "enemy_tlb/door.h"
#include "douchu/gauge.h"
#include "douchu/pl_init.h"
#include "enemy/ene_common.h"
#include "enemy/ene_ctrl.h"
#include "enemy/ene_move.h"
#include "enemy/ene_talk.h"
#include "enemy/ene_util.h"
#include "enemy/ocs_player.h"
#include "sys/dracam.h"
#include "sys/fade.h"
#include "sys/flag.h"
#include "sys/ripple.h"
#include "sys/scenario.h"
#include "sys/sd_main.h"
#include "sys/sys.h"
#include "sys/tsk.h"
#include "sys/wave_uty.h"
#include "waves/enums.h"

void kyushu_demo_init(Task *task, ObjSolid *obj)
{
    KyushuDemoWork *L;

    if (!(*flag_test)(SAVE_FLAG_TSURAMI_BEATEN)) {
        PRINTF(("お祭り城をクリアしていないので通行止を表\示します\n"));
        kyushu_demo_roadblock_create(task);
        L = KYUSHU_DEMO_WORK(task);
        L->bridge = (*ene_util_create_child)(task, kyushu_demo_bridge, ENE_CATEGORY_MAIN);
        L->bridge->Eid = g_ene_mgr.next_id;
        g_ene_mgr.next_id++;
        L->kyushu = (*ene_util_create_child)(task, kyushu_demo_kyushu, ENE_CATEGORY_MAIN);
        L->kyushu->Eid = g_ene_mgr.next_id;
        g_ene_mgr.next_id++;
        (*tsk_chg)(tsk_nop);

        return;
    }

    PRINTF(("お祭り城をクリアしているので表\示しません\n"));

    if ((*flag_test)(SAVE_FLAG_KYUSHU_GONE)) {
        PRINTF(("九州がすでに浮上しているので、デモはしません\n"));
        (*tsk_kill_self_and_children)();
    } else {
        PRINTF(("デモ開始します\n"));
        L = KYUSHU_DEMO_WORK(task);
        L->bridge = (*ene_util_create_child)(task, kyushu_demo_bridge, ENE_CATEGORY_MAIN);
        L->bridge->Eid = g_ene_mgr.next_id;
        g_ene_mgr.next_id++;
        L->kyushu = (*ene_util_create_child)(task, kyushu_demo_kyushu, ENE_CATEGORY_MAIN);
        L->kyushu->Eid = g_ene_mgr.next_id;
        g_ene_mgr.next_id++;
        task->Estep_count = 10000;
        ENE_TALK_SEQUENCE_FAR(task, ene_talk_wait_touch_init, kyushu_demo_main);
        PRINTF(("デモは終了しました\n"));
    }
}

void kyushu_demo_main(Task *task, ObjSolid *obj)
{
    KyushuDemoWork *L = KYUSHU_DEMO_WORK(task);
    Task *camera;
    Task *omitchan;

    switch (L->step) {
        case 0:
            (*SdSet)(SD_FADE_OUT);
            (*gauge_hide)();
            (*tsk_create_last)(kyushu_demo_pl_main, 0);
            camera = (*tsk_create_last)(kyushu_demo_cam_main, 0);
            L->camera = camera;
            KYUSHU_DEMO_CAM_WORK(camera)->owner = L;
            L->timer = 90;
            L->step++;
            break;

        case 1:
            if (L->timer--) {
                break;
            }

            omitchan =
                (*ene_util_create_child)(task, kyushu_demo_omitchan_appear, ENE_CATEGORY_MAIN);
            L->omitchan = omitchan;
            KYUSHU_DEMO_OMITCHAN_WORK(omitchan)->owner = L;
            L->step++;
            break;

        case 2:
            if ((*flag_test_temp)(12)) {
                (*tsk_create_last)(kyushu_demo_filter, 0);
                L->step++;
            }
            break;

        case 3:
            if ((*flag_test_temp)(11)) {
                L->step++;
            }
            break;

        case 4:
            L->step++;
            break;

        case 5:
            if ((*flag_test_temp)(17)) {
                (*gauge_show)();
                (*tsk_kill_self_and_children)();
            }
            break;
    }
}

void kyushu_demo_pl_main(Task *task, ObjSolid *obj)
{
    KyushuDemoPlWork *L = KYUSHU_DEMO_PL_WORK(task);

    switch (L->step) {
        case 0:
            PRINTF(("プレイヤー移動\n"));
            g_sys->event_input_locked = 1;
            L->walk_done = 0;
            L->walk = (*ocs_player_set_abs)(g_pl_1, 0x68, &L->walk_done);
            L->step++;
            break;

        case 1:
            if (L->walk_done) {
                (*flag_set_temp)(0);
                L->timer = 15;
                L->step++;
            }
            break;

        case 2:
            if (L->timer--) {
                break;
            }

            g_sys_real.pl_event_mode = 2;
            L->timer = 21;
            L->step++;
            break;

        case 3:
            g_pl_1_sld->ry += 0x18;

            if (L->timer--) {
                break;
            }

            (*flag_set_temp)(2);
            L->step++;
            break;

        case 4:
            if ((*flag_test_temp)(3)) {
                L->timer = 64;
                L->step++;
            }
            break;

        case 5:
            g_pl_1_sld->ry += 8;

            if (L->timer--) {
                break;
            }

            g_sys_real.pl_event_mode = 0;
            L->timer = 15;
            L->step++;
            break;

        case 6:
            if (L->timer--) {
                break;
            }

            (*scTalkStart)(SC_KANMON_754);
            L->step++;
            break;

        case 7:
            if (!(*scenario_is_running)()) {
                (*flag_set_temp)(4);
                L->step++;
            }
            break;

        case 8:
            L->walk_done = 0;
            L->walk = (*ocs_player_set_abs)(g_pl_1, 0x69, &L->walk_done);
            (*SdSet)(0x2E);
            L->step++;
            break;

        case 9:
            if (L->walk_done) {
#ifdef EUROPE
                L->timer = 12;
#else
                L->timer = 30;
#endif
                L->step++;
            }
            break;

        case 10:
            if (L->timer--) {
                break;
            }

            (*flag_set_temp)(5);
            L->timer = 30;
            L->step++;
            break;

        case 11:
            if (L->timer--) {
                break;
            }

            (*scTalkStart)(SC_KANMON_755);
            L->step++;
            break;

        case 12:
            if ((*scenario_is_running)()) {
                (*flag_set_temp)(7);
                L->step++;
            }
            break;

        case 13:
            if ((*flag_test_temp)(16)) {
#ifdef EUROPE
                L->timer = 50;
#else
                L->timer = 60;
#endif
                L->step++;
            }
            break;

        case 14:
            if (L->timer--) {
                break;
            }

            (*scTalkStart)(SC_KANMON_756);
            L->step++;
            break;

        case 15:
            if (!(*scenario_is_running)()) {
                (*flag_set_temp)(17);
                g_pl_1->Pangle = g_pl_1_sld->ry;
                g_sys_real.pl_event_mode = 0;
                g_sys->event_input_locked = 0;
                (*tsk_kill_self)();
            }
            break;
    }

    PRINTF(("step: %d\n", L->step));
}

void kyushu_demo_omitchan_appear(Task *task, ObjSolid *obj)
{
    KyushuDemoOmitchanWork *L = KYUSHU_DEMO_OMITCHAN_WORK(task);

    switch (L->step) {
        case 0:
            L->step++;
            break;

        case 1:
            (*SdSet)(0x3E);
            (*scTalkStart)(SC_KANMON_750);
            L->step++;
            break;

        case 2:
            if ((*flag_test_temp)(2)) {
                (*scTalkStart)(SC_KANMON_751);
                task->Etype2 = 795;
                task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK
                                | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                                | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH | ENE_FLAG_SOLID_BODY;
                (*ene_util_set_anim)(task, 3, 0.5f, 1);
                obj->ry = 0x100;
                obj->tz = obj->ty = obj->tx = 0.0f;

                (*ene_move_ground_set)(task);
                (*ene_util_shadow_create)(task, 5, 0);
                (*ene_ctrl_set)(task, 0x41);
                L->step++;
            }
            break;

        case 3:
            if ((*enemy_control)(task) == 1) {
                L->step++;
            }
            break;

        case 4:
            if (!(*scenario_is_running)()) {
                L->step++;
            }
            break;

        case 5:
            (*ene_util_set_anim)(task, 3, 1.0f / 3, 1);
            (*pseudoTalkWith)(task, SC_KANMON_753, kyushu_demo_omitchan_walk);
            L->step = 0;
            break;
    }
}

void kyushu_demo_omitchan_walk(Task *task, ObjSolid *obj)
{
    KyushuDemoOmitchanWork *L = KYUSHU_DEMO_OMITCHAN_WORK(task);

    switch (L->step) {
        case 0:
            (*flag_set_temp)(3);
            (*ene_ctrl_set)(task, 0x42);
            L->step++;
            break;

        case 1:
            if ((*enemy_control)(task) == 1) {
                L->step++;
            }
            break;

        case 2:
            task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_MOVE
                            | ENE_FLAG_FALL_OUT | ENE_FLAG_SOLID_BODY;

#ifdef EUROPE
            if (!(*ene_move_to_point)(task, 478.0f, 105.0f, 400.0f, 0.8f)) {
#else
            if (!(*ene_move_to_point)(task, 478.0f, 105.0f, 300.0f, 0.8f)) {
#endif
                (*ene_util_shadow_hide)(task);
                L->step++;
            }
            break;

        case 3:
            if ((*flag_test_temp)(5)) {
                L->step++;
            }
            break;

        case 4:
            if (!(*ene_move_to_point)(task, 478.0f, 105.0f, 658.0f, 0.8f)) {
                obj->ry = 0xAF;
                L->step++;
            }
            break;

        case 5:
#ifdef EUROPE
            if (!(*ene_move_to_point)(task, 528.0f, 105.0f, 683.0f, 0.8f)) {
                (*flag_set_temp)(6);
                L->timer = 5;
                L->step++;
            }
            break;

        case 6:
            (*ene_move_to_point)(task, 571.0f, 105.0f, 706.0f, 0.8f);

            if (L->timer--) {
                break;
            }

            L->step++;
            break;

        case 7:
#else
            if (!(*ene_move_to_point)(task, 571.0f, 105.0f, 706.0f, 0.8f)) {
                (*flag_set_temp)(6);
                L->step++;
            }
            break;

        case 6:
#endif
            (*tsk_kill_self)();
            break;
    }
}

void kyushu_demo_cam_main(Task *task, ObjSolid *obj)
{
    KyushuDemoCamWork *L = KYUSHU_DEMO_CAM_WORK(task);

    switch (L->step) {
        case 0:
            PRINTF(("カメラ発生\n"));
            L->key = (AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK);

            L->cam = (*dracam_create)(task, 0);
            if (L->cam == NULL) {
                (*tsk_kill_self)();
                return;
            }

            PRINTF(("カメラ発生 2\n"));
            (*dracam_set_cam)(L->cam, L->key);
            g_cam_obj->hidden = 1;
            L->step++;
            break;

        case 1:
            PRINTF(("ゴエモンの方に向ける\n"));
            (*dracam_set_steps)(L->cam, 30.0f);
            (*dracam_move_view)(L->cam, 2560.0f);
            (*dracam_set_steps)(L->cam, 15.0f);
            (*dracam_move_pos)(L->cam, g_pl_1_sld->tx - 200.0f, g_pl_1_sld->ty + 50.0f,
                               g_pl_1_sld->tz);
            (*dracam_set_steps)(L->cam, 15.0f);
            (*dracam_move_ipos)(L->cam, g_pl_1_sld->tx, g_pl_1_sld->ty + 20.0f, g_pl_1_sld->tz);

            if ((*flag_test_temp)(0)) {
                L->step++;
            }
            break;

        case 2:
            if ((*flag_test_temp)(2)) {
                PRINTF(("おみっちゃんをうつす\n"));
                L->target = (ObjSolid *)L->owner->omitchan->obj_head;
                (*dracam_set_pos)(L->cam, 296.0f, 90.0f, 70.0f);
                (*dracam_set_ipos)(L->cam, L->target->tx, L->target->ty, L->target->tz);
                (*dracam_set_steps)(L->cam, 240.0f);
                (*dracam_move_pos)(L->cam, 250.0f, 90.0f, -80.0f);
                (*dracam_set_steps)(L->cam, 150.0f);

                (*dracam_move_ipos)(L->cam, (g_pl_1_sld->tx + 304.0f) / 3.0f,
                                    (g_pl_1_sld->ty + 104.0f) / 3.0f + 20.0f,
                                    (g_pl_1_sld->ty + 44.0f) / 3.0f);
                L->step++;
            }
            break;

        case 3:
            if ((*flag_test_temp)(3)) {
                L->timer = 300;
                L->step++;
            }
            break;

        case 4:
            (*dracam_set_steps)(L->cam, 240.0f);
            (*dracam_move_pos)(L->cam, 250.0f, 120.0f, -80.0f);
            (*dracam_set_steps)(L->cam, 60.0f);
            (*dracam_move_ipos)(L->cam, L->target->tx + 40.0f, L->target->ty + 30.0f,
                                L->target->tz);

            if (L->timer--) {
                break;
            }

            L->step++;
            break;

        case 5:
            if ((*flag_test_temp)(4)) {
                (*dracam_set_pos)(L->cam, 615.0f, 300.0f, -70.0f);
                (*dracam_set_ipos)(L->cam, g_pl_1_sld->tx, g_pl_1_sld->ty + 30.0f, g_pl_1_sld->tz);
                (*dracam_set_steps)(L->cam, 120.0f);
                (*dracam_move_pos)(L->cam, 487.0f, 150.0f, -60.0f);
                L->step++;
            }
            break;

        case 6:
            (*dracam_set_steps)(L->cam, 15.0f);
            (*dracam_move_ipos)(L->cam, g_pl_1_sld->tx, g_pl_1_sld->ty + 30.0f, g_pl_1_sld->tz);

            if ((*flag_test_temp)(5)) {
                (*dracam_set_pos)(L->cam, 800.0f, 440.0f, -100.0f);
                (*dracam_set_ipos)(L->cam, L->target->tx, L->target->ty + 30.0f, L->target->tz);
                (*dracam_set_steps)(L->cam, 300.0f);
                (*dracam_move_pos)(L->cam, 800.0f, 540.0f, -100.0f);
                (*dracam_set_steps)(L->cam, 270.0f);
                (*dracam_move_ipos)(L->cam, 470.0f, 135.0f, 400.0f);
                L->step++;
            }
            break;

        case 7:
            if ((*flag_test_temp)(8)) {
                (*dracam_set_pos)(L->cam, g_pl_1_sld->tx, g_pl_1_sld->ty + 10.0f,
                                  g_pl_1_sld->tz - 60.0f);
                (*dracam_set_ipos)(L->cam, g_pl_1_sld->tx, g_pl_1_sld->ty + 10.0f, 600.0f);
#ifdef EUROPE
                (*dracam_set_steps)(L->cam, 25.0f);
#else
                (*dracam_set_steps)(L->cam, 30.0f);
#endif
                (*dracam_move_pos)(L->cam, g_pl_1_sld->tx, g_pl_1_sld->ty + 10.0f,
                                   g_pl_1_sld->tz - 60.0f);
#ifdef EUROPE
                (*dracam_set_steps)(L->cam, 250.0f);
#else
                (*dracam_set_steps)(L->cam, 300.0f);
#endif
                (*dracam_move_ipos)(L->cam, g_pl_1_sld->tx, g_pl_1_sld->ty + 260.0f, 600.0f);
                L->step++;
            }
            break;

        case 8:
            if ((*flag_test_temp)(13)) {
#ifdef EUROPE
                (*dracam_set_steps)(L->cam, 100.0f);
#else
                (*dracam_set_steps)(L->cam, 120.0f);
#endif
                (*dracam_move_pos)(L->cam, g_pl_1_sld->tx, g_pl_1_sld->ty + 30.0f,
                                   g_pl_1_sld->tz - 150.0f);
#ifdef EUROPE
                (*dracam_set_steps)(L->cam, 100.0f);
#else
                (*dracam_set_steps)(L->cam, 120.0f);
#endif
                (*dracam_move_ipos)(L->cam, g_pl_1_sld->tx, g_pl_1_sld->ty + 100.0f, 600.0f);
                L->step++;
            }
            break;

        case 9:
            if ((*flag_test_temp)(11)) {
                L->step++;
            }
            break;

        case 10:
            (*dracam_set_pos)(L->cam, 800.0f, 440.0f, -1000.0f);
#ifdef EUROPE
            (*dracam_set_ipos)(L->cam, 500.0f, 450.0f, 700.0f);
            (*dracam_set_steps)(L->cam, 250.0f);
#else
            (*dracam_set_ipos)(L->cam, 500.0f, 300.0f, 700.0f);
            (*dracam_set_steps)(L->cam, 300.0f);
#endif
            (*dracam_move_pos)(L->cam, 800.0f, 440.0f, -1200.0f);
#ifdef EUROPE
            (*dracam_set_steps)(L->cam, 225.0f);
#else
            (*dracam_set_steps)(L->cam, 270.0f);
#endif
            (*dracam_move_ipos)(L->cam, 500.0f, 1000.0f, 700.0f);

#ifdef EUROPE
            L->timer = 50;
#else
            L->timer = 60;
#endif
            L->step++;
            break;

        case 11:
            if (L->timer--) {
                break;
            }

#ifdef EUROPE
            L->timer = 250;
#else
            L->timer = 300;
#endif
            L->step++;
            break;

        case 12:
            if ((*flag_test_temp)(16)) {
#ifdef EUROPE
                L->timer = 50;
#else
                L->timer = 60;
#endif
                L->step++;
            }
            break;

        case 13:
            if (L->timer--) {
                break;
            }

            (*dracam_set_pos)(L->cam, 570.0f, 200.0f, -70.0f);
            (*dracam_set_ipos)(L->cam, g_pl_1_sld->tx, g_pl_1_sld->ty + 30.0f, g_pl_1_sld->tz);
#ifdef EUROPE
            (*dracam_set_steps)(L->cam, 100.0f);
#else
            (*dracam_set_steps)(L->cam, 120.0f);
#endif
            (*dracam_move_pos)(L->cam, 487.0f, 140.0f, -90.0f);
#ifdef EUROPE
            (*dracam_set_steps)(L->cam, 12.0f);
#else
            (*dracam_set_steps)(L->cam, 15.0f);
#endif
            (*dracam_move_ipos)(L->cam, g_pl_1_sld->tx, g_pl_1_sld->ty + 30.0f, g_pl_1_sld->tz);

            L->step++;
            break;

        case 14:
            if ((*flag_test_temp)(17)) {
#ifdef EUROPE
                g_cam_task->Ctarget_blend_frames = 50;
#else
                g_cam_task->Ctarget_blend_frames = 60;
#endif
                g_cam_obj->hidden = 0;
                (*tsk_kill_self)();
                return;
            }
            break;
    }

    (*dracam_copy_cam)(L->cam, L->key);
}

void kyushu_demo_bridge(Task *task, ObjSolid *obj)
{
    KyushuDemoPartWork *L = KYUSHU_DEMO_PART_WORK(task);

    switch (L->step) {
        case 0:
            PRINTF(("関門橋発生\n"));
            task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_MOVE;
            task->Etype2 = 590;
            task->wave.wave_no = WAVE_KYUSHU_DEMO_TLB;
            task->wave.data = (*wave_uty_get_addr)(WAVE_KYUSHU_DEMO_TLB);

            (*ene_util_set_model)(task, 1);
            obj->tx = obj->ty = obj->tz = 0.0f;
            obj->sx = obj->sy = obj->sz = 1.0f;
            L->step++;
            break;

        case 1:
            if ((*flag_test_temp)(9)) {
                L->step++;
            }
            break;

        case 2:
            kyushu_demo_shake(task, L->shakes++, 2);

            if ((*flag_test_temp)(10)) {
                L->step++;
            }
            break;

        case 3:
            kyushu_demo_shake(task, L->shakes++, 2);
            task->Eflags_04 |= ENE_FLAG_ANIMATE;
            (*ene_util_set_anim)(task, 0, 0.05f, 1);
            L->step++;
            break;

        case 4:
            kyushu_demo_shake(task, L->shakes++, 2);

            if ((*flag_test_temp)(11)) {
                L->step++;
            }
            break;

        case 5:
            (*tsk_kill_self)();
            break;
    }
}

void kyushu_demo_kyushu(Task *task, ObjSolid *obj)
{
    KyushuDemoPartWork *L = KYUSHU_DEMO_PART_WORK(task);
    Task *ripples;

    switch (L->step) {
        case 0:
            PRINTF(("九州発生\n"));
            task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                            | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE;
            task->Etype2 = 590;

            (*ene_util_set_model)(task, 2);
            obj->sx = obj->sy = obj->sz = 1.0f;
            obj->tz = obj->tx = -3.0f;
            obj->ty = 153.0f;

            L->step++;
            break;

        case 1:
            if ((*flag_test_temp)(7) && (*flag_test_temp)(6)) {
#ifdef EUROPE
                L->timer = 12;
#else
                L->timer = 15;
#endif
                L->step++;
            }
            break;

        case 2:
            ripples = (*ene_util_create_child)(task, kyushu_demo_ripple_init, ENE_CATEGORY_MAIN);
            ripples->Eid = g_ene_mgr.next_id;
            g_ene_mgr.next_id++;
            L->step++;
            break;

        case 3:
            if ((*flag_test_temp)(13)) {
                PRINTF_DEAD(("九州浮上スタート\n"));
                (*flag_set_temp)(9);
#ifdef EUROPE
                L->timer = 12;
#else
                L->timer = 60;
#endif
                L->shakes = 0;
                L->step++;
            }
            break;

        case 4:
            kyushu_demo_shake(task, L->shakes++, 5);

            if (L->timer--) {
                break;
            }

            (*flag_set_temp)(10);
#ifdef EUROPE
            L->timer = 225;
#else
            L->timer = 270;
#endif
            L->step++;
            break;

        case 5:
            kyushu_demo_shake(task, L->shakes++, 5);
#ifdef EUROPE
            obj->ty += 0.74 * 6 / 5;
#else
            obj->ty += 0.74;
#endif

            if (L->timer--) {
                break;
            }

            (*flag_set_temp)(11);
#ifdef EUROPE
            L->timer = 725;
#else
            L->timer = 900;
#endif
            L->step++;
            break;

        case 6:
            L->step++;
            break;

        case 7:
            kyushu_demo_shake(task, L->shakes++, 2);
#ifdef EUROPE
            obj->ty += 3.0;
#else
            obj->ty += 2.5;
#endif

            if (L->timer--) {
                break;
            }

            (*flag_set_temp)(14);
            L->step++;
            break;

        case 8:
            (*tsk_kill_self)();
            break;
    }
}

void kyushu_demo_shake(Task *task, int dir, int dist)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    if (dir & 1) {
        model->tx += dist;
    } else {
        model->tx -= dist;
    }
}

void kyushu_demo_ripple_init(Task *task, ObjSolid *obj)
{
    Task *grid_task = task;
    ObjSolid *model;
    RippleSurface *surface;

    surface = (*ripple_create_surface)();
    if (surface == NULL) {
        PRINTF(("Eripple_temp: no memory\n"));
        (*tsk_kill_self)();
        return;
    }

    grid_task->Ebuf00P = surface;
    surface->cols = 15;
    surface->rows = 15;
    surface->width = 50000;
    surface->depth = 50000;
    surface->flags = RIPPLE_SMOOTH | RIPPLE_XLU | RIPPLE_LOOKAT | RIPPLE_DOUBLE_BUF
                   | RIPPLE_COPY_GLIST | RIPPLE_REBUILD;
    surface->r = 0;
    surface->g = 0x80;
    surface->b = 0;
    surface->a = 0;
    surface->texture = (unsigned short *)0x80010000;
    surface->env_tex = NULL;
    surface->env_tex2 = NULL;
    surface->damping = 0.0f;
    surface->time_step = 0.06f;

    model = (ObjSolid *)grid_task->obj_head;
    model->tx = 500.0f;
    model->rx = 0;
    model->header.pri = 7;
    model->ty = 1200.0f;
    model->tz = 2000.0f;

    grid_task->Etimer = 0;
    surface->exec = kyushu_demo_ripple_raise;
    surface->update = (void (*)(Task *))kyushu_demo_ripple_update;
    (*tsk_chg)(ripple_start);
}

void kyushu_demo_ripple_raise(Task *task, ObjSolid *obj)
{
    RippleSurface *surface = task->Ebuf00P;

    surface->heights[RIPPLE_CELL(surface, surface->cols / 2, surface->rows / 2)] = 5000.0f;
    surface->heights[RIPPLE_CELL(surface, surface->cols / 2, surface->rows / 2 + 1)] = 5000.0f;
    surface->heights[RIPPLE_CELL(surface, surface->cols / 2 + 1, surface->rows / 2)] = 5000.0f;
    surface->heights[RIPPLE_CELL(surface, surface->cols / 2 + 1, surface->rows / 2 + 1)] = 5000.0f;
    (*tsk_chg)(ripple_main);
}

void kyushu_demo_ripple_update(Task *task)
{
    KyushuDemoStepWork *L = KYUSHU_DEMO_RIPPLE_WORK(task);
    RippleSurface *surface = task->Eripple_surface;
    int level;

    switch (L->step) {
        case 0:
            (*flag_set_temp)(8);
#ifdef EUROPE
            L->timer = 175;
#else
            L->timer = 210;
#endif
            L->step++;
            break;

        case 1:
            if (L->timer--) {
                break;
            }

            (*SdSet)(0x15B);
            (*flag_set_temp)(12);
            L->step++;
            break;

        case 2:
            level = surface->a + 2;
            if (level >= 0xFF) {
                surface->a = 0xFF;
                (*flag_set_temp)(13);
#ifdef EUROPE
                L->timer = 875;
#else
                L->timer = 1050;
#endif
                L->step++;
            } else {
                surface->a = level;
            }
            break;

        case 3:
            if (L->timer--) {
                break;
            }

            (*flag_set_temp)(15);
            L->step++;
            break;

        case 4:
            (*SdSet)(SD_FADE_OUT_SLOW);
            level = surface->a - 2;
            if (level < 0) {
                surface->a = 0;
                (*flag_set_temp)(16);
                (*ripple_kill)(task);
            } else {
                surface->a = level;
            }
            break;

        case 5:
            break;
    }
}

void kyushu_demo_filter(Task *task, ObjSolid *obj)
{
    KyushuDemoStepWork *L = KYUSHU_DEMO_STEP_WORK(task);
    int alpha;

    switch (L->step) {
        case 0:
            PRINTF(("フィルタオン\n"));
            (*fade_create_color)(task);
            g_sys->color_fade->r = 0xC0;
            g_sys->color_fade->b = 0;
            g_sys->color_fade->g = g_sys->color_fade->b;
            g_sys->color_fade->a = 0;
            g_sys->color_fade->header.pri = 1;
            g_sys->color_fade->header.s_pri = 0xFFFF;

            L->timer = 64;
            L->step++;
            break;

        case 1:
            g_sys->color_fade->a += 2;

            if (L->timer--) {
                break;
            }

            L->step++;
            break;

        case 2:
            if ((*flag_test_temp)(15)) {
#ifdef EUROPE
                L->timer = 50;
#else
                L->timer = 60;
#endif
                L->step++;
            }
            break;

        case 3:
            if (L->timer--) {
                break;
            }

            L->step++;
            break;

        case 4:
            alpha = g_sys->color_fade->a - 2;
            if (alpha <= 0) {
                (*tsk_kill_self)();
            } else {
                g_sys->color_fade->a = alpha;
            }
            break;
    }
}

void kyushu_demo_roadblock_idle(Task *task, ObjSolid *obj) {}

Task *kyushu_demo_roadblock_create(Task *task)
{
    Task *roadblock = (*ene_util_create_child)(task, kyushu_demo_roadblock_idle, ENE_CATEGORY_MAIN);
    ObjSolid *model;

    if (roadblock == NULL) {
        return NULL;
    }

    roadblock->wave.wave_no = WAVE_KYUSHU_DEMO_TLB;
    roadblock->wave.data = (*wave_uty_get_addr)(WAVE_KYUSHU_DEMO_TLB);
    roadblock->Etype2 = 831;
    roadblock->Eflags_04 = ENE_FLAG_VISIBLE;

    (*ene_util_set_model)(roadblock, 0);
    model = (ObjSolid *)roadblock->obj_head;
    model->sx = model->sy = model->sz = 0.7f;
    model->ry = 0x200;
    model->tx = 480.0f;
    model->ty = 110.0f;
    model->tz = 91.0f;

    return roadblock;
}
