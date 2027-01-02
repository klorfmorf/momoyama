/*
 * Author: Noriyuki Gonda
 */

#include "enemy_tlb/demo_wact6.h"
#include "demo_work.h"
#include "save_flags.h"
#include "douchu/gauge.h"
#include "douchu/pl_act.h"
#include "douchu/pl_change.h"
#include "douchu/pl_init.h"
#include "douchu/pl_interact.h"
#include "enemy/ene_util.h"
#include "enemy/ocs_player.h"
#include "sys/amem.h"
#include "sys/dracam.h"
#include "sys/fade.h"
#include "sys/flag.h"
#include "sys/scenario.h"
#include "sys/sd_main.h"
#include "sys/sys.h"
#include "sys/tsk.h"
#include "sys/warp.h"
#include "sys/wave_uty.h"
#include "waves/enums.h"

// clang-format off

// <<<<< data >>>>>
unsigned short g_demo_wact6_waves[] = { WAVE_EBISUMARU_DEMO, WAVE_CAMERA_TEX, WAVE_YAE_DEMO, WAVE_SASUKE_DEMO, WAVE_KUNAI_TEX, WAVE_SC_FACE_DANSHIN, WAVE_SC_FACE_RANKO, WAVE_SC_FACE_PLAYER, 0 };
int g_demo_wact6_chara_types[4] = { 0, 730, 812, 726 };
int g_demo_wact6_chara_shadows[4] = { 7, 9, 5, 7 };
// clang-format on

void demo193_init(Task *task, ObjSolid *obj)
{
    DemoWact6Work *work = task->Edemo_work =
        (*amem_alloc)(g_sys->memory_blocks, sizeof(DemoWact6Work));

    work->step = 0;
    PRINTF(("demo193 start\n"));
    (*tsk_chg)(demo193_main);
}

