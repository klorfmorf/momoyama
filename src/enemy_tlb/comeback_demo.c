/*
 * Author: Masaru Moriwaki (likely)
 */

#include "enemy_tlb/comeback_demo.h"
#include "demo_work.h"
#include "math_types.h"
#include "save_flags.h"
#include "douchu/pl_act.h"
#include "douchu/pl_init.h"
#include "enemy/ene_talk.h"
#include "enemy/ene_util.h"
#include "sys/amem.h"
#include "sys/dracam.h"
#include "sys/flag.h"
#include "sys/scenario.h"
#include "sys/sd_main.h"
#include "sys/sys.h"
#include "sys/tsk.h"

typedef enum ComebackDemoStep {
    CAMERA_SET_STEP = 0,
    PL_FALL_STEP = 1,
    CAMERA_PAN_STEP = 2,
    TALK_STEP = 3,
    CAMERA_BACK_STEP = 4,
#ifdef JAPAN_0
    END_STEP = 5,
#else
    TALK_WAIT_STEP = 5,
    END_STEP = 6,
#endif
} ComebackDemoStep;

// clang-format off

// <<<<< data >>>>>
Vec3f g_comeback_demo_taisanbar_path[4] = {
    { 26.0f, 179.0f, -657.0f },
    { 85.0f, 389.0f, -437.0f },
    { 215.0f, 496.0f, -126.0f },
    { 452.0f, 670.0f, -1.0f },
};

Vec3f g_comeback_demo_kashiwagi_path[4] = {
    { 1732.0f, 434.0f, 5.0f },
    { 1711.0f, 316.0f, 40.0f },
    { 2131.0f, 362.0f, 107.0f },
    { 2187.0f, 522.0f, -117.0f },
};
// clang-format on

void comeback_demo_init(Task *task, ObjSolid *obj)
{
    int boss = task->Earg00I;

    task->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
    PRINTF(("Set [Ecomeback_demo]\n"));
    task->Ebuf07U = boss;
    PRINTF(("boss_flg [%d]\n", task->Ebuf07U));
    PRINTF(("DEMO: FLAG0[%d] FLAG1[%d] EInfo [%f] Ebuf07U [%d]\n"));

    if (((*flag_test)(SAVE_FLAG_KASHIWAGI_RETURN_DONE) && task->Ebuf07U == 1)
        || ((*flag_test)(SAVE_FLAG_THAISAMBA_RETURN_DONE) && task->Ebuf07U == 0)) {
        PRINTF(("DEMO: 帰還デモが既に終了 && EInfo が異なるので終了\n"));
        (*tsk_kill_self_and_children)();
        return;
    }

    if (g_save.stage_reached[1] != 0 && task->Ebuf07U == 1) {
        PRINTF(("DEMO: カシワギボス帰還デモ実行\n"));
        PRINTF(("D->Ebuf07U[%d]\n", task->Ebuf07U));
        (*SdSet2)(SD_BGM_OFF);
        (*ene_talk_lock_input)();
        (*ene_talk_stop_enemies)();
        (*tsk_chg)(comeback_demo_setup);
    } else if (g_save.stage_reached[2] != 0 && task->Ebuf07U == 0) {
        PRINTF(("DEMO: タイサンバー帰還デモ実行\n"));
        PRINTF(("D->Ebuf07U[%d]\n", task->Ebuf07U));
        (*SdSet2)(SD_BGM_OFF);
        (*ene_talk_lock_input)();
        (*ene_talk_stop_enemies)();
        (*tsk_chg)(comeback_demo_setup);
    } else {
        PRINTF(("DEMO: 帰還デモ死亡(最終チェック)\n"));
        (*tsk_kill_self_and_children)();
    }
}

