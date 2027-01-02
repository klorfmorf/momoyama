/*
 * Author: Noriyuki Gonda (likely)
 */

#include "enemy_tlb/monoshiri_house_demo.h"
#include "math_types.h"
#include "save_flags.h"
#include "enemy_tlb/comeback_demo.h"
#include "douchu/gauge.h"
#include "douchu/pl_act.h"
#include "douchu/pl_init.h"
#include "douchu/pl_interact.h"
#include "douchu/stage_setup.h"
#include "enemy/ene_common.h"
#include "enemy/ene_talk.h"
#include "enemy/ene_util.h"
#include "enemy/ocs_player.h"
#include "sys/anime.h"
#include "sys/dracam.h"
#include "sys/fade.h"
#include "sys/flag.h"
#include "sys/gfx_data.h"
#include "sys/obj_alloc.h"
#include "sys/scenario.h"
#include "sys/sd_main.h"
#include "sys/sys.h"
#include "sys/trig.h"
#include "sys/tsk.h"
#include "sys/warp.h"
#include "sys/wave_uty.h"
#include "files/enums.h"

// clang-format off

// <<<<< data >>>>>
Vec3f g_monoshiri_house_demo_cam_path[4] = {
    { 1268.0f, 260.7f, -44.6f },
    { 1291.0f, 244.3f, -73.7f },
    { 1297.1f, 165.0f, -193.6f },
    { 1252.4f, 141.3f, -240.6f },
};
// clang-format on

void monoshiri_house_demo_init(Task *task, ObjSolid *obj)
{
    MonoshiriHouseDemoWork *L = MONOSHIRI_HOUSE_DEMO_WORK(task);
    Task *house;
    Task *demo;

    PRINTF(("爆発デモをセットします\n"));
    (*flag_clear_temp)(2);
    (*flag_clear_temp)(1);

    if ((*flag_test)(SAVE_FLAG_WISE_MAN_HOUSE_BLOWN_UP)) {
        PRINTF(("じじいの家はすでに壊れています\n"));

        if (!(*flag_test)(SAVE_FLAG_KASHIWAGI_RETURN_DONE)) {
            PRINTF(("帰還デモに"));
            demo = (*tsk_create_last_from)(task, comeback_demo_init, FILE_COMEBACK_DEMO_TLB);
            if (demo != NULL) {
                PRINTF(("突入します\n"));
                demo->file.file_id = FILE_COMEBACK_DEMO_TLB;
                demo->file.data = (*wave_uty_get_addr)(FILE_COMEBACK_DEMO_TLB);
                demo->Ebuf00I = 1;
            } else {
                PRINTF(("突入できませんでした\n"));
            }
        }

        (*tsk_kill_self)();
        return;
    }

    PRINTF(("じじいの家は壊れていません\n"));
    house = (*ene_util_create_child)(task, monoshiri_house_demo_house_init, ENE_CATEGORY_MAIN);
    if (house != NULL) {
        house->file.file_id = FILE_MONOSHIRI_HOUSE_DEMO_TLB;
        house->file.data = (*wave_uty_get_addr)(FILE_MONOSHIRI_HOUSE_DEMO_TLB);
    }

    L->house = house;
    L->horagai = (struct Task *)(*ene_util_create_child)(task, monoshiri_house_demo_horagai,
                                                         ENE_CATEGORY_MAIN);
    if (L->horagai != NULL) {
        L->horagai->file.file_id = FILE_MONOSHIRI_HOUSE_DEMO_TLB;
        L->horagai->file.data = (*wave_uty_get_addr)(FILE_MONOSHIRI_HOUSE_DEMO_TLB);
    }

    L->step = 0;
    L->timer = 0;
    task->Estep_count = 20000;

    ENE_TALK_SEQUENCE_FAR(task, ene_talk_wait_touch_init, demo306_hit);
}