void demo193_main(Task *task, ObjSolid *obj)
{
    DemoWact6Work *work = task->Edemo_work;

    switch (work->step) {
        case 0:
            if (g_pl_1_sld->tx >= -305.0f && g_pl_1->Pground_kind != 0) {
                PRINTF(("demo193_main INIT\n"));
                work->camera = (*dracam_create)(task, 0);
                DEMO_DRACAM = work->camera;
                work->key = (AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK);
                (*dracam_set_cam)(work->camera, work->key);
                PRINTF(("demo193_main INIT 1\n"));
                g_cam_obj->hidden = 1;

#ifdef JAPAN_0
                (*dracam_set_steps)(work->camera, 90.0f);
                (*dracam_move_view)(work->camera, 2560.0f);
                (*dracam_set_steps)(work->camera, 150.0f);
                (*dracam_move_pos)(work->camera, -112.1f, -126.8f, 0.0f);
#else
                if (!(*pl_interact_is_ebi_magic_on)(g_pl_1)) {
                    (*dracam_set_steps)(work->camera, 90.0f);
                    (*dracam_move_view)(work->camera, 2560.0f);
                    (*dracam_set_steps)(work->camera, 150.0f);
                    (*dracam_move_pos)(work->camera, -112.1f, -126.8f, 0.0f);
                } else {
                    (*dracam_set_steps)(work->camera, 225.0f);
                    (*dracam_move_view)(work->camera, 2560.0f);
                    (*dracam_set_steps)(work->camera, 375.0f);
                    (*dracam_move_pos)(work->camera, -112.1f, -126.8f, 0.0f);
                }
#endif

                PRINTF(("demo193_main INIT 2\n"));
                work->player = demo_wact6_pl_create(task);
                demo_wact6_pl_walk(work->player, 11);
                PRINTF(("demo193_main INIT 3\n"));
                (*gauge_hide)();
                work->step++;
            }
            break;

        case 1:
            if (g_pl_1_sld->ty < -170.0f) {
                PRINTF(("goe dying\n"));
                g_cam_obj->hidden = 0;
                (*dracam_destroy)(work->camera);
                demo_wact6_pl_delete(work->player);
                (*gauge_show)();
                (*tsk_chg)(tsk_nop);

                return;
            }

            (*dracam_set_steps)(work->camera, 5.0f);
            (*dracam_move_ipos)(work->camera, g_pl_1_sld->tx, g_pl_1_sld->ty + 20.0f,
                                g_pl_1_sld->tz);

            if (!demo_wact6_pl_is_walking(work->player)) {
                work->timer = 45;
                work->step++;
            }
            break;

        case 2:
            if (work->timer--) {
                break;
            }

            (*scTalkStart)(SC_AJITO2_261);
            work->step++;
            break;

        case 3:
            if ((*scenario_is_running)()) {
                break;
            }

            (*flag_set_temp)(0);
            PRINTF(("Pl_chr_change 使用前\n"));
            (*pl_change_set_chr)(g_pl_1, 0);
            PRINTF(("使用後\n"));
            work->step++;
            break;

        case 4:
            if ((*flag_test_temp)(1)) {
                PRINTF(("demo_wact6: バトンタッチされました\n"));
                work->step++;
            }
            break;

        case 5:
            if ((*wave_uty_load_step)(g_demo_wact6_waves)) {
                work->step++;
            }
            break;

        case 6:
            PRINTF(("====\n"));
            g_sys_real.disable_graphics_tasks = 0;
            g_sys_real.pl_event_mode = 1;
            demo_wact6_pl_set_pos(work->player, -15.0f, -140.0f, 10.0f);

#ifndef JAPAN_0
            g_pl_1->Pcontrol->jyutu_time = 0;
            g_pl_1_sld->sx = 0.1f;
            g_pl_1_sld->sy = 0.1f;
            g_pl_1_sld->sz = 0.1f;
            g_pl_shadow_obj->sx = 0.1f;
            g_pl_shadow_obj->sz = 0.1f;
#endif

            PRINTF(("==== 2\n"));
            work->charas[0] = demo_wact6_chara_create(task, 1);
            demo_wact6_chara_set_pos(work->charas[0], -8.0f, -140.0f, -7.0f, 0x100);
            work->charas[1] = demo_wact6_chara_create(task, 2);
            demo_wact6_chara_set_pos(work->charas[1], 8.0f, -140.0f, 32.0f, 0x120);
            work->charas[2] = demo_wact6_chara_create(task, 3);
            demo_wact6_chara_set_pos(work->charas[2], 9.0f, -140.0f, -25.0f, 0xB0);

            PRINTF(("==== 3\n"));
            work->key = (AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK);
            (*dracam_set_pos)(work->camera, 143.3f, -67.0f, 99.3f);
            (*dracam_set_ipos)(work->camera, -10.9f, -117.2f, 1.5f);
            work->timer = 60;
            work->step++;
            break;

        case 7:
            (*scTalkStart)(SC_AJITO2_262);
            work->step++;
            break;

        case 8:
            if ((*flag_test)(SAVE_FLAG_GORGEOUS_STAGE_DEMO_1)) {
                demo_wact6_chara_set_turn_frames(work->charas[2], 30);
                demo_wact6_chara_turn_to(work->charas[2], 0x3C0);
            }

            if ((*flag_test)(SAVE_FLAG_GORGEOUS_STAGE_DEMO_2)) {
                demo_wact6_chara_set_turn_frames(work->charas[1], 30);
                demo_wact6_chara_turn_to(work->charas[1], 0x240);
                work->step++;
            }
            break;

        case 9:
            if (!(*scenario_is_running)()) {
                work->timer = 30;
                work->step++;
            }
            break;

        case 10:
            if (work->timer--) {
                break;
            }

            work->quake = quake_create(task, work->camera);
            quake_set(work->quake, 0.0f, 2.0f, 0.0f);
            (*SdSet)(0x251);
            (*pl_act_set)(g_pl_1, PL_STATE_KNOCKED_FORWARD);

            demo_wact6_chara_set_anim(work->charas[2], 2, 0.125f, 0);
            demo_wact6_chara_set_anim(work->charas[1], 6, 0.125f, 0);
            demo_wact6_chara_set_anim(work->charas[0], 5, 0.125f, 0);

            work->timer = 120;
            work->step++;
            break;

        case 11:
            if (work->timer--) {
                break;
            }

            (*pl_act_set)(g_pl_1, PL_STATE_IDLE);
            demo_wact6_chara_set_anim(work->charas[0], 0, 0.25f, 1);
            demo_wact6_chara_set_anim(work->charas[1], 0, 0.25f, 1);
            demo_wact6_chara_set_anim(work->charas[2], 0, 0.25f, 1);
            work->step++;
            break;

        case 12:
            (*SdSet)(0x6D);
            work->alarm = demo_wact6_alarm_create(task);
            work->timer = 15;
            work->step++;
            break;

        case 13:
            if (work->timer--) {
                break;
            }

            (*scTalkStart)(SC_AJITO2_263);
            work->step++;
            break;

        case 14:
            if ((*scenario_is_running)()) {
                break;
            }

            (*scTalkStart)(SC_IGA_465);
            work->step++;
            break;

        case 15:
            if (!(*scenario_is_running)()) {
                work->timer = 30;
                work->step++;
            }
            break;

        case 16:
            if (work->timer--) {
                break;
            }

            (*SdSet)(0x251 | SD_SE_FADE_OUT);
            work->timer = 10;
            work->step++;
            break;

        case 17:
            if (work->timer--) {
                break;
            }

            (*warp_to_geton)(2);

#ifdef JAPAN_0
            work->step++;
#endif
            break;

        case 18:
        case 19:
            break;
    }

    if (work->camera != NULL) {
        (*dracam_copy_cam)(work->camera, work->key);
    }
}

