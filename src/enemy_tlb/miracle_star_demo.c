/*
 * Author: Noriyuki Gonda (likely)
 */

#include "enemy_tlb/miracle_star_demo.h"
#include "demo_work.h"
#include "save_flags.h"
#include "douchu/gauge.h"
#include "douchu/pl_act.h"
#include "douchu/pl_init.h"
#include "douchu/stage_setup.h"
#include "enemy/ene_ctrl.h"
#include "enemy/ene_move.h"
#include "enemy/ene_talk.h"
#include "enemy/ene_util.h"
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

void demo113_init(Task *task, ObjSolid *obj)
{
    MiracleStarDemoSubWork *work;

    if ((*flag_test)(SAVE_FLAG_TSURAMI_BEATEN)) {
        (*tsk_kill_self_and_children)();
    } else {
        PRINTF(("demo113 start\n"));
        work = MIRACLE_STAR_DEMO_WORK(task)->work =
            (*amem_alloc)(g_sys->memory_blocks, sizeof(MiracleStarDemoSubWork));
        work->step = 0;
        (*tsk_chg)(demo113_main);
    }
}

void demo113_main(Task *task, ObjSolid *obj)
{
    MiracleStarDemoSubWork *work = MIRACLE_STAR_DEMO_WORK(task)->work;

    switch (work->step) {
        case 0:
            if ((*flag_test)(SAVE_FLAG_SARA_CAM_DONE)) {
                (*gauge_hide)();
                work->player = miracle_star_demo_pl_create(task);
                work->cam = (*dracam_create)(task, 0);
                work->key = (AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK);
                work->player_x = g_pl_1_sld->tx;
                work->player_y = g_pl_1_sld->ty;
                work->player_z = g_pl_1_sld->tz;

                (*dracam_set_cam)(work->cam, work->key);
                g_cam_obj->hidden = 1;
                (*dracam_set_steps)(work->cam, 90.0f);
                (*dracam_move_view)(work->cam, 2560.0f);
                (*dracam_set_steps)(work->cam, 90.0f);
                (*dracam_move_pos)(work->cam, -170.0f, -100.0f, -40.0f);
                (*dracam_set_steps)(work->cam, 90.0f);
                (*dracam_move_ipos)(work->cam, 0.0f, 30.0f, 0.0f);

                work->timer = 105;
                work->step++;
            }
            break;

        case 1:
            if (work->timer--) {
                break;
            }

            work->star = mstar_new(task);
            work->timer = 75;
            work->step++;
            break;

        case 2:
            if (work->timer--) {
                break;
            }

            mstar_throw(work->star);
            (*SdSet)(0x12D);
            work->step++;
            break;

        case 3: {
            ObjSolid *object_model = (ObjSolid *)work->star->obj_head;

            (*dracam_set_steps)(work->cam, 5.0f);
            (*dracam_move_ipos)(work->cam, object_model->tx, object_model->ty, object_model->tz);

            if (work->star->Eflags_0c & ENE_STATE_ON_FLOOR) {
                work->step++;
                work->timer = 30;
            }
            break;
        }

        case 4:
            if (work->timer--) {
                break;
            }

            (*dracam_set_steps)(work->cam, 30.0f);
            (*dracam_move_ipos)(work->cam, work->player_x, work->player_y, work->player_z);
            work->step++;
            break;

        case 5:
            if ((*dracam_is_moving)(work->cam)) {
                break;
            }

            if (g_pl_1_sld->tx >= 0.0f) {
                miracle_star_demo_pl_walk(work->player, (g_pl_1_sld->tz >= 0.0f) ? 7 : 9);
            } else {
                miracle_star_demo_pl_walk(work->player, (g_pl_1_sld->tz >= 0.0f) ? 8 : 10);
            }

            (*dracam_set_steps)(work->cam, 60.0f);
            (*dracam_move_pos)(work->cam, -70.0f, -40.0f, 100.0f);
            work->step++;
            break;

        case 6:
            (*dracam_set_steps)(work->cam, 5.0f);
            (*dracam_move_ipos)(work->cam, g_pl_1_sld->tx, g_pl_1_sld->ty + 30.0f, g_pl_1_sld->tz);

            if ((*miracle_star_demo_pl_is_walking)(work->player)) {
                break;
            }

            mstar_vanish(work->star);
            (*scTalkStart)(SC_KYOTU_115);
            work->step++;
            break;

        case 7:
            if (!(*scenario_is_running)()) {
                work->timer = 60;
                work->step++;
            }
            break;

        case 8:
            if (work->timer--) {
                break;
            }

            work->shalon = miracle_star_demo_shalon_create(task);
            (*SdSet)(0x180);
            miracle_star_demo_shalon_set_pos(work->shalon, -67.0f, -50.0f, 64.0f);
            miracle_star_demo_shalon_move_to(work->shalon, -67.0f, -86.0f, 64.0f, 0.2f);
            miracle_star_demo_shalon_set_spin(work->shalon, 0x40);

            work->timer = 5;
            work->step++;
            break;

        case 9:
            if (work->timer-- == 0) {
                (*SdSet)(0x69);
            }

            if (!miracle_star_demo_shalon_is_moving(work->shalon)) {
                work->timer = 0;
                work->step++;
            }
            break;

        case 10:
            miracle_star_demo_shalon_set_spin(work->shalon, 0x40 - work->timer);

            if (0x40 - work->timer < 20) {
                ObjSolid *chara_model = (ObjSolid *)work->shalon->obj_head;

                if (chara_model->ry <= 0x1B0 && chara_model->ry >= 0x19D) {
                    miracle_star_demo_shalon_set_spin(work->shalon, 0);
                    chara_model->ry = 0x1B0;
                    work->step++;
                    break;
                }
            }

            work->timer += 2;
            break;

        case 11:
            (*ene_util_set_anim)(work->shalon, 0, 0.5f, 1);
            (*scTalkStart)(SC_AGITO_209);
            g_sys_real.pl_event_mode = 0;
            miracle_star_demo_pl_set_turn_frames(work->player, 30);
            miracle_star_demo_pl_turn_to(work->player, 0x3A0);
            work->step++;
            break;

        case 12:
            if (miracle_star_demo_pl_is_turning(work->player)) {
                break;
            }

            (*pl_act_set)(g_pl_1, PL_STATE_LOOK_UP);
            work->step++;
            break;

        case 13:
            if ((*scenario_is_running)()) {
                break;
            }

            (*scTalkStart)(SC_AGITO_210);
            work->timer = 30;
            work->step++;
            break;

        case 14:
            if (work->timer--) {
                break;
            }

            (*dracam_set_pos)(work->cam, 228.0f, 44.0f, 6.0f);
            (*dracam_set_ipos)(work->cam, -8.0f, -28.0f, 104.0f);
            (*dracam_set_steps)(work->cam, 240.0f);
            (*dracam_move_pos)(work->cam, 0.0f, -226.0f, -218.0f);
            (*dracam_move_ipos)(work->cam, -8.0f, -42.0f, 104.0f);

            work->ranko = miracle_star_demo_ranko_create(task);
            work->wait = miracle_star_demo_wait_create(task);
            miracle_star_demo_shalon_set_pos(work->shalon, -28.0f, -170.0f, -74.0f);
            miracle_star_demo_shalon_set_turn_frames(work->shalon, 90);
            miracle_star_demo_shalon_turn_to(work->shalon, 0x68);

            g_sys_real.pl_event_mode = 0;
            miracle_star_demo_pl_set_pos(work->player, 15.0f, -212.0f, -134.0f);
            miracle_star_demo_pl_set_turn_frames(work->player, 60);
            miracle_star_demo_pl_turn_to(work->player, 0x3E8);

            work->timer = 30;
            work->step++;
            break;

        case 15:
            if ((*flag_test)(SAVE_FLAG_TSURAMI_DEMO)) {
                miracle_star_demo_ranko_set_anim(work->ranko, 0, 0.1f, 1);
                work->step++;
            }
            break;

        case 16:
            if ((*scenario_is_running)()) {
                break;
            }

            miracle_star_demo_ranko_set_fade_frames(work->ranko, 30);
            miracle_star_demo_ranko_fade_out(work->ranko, 0xFF);
            work->timer = 60;
            work->step++;
            break;

        case 17:
            if (work->timer--) {
                break;
            }

            miracle_star_demo_shalon_set_turn_frames(work->shalon, 30);
            miracle_star_demo_shalon_turn_to(work->shalon, 0x1C8);
            work->timer = 37;
            work->step++;

        case 18:
            if (work->timer--) {
                break;
            }

            (*scTalkStart)(SC_AGITO_211);
            work->step++;
            break;

        case 19:
            if ((*scenario_is_running)()) {
                break;
            }

            (*ene_util_set_anim)(work->shalon, 1, 0.5f, 0);
            work->timer = 45;
            work->step++;
            break;

        case 20:
            if (work->timer--) {
                break;
            }

            miracle_star_demo_shalon_move_to(work->shalon, -28.0f, 0.0f, -74.0f, 0.6f);
            miracle_star_demo_shalon_set_spin(work->shalon, 0x80);
            (*SdSet)(0x17C);
            work->timer = 90;
            work->step++;
            break;

        case 21:
            if (work->timer--) {
                break;
            }

            (*scTalkStart)(SC_AGITO_216);
            work->step++;
            break;

        case 22:
            if ((*scenario_is_running)()) {
                break;
            }

            work->timer = 15;
            work->step++;

        case 23:
            if (work->timer--) {
                break;
            }

            (*ene_talk_unlock_input)();
            g_sys_real.pl_input_locked = 1;
            (*stage_setup_set_start_pos)(0x147, 0x3B6, -0xA5, 0x3A, 0, 0);
            (*gauge_show)();
            break;

        case 24:
            (*tsk_kill_self_and_children)();
            return;
    }

    if (work->cam != NULL) {
        (*dracam_copy_cam)(work->cam, work->key);
    }
}