void comeback_demo_setup(Task *task, ObjSolid *obj)
{
    ComebackDemoWork *work;

    task->Edemo_work = (*amem_alloc)(g_sys->memory_blocks, sizeof(ComebackDemoWork));
    if (task->Edemo_work == NULL) {
        PRINTF(("帰還デモのバッファ確保に失敗しました。\n"));
        (*tsk_kill_self_and_children)();
        return;
    }

    work = task->Edemo_work;
    PRINTF(("D->Ebuf07U[%d]\n", task->Ebuf07U));
    (*SdSet2)(SD_BGM_OFF);
    work->key = (AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK);
    work->cam = (*dracam_create)(task, 0);
    (*dracam_set_cam)(work->cam, work->key);
    task->Etimer = 0;

    if (task->Ebuf07U == 1) {
        PRINTF(("DEMO: カシワギボス\n"));
        (*dracam_set_view)(work->cam, 0xB00);
        (*dracam_set_pos)(work->cam, 1711.0f, 316.0f, 40.0f);
        (*dracam_set_ipos)(work->cam, 1741.0f, 449.0f, 12.0f);
        (*tsk_chg)(comeback_demo_kashiwagi);
    } else if (task->Ebuf07U == 0) {
        PRINTF(("DEMO: タイサンバ\n"));
        (*dracam_set_view)(work->cam, 0xB00);
        (*dracam_set_pos)(work->cam, 85.0f, 389.0f, -437.0f);
        (*dracam_set_ipos)(work->cam, 210.0f, 536.0f, -473.0f);
        (*tsk_chg)(comeback_demo_taisanbar);
    } else {
        PRINTF(("DEMO: ３Ｄボス殺しているのでは？\n"));
        (*amem_free)(g_sys->memory_blocks, work);
        (*tsk_kill_self_and_children)();
    }
}