void demo_wact6_pl_main(Task *task, ObjSolid *obj)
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
    }
}

Task *demo_wact6_pl_create(Task *parent)
{
    Task *task = (*tsk_create_last_from)(parent, demo_wact6_pl_main, 0);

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

void demo_wact6_pl_delete(Task *task)
{
    (*tsk_kill_with_children)(task);
    g_sys_real.event_input_locked = 0;
    g_sys_real.pl_event_mode = 0;
}

void demo_wact6_pl_walk(Task *task, int path)
{
    DemoPlWork *L = DEMO_PL_WORK(task);

    L->walk_done = 0;
    L->walk = (*ocs_player_set_abs)(g_pl_1, path, &L->walk_done);
}

int demo_wact6_pl_is_walking(Task *task)
{
    DemoPlWork *L = DEMO_PL_WORK(task);

    return L->walk_done == 0;
}

void demo_wact6_nop(void) {}

void demo_wact6_pl_set_pos(Task *task, float x, float y, float z)
{
    g_pl_1_sld->tx = x;
    g_pl_shadow_obj->tx = g_pl_follow_obj->tx = g_pl_1_sld->tx;
    g_pl_1_sld->ty = y;
    g_pl_shadow_obj->ty = g_pl_follow_obj->ty = g_pl_1_sld->ty;
    g_pl_1_sld->tz = z;
    g_pl_shadow_obj->tz = g_pl_follow_obj->tz = g_pl_1_sld->tz;
}

void demo_wact6_nop_2(void) {}

void demo_wact6_chara_main(Task *task, ObjSolid *obj)
{
    DemoWact6CharaWork *work = task->Edemo_work;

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

Task *demo_wact6_chara_create(Task *parent, int kind)
{
    DemoWact6CharaWork *work;
    Task *base;
    Task *task = (*ene_util_create_child)(parent, demo_wact6_chara_main, ENE_CATEGORY_MAIN);

    if (task == NULL) {
        return NULL;
    }

    base = task;
    base->wave.wave_no = WAVE_DEMO_WACT6_TLB;
    base->wave.data = (*wave_uty_get_addr)(WAVE_DEMO_WACT6_TLB);

    work = task->Edemo_work = (*amem_alloc)(g_sys->memory_blocks, sizeof(DemoWact6CharaWork));
    base->Etype2 = g_demo_wact6_chara_types[kind];
    base->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE
                    | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH;
    base->Eflags_08 = ENE_ATTR_SHADOW_ON_FLOOR;

    demo_wact6_chara_set_anim(task, 0, 0.25f, 1);
    task->Eid = g_ene_mgr.next_id;
    g_ene_mgr.next_id++;
    (*ene_util_shadow_create)(base, g_demo_wact6_chara_shadows[kind], 0);

    work->turn_frames = 0;
    work->turn_left = 0;
    work->unk_08 = 0;
    work->angle = 0.0f;

    return task;
}

void demo_wact6_chara_set_pos(Task *task, float x, float y, float z, unsigned short rot_y)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    model->tx = x;
    model->ty = y;
    model->tz = z;
    model->ry = rot_y;
}

void demo_wact6_chara_turn_to(Task *task, unsigned short angle)
{
    DemoWact6CharaWork *work = task->Edemo_work;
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
}

void demo_wact6_nop_3(void) {}

void demo_wact6_chara_set_turn_frames(Task *task, int frames)
{
    DemoWact6CharaWork *work = task->Edemo_work;

    work->turn_frames = frames;
}

void demo_wact6_chara_set_anim(Task *task, int anim, float scale, int loop)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    (*ene_util_set_anim)(task, anim, scale, loop);
    model->AModel = (model->AModel & ANIME_ADDR_MASK) + ANIME_KIND_ANIME;
}

void quake_tsk(Task *task, ObjSolid *obj)
{
    DemoQuakeWork *L = DEMO_QUAKE_WORK(task);
    float eye_x, eye_y, eye_z;
    float at_x, at_y, at_z;

    if (DEMO_QUAKE_WORK(task)->x == 0.0f && L->y == 0.0f && L->z == 0.0f) {
        return;
    }

    (*dracam_get_pos)(L->camera, &eye_x, &eye_y, &eye_z);
    (*dracam_get_ipos)(L->camera, &at_x, &at_y, &at_z);
    (*dracam_set_pos)(L->camera, L->x + eye_x, L->y + eye_y, L->z + eye_z);
    (*dracam_set_ipos)(L->camera, L->x + at_x, L->y + at_y, L->z + at_z);
    L->x = -L->x;
    L->y = -L->y;
    L->z = -L->z;

    if (L->left != 0) {
        PRINTF(("quake_tsk: fade: %.1f\n", L->y));
        L->x -= L->x / L->frames;
        L->y -= L->y / L->frames;
        L->z -= L->z / L->frames;

        if (--L->left == 0) {
            L->x = L->y = L->z = 0.0f;
        }
    }
}