void demo306_hit(Task *task, ObjSolid *obj)
{
    MonoshiriHouseDemoWork *L = MONOSHIRI_HOUSE_DEMO_WORK(task);
    Task *header = task;
    Task *explosion;
    Task *baron;

    switch (L->step) {
        case 0:
            PRINTF(("指令\n"));
            (*SdSet)(SD_FADE_OUT_SLOW_2);
            (*gauge_hide)();
            (*tsk_create_last)(monoshiri_house_demo_pl_main, 0);
            (*flag_set_temp)(2);
            L->step++;
            break;

        case 1:
            if ((*flag_test_temp)(1)) {
                explosion = (*tsk_create_last)(monoshiri_house_demo_explosion, 0);
                L->explosion = explosion;
                L->step++;
            }
            break;

        case 2:
            L->step++;
            break;

        case 3:
            if ((*flag_test_temp)(9)) {
                baron =
                    (*ene_util_create_child)(header, monoshiri_house_demo_baron, ENE_CATEGORY_MAIN);
                L->baron = baron;
                if (L->baron != NULL) {
                    L->baron->file.file_id = FILE_MONOSHIRI_HOUSE_DEMO_TLB;
                    L->baron->file.data = (*wave_uty_get_addr)(FILE_MONOSHIRI_HOUSE_DEMO_TLB);
                }

                L->step++;
            }
            break;

        case 4:
            break;

        default:
            PRINTF_DEAD(("demo306_hit step error\n"));
            break;
    }
}

void monoshiri_house_demo_house_init(Task *task, ObjSolid *obj)
{
    MonoshiriHouseDemoHouseWork *L = MONOSHIRI_HOUSE_DEMO_HOUSE_WORK(task);

    PRINTF(("monoshiri\n"));
    (*wave_uty_load)(FILE_MONOSHIRI);
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_MOVE;
    task->Etype2 = 431;
    (*ene_util_set_anim)(task, 0, 0.0f, 0);
    (*ene_util_scale_by)(task, 7.0f);
    obj->init_glist = (Gfx *)((unsigned int)L->dl | ANIME_GLIST_COPY);
    monoshiri_house_demo_house_make_dl(task, 0xFF, 0xFF, 0xFF, 0);

    obj->header.pri = 7;
    obj->tx = 1337.0f;
    obj->ty = 166.0f;
    obj->tz = -262.0f;
    obj->ry = 0x2FC;
    (*tsk_chg)(monoshiri_house_demo_house_wait);
}

void monoshiri_house_demo_house_wait(Task *task, ObjSolid *obj)
{
    MonoshiriHouseDemoHouseWork *L = MONOSHIRI_HOUSE_DEMO_HOUSE_WORK(task);

    monoshiri_house_demo_house_make_dl(task, 0xFF, 0xFF, 0xFF, 0);

    if ((*flag_test_temp)(2)) {
        (*flag_clear_temp)(2);
        L->step = 0;
        L->timer = 150;
        (*tsk_chg)(monoshiri_house_demo_house_explode);
    }
}

void monoshiri_house_demo_house_explode(Task *task, ObjSolid *obj)
{
    MonoshiriHouseDemoHouseWork *L = MONOSHIRI_HOUSE_DEMO_HOUSE_WORK(task);

    switch (L->step) {
        case 0:
            monoshiri_house_demo_house_make_dl(task, 0xFF, 0xFF, 0xFF, 0);

            if ((*flag_test_temp)(1)) {
                L->alpha = 0;
                L->step++;
            }
            break;

        case 1:
            L->alpha += 8;

            if (L->alpha >= 200) {
                L->alpha = 200;
            }

            PRINTF(("white %d\n", L->alpha));
            monoshiri_house_demo_house_make_dl(task, 0xFF, 0xFF, 0xFF, L->alpha);

            if (L->alpha == 200) {
                (*SdSet)(0x6C);
                (*SdSet)(0x10D);
                (*fade_create_color)(task);
                g_sys->color_fade->a = 0xFF;
                g_sys->color_fade->r = g_sys->color_fade->g = g_sys->color_fade->b =
                    g_sys->color_fade->a;
                L->step++;
            }
            break;

        case 2:
            if (g_sys->color_fade->a > 5) {
                g_sys->color_fade->a -= 5;
                break;
            }

            (*obj_alloc_free_from)(task, &g_sys->color_fade->header, 1);
            monoshiri_house_demo_house_make_dl(task, 0xFF, 0xFF, 0xFF, 0);
            (*SdSet)(0x10E);
            L->timer = 390;
            L->step++;
            break;

        case 3:
            if (L->timer == 330) {
                (*SdSet)(0x21);
            }

            obj->ty -= 1.0f;

            if ((L->timer & 3) < 2) {
                obj->tx += 2.5;
                obj->tz += 2.5;
            } else {
                obj->tx -= 2.5;
                obj->tz -= 2.5;
            }

            if (L->timer--) {
                break;
            }

            (*tsk_kill_self)();
            break;
    }
}