void comeback_demo_kashiwagi(Task *task, ObjSolid *obj)
{
    ComebackDemoWork *work = task->Edemo_work;
    int moving;

    switch (work->step) {
        case CAMERA_SET_STEP:
            (*ene_util_set_pl)(task);
            task->Eplayer->tx = 1732.0f;
            task->Eplayer->ty = 434.0f;
            task->Eplayer->tz = 5.0f;

            g_cam_obj->hidden = 1;
            PRINTF(("CAMERA_SET_STEP\n"));
            task->Etimer = 0;
            work->step = PL_FALL_STEP;
            break;

        case PL_FALL_STEP:
            PRINTF(("PL_FALL_STEP\n"));

            if (task->Etimer == 1) {
                (*SdSet2)(0x24D);
                work->unk_08 = 0;
            }

            if (task->Etimer <= 80) {
                switch (task->Etimer & 7) {
                    case 0:
                        PRINTF(("キラキラ\n"));
                        work->sparkle = (*ene_util_sparkle_create)(task, 0);
                        if (work->sparkle != NULL) {
                            work->sparkle->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
                            ((ObjSolid *)work->sparkle->obj_head)->tx =
                                task->Eplayer->tx - (*ene_util_rand)(10);
                            ((ObjSolid *)work->sparkle->obj_head)->ty = task->Eplayer->ty;
                            ((ObjSolid *)work->sparkle->obj_head)->tz =
                                task->Eplayer->tz - (*ene_util_rand)(10);
                        }
                        break;

                    case 4:
                        PRINTF(("キラキラ\n"));
                        work->sparkle = (*ene_util_sparkle_create)(task, 0);
                        if (work->sparkle != NULL) {
                            work->sparkle->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
                            ((ObjSolid *)work->sparkle->obj_head)->tx =
                                task->Eplayer->tx + (*ene_util_rand)(10);
                            ((ObjSolid *)work->sparkle->obj_head)->ty = task->Eplayer->ty;
                            ((ObjSolid *)work->sparkle->obj_head)->tz =
                                task->Eplayer->tz + (*ene_util_rand)(10);
                        }
                        break;
                }
            }

            if (g_pl_1->Pground_kind != 0) {
                (*SdSet2)(0x17);
                PRINTF(("Pjimen_kind ON\n"));
                g_sys->pl_event_mode = 2;

                task->Eplayer->ry = 0xC0;
                task->Eplayer->rx = 0;
                task->Eplayer->rz = 0;

                g_pl_1->Pangle = 0xC0;
                g_pl_shadow_obj->tx = g_pl_follow_obj->tx = task->Eplayer->tx;
                g_pl_shadow_obj->ty = g_pl_follow_obj->ty = task->Eplayer->ty;
                g_pl_shadow_obj->tz = g_pl_follow_obj->tz = task->Eplayer->tz;
                g_pl_shadow_obj->ry = g_pl_follow_obj->ry = task->Eplayer->ry;

                (*pl_act_set)(g_pl_1, PL_STATE_LOOK_UP);
                task->Etimer = 0;
                work->step = CAMERA_PAN_STEP;
            }

            (*dracam_set_ipos)(work->cam, task->Eplayer->tx, task->Eplayer->ty, task->Eplayer->tz);
            break;

        case CAMERA_PAN_STEP:
            PRINTF(("CAMERA_PAN_STEP\n"));

            if (task->Etimer == 1) {
                (*dracam_set_steps)(work->cam, 50.0f);
                (*dracam_move_ipos)(work->cam, task->Eplayer->tx, task->Eplayer->ty,
                                    task->Eplayer->tz);
                (*dracam_set_steps)(work->cam, 5.0f);
                (*dracam_move_pos_path)(work->cam, 2, g_comeback_demo_kashiwagi_path, 1.0f, 60);
            }

            moving = (*dracam_is_moving)(work->cam);
            if (moving == 0) {
                task->Etimer = 0;
                work->step = TALK_STEP;
            }
            break;

        case TALK_STEP:
#ifdef JAPAN_0
            if (task->Etimer == 10) {
                (*scTalkStartPl)(SC_IGA_468, 1);
                (*flag_set)(SAVE_FLAG_KASHIWAGI_RETURN_DONE);
            }
            if (task->Etimer >= 10 && (*scenario_is_running)() == 0) {
                task->Etimer = 0;
                work->step = CAMERA_BACK_STEP;
            }
#else
            if (task->Etimer == 10) {
                (*scTalkStartPl)(SC_IGA_468, 1);
                (*flag_set)(SAVE_FLAG_KASHIWAGI_RETURN_DONE);
                task->Etimer = 0;
                work->step = TALK_WAIT_STEP;
            }
#endif
            break;
#ifndef JAPAN_0
        case TALK_WAIT_STEP:
            if ((*scenario_is_running)() == 0) {
                task->Etimer = 0;
                work->step = CAMERA_BACK_STEP;
            }
            break;
#endif
        case CAMERA_BACK_STEP:
            if (task->Etimer == 1) {
                (*dracam_set_ipos)(work->cam, task->Eplayer->tx, task->Eplayer->ty,
                                   task->Eplayer->tz);
                (*dracam_set_steps)(work->cam, 30.0f);
                (*dracam_move_view)(work->cam, 5120.0f);
                (*dracam_move_pos)(work->cam, 1823.0f, 184.0f, 24.0f);
                (*dracam_move_ipos)(work->cam, 1725.0f, 166.0f, 3.0f);
            }

            moving = (*dracam_is_moving)(work->cam);
            if (moving == 0) {
                (*dracam_destroy)(work->cam);
                work->cam = NULL;
                g_cam_obj->hidden = 0;

                work->key->fovy = 0x1400;
                work->key->eye.x = 1824.0f;
                work->key->eye.y = 167.0f;
                work->key->eye.z = 27.0f;
                work->key->at.x = 1727.0f;
                work->key->at.y = 168.0f;
                work->key->at.z = 8.0f;
                task->Etimer = 0;

                work->step = END_STEP;
            }
            break;

        case END_STEP:

            PRINTF(("END_STEP\n"));
            if (task->Etimer == 1) {
                g_sys->pl_event_mode = 0;
                (*pl_act_set)(g_pl_1, PL_STATE_IDLE);
                g_cam_obj->hidden = 0;
                g_cam_task->Ctarget_blend_frames = 30;
                work->key->fovy = 0x1400;
                work->key->eye.x = 1824.0f;
                work->key->eye.y = 167.0f;
                work->key->eye.z = 27.0f;
                work->key->at.x = 1727.0f;
                work->key->at.y = 168.0f;
                work->key->at.z = 8.0f;
                (*ene_talk_unlock_input)();
                g_cam_obj->hidden = 0;
                work->key->fovy = 0x1400;
                work->key->eye.x = 1824.0f;
                work->key->eye.y = 167.0f;
                work->key->eye.z = 27.0f;
                work->key->at.x = 1727.0f;
                work->key->at.y = 168.0f;
                work->key->at.z = 8.0f;
                (*ene_talk_resume_enemies)();
                g_cam_obj->hidden = 0;
                work->key->fovy = 0x1400;
                work->key->eye.x = 1824.0f;
                work->key->eye.y = 167.0f;
                work->key->eye.z = 27.0f;
                work->key->at.x = 1727.0f;
                work->key->at.y = 168.0f;
                work->key->at.z = 8.0f;
                (*amem_free)(g_sys->memory_blocks, work);
                (*tsk_kill_self_and_children)();
                return;
            }
            break;
    }

    if (work->cam != NULL) {
        (*dracam_copy_cam)(work->cam, work->key);
    }

    task->Etimer++;
}

