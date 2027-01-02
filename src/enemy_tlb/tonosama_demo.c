/*
 * Author: Masaru Moriwaki (likely)
 */

#include "enemy_tlb/tonosama_demo.h"
#include "save_flags.h"
#include "douchu/gauge.h"
#include "douchu/pl_act.h"
#include "douchu/pl_init.h"
#include "douchu/stage_setup.h"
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
#include "sys/sd_main.h"
#include "sys/sys.h"
#include "sys/tsk.h"
#include "sys/wave_uty.h"
#include "waves/enums.h"
#include "gfx/tonosama/tonosama.h"

typedef enum TonosamaDemoStep {
    CAMERA_SET_STEP = 0,
    TONO_TALK_STEP = 1,
    YUKI_TALK_STEP = 2,
    TONO_TALK_STEP2 = 3,
    TONO_IYAIYA_STEP = 6,
    PL_ANGRY_STEP = 7,
    PL_ANGRY2_STEP = 12,
    TONO_HAPPY_STEP = 9,
    TEGATA_STEP = 4,
    TONO_TEGATAGIVE_STEP = 8,
    TONO_TALK_STEP3 = 11,
    TONO_MODOSU_STEP = 10,
    TALK_END_STEP = 5,
    END_STEP = 13
} TonosamaDemoStep;

void tonosama_demo_init(Task *task, ObjSolid *obj)
{
    TonosamaDemoSubWork *work;
    unsigned char congo_dead;
    unsigned char demo_done;

    (*SdSet2)(SD_ALL_OFF);
    TONOSAMA_DEMO_WORK(task)->work =
        (*amem_alloc)(g_sys->memory_blocks, sizeof(TonosamaDemoSubWork));
    if (TONOSAMA_DEMO_WORK(task)->work == NULL) {
        PRINTF(("殿様デモのバッファ確保に失敗しました。\n"));
        (*tsk_kill_self_and_children)();
        return;
    }

    work = TONOSAMA_DEMO_WORK(task)->work;
    congo_dead = (*flag_test)(SAVE_FLAG_CONGO_BEATEN);
    if (!congo_dead) {
        PRINTF(("DEMO: [TONOSAMA DEMO KILL]ニオウボス死んでいない\n"));
        (*tsk_kill_self_and_children)();
        return;
    }

    demo_done = (*flag_test)(SAVE_FLAG_LORD_DEMO_DONE);
    if (demo_done) {
        PRINTF(("DEMO: [TONOSAMA DEMO KILL]殿様デモが済んでいた\n"));
        (*tsk_kill_self_and_children)();
        return;
    }

    PRINTF(("DEMO: シナリオトリガーの初期化\n"));
    (*flag_clear)(SAVE_FLAG_SCENARIO_TRIGGER_1);
    (*flag_clear)(SAVE_FLAG_SCENARIO_TRIGGER_2);
    (*flag_clear)(SAVE_FLAG_SCENARIO_TRIGGER_3);
    PRINTF(("DEMO: [TONOSAMA DEMO START]\n"));

    work->tonosama = (*ene_util_2_effect_create)(task, tonosama_demo_tonosama_init, 123.0f, -70.0f,
                                                 13.0f, 0x300);
    if (work->tonosama != NULL) {
        work->tonosama->wave.wave_no = WAVE_TONOSAMA_DEMO_TLB;
        work->tonosama->wave.data = (*wave_uty_get_addr)(WAVE_TONOSAMA_DEMO_TLB);
    }

    work->yukihime = (*ene_util_2_effect_create)(task, tonosama_demo_yukihime_init, 123.0f, -70.0f,
                                                 -6.0f, 0x358);
    if (work->yukihime != NULL) {
        work->yukihime->wave.wave_no = WAVE_TONOSAMA_DEMO_TLB;
        work->yukihime->wave.data = (*wave_uty_get_addr)(WAVE_TONOSAMA_DEMO_TLB);
    }

    (*tsk_chg_before_for)(task, ene_util_before);
    (*tsk_chg_after_for)(task, ene_util_after);
    (*tsk_chg)(tonosama_demo_stop_sound);
}