void monoshiri_house_demo_house_make_dl(Task *task, int r, int g, int b, int a)
{
    MonoshiriHouseDemoHouseWork *L = MONOSHIRI_HOUSE_DEMO_HOUSE_WORK(task);
    Gfx *gfx = L->dl;

    gSPDisplayList(gfx++, g_gfx_data_stage_fog_dl);
    gDPSetCombineLERP(gfx++, ENVIRONMENT, TEXEL0, ENV_ALPHA, TEXEL0, 0, 0, 0, TEXEL0, COMBINED, 0,
                      SHADE, 0, 0, 0, 0, COMBINED);
    gDPSetEnvColor(gfx++, r, g, b, a);
    gSPEndDisplayList(gfx++);
    (*osWritebackDCache)(L->dl, (unsigned char *)gfx - (unsigned char *)L->dl);
}

void monoshiri_house_demo_pl_main(Task *task, ObjSolid *obj)
{
    MonoshiriHouseDemoPlWork *L = MONOSHIRI_HOUSE_DEMO_PL_WORK(task);

    switch (L->step) {
        case 0:
            PRINTF(("爆発デモ（プレイヤー移動）\n"));
            (*ene_talk_lock_input)();
            L->walk_done = 0;
            L->walk = (*ocs_player_set_abs)(g_pl_1, 0x3C, &L->walk_done);
            L->camera = (*tsk_create_last)(monoshiri_house_demo_cam_init, 0);
            L->step++;
            break;

        case 1:
            PRINTF(("爆発マーカ\n"));

            if ((*ocs_player_get_pressed)(L->walk) & 1) {
                (*flag_set_temp)(1);
                L->step++;
            }
            break;

        case 2:
            if ((*flag_test_temp)(3)) {
                L->step++;
            }
            break;

        case 3:
            (*scTalkStart)(SC_IGA_460);
            L->step++;
            break;

        case 4:
            if (!(*scenario_is_running)()) {
                (*flag_set_temp)(4);
                L->timer = 10;
                L->step++;
            }
            break;

        case 5:
            PRINTF(("プレイヤー近付きます\n"));

            if (L->timer--) {
                break;
            }

            L->walk_done = 0;
            L->walk = (*ocs_player_set_abs)(g_pl_1, 0x3D, &L->walk_done);
            L->step++;
            break;

        case 6:
            if (L->walk_done) {
                (*flag_set_temp)(5);
                g_sys_real.pl_event_mode = 2;
                L->timer = 15;
                L->step++;
            }
            break;

        case 7:
            if (L->timer-- == 0) {
                g_pl_1->Pcontrol->forced_move = 0;
                g_pl_1_sld->rx = g_pl_1_sld->rz = 0;
                L->step++;
                L->timer = 16;
            }
            break;

        case 8:
            g_pl_1->Pangle = g_pl_1_sld->ry = (g_pl_1_sld->ry + 16) & 0x3FF;

            if (L->timer--) {
                break;
            }

            (*flag_set_temp)(6);
            L->timer = 30;
            L->step++;
            break;

        case 9:
            g_pl_1_sld->tx = 1330.0f;
            g_pl_1_sld->ty = 164.0f;
            g_pl_1_sld->tz = -176.0f;
            PRINTF(("pl1_sld: %03x, %03x, %03x\n", g_pl_1_sld->rx, g_pl_1_sld->ry, g_pl_1_sld->rz));
            L->step++;
            break;

        case 10:
            PRINTF(("horagai\n"));

            if (L->timer--) {
                break;
            }

            (*flag_set_temp)(7);
            (*pl_act_set)(g_pl_1, PL_STATE_DEMO_PICK_UP_HOLD);
            g_pl_1->Panim_mode = 1;
            L->step++;
            break;

        case 11:
            PRINTF(("horagai 2\n"));
            g_pl_1_sld->time += 0.01;

            if (g_pl_1_sld->time >= (*anime_get_frame_count)(g_pl_1_sld)-1.0f) {
                (*SdSet)(0x26C);
                (*pl_act_set)(g_pl_1, PL_STATE_IDLE);
                (*flag_set_temp)(8);
                g_pl_1->Panim_mode = 0;
                L->timer = 20;
                L->step++;
            }
            break;

        case 12:
            if (L->timer--) {
                break;
            }

            (*scTalkStart)(SC_IGA_461);
            L->step++;
            break;

        case 13:
            if (!(*scenario_is_running)()) {
                (*flag_set_temp)(9);
                L->timer = 10;
                L->step++;
            }
            break;

        case 14:
            if (L->timer--) {
                break;
            }

            (*SdSet)(0x69);
            (*scTalkStart)(SC_IGA_462);
            L->timer = 30;
            L->step++;
            break;

        case 15:
            if (L->timer--) {
                break;
            }

            (*flag_set_temp)(10);
            L->step++;
            L->timer = 30;
            break;

        case 16:
            g_pl_1_sld->ry += 8;

            if (L->timer--) {
                break;
            }

            L->step++;
            break;

        case 17:
            if (!(*scenario_is_running)()) {
                (*scTalkStart)(SC_IGA_463);
                L->step++;
            }
            break;

        case 18:
            if (!(*scenario_is_running)()) {
                (*flag_set_temp)(12);
                (*SdSet)(0x17C);
                L->timer = 60;
                L->step++;
            }
            break;

        case 19:
            if (L->timer--) {
                break;
            }

            (*flag_set)(SAVE_FLAG_WISE_MAN_HOUSE_BLOWN_UP);
            (*scTalkStart)(SC_IGA_464);
            L->step++;
            break;

        case 20:
            if (!(*scenario_is_running)()) {
                L->timer = 30;
                L->step++;
            }
            break;

        case 21:
            if (L->timer--) {
                break;
            }

            (*warp_to_geton)(0);
            g_pl_1->Pangle = g_pl_1_sld->ry;
            g_sys_real.pl_event_mode = 0;
            (*ene_talk_unlock_input)();
            L->step++;
            break;

        case 22:
            break;
    }
}