Task *quake_create(Task *parent, Task *camera)
{
    Task *task = (*tsk_create_last_from)(parent, quake_tsk, 0);

    if (task == NULL) {
        return NULL;
    }

    DEMO_QUAKE_WORK(task)->camera = camera;
    DEMO_QUAKE_WORK(task)->unk_04 = 0;
    DEMO_QUAKE_WORK(task)->frames = 0;
    DEMO_QUAKE_WORK(task)->left = 0;
    DEMO_QUAKE_WORK(task)->x = DEMO_QUAKE_WORK(task)->y = DEMO_QUAKE_WORK(task)->z = 0.0f;

    return task;
}

void demo_wact6_nop_4(void) {}

void demo_wact6_nop_5(void) {}

void quake_set(Task *task, float x, float y, float z)
{
    DemoQuakeWork *L = DEMO_QUAKE_WORK(task);

    L->x = x;
    L->y = y;
    L->z = z;
}

void demo_wact6_nop_6(void) {}

void demo_wact6_alarm_main(Task *task, ObjSolid *obj)
{
    DemoAlarmWork *L = DEMO_ALARM_WORK(task);

    switch (DEMO_ALARM_WORK(task)->step) {
        case 0:
            L->flash = demo_wact6_flash_create(task, 0xFF, 30, 30, 150, 10, 10, 15);
            L->step++;
            break;

        case 1:
            if (!demo_wact6_flash_is_active(L->flash)) {
                L->timer = 20;
                L->step++;
            }
            break;

        case 2:
            if (L->timer--) {
                break;
            }

            L->step = 0;
            demo_wact6_flash_delete(L->flash);
            break;
    }
}

Task *demo_wact6_alarm_create(Task *parent)
{
    Task *task = (*tsk_create_last_from)(parent, demo_wact6_alarm_main, 0);

    if (task == NULL) {
        return NULL;
    }

    DEMO_ALARM_WORK(task)->flash = NULL;
    DEMO_ALARM_WORK(task)->step = 0;
    DEMO_ALARM_WORK(task)->timer = 0;
    return task;
}

void demo_wact6_flash_main(Task *task, ObjSolid *obj)
{
    DemoFlashWork *L = DEMO_FLASH_WORK(task);

    switch (L->step) {
        case 0:
            L->alpha += L->alpha_step;

            if (L->alpha > L->max_alpha) {
                L->alpha = L->max_alpha;
                L->hold_left = L->hold_frames;
                L->step++;
            } else {
                break;
            }

        case 1:
            L->alpha = L->max_alpha;

            if (L->hold_left == -1) {
                L->step = 3;
            } else if (L->hold_left-- == 0) {
                L->step++;

                if (L->out_frames != 0) {
                    L->alpha_step = (float)L->max_alpha / L->out_frames;
                } else {
                    L->alpha_step = L->max_alpha;
                }
            } else {
                break;
            }

        case 2:
            L->alpha -= L->alpha_step;

            if (L->alpha <= 0.0f) {
                L->alpha = 0.0f;
                L->step++;
            } else {
                break;
            }

        case 3:
            L->active = 0;
            break;
    }

    g_sys->color_fade->a = L->alpha;
}

Task *demo_wact6_flash_create(Task *parent, int r, int g, int b, int alpha, int in_frames,
                              int hold_frames, int out_frames)
{
    Task *task = (*tsk_create_last_from)(parent, demo_wact6_flash_main, 0);
    DemoFlashWork *L;

    if (task == NULL) {
        return NULL;
    }

    (*fade_create_color)(task);
    g_sys->color_fade->r = r;
    g_sys->color_fade->g = g;
    g_sys->color_fade->b = b;
    g_sys->color_fade->a = 0;

    L = DEMO_FLASH_WORK(task);
    L->in_frames = in_frames;
    L->hold_frames = hold_frames;
    L->out_frames = out_frames;
    L->max_alpha = alpha;

    if (in_frames != 0) {
        L->alpha_step = (float)L->max_alpha / in_frames;
    } else {
        L->alpha_step = 256.0f;
    }

    L->active = 1;
    return task;
}

int demo_wact6_flash_is_active(Task *task)
{
    DemoFlashWork *L = DEMO_FLASH_WORK(task);

    return L->active;
}

void demo_wact6_flash_delete(Task *task)
{
    (*tsk_kill_with_children)(task);
}