void tonosama_demo_stop_sound(Task *task, ObjSolid *obj)
{
    (*SdSet2)(SD_ALL_OFF);
    (*tsk_chg)(tonosama_demo_wait_pl);
}

void tonosama_demo_wait_pl(Task *task, ObjSolid *obj)
{
    ENE_TALK_SEQUENCE_FAR(task, tonosama_demo_wait_pl_x, tonosama_demo_pl_run);
}

void tonosama_demo_pl_run(Task *task, ObjSolid *obj)
{
    TonosamaDemoSubWork *work = TONOSAMA_DEMO_WORK(task)->work;

    (*ene_talk_lock_input)();
    PRINTF(("PL_RUN_STEP\n"));

    if (task->Etimer == 0) {
        (*SdSet2)(0x5C);
        work->walk_done = 0;
        work->walk = (*ocs_player_set_abs)(g_pl_1, 3, &work->walk_done);
    }

    if (work->walk_done) {
        work->walk_done = 0;
        g_sys->pl_input_locked = 1;
        task->Etimer = 0;
        (*tsk_chg)(tonosama_demo_set_dracam);
    }

    task->Etimer++;
}

void tonosama_demo_set_dracam(Task *task, ObjSolid *obj)
{
    Task *cam;
    TonosamaDemoSubWork *work = TONOSAMA_DEMO_WORK(task)->work;

    PRINTF(("ドラカムセット\n"));
    work->key = (AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK);
    cam = (*dracam_create)(task, 0);
    work->cam = cam;
    (*dracam_set_cam)(work->cam, work->key);
    g_cam_obj->hidden = 1;
    (*dracam_get_cam)(work->cam);
    task->Etimer = 0;
    (*tsk_chg)(tonosama_demo_main);
}