void monoshiri_house_demo_cam_init(Task *task, ObjSolid *obj)
{
    MonoshiriHouseDemoCamWork *L = MONOSHIRI_HOUSE_DEMO_CAM_WORK(task);

    L->key = (AnimeCam *)(g_cam_obj->AModel & ANIME_REF_MASK);
    PRINTF(("デモカメラ発生します\n"));

    L->cam = (*dracam_create)(task, 0);
    if (L->cam == NULL) {
        PRINTF(("カメラ発生に失敗しました\n"));
        (*tsk_kill_self)();
        return;
    }

    (*dracam_set_cam)(L->cam, L->key);
    g_cam_obj->hidden = 1;
    L->timer = 60;
    PRINTF(("デモカメラ発生しました\n"));
    (*tsk_chg)(monoshiri_house_demo_cam_main);
}

void monoshiri_house_demo_cam_main(Task *task, ObjSolid *obj)
{
    MonoshiriHouseDemoCamWork *L = MONOSHIRI_HOUSE_DEMO_CAM_WORK(task);

    switch (L->step) {
        case 0:
            (*dracam_set_steps)(L->cam, 30.0f);
            (*dracam_move_view)(L->cam, 2560.0f);
            (*dracam_set_steps)(L->cam, 15.0f);
            (*dracam_move_pos)(L->cam, g_pl_1_sld->tx - 120.0f, g_pl_1_sld->ty + 30.0f,
                               g_pl_1_sld->tz);
            (*dracam_set_steps)(L->cam, 15.0f);
            (*dracam_move_ipos)(L->cam, g_pl_1_sld->tx, g_pl_1_sld->ty + 20.0f, g_pl_1_sld->tz);

            if (L->timer-- == 0) {
                L->step++;
                L->timer = 30;
                L->unk_08 = 0.0f;
                L->eye_x = g_pl_1_sld->tx - 120.0f;
                (*dracam_set_steps)(L->cam, 150.0f);
                (*dracam_move_ipos)(L->cam, 1337.0f, 341.0f, -262.0f);
            }
            break;

        case 1:
            (*dracam_set_steps)(L->cam, 30.0f);
            (*dracam_move_pos)(L->cam, L->eye_x, g_pl_1_sld->ty + 20.0f, g_pl_1_sld->tz);
            L->eye_x += 4.0;

            if (L->timer-- == 0) {
                L->step++;
                L->timer = 150;
            }
            break;

        case 2:
            (*dracam_set_steps)(L->cam, 30.0f);
            (*dracam_move_pos)(L->cam, L->eye_x, g_pl_1_sld->ty + 20.0f, g_pl_1_sld->tz);
            L->eye_x += 2.0;

            if (L->timer-- == 0) {
                L->step++;
            }
            break;

        case 3:
            if ((*flag_test_temp)(4)) {
                L->step++;
                L->timer = 60;
            }
            break;

        case 4:
            (*dracam_set_steps)(L->cam, 20.0f);
            (*dracam_move_pos)(L->cam, g_pl_1_sld->tx - 170.0f, g_pl_1_sld->ty + 60.0f,
                               g_pl_1_sld->tz);
            (*dracam_set_steps)(L->cam, 20.0f);
            (*dracam_move_ipos)(L->cam, g_pl_1_sld->tx + 50.0f, g_pl_1_sld->ty + 20.0f,
                                g_pl_1_sld->tz);

            if (L->timer--) {
                break;
            }

            L->step++;
            break;

        case 5:
            (*dracam_set_steps)(L->cam, 30.0f);
            (*dracam_move_pos)(L->cam, g_pl_1_sld->tx - 170.0f, g_pl_1_sld->ty + 60.0f,
                               g_pl_1_sld->tz);
            (*dracam_set_steps)(L->cam, 30.0f);
            (*dracam_move_ipos)(L->cam, g_pl_1_sld->tx + 50.0f, g_pl_1_sld->ty + 20.0f,
                                g_pl_1_sld->tz);

            if ((*flag_test_temp)(6)) {
                L->step++;
            }
            break;

        case 6:
            (*dracam_set_pos)(L->cam, 1135.0f, 254.0f, -313.0f);
            (*dracam_set_ipos)(L->cam, g_pl_1_sld->tx, g_pl_1_sld->ty, g_pl_1_sld->tz);
            (*dracam_set_steps)(L->cam, 150.0f);
            (*dracam_move_pos)(L->cam, 1418.0f, 228.0f, -355.0f);
            (*dracam_set_steps)(L->cam, 150.0f);
            (*dracam_move_ipos)(L->cam, g_pl_1_sld->tx, g_pl_1_sld->ty + 30.0f, g_pl_1_sld->tz);

            L->step++;
            break;

        case 7:
            if ((*flag_test_temp)(9)) {
                L->step++;
            }
            break;

        case 8:
            if ((*flag_test_temp)(10)) {
                (*dracam_set_steps)(L->cam, 30.0f);
                (*dracam_move_ipos)(L->cam, (g_pl_1_sld->tx + 1197.0f) * 0.5f,
                                    (g_pl_1_sld->ty + 30.0f + 174.0f) * 0.5f,
                                    (g_pl_1_sld->tz + -127.0f) * 0.5f);
                L->step++;
            }
            break;

        case 9:
            if ((*flag_test)(SAVE_FLAG_MET_BARON_IN_IGA)) {
                (*dracam_set_pos)(L->cam, 1291.0f, 244.3f, -73.7f);
                (*dracam_set_ipos)(L->cam, 1197.0f, 204.0f, -127.0f);
                (*dracam_set_steps)(L->cam, 5.0f);
                (*dracam_move_pos_path)(L->cam, 2, g_monoshiri_house_demo_cam_path, 1.0f, 120);
                L->step++;
            }
            break;

        case 10:
            if (!(*dracam_is_moving)(L->cam)) {
                L->step++;
            }
            break;

        case 11:
            break;
    }

    if (L->cam != NULL) {
        (*dracam_copy_cam)(L->cam, L->key);
    }
}