void miracle_star_demo_pl_main(Task *task, ObjSolid *obj)
{
    DemoPlWork *L = DEMO_PL_WORK(task);

    if (DEMO_PL_WORK(task)->turn_left != 0) {
        L->angle += L->turn_step;

        if (L->angle >= 1024.0f) {
            L->angle -= 1024.0f;
        } else if (L->angle < 0.0f) {
            L->angle += 1024.0f;
        }

        L->turn_left--;
        g_pl_1->Pangle = g_pl_1_sld->ry = L->angle;
        PRINTF(("goe_turn active (%.1f,%03x)\n", L->angle, g_pl_1_sld->ry));
    }
}

Task *miracle_star_demo_pl_create(Task *parent)
{
    Task *task = (*tsk_create_last_from)(parent, miracle_star_demo_pl_main, 0);

    if (task == NULL) {
        return NULL;
    }

    PRINTF(("プレイヤー制御\n"));
    DEMO_PL_WORK(task)->unk_00 = 0;
    DEMO_PL_WORK(task)->turn_frames = 10;
    DEMO_PL_WORK(task)->turn_left = 0;
    DEMO_PL_WORK(task)->walk_done = 1;
    DEMO_PL_WORK(task)->turn_step = 0.0f;

    g_sys_real.event_input_locked = 1;
    g_sys_real.controller[0].btn_held_down = 0;
    g_sys_real.controller[0].btn_pressed = 0;
    g_sys_real.pl_controller[0].btn_held_down = 0;
    g_sys_real.pl_controller[0].btn_pressed = 0;

    return task;
}

