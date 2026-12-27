/*
 * Author: Noriyuki Gonda (likely)
 */

#include "enemy_tlb/itako_demo.h"
#include "save_flags.h"
#include "enemy/ene_move.h"
#include "enemy/ene_util.h"
#include "sys/anime.h"
#include "sys/dracam.h"
#include "sys/fade.h"
#include "sys/flag.h"
#include "sys/scenario.h"
#include "sys/sys.h"
#include "sys/tsk.h"
#include "sys/wave_uty.h"
#include "files/enums.h"

void itako_demo_main(Task *task, ObjSolid *obj)
{
    Task *base = task;
    ItakoDemoWork *L = ITAKO_DEMO_WORK(task);
    Task *mmimic;
    Task *mmimic_light;

    switch (L->step) {
        case 0:
            PRINTF(("itako_demo start\n"));
            base->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
            g_sys->stage_lighting_task->status |= (0x04 | 0x10);

            L->light = (*dralig_create)(base, 0);
            (*dralig_set_ambient)(L->light, 5, 25, 50);
            (*dralig_set_color)(L->light, 10, 50, 100);

            (*flag_clear)(SAVE_FLAG_TALK_CUE_1);
            (*flag_clear)(SAVE_FLAG_TALK_CUE_2);
            (*flag_clear)(SAVE_FLAG_TALK_CUE_3);
            (*flag_clear)(SAVE_FLAG_TALK_CUE_4);
            (*flag_clear)(SAVE_FLAG_TALK_CUE_5);

            L->step++;
            break;

        case 1:
            if ((*flag_test)(SAVE_FLAG_WITCH_PRAYS)) {
                PRINTF(("itako_demo pray\n"));
                (*flag_clear)(SAVE_FLAG_WITCH_PRAYS);
                L->blink = itako_demo_blink_create(base, L->light);
                itako_demo_blink_set_color(L->blink, 10, 50, 100);
                itako_demo_blink_set_flash_color(L->blink, 10, 50, 255);
                itako_demo_blink_set_period(L->blink, 10);
                L->step++;
            }
            break;

        case 2:
            if ((*flag_test)(SAVE_FLAG_TALK_CUE_1)) {
                itako_demo_blink_set_period(L->blink, 7);
                L->step++;
            }
            break;

        case 3:
            if ((*flag_test)(SAVE_FLAG_TALK_CUE_2)) {
                itako_demo_blink_set_period(L->blink, 5);
                L->step++;
            }
            break;

        case 4:
            if ((*flag_test)(SAVE_FLAG_TALK_CUE_3)) {
                itako_demo_blink_set_period(L->blink, 3);
                L->step++;
            }
            break;

        case 5:
            if ((*flag_test)(SAVE_FLAG_TALK_CUE_4)) {
                itako_demo_blink_set_period(L->blink, 1);
                L->step++;
            }
            break;

        case 6:
            if ((*flag_test)(SAVE_FLAG_TALK_CUE_5)) {
                L->fade = (*fade_start_color_timed)(base, 255, 255, 255, 5, 7, 15);
                L->timer = 0;
                L->step++;
            }
            break;

        case 7:
            if (L->timer == 5) {
                mmimic = itako_demo_mmimic_create(task);
                L->mmimic = mmimic;
                itako_demo_mmimic_set_pos(L->mmimic, -9.0f, -9.0f, -21.0f);
                mmimic_light = (*dralig_create)(base, 0);
                L->mmimic_light = mmimic_light;
                (*dralig_set_dir)(L->mmimic_light, -10.0f, -100.0f, 20.0f);
                (*dralig_set_ambient)(L->mmimic_light, 0, 30, 60);
                (*dralig_set_color)(L->mmimic_light, 10, 60, 220);

                L->blink = itako_demo_blink_delete(L->blink);
                (*dralig_set_color)(L->light, 0, 0, 0);
            } else if (!(*fade_is_color_active)(L->fade)) {
                (*tsk_kill_with_children)(L->fade);
                L->step++;
            }
            break;

        case 8:
            if (!(*scenario_is_running)()) {
                itako_demo_mmimic_set_fade_frames(L->mmimic, 30);
                itako_demo_mmimic_fade_out(L->mmimic);
                (*dralig_set_steps)(L->light, 60.0f);
                (*dralig_move_color)(L->light, 10, 50, 100);
                (*dralig_set_steps)(L->mmimic_light, 60.0f);
                (*dralig_move_color)(L->mmimic_light, 0, 0, 0);
                (*dralig_move_ambient)(L->mmimic_light, 0, 0, 0);

                L->timer = 0;
                L->step++;
            }
            break;

        case 9:
            if (L->timer >= 30) {
                L->mmimic = itako_demo_mmimic_delete(L->mmimic);
                (*tsk_kill_with_children)(L->mmimic_light);
                L->mmimic_light = NULL;
                L->step++;
            }
            break;

        case 10:
            break;
    }

    L->timer++;
}