void monoshiri_house_demo_horagai(Task *task, ObjSolid *obj)
{
    MonoshiriHouseDemoPropWork *L = MONOSHIRI_HOUSE_DEMO_PROP_WORK(task);

    switch (L->step) {
        case 0:
            task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_MOVE;
            task->Etype2 = 791;
            (*ene_util_set_model_scaled)(task, 0);

            obj->tx = 1328.8f;
            obj->ry = 0x216;
            obj->ty = 164.0f;
            obj->tz = -185.0f;

            L->step++;
            break;

        case 1:
            if ((*flag_test_temp)(7)) {
                (*pl_interact_lift_hold)(g_pl_1, task);
                L->step++;
            }
            break;

        case 2:
            if ((*flag_test_temp)(8)) {
                (*tsk_kill_self)();
            }
            break;
    }
}

void monoshiri_house_demo_baron(Task *task, ObjSolid *obj)
{
    MonoshiriHouseDemoPropWork *L = MONOSHIRI_HOUSE_DEMO_PROP_WORK(task);

    switch (L->step) {
        case 0:
            PRINTF(("バロン\n"));
            (*wave_uty_clear_file)(FILE_MONOSHIRI);
            (*wave_uty_load)(FILE_BARON);

            task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_MOVE;
            task->Etype2 = 792;
            (*ene_util_set_anim)(task, 0, 0.5f, 1);

            obj->tx = 1197.0f;
            obj->ty = 174.0f;
            obj->tz = -127.0f;
            obj->ry = 0x100;

            L->step++;
            break;

        case 1:
            if ((*flag_test_temp)(12)) {
                (*ene_util_set_anim)(task, 0, 1.0f / 3, 1);
                L->step++;
            }
            break;

        case 2:
            obj->ty += 2.0f;
            obj->ry += 0x80;

#ifndef JAPAN_0
            if (obj->ty > 500.0f) {
                (*tsk_kill_self_and_children)();
            }
#endif
            break;
    }
}