void miracle_star_demo_nop(void) {}

void miracle_star_demo_pl_walk(Task *task, int path)
{
    DemoPlWork *L = DEMO_PL_WORK(task);

    L->walk_done = 0;
    L->walk = (*ocs_player_set_abs)(g_pl_1, path, &L->walk_done);
}

int miracle_star_demo_pl_is_walking(Task *task)
{
    DemoPlWork *L = DEMO_PL_WORK(task);

    return L->walk_done == 0;
}

void miracle_star_demo_pl_set_turn_frames(Task *task, int frames)
{
    DemoPlWork *L = DEMO_PL_WORK(task);

    L->turn_frames = frames;
}

void miracle_star_demo_pl_set_pos(Task *task, float x, float y, float z)
{
    g_pl_1_sld->tx = x;
    g_pl_1_sld->ty = y;
    g_pl_1_sld->tz = z;
}

void miracle_star_demo_pl_turn_to(Task *task, unsigned short angle)
{
    DemoPlWork *L = DEMO_PL_WORK(task);
    int diff = g_pl_1_sld->ry - angle;

    if (diff < 0) {
        diff += 0x400;
    }

    if (diff > 0x200) {
        L->turn_step = (float)(0x400 - diff) / L->turn_frames;
    } else {
        L->turn_step = -(float)diff / L->turn_frames;
    }

    L->turn_left = L->turn_frames;
    L->angle = g_pl_1_sld->ry;
    PRINTF(("goe_turn  dry:%.1f, try:%d\n", L->turn_step, L->turn_left));
}

int miracle_star_demo_pl_is_turning(Task *task)
{
    DemoPlWork *L = DEMO_PL_WORK(task);

    return L->turn_left != 0;
}