void tonosama_demo_main(Task *task, ObjSolid *obj)
{
    TonosamaDemoSubWork *work = TONOSAMA_DEMO_WORK(task)->work;
    ObjSolid hand;
    unsigned short time;
    ObjSolid *tonosama_model;

    switch (work->step) {
        case CAMERA_SET_STEP:
            if (task->Etimer == 0) {
                PRINTF(("CAMERA_SET_STEP\n"));
                g_pl_1->Pcontrol->forced_move = 0;
                g_sys->pl_event_mode = 2;
                (*dracam_set_steps)(work->cam, 40.0f);
                (*dracam_move_view)(work->cam, 6080.0f);
                (*dracam_move_pos)(work->cam, 81.0f, -60.0f, 47.0f);
                (*dracam_move_ipos)(work->cam, 108.0f, -40.0f, -7.0f);
            }

            task->Eplayer->rx = 0;
            task->Eplayer->rz = 0;

            if (!(*dracam_is_moving)(work->cam) && (*ene_move_turn_to_angle)(g_pl_1, 0x90, 5)) {
                (*gauge_hide)();
                (*scTalkStartPl)(SC_AGITO_201, 1);
                task->Etimer = 0;
                work->step = TONO_TALK_STEP;
            }
            break;

        case TONO_TALK_STEP:
            (*ene_talk_lip_sync)(work->tonosama);

            if ((*flag_test)(SAVE_FLAG_SCENARIO_TRIGGER_1)) {
                task->Etimer = 0;
                work->step = YUKI_TALK_STEP;
                (*flag_clear)(SAVE_FLAG_SCENARIO_TRIGGER_1);
            }
            break;

        case YUKI_TALK_STEP:
            PRINTF(("YUKI_TALK_STEP\n"));
            (*ene_util_2_lip_sync)(work->yukihime, 1);

            if ((*flag_test)(SAVE_FLAG_SCENARIO_TRIGGER_2)) {
                task->Etimer = 0;
                work->step = TONO_TALK_STEP2;
                (*flag_clear)(SAVE_FLAG_SCENARIO_TRIGGER_2);
            }
            break;

        case TONO_TALK_STEP2:
            PRINTF(("TONO_TALK_STEP2\n"));
            (*ene_util_2_lip_sync)(work->tonosama, 1);

            if ((*flag_test)(SAVE_FLAG_SCENARIO_TRIGGER_1)) {
                (*flag_clear)(SAVE_FLAG_SCENARIO_TRIGGER_1);
                task->Etimer = 0;
                work->step = TONO_IYAIYA_STEP;
            } else if ((*flag_test)(SAVE_FLAG_SCENARIO_TRIGGER_3)) {
                (*flag_clear)(SAVE_FLAG_SCENARIO_TRIGGER_3);
                task->Etimer = 0;
                work->step = PL_ANGRY_STEP;
            }
            break;

        case PL_ANGRY_STEP:
            if (task->Etimer == 1) {
                PRINTF(("PL_ANGRY_STEP\n"));
                (*pl_act_set)(g_pl_1, PL_STATE_TALK_ANGRILY);
                g_pl_1->Panim_mode = 1;
            }

            g_pl_1_sld->time += 0.01;

            if (g_pl_1_sld->time >= (*anime_get_frame_count)(g_pl_1_sld)-1.0f) {
                g_pl_1->Panim_mode = 0;
                task->Etimer = 0;
                work->step = PL_ANGRY2_STEP;
            }
            break;

        case PL_ANGRY2_STEP:
            if (task->Etimer == 1) {
                PRINTF(("PL_ANGRY2_STEP\n"));
                (*pl_act_set)(g_pl_1, PL_STATE_TALK_ANGRILY);
                g_pl_1->Panim_mode = 1;
            }

            g_pl_1_sld->time += 0.01;

            if (g_pl_1_sld->time >= (*anime_get_frame_count)(g_pl_1_sld)-1.0f) {
                (*pl_act_set)(g_pl_1, PL_STATE_DEMO_IDLE);
                g_pl_1->Panim_mode = 0;
                task->Etimer = 0;
                work->step = TONO_HAPPY_STEP;
            }
            break;

        case TONO_HAPPY_STEP:
            PRINTF(("TONO_HAPPY_STEP\n"));
            (*ene_util_2_lip_sync)(work->tonosama, 1);

            if (!(*scenario_is_running)()) {
                task->Etimer = 0;
                work->step = TEGATA_STEP;
            }
            break;

        case TONO_IYAIYA_STEP:
            if (task->Etimer == 1) {
                PRINTF(("TONO_IYAIYA_STEP!!\n"));
                (*ene_ctrl_set)(work->tonosama, 0x35);
            }

            if ((*enemy_control)(work->tonosama) == 1) {
                task->Etimer = 0;
                work->step = TONO_TALK_STEP2;
            }
            break;

        case TEGATA_STEP:
            if (task->Etimer == 1) {
                PRINTF(("TEGATA STEP!!\n"));
                (*ene_ctrl_set)(work->tonosama, 0x32);
            }

            if ((*enemy_control)(work->tonosama) == 1) {
                task->Etimer = 0;
                work->step = TONO_TEGATAGIVE_STEP;
            }
            break;

        case TONO_TEGATAGIVE_STEP:
            tonosama_model = (ObjSolid *)work->tonosama->obj_head;

            if (task->Etimer == 1) {
                PRINTF(("TONO_TEGATAGIVE_STEP!!\n"));
                (*ene_util_set_anim)(work->tonosama, 1, 0.25f, 0);

                work->tegata = (*ene_util_2_effect_create)(task, tonosama_demo_tegata_init, 101.0f,
                                                           -64.0f, 20.0f, 0x8000);
                if (work->tegata != NULL) {
                    work->tegata->wave.wave_no = WAVE_TONOSAMA_DEMO_TLB;
                    work->tegata->wave.data = (*wave_uty_get_addr)(WAVE_TONOSAMA_DEMO_TLB);
                }
            }

            if (task->Etimer >= 2) {
                (*anime_locate_joint)(&hand, tonosama_model, (unsigned int)g_tonosama_dl_2E68);
                obj = (ObjSolid *)work->tegata->obj_head;
                obj->tx = hand.tx - 5.0;
                obj->ty = hand.ty;
                obj->tz = hand.tz;

                work->tegata->Eflags_04 |= ENE_FLAG_VISIBLE;
                PRINTF(("B [%f]\n", hand.tx));
                PRINTF(("C [%f]\n", hand.ty));
                PRINTF(("D [%f]\n", hand.tz));
            }

            if (tonosama_model->ani_fg & ANI_FG_END) {
                PRINTF(("手形キラキラ\n"));
                task->Etimer = task->Etimer = 45;
                work->step = TONO_TALK_STEP3;
            }
            break;

        case TONO_TALK_STEP3:
            if (task->Etimer-- > 0) {
                return;
            }

            PRINTF(("TONO_TALK_STEP3!!\n"));
            (*ene_util_sparkle_create)(work->tegata, 0);
            (*tsk_kill_with_children)(work->tegata);
            (*scTalkStartPl)(SC_AGITO_202, 1);
            task->Etimer = 0;
            work->step = TONO_MODOSU_STEP;
            break;

        case TONO_MODOSU_STEP:
            if (task->Etimer == 1) {
                PRINTF(("TONO_MODOSU_STEP\n"));
                (*ene_ctrl_set)(work->tonosama, 0x34);
            }

            if ((*enemy_control)(work->tonosama) == 1) {
                (*flag_set)(SAVE_FLAG_LORD_DEMO_DONE);
                task->Etimer = 0;
                work->step = TALK_END_STEP;
            }
            break;

        case TALK_END_STEP:
            if (!(*scenario_is_running)()) {
                task->Etimer = 0;
                work->step = END_STEP;
            }
            break;

        case END_STEP:
            PRINTF(("END_STEP\n"));
            time = task->Etimer;
            if (time == 60) {
                (*stage_setup_set_pos_cam)(0x166, 0x95, 0xAB, -0x53, 0x200, 0x50, 0);
            }
            break;
    }

    if (g_cam_obj->hidden == 1) {
        (*dracam_copy_cam)(work->cam, work->key);
    }

    task->Etimer++;
}

