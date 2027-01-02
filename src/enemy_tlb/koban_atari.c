/*
 * Author: Masaru Moriwaki (likely)
 */

#include "enemy_tlb/koban_atari.h"
#include "save_flags.h"
#include "douchu/pl_init.h"
#include "enemy/ene_talk.h"
#include "enemy/ene_util.h"
#include "enemy/ene_util_2.h"
#include "sys/dracam.h"
#include "sys/flag.h"
#include "sys/scenario.h"
#include "sys/sd_main.h"
#include "sys/sys.h"
#include "sys/tsk.h"

typedef enum KobanAtariDemoStep {
    CAMERA_SET_STEP = 0,
    CAMERA_SET_STEP_2 = 1,
    CAMERA_SET_STEP_3 = 2,
    OTSUGE_STEP = 3,
    WHITE_OUT_STEP = 4
} KobanAtariDemoStep;

void koban_atari_init(Task *task, ObjSolid *obj)
{
    KobanAtariWork *L = KOBAN_ATARI_WORK(task);

    PRINTF(("Set [KOBAN ATARI]\n"));
    task->Eflags_08 |= ENE_ATTR_KEEP_RUNNING | ENE_ATTR_NO_LOCK_ON;
    L->life = 5;
    (*ene_util_set_hit_cylinder)(task, 0, 0, 0);
    (*tsk_chg)(koban_atari_wait_hit);
}

void koban_atari_wait_hit(Task *task, ObjSolid *obj)
{
    if (koban_atari_is_hit(task)) {
        KOBAN_ATARI_WORK(task)->life--;
        (*SdSet2)(0x23C);
        PRINTF(("DEMO: KOBAN ATK. LIFE[%d / 5]\n", KOBAN_ATARI_WORK(task)->life));

        if (KOBAN_ATARI_WORK(task)->life <= 0) {
            (*ene_talk_lock_input)();
            task->Etimer = 0;
            (*tsk_chg)(koban_atari_dracam_set);
        }
    }
}

void koban_atari_dracam_set(Task *task, ObjSolid *obj)
{
    KobanAtariWork *L = KOBAN_ATARI_WORK(task);

    L->key = (AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK);
    L->cam = (*dracam_create)(task, 0);
    (*dracam_set_cam)(L->cam, L->key);
    PRINTF(("DRACAM_SET\n"));
    g_cam_obj->hidden = 1;
    task->Etimer = 0;
    (*tsk_chg)(koban_atari_demo);
}

void koban_atari_demo(Task *task, ObjSolid *obj)
{
    KobanAtariWork *L = KOBAN_ATARI_WORK(task);

    switch (L->step) {
        case CAMERA_SET_STEP:
            PRINTF(("CAMERA_SET_STEP\n"));

            if (task->Etimer == 20) {
                (*dracam_set_steps)(L->cam, 25.0f);
                (*dracam_move_view)(L->cam, 5120.0f);
                (*dracam_move_pos)(L->cam, 5.0f, -6.0f, -59.0f);
                (*dracam_move_ipos)(L->cam, 1.0f, 16.0f, -190.0f);
            }

            if (task->Etimer >= 20 && !(*dracam_is_moving)(L->cam)) {
                task->Etimer = 0;
                L->step = CAMERA_SET_STEP_2;
            }
            break;

        case CAMERA_SET_STEP_2:
            PRINTF(("CAMERA_SET_STEP _2\n"));

            if (task->Etimer == 1) {
#ifdef EUROPE
                (*dracam_set_steps)(L->cam, 125.0f);
#else
                (*dracam_set_steps)(L->cam, 150.0f);
#endif
                (*dracam_move_pos)(L->cam, 5.0f, 18.0f, -55.0f);
                (*dracam_move_ipos)(L->cam, 1.0f, 41.0f, -186.0f);

                if (!(*flag_test)(SAVE_FLAG_GOT_FIRE_RYO)) {
                    (*scTalkStartPl)(SC_DOUTYU_493, 1);
                }
            }

            if (!(*scenario_is_running)() || !(*dracam_is_moving)(L->cam)) {
                task->Etimer = 0;
                L->step = CAMERA_SET_STEP_3;
            }
            break;

        case CAMERA_SET_STEP_3:
            PRINTF(("CAMERA_SET_STEP _3\n"));

            if (task->Etimer == 1) {
                (*ene_util_2_fade_create)(task, 0xFF, 0xFF, 0xFF);
                (*SdSet2)(0x108);
            }

            if (!(*ene_util_2_fade_out)(task)) {
                task->Etimer = 0;
                L->step = OTSUGE_STEP;
            }
            break;

        case OTSUGE_STEP:
            PRINTF(("OTSUGE_STEP\n"));

            if (task->Etimer >= 50 && !(*ene_util_2_fade_in)(task)) {
                if (g_save.has_charge[0] == 1) {
                    (*scTalkStartPl)(SC_DOUTYU_493, 1);
                } else {
                    (*scTalkStartPl)(SC_KYOTU_130, 1);
                }

                task->Etimer = 0;
                L->step = WHITE_OUT_STEP;
            }
            break;

        case WHITE_OUT_STEP:
            PRINTF(("WHITE_OUT_STEP\n"));

            if (!(*scenario_is_running)() && task->Etimer >= 30) {
                task->Etimer = 0;
                (*tsk_chg)(koban_atari_demo_end);
            }
            break;
    }

    task->Etimer++;
}

void koban_atari_demo_end(Task *task, ObjSolid *obj)
{
    KobanAtariWork *L = KOBAN_ATARI_WORK(task);

    task->Eflags_0c &= ~ENE_STATE_HIT;
    g_cam_task->Ctarget_blend_frames = 30;
    (*dracam_copy_cam)(L->cam, L->key);
    (*ene_talk_unlock_input)();
    g_cam_obj->hidden = 0;
    L->step = CAMERA_SET_STEP;
    KOBAN_ATARI_WORK(task)->life = 5;
    task->Ehealth = 30;
    (*dracam_destroy)(L->cam);
    L->cam = NULL;
    (*tsk_chg)(koban_atari_wait_hit);
}

int koban_atari_is_hit(Task *task)
{
    Task *node = g_pl_1->Pattack;
    unsigned short depth = node->level;
    ObjSolid *model;

    for (node = node->next; node != NULL; node = node->next) {
        if (node->level <= depth) {
            break;
        }

        if (node->PAkind == 1) {
            if (node != task->Ehit_attack) {
                model = (ObjSolid *)node->obj_head;
                PRINTF(("demo: 小判座標 x [%f] y [%f] z [%f]\n", model->tx, model->ty, model->tz));

                if (-18.0 < model->tx && model->tx < 20.0 && -15.0 < model->ty && model->ty < 0.0
                    && model->tz < -200.0) {
                    task->Ehit_attack = node;
                    return 1;
                }
            }

            task->Ehit_attack = NULL;
        }
    }

    return 0;
}