void comeback_demo_taisanbar(Task *task, ObjSolid *obj)
{
    ComebackDemoWork *work = task->Edemo_work;
    int moving;

    switch (work->step) {
        case CAMERA_SET_STEP:
            (*ene_util_set_pl)(task);
            task->Eplayer->tx = 225.0f;
            task->Eplayer->ty = 514.0f;
            task->Eplayer->tz = -499.0f;

            g_cam_obj->hidden = 1;
            (*flag_set_temp)(0);
            task->Etimer = 0;
            work->step = PL_FALL_STEP;
            break;

        case PL_FALL_STEP:
            PRINTF(("PL_FALL_STEP\n"));

            if (task->Etimer == 1) {
                (*SdSet2)(0x24D);
                work->unk_08 = 0;
            }

            if (task->Etimer <= 80) {
                switch (task->Etimer & 7) {
                    case 0:
                        PRINTF(("キラキラ\n"));
                        work->sparkle = (*ene_util_sparkle_create)(task, 0);
                        if (work->sparkle != NULL) {
                            work->sparkle->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
                            ((ObjSolid *)work->sparkle->obj_head)->tx =
                                task->Eplayer->tx - (*ene_util_rand)(10);
                            ((ObjSolid *)work->sparkle->obj_head)->ty = task->Eplayer->ty;
                            ((ObjSolid *)work->sparkle->obj_head)->tz =
                                task->Eplayer->tz - (*ene_util_rand)(10);
                        }
                        break;

                    case 4:
                        work->sparkle = (*ene_util_sparkle_create)(task, 0);
                        if (work->sparkle != NULL) {
                            work->sparkle->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
                            ((ObjSolid *)work->sparkle->obj_head)->tx =
                                task->Eplayer->tx + (*ene_util_rand)(10);
                            ((ObjSolid *)work->sparkle->obj_head)->ty = task->Eplayer->ty;
                            ((ObjSolid *)work->sparkle->obj_head)->tz =
                                task->Eplayer->tz + (*ene_util_rand)(10);
                        }
                        break;
                }
            }

            if (g_pl_1->Pground_kind != 0) {
                (*SdSet2)(0x49);
                PRINTF(("PL_FALL_STEP\n"));
                g_sys->pl_event_mode = 2;

                task->Eplayer->ry = 0;
                task->Eplayer->rx = 0;
                task->Eplayer->rz = 0;

                g_pl_1->Pangle = 0;
                g_pl_shadow_obj->tx = g_pl_follow_obj->tx = task->Eplayer->tx;
                g_pl_shadow_obj->ty = g_pl_follow_obj->ty = task->Eplayer->ty;
                g_pl_shadow_obj->tz = g_pl_follow_obj->tz = task->Eplayer->tz;
                g_pl_shadow_obj->ry = g_pl_follow_obj->ry = task->Eplayer->ry;

                (*pl_act_set)(g_pl_1, PL_STATE_LOOK_UP);
                task->Etimer = 0;
                work->step = CAMERA_PAN_STEP;
            }

            (*dracam_set_ipos)(work->cam, task->Eplayer->tx, task->Eplayer->ty, task->Eplayer->tz);
            break;

        case CAMERA_PAN_STEP:
            PRINTF(("CAMERA_PAN_STEP\n"));

            if (task->Etimer == 1) {
                (*dracam_set_steps)(work->cam, 50.0f);
                (*dracam_move_ipos)(work->cam, task->Eplayer->tx, task->Eplayer->ty,
                                    task->Eplayer->tz);
                (*dracam_set_steps)(work->cam, 5.0f);
                (*dracam_move_pos_path)(work->cam, 2, g_comeback_demo_taisanbar_path, 1.0f, 60);
            }

            moving = (*dracam_is_moving)(work->cam);
            if (moving == 0) {
                task->Etimer = 0;
                work->step = TALK_STEP;
            }
            break;

        case TALK_STEP:
#ifdef JAPAN_0
            if (task->Etimer == 10) {
                (*scTalkStartPl)(SC_DOUTYU_500, 1);
                (*flag_set)(SAVE_FLAG_THAISAMBA_RETURN_DONE);
            }

            if (task->Etimer >= 10 && (*scenario_is_running)() == 0) {
                task->Etimer = 0;
                work->step = CAMERA_BACK_STEP;
            }
#else
            if (task->Etimer == 10) {
                (*scTalkStartPl)(SC_DOUTYU_500, 1);
                (*flag_set)(SAVE_FLAG_THAISAMBA_RETURN_DONE);
                task->Etimer = 0;
                work->step = TALK_WAIT_STEP;
            }
#endif
            break;
#ifndef JAPAN_0
        case TALK_WAIT_STEP:
            if ((*scenario_is_running)() == 0) {
                task->Etimer = 0;
                work->step = CAMERA_BACK_STEP;
            }
            break;
#endif
        case CAMERA_BACK_STEP:
            PRINTF(("END_STEP\n"));

            if (task->Etimer == 1) {
                (*dracam_set_ipos)(work->cam, task->Eplayer->tx, task->Eplayer->ty,
                                   task->Eplayer->tz);
                (*dracam_set_steps)(work->cam, 30.0f);
                (*dracam_move_view)(work->cam, 5120.0f);
                (*dracam_move_pos)(work->cam, 217.0f, 212.0f, -436.0f);
                (*dracam_move_ipos)(work->cam, 213.0f, 222.0f, -494.0f);
            }

            moving = (*dracam_is_moving)(work->cam);
            if (moving == 0) {
                (*dracam_destroy)(work->cam);
                work->cam = NULL;
                g_cam_obj->hidden = 0;
                g_cam_task->Ctarget_blend_frames = 30;

                work->key->fovy = 0x1400;
                work->key->eye.x = 217.0f;
                work->key->eye.y = 212.0f;
                work->key->eye.z = -436.0f;
                work->key->at.x = 213.0f;
                work->key->at.y = 222.0f;
                work->key->at.z = -494.0f;

                (*flag_clear_temp)(0);
                g_sys->pl_event_mode = 0;
                (*pl_act_set)(g_pl_1, PL_STATE_IDLE);
                g_cam_obj->hidden = 0;

                work->key->fovy = 0x1400;
                work->key->eye.x = 217.0f;
                work->key->eye.y = 212.0f;
                work->key->eye.z = -436.0f;
                work->key->at.x = 213.0f;
                work->key->at.y = 222.0f;
                work->key->at.z = -494.0f;

                (*ene_talk_unlock_input)();
                g_cam_obj->hidden = 0;
                work->key->fovy = 0x1400;
                work->key->eye.x = 217.0f;
                work->key->eye.y = 212.0f;
                work->key->eye.z = -436.0f;
                work->key->at.x = 213.0f;
                work->key->at.y = 222.0f;
                work->key->at.z = -494.0f;

                (*ene_talk_resume_enemies)();
                g_cam_obj->hidden = 0;
                work->key->fovy = 0x1400;
                work->key->eye.x = 217.0f;
                work->key->eye.y = 212.0f;
                work->key->eye.z = -436.0f;
                work->key->at.x = 213.0f;
                work->key->at.y = 222.0f;
                work->key->at.z = -494.0f;

                (*amem_free)(g_sys->memory_blocks, work);
                (*tsk_kill_self_and_children)();
                return;
            }
            break;
    }

    if (work->cam != NULL) {
        (*dracam_copy_cam)(work->cam, work->key);
    }

    task->Etimer++;
}

void comeback_demo_nop(void) {}