void tonosama_demo_tonosama_init(Task *task, ObjSolid *obj)
{
    PRINTF(("Set [Tonosama]\n"));
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_MOVE;
    task->Etype2 = 721;

    (*ene_util_shadow_create)(task, 7, 5);
    (*ene_util_set_hit_cylinder)(task, 0, 0, 0);
    (*ene_talk_set_anim)(task, 0, 1.0f / 3, 1);

    task->Eid = g_ene_mgr.next_id;
    g_ene_mgr.next_id++;
    obj->sx = obj->sy = obj->sz = 0.12f;
    task->Etalk_speed = 0x2A;
    (*tsk_chg)(tonosama_demo_tonosama_idle);
}

void tonosama_demo_tonosama_idle(Task *task, ObjSolid *obj) {}

void tonosama_demo_tonosama_after(Task *task, ObjSolid *obj)
{
    task->Etype2 = 721;
    (*ene_talk_set_anim)(task, 0, 0.5f, 1);
    (*ene_talk_init)(task);
    obj->sx = obj->sy = obj->sz = 0.12f;
    task->Ecol_width = 8;

    if (!(*flag_test)(SAVE_FLAG_LORD_DEMO_DONE)) {
        PRINTF(("E_tonosama: とのさまデモおわってない\n"));
        (*tsk_kill_self_and_children)();
    } else {
        (*tsk_chg)(tonosama_demo_tonosama_talk);
    }
}

void tonosama_demo_tonosama_talk(Task *task, ObjSolid *obj)
{
    (*ene_talk_check)(task);

    if (task->Eflags_0c & ENE_STATE_TALK_ENDED) {
        task->Eflags_0c &= ~ENE_STATE_TALK_ENDED;
        (*ene_util_set_anim)(task, 0, 0.25f, 1);
    }
}