void mstar_main(Task *task, ObjSolid *obj)
{
    DemoObjectWork *L = DEMO_OBJECT_WORK(task);

    if (DEMO_OBJECT_WORK(task)->thrown != 0 && !(DEMO_OBJECT_WORK(task)->frame & 3)) {
        (*ene_util_sparkle_create)(task, 0);
    }

    if ((task->Eflags_0c & ENE_STATE_TOUCHED) || L->leave != 0) {
        (*ene_util_sparkle_create)(task, 0);
        PRINTF(("miracle_star killed\n"));
        task->Eflags_04 &= ~ENE_FLAG_VISIBLE;
        (*tsk_chg)(tsk_nop);

        return;
    }

    if (task->Eflags_0c & ENE_STATE_ON_FLOOR) {
        L->thrown = 0;
        task->Evx = 0.0f;
        task->Evy = 0.0f;
        task->Evz = 0.0f;
    }

    obj->ry = (obj->ry + 8) & 0x3FF;
    L->frame++;
}

Task *mstar_new(Task *parent)
{
    Task *task = (*ene_util_create_child)(parent, mstar_main, ENE_CATEGORY_TOUCH);
    ObjSolid *model;

    if (task == NULL) {
        return NULL;
    }

    task->wave.wave_no = WAVE_MIRACLE_STAR_DEMO_TLB;
    task->wave.data = (*wave_uty_get_addr)(WAVE_MIRACLE_STAR_DEMO_TLB);
    model = (ObjSolid *)task->obj_head;
    PRINTF(("mstar_new\n"));
    task->Etype2 = 848;
    (*ene_util_set_model)(task, 4);
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80 | ENE_FLAG_MOVE
                    | ENE_FLAG_FALL_OUT | ENE_FLAG_NO_DMG;
    task->Eid = g_ene_mgr.next_id;
    g_ene_mgr.next_id++;

    model->rx = model->ry = model->rz = 0;
    model->sx = 0.2f;
    model->sy = 0.2f;
    model->sz = 0.2f;
    model->tx = 0.0f;
    model->tz = 0.0f;
    model->ty = 30.0f;

    (*ene_util_set_atk_sphere)(task, 200, 0, 0);
    (*SdSet)(0x39);
    return task;
}

void mstar_throw(Task *task)
{
    task->Evz = -1.4f;
    task->Eflags_04 |=
        ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH;
    task->Egravity = 10;
    task->Ebuf01I = 1;
}

void mstar_vanish(Task *task)
{
    task->Ebuf03I = 1;
}

void miracle_star_demo_shalon_main(Task *task, ObjSolid *obj)
{
    DemoCharaWork *work = task->Ebuf00P;

    obj->ry = (obj->ry + work->spin) & 0x3FF;

    if (work->anim_wait != 0 && (*enemy_control)(task) != 0) {
        work->anim_wait = 0;
    }

    if (work->moving != 0
        && (*ene_move_to_point)(task, work->target_x, work->target_y, work->target_z, work->speed)
               == 0) {
        work->moving = 0;
    }

    if (work->turn_left != 0) {
        work->angle += work->turn_step;

        if (work->angle >= 1024.0f) {
            work->angle -= 1024.0f;
        } else if (work->angle < 0.0f) {
            work->angle += 1024.0f;
        }

        work->turn_left--;
        obj->ry = work->angle;
    }
}

Task *miracle_star_demo_shalon_create(Task *parent)
{
    DemoCharaWork *work;
    Task *task = (*ene_util_create_child)(parent, miracle_star_demo_shalon_main, ENE_CATEGORY_MAIN);

    if (task == NULL) {
        return NULL;
    }

    task->wave.wave_no = WAVE_MIRACLE_STAR_DEMO_TLB;
    task->wave.data = (*wave_uty_get_addr)(WAVE_MIRACLE_STAR_DEMO_TLB);
    work = task->Ebuf00P = (*amem_alloc)(g_sys->memory_blocks, sizeof(DemoCharaWork));
    PRINTF(("シャロン発生\n"));
    task->Etype2 = 850;
    (*ene_util_set_anim)(task, 0, 0.5f, 1);
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_MOVE;
    task->Eid = g_ene_mgr.next_id;
    g_ene_mgr.next_id++;
    work->anim_wait = 0;
    work->angle = 896.0f;

    return task;
}

void miracle_star_demo_nop_2(void) {}

void miracle_star_demo_shalon_set_pos(Task *task, float x, float y, float z)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    model->tx = x;
    model->ty = y;
    model->tz = z;
}

void miracle_star_demo_shalon_move_to(Task *task, float x, float y, float z, float speed)
{
    DemoCharaWork *work = task->Ebuf00P;

    work->moving = 1;
    work->target_x = x;
    work->target_y = y;
    work->target_z = z;
    work->speed = speed;
}

int miracle_star_demo_shalon_is_moving(Task *task)
{
    DemoCharaWork *work = task->Ebuf00P;

    return work->moving;
}

void miracle_star_demo_nop_3(void) {}

void miracle_star_demo_nop_4(void) {}