void monoshiri_house_demo_explosion(Task *task, ObjSolid *obj)
{
    MonoshiriHouseDemoExplosionWork *L = MONOSHIRI_HOUSE_DEMO_EXPLOSION_WORK(task);
    ObjSolid *head;
    int i;

    switch (L->step) {
        case 0:
            if ((*flag_test_temp)(1)) {
                L->timer = 30;
                L->step++;
            }
            break;

        case 1:
            L->level -= 20;

            if (L->level < 0) {
                L->level = 0;
            }

            if (L->timer-- == 0) {
                L->timer = 5;
                PRINTF(("でかい爆発を発生\n"));

                for (i = 0; i < 2; i++) {
                    L->blast =
                        (*ene_util_create_child)(task, mbomb_shock_main, ENE_CATEGORY_EFFECT);
                    if (L->blast != NULL) {
                        L->blast->file.file_id = FILE_MONOSHIRI_HOUSE_DEMO_TLB;
                        L->blast->file.data = (*wave_uty_get_addr)(FILE_MONOSHIRI_HOUSE_DEMO_TLB);
                        head = (ObjSolid *)L->blast->obj_head;
                        head->tx = 1337.0f;
                        head->ty = 166.0f;
                        head->tz = -262.0f;
                        L->blast->Eshock_scale = (i == 0) ? 1.8 : 2.0;
                    }
                }

                L->level = 0xFF;
                L->step++;
            }

            (*stage_setup_light_color)(L->level, L->level, L->level);
            break;

        case 2:
            if (L->timer--) {
                break;
            }

            L->timer = 450;
            g_ene_mgr.limits[0] = 30;
            L->step++;
            break;

        case 3:
            if (L->timer-- == 0) {
                L->step++;
            } else if (L->timer > 300) {
                if (!(*ene_util_rand)(2)) {
                    mbomb_hahen(task, 1.0f, 1.05f);
                }
            } else if (L->timer > 90) {
                if (!(*ene_util_rand)(4)) {
                    mbomb_hahen(task, 0.5f, 1.03f);
                }
            } else if (L->timer > 30) {
                if (!(*ene_util_rand)(9)) {
                    mbomb_hahen(task, 0.5f, 1.0f);
                }
            } else {
                if (!(*ene_util_rand)(17)) {
                    mbomb_hahen(task, 0.3f, 0.4f);
                }
            }
            break;

        case 4:
            if (L->timer++ > 60) {
                (*flag_set_temp)(3);
                (*tsk_kill_self)();
            }
            break;
    }
}