void itako_demo_mmimic_main(Task *task, ObjSolid *obj)
{
    ItakoDemoMmimicWork *L = ITAKO_DEMO_MMIMIC_WORK(task);
    int alpha;

    if (ITAKO_DEMO_MMIMIC_WORK(task)->fade_left != 0) {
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

Task *itako_demo_mmimic_create(Task *demo)
{
    Task *task = (*ene_util_create_child)(demo, itako_demo_mmimic_main, ENE_CATEGORY_MAIN);
    ItakoDemoMmimicWork *L;
    ObjSolid *model;

    if (task == NULL) {
        return NULL;
    }

    model = (ObjSolid *)task->obj_head;
    L = ITAKO_DEMO_MMIMIC_WORK(task);
    task->Etype2 = 984;
    task->Eflags_04 = ENE_FLAG_VISIBLE;
    task->Eflags_08 = ENE_ATTR_KEEP_RUNNING;
    task->file.file_id = FILE_ITAKO_DEMO_TLB;
    task->file.data = (*wave_uty_get_addr)(FILE_ITAKO_DEMO_TLB);
    task->Eid = g_ene_mgr.next_id;
    g_ene_mgr.next_id++;
    itako_demo_mmimic_set_anim(task, 0, 0.5f);

    L->fade_frames = 0;
    L->frame = 0;
    L->fade_left = 0;
    L->alpha = 200.0f;
    model->init_glist =
        (Gfx *)((unsigned int)(*ene_move_fade_dl)(task, (unsigned char)L->alpha, 0, 0, 0)
                | ANIME_GLIST_COPY);

    return task;
}

Task *itako_demo_mmimic_delete(Task *task)
{
    (*tsk_kill_with_children)(task);
    return NULL;
}

void itako_demo_mmimic_set_pos(Task *task, float x, float y, float z)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    model->tx = x;
    model->ty = y;
    model->tz = z;
}

void itako_demo_mmimic_set_anim(Task *task, int anim, float scale)
{
    (*ene_util_set_anim)(task, anim, scale, 1);
}

void itako_demo_mmimic_set_fade_frames(Task *task, int frames)
{
    ItakoDemoMmimicWork *L = ITAKO_DEMO_MMIMIC_WORK(task);

    L->fade_frames = frames;
}

void itako_demo_mmimic_fade_out(Task *task)
{
    ItakoDemoMmimicWork *L = ITAKO_DEMO_MMIMIC_WORK(task);

    L->fade_left = L->fade_frames;
    L->fade_step = L->alpha / L->fade_frames;
}

void itako_demo_blink_main(Task *task, ObjSolid *obj)
{
    ItakoDemoBlinkWork *L = ITAKO_DEMO_BLINK_WORK(task);

    if (ITAKO_DEMO_BLINK_WORK(task)->period != ITAKO_DEMO_BLINK_OFF) {
        if (L->frame >= L->period) {
            (*dralig_set_color)(L->light, L->flash_color[0], L->flash_color[1], L->flash_color[2]);
            L->frame = 0;
        } else {
            (*dralig_set_color)(L->light, L->color[0], L->color[1], L->color[2]);
            L->frame++;
        }
    }
}

Task *itako_demo_blink_create(Task *parent, Task *light)
{
    Task *task = (*tsk_create_last_from)(parent, itako_demo_blink_main, 0);

    if (task == NULL) {
        return task;
    }

    ITAKO_DEMO_BLINK_WORK(task)->light = light;
    ITAKO_DEMO_BLINK_WORK(task)->period = ITAKO_DEMO_BLINK_OFF;
    ITAKO_DEMO_BLINK_WORK(task)->frame = 0;
    return task;
}

Task *itako_demo_blink_delete(Task *task)
{
    ItakoDemoBlinkWork *L = ITAKO_DEMO_BLINK_WORK(task);

    (*dralig_set_color)(L->light, L->color[0], L->color[1], L->color[2]);
    (*tsk_kill_with_children)(task);
    return NULL;
}

void itako_demo_blink_set_color(Task *task, unsigned char r, unsigned char g, unsigned char b)
{
    ItakoDemoBlinkWork *L = ITAKO_DEMO_BLINK_WORK(task);

    L->color[0] = r;
    L->color[1] = g;
    L->color[2] = b;
}

void itako_demo_blink_set_flash_color(Task *task, unsigned char r, unsigned char g, unsigned char b)
{
    ItakoDemoBlinkWork *L = ITAKO_DEMO_BLINK_WORK(task);

    L->flash_color[0] = r;
    L->flash_color[1] = g;
    L->flash_color[2] = b;
}

void itako_demo_blink_set_period(Task *task, int period)
{
    ItakoDemoBlinkWork *L = ITAKO_DEMO_BLINK_WORK(task);

    L->period = period;
}