void tonosama_demo_yukihime_init(Task *task, ObjSolid *obj)
{
    PRINTF(("Set [Yukihime]\n"));
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_MOVE;
    task->Etype2 = 722;

    (*ene_util_shadow_create)(task, 7, 5);
    (*ene_util_set_hit_cylinder)(task, 0, 0, 0);
    (*ene_talk_set_anim)(task, 0, 0.25f, 1);

    task->Eid = g_ene_mgr.next_id;
    g_ene_mgr.next_id++;
    obj->sx = obj->sy = obj->sz = 0.12f;
    task->Etalk_speed = 0x2A;
    (*tsk_chg)(tonosama_demo_yukihime_wait_cheat);
}

void tonosama_demo_yukihime_wait_cheat(Task *task, ObjSolid *obj)
{
#ifdef JAPAN_0
    if (g_sys->controller[2].btn_pressed & A_BUTTON) {
#else
    unsigned short held = g_sys->controller[2].btn_held_down;

    if ((held & R_TRIG) && (held & L_TRIG) && (held & Z_TRIG)) {
#endif

        (*ene_ctrl_set)(task, 0x35);
        (*tsk_chg)(tonosama_demo_yukihime_wait_anim);
    }
}

void tonosama_demo_yukihime_wait_anim(Task *task, ObjSolid *obj)
{
    if ((*enemy_control)(task) == 1) {
        (*ene_util_set_anim)(task, 0, 0.25f, 1);
        (*tsk_chg)(tonosama_demo_yukihime_turn_back);
    }
}

void tonosama_demo_yukihime_turn_back(Task *task, ObjSolid *obj)
{
    if ((*ene_move_turn_to_angle)(task, 0x358, 0x15)) {
        (*tsk_chg)(tonosama_demo_yukihime_wait_cheat);
    }
}

void tonosama_demo_yukihime_after(Task *task, ObjSolid *obj)
{
    task->Etype2 = 722;
    (*ene_talk_set_anim)(task, 0, 0.5f, 1);
    (*ene_talk_init)(task);
    obj->sx = obj->sy = obj->sz = 0.12f;
    task->Ecol_width = 8;

    if (!(*flag_test)(SAVE_FLAG_LORD_DEMO_DONE)) {
        PRINTF(("E_yuki: とのさまデモおわってない\n"));
        (*tsk_kill_self_and_children)();
    } else {
        (*tsk_chg)(tonosama_demo_yukihime_talk);
    }
}

void tonosama_demo_yukihime_talk(Task *task, ObjSolid *obj)
{
    (*ene_talk_person_check)(task);

    if (task->Eflags_0c & ENE_STATE_TALK_ENDED) {
        task->Eflags_0c &= ~ENE_STATE_TALK_ENDED;
        (*ene_util_set_anim)(task, 0, 0.25f, 1);
    }
}

void tonosama_demo_tegata_init(Task *task, ObjSolid *obj)
{
    PRINTF(("手形をセットします。\n"));
    task->Eflags_04 = ENE_FLAG_MOVE;
    task->Etype2 = 121;

    (*ene_util_set_model_scaled)(task, 0);
    obj->sx = obj->sy = obj->sz = 1.2f;
    (*tsk_chg_before_for)(task, ene_util_before);
    (*tsk_chg_after_for)(task, ene_util_after);
    task->Eid = g_ene_mgr.next_id;
    g_ene_mgr.next_id++;
    (*ene_util_face_cam)(task);
    (*tsk_chg)(tonosama_demo_tegata_idle);
}

void tonosama_demo_tegata_idle(Task *task, ObjSolid *obj) {}

void tonosama_demo_wait_pl_x(Task *task, ObjSolid *obj)
{
    if (task->Eplayer->tx >= -6.0f) {
        (*tsk_chg)(tonosama_demo_wait_pl_landed);
    }
}

void tonosama_demo_wait_pl_landed(Task *task, ObjSolid *obj)
{
    if (g_pl_1->Pground_kind != 0) {
        (*tsk_chg)(task->Enext_exec);
        task->exec[1](task, task->obj_head);
    }
}