void miracle_star_demo_shalon_set_spin(Task *task, int spin)
{
    DemoCharaWork *work = task->Ebuf00P;

    work->spin = spin;
}

void miracle_star_demo_shalon_set_turn_frames(Task *task, int frames)
{
    DemoCharaWork *work = task->Ebuf00P;

    work->turn_frames = frames;
}

void miracle_star_demo_shalon_turn_to(Task *task, unsigned short angle)
{
    DemoCharaWork *work = task->Ebuf00P;
    ObjSolid *model = (ObjSolid *)task->obj_head;
    int diff = model->ry - angle;

    if (diff < 0) {
        diff += 0x400;
    }

    if (diff > 0x200) {
        work->turn_step = (float)(0x400 - diff) / work->turn_frames;
    } else {
        work->turn_step = -(float)diff / work->turn_frames;
    }

    work->turn_left = work->turn_frames;
    work->angle = model->ry;
    PRINTF(("シャロンターン\n"));
}

void miracle_star_demo_nop_5(void) {}

void miracle_star_demo_ranko_main(Task *task, ObjSolid *obj)
{
    MiracleStarDemoRankoWork *L = MIRACLE_STAR_DEMO_RANKO_WORK(task);
    int alpha;

    if (MIRACLE_STAR_DEMO_RANKO_WORK(task)->fade_left != 0) {
        L->alpha -= L->fade_step;
        L->fade_left--;

        if (L->alpha < 0.0f) {
            L->alpha = 0.0f;
        }
    }

    if (L->frame++ & 1) {
        alpha = L->alpha * 1.0;
    } else {
        alpha = L->alpha * 0.5;
    }

    (*ene_move_fade_dl)(task, alpha, 0, 0, 0);
}

Task *miracle_star_demo_ranko_create(Task *parent)
{
    Task *task = (*ene_util_create_child)(parent, miracle_star_demo_ranko_main, ENE_CATEGORY_TOUCH);
    ObjSolid *model;
    MiracleStarDemoRankoWork *L;

    if (task == NULL) {
        return NULL;
    }

    task->wave.wave_no = WAVE_MIRACLE_STAR_DEMO_TLB;
    task->wave.data = (*wave_uty_get_addr)(WAVE_MIRACLE_STAR_DEMO_TLB);
    model = (ObjSolid *)task->obj_head;
    L = MIRACLE_STAR_DEMO_RANKO_WORK(task);
    task->Etype2 = 784;
    (*ene_util_set_anim)(task, 2, 0.025f, 0);
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_MOVE;
    task->Eid = g_ene_mgr.next_id;
    g_ene_mgr.next_id++;
    model->init_glist =
        (Gfx *)((unsigned int)(*ene_move_fade_dl)(task, 255, 0, 0, 0) | ANIME_GLIST_COPY);
    (*ene_util_scale_by)(task, 3.0f);

    PRINTF(("蘭子\n"));
    model->ry = 0x200;
    model->tx = 0.0f;
    model->ty = -124.0f;
    model->tz = 132.0f;

    L->fade_frames = 0;
    L->frame = 0;
    L->fade_left = 0;
    L->alpha = 255.0f;

    return task;
}

void miracle_star_demo_nop_6(void) {}

void miracle_star_demo_ranko_set_anim(Task *task, int anim, float scale, int loop)
{
    (*ene_util_set_anim)(task, anim, scale, 0);
}

void miracle_star_demo_ranko_set_fade_frames(Task *task, int frames)
{
    MiracleStarDemoRankoWork *L = MIRACLE_STAR_DEMO_RANKO_WORK(task);

    L->fade_frames = frames;
}

void miracle_star_demo_ranko_fade_out(Task *task, int alpha)
{
    MiracleStarDemoRankoWork *L = MIRACLE_STAR_DEMO_RANKO_WORK(task);

    L->fade_left = L->fade_frames;
    L->alpha = alpha;
    L->fade_step = L->alpha / L->fade_frames;
}

void miracle_star_demo_wait_main(Task *task, ObjSolid *obj)
{
    MiracleStarDemoWaitWork *L = MIRACLE_STAR_DEMO_WAIT_WORK(task);

    switch (MIRACLE_STAR_DEMO_WAIT_WORK(task)->step) {
        case 0:
            L->timer = 0;
            L->step++;
            break;

        case 1:
            if (L->timer == 7) {
                (*tsk_kill_self_and_children)();
                L->step++;
            }
            break;

        case 2:
            break;
    }

    L->timer++;
}

Task *miracle_star_demo_wait_create(Task *task)
{
    return (*tsk_create_last_from)(task, miracle_star_demo_wait_main, 0);
}