void mbomb_hahen(Task *task, float vel_y, float lift)
{
    int angle;
    Task *shard;
    ObjSolid *head;

    PRINTF(("mbomb_hahen\n"));
    shard = (*ene_util_create_child)(task, mbomb_hahen_main, ENE_CATEGORY_EFFECT);
    if (shard == NULL) {
        PRINTF(("効果ワークオーバー\n"));
        return;
    }

    shard->file.file_id = FILE_MONOSHIRI_HOUSE_DEMO_TLB;
    shard->file.data = (*wave_uty_get_addr)(FILE_MONOSHIRI_HOUSE_DEMO_TLB);
    head = (ObjSolid *)shard->obj_head;
    (*ene_util_scale_by)(shard, (float)(*ene_util_rand)(10) / 3.0 + 1.0);
    angle = (*ene_util_rand)(0x200) + 0x100;
    head->tx = (*trig_cos)(angle) * 100.0 + 1337.0;
    head->ty = 166.0f;
    head->tz = (*trig_sin)(angle) * 100.0 + -262.0;

    shard->Evx = (*trig_cos)(angle) * 4.0;
    shard->Evz = (*trig_sin)(angle) * 4.0;
    shard->Ehahen_lift = lift;
    shard->Evy = vel_y;
}

void monoshiri_house_demo_nop(void) {}

void mbomb_bmb2(void)
{
    PRINTF(("mbomb_bmb2\n"));
    PRINTF(("効果ワークオーバー\n"));
}

void monoshiri_house_demo_nop_2(void) {}

void mbomb_bmb4(void)
{
    PRINTF(("mbomb_bmb4\n"));
    PRINTF(("効果ワークオーバー\n"));
}

void monoshiri_house_demo_nop_3(void) {}

void mbomb_shock_main(Task *task, ObjSolid *obj)
{
    MbombShockWork *L = MBOMB_SHOCK_WORK(task);
    Gfx *dl;

    PRINTF(("bmb4: %.1f, %.1f, %.1f\n", obj->tx, obj->ty, obj->tz));
    PRINTF(("shock: %.1f\n", L->scale));

    switch (L->step) {
        case 0:
            dl = (*ene_util_env_color_dl)(task, 0xFF, 0, 0, 0);
            obj->init_glist = (Gfx *)((unsigned int)dl | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
            task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_MOVE;
            task->Etype2 = 126;
            (*ene_util_set_model_scaled)(task, 8);

            obj->rx = 0;
            obj->ry = 0;
            obj->rz = 0;
            obj->header.pri = 7;

            L->alpha = 250;
            L->scale = (task->Eshock_scale == 0.0f) ? 0.5 : task->Eshock_scale;
            L->step++;
            break;

        case 1:
            obj->ry += 0x80;
            (*ene_util_env_color_dl)(task, L->alpha, 0, 0, 0);

            if (L->scale < 5.0) {
                obj->sx = obj->sy = obj->sz = L->scale;
                L->scale *= 1.08;
                L->alpha -= 3;
            } else {
                (*tsk_kill_self_and_children)();
            }
            break;
    }
}

void mbomb_hahen_main(Task *task, ObjSolid *obj)
{
    MbombHahenWork *L = MBOMB_HAHEN_WORK(task);

    switch (L->step) {
        case 0:
            task->Etype2 = 1;
            task->Eflags_04 =
                ENE_FLAG_TEX_ANIMATE | ENE_FLAG_TEX_FILE_2 | ENE_FLAG_VISIBLE | ENE_FLAG_MOVE;
            obj->header.pri = 7;
            L->alpha = 240;
            (*ene_util_set_model)(task, 6);
            (*ene_util_face_cam)(task);
            (*ocs_player_tex_anim_set)(task, 2, 1.0f, 1);
            L->grey = (*ene_util_rand)(120);
            obj->init_glist = (Gfx *)((unsigned int)(*ene_util_env_color_dl)(
                                          task, L->alpha, L->grey, L->grey, L->grey)
                                      | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
            L->step++;
            break;

        case 1:
            L->alpha -= 4;

            if (obj->ty > 600.0f || L->alpha <= 0) {
                (*tsk_kill_self_and_children)();
                return;
            }

            task->Evx *= 0.95;
            task->Evz *= 0.95;
            task->Evy *= task->Ehahen_lift;
            (*ene_util_env_color_dl)(task, L->alpha, L->grey, L->grey, L->grey);
            (*ene_util_scale_by)(task, 1.05f);
            break;
    }
}

void monoshiri_house_demo_idle(Task *task, ObjSolid *obj) {}
