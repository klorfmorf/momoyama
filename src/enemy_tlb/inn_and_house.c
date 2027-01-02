/*
 * Author: Noriyuki Gonda (possible)
 */

#include "enemy_tlb/inn_and_house.h"
#include "save_flags.h"
#include "enemy_tlb/door.h"
#include "douchu/gauge.h"
#include "douchu/pl_change.h"
#include "douchu/pl_init.h"
#include "douchu/stage_setup.h"
#include "enemy/ene_talk.h"
#include "enemy/ene_util.h"
#include "sys/dracam.h"
#include "sys/flag.h"
#include "sys/scenario.h"
#include "sys/scenario_flags.h"
#include "sys/sd_main.h"
#include "sys/sys.h"
#include "sys/tsk.h"
#include "sys/wave_uty.h"
#include "waves/enums.h"
#include "gfx/otukitai/otukitai.h"

void inn_sleep_main(Task *task, ObjSolid *obj)
{
    InnWork *L = INN_WORK(task);
    int i;

    switch (L->step) {
        case 0:
            for (i = 0; i < 10000; i++) {
            }
            L->key = (AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK);
            g_cam_obj->hidden = 1;
            L->cam = (*dracam_create)(task, 0);
            (*dracam_set_cam)(L->cam, L->key);

            switch (L->room) {
                default:
                case 0:
                    (*dracam_set_pos)(L->cam, -94.0f, 0.0f, 68.0f);
                    (*dracam_set_ipos)(L->cam, 0.0f, -10.0f, 0.0f);
                    inn_fan_woman_create(task, 0.0f, -28.0f, 44.0f, 0x200);
                    inn_fan_woman_create(task, 0.0f, -28.0f, -42.0f, 0);
                    (*SdSet)(0x65);
                    L->heal = 40;
                    break;

                case 1:
                    (*SdSet)(0x171);
                    (*dracam_set_pos)(L->cam, -6.0f, 2.0f, 72.0f);
                    (*dracam_set_ipos)(L->cam, 2.0f, -14.0f, 0.0f);
                    L->heal = 24;
                    break;

                case 2:
                    (*SdSet)(0x171);
                    (*dracam_set_pos)(L->cam, -8.0f, 4.0f, 42.0f);
                    (*dracam_set_ipos)(L->cam, 4.0f, 0.0f, 0.0f);
                    (*SdSet)(0x3C);
                    L->heal = 16;
                    break;
            }

            (*dracam_set_view)(L->cam, 0xF00);
            (*dracam_set_steps)(L->cam, 120.0f);
            (*gauge_hide)();
            L->sleeper = inn_sleeper_create(task);
            inn_sleeper_pose(L->sleeper, g_pl_1->Pcharacter, L->room);
#ifdef EUROPE
            L->timer = 120;
#else
            L->timer = 150;
#endif
            L->step++;
            break;

        case 1:
            if (L->timer == 60) {
                (*pl_change_add_health)(L->heal);
            }
            if (!(L->timer-- > 0)) {
                L->step++;
            }
            break;

        case 2:
            g_scenario_flags_inn_room = -1;
            g_sys_real.no_enter_walk = 1;
            (*SdSet)(SD_FADE_OUT_FAST);
            (*stage_setup_go_back_mode)(1);
            break;
    }

    if (L->cam != NULL) {
        (*dracam_copy_cam)(L->cam, L->key);
    }
}

void inn_idle(Task *task, ObjSolid *obj) {}

Task *inn_sleeper_create(Task *task)
{
    Task *sleeper = (*ene_util_create_child)(task, inn_idle, ENE_CATEGORY_MAIN);

    if (sleeper == NULL) {
        return NULL;
    }

    sleeper->wave.wave_no = WAVE_INN_AND_HOUSE_TLB;
    sleeper->wave.data = (*wave_uty_get_addr)(WAVE_INN_AND_HOUSE_TLB);
    sleeper->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE;
    sleeper->Etype2 = 756;
    sleeper->Eid = g_ene_mgr.next_id++;
    inn_sleeper_pose(sleeper, 0, 0);

    return sleeper;
}

void inn_sleeper_pose(Task *task, int character, int room)
{
    switch (room) {
        case 0:
            (*ene_util_scale_by)(task, 1.0f);

            switch (character) {
                case CHR_GOE:
                    (*ene_util_set_anim)(task, 0, 0.05f, 1);
                    inn_set_pos_rot(task, 2.0f, -28.0f, 1.0f, 0, 0x300, 0);
                    break;
                case CHR_EBI:
                    (*ene_util_set_anim)(task, 1, 0.05f, 1);
                    inn_set_pos_rot(task, 2.0f, -28.0f, 1.0f, 0, 0x200, 0);
                    break;
                case CHR_SAS:
                    (*ene_util_set_anim)(task, 2, 0.05f, 1);
                    inn_set_pos_rot(task, 2.0f, -28.0f, 1.0f, 0, 0x300, 0);
                    break;
                case CHR_YAE:
                    (*ene_util_set_anim)(task, 3, 0.05f, 1);
                    inn_set_pos_rot(task, 2.0f, -28.0f, 1.0f, 0, 0x300, 0);
                    break;
            }
            break;

        case 1:
            (*ene_util_scale_by)(task, 0.75f);

            switch (character) {
                case CHR_GOE:
                    (*ene_util_set_anim)(task, 4, 0.05f, 1);
                    inn_set_pos_rot(task, 1.0f, -24.0f, 3.0f, 0, 0x2FF, 0);
                    break;
                case CHR_EBI:
                    (*ene_util_set_anim)(task, 5, 0.05f, 1);
                    inn_set_pos_rot(task, 1.0f, -24.0f, 3.0f, 0, 0x2FF, 0);
                    break;
                case CHR_SAS:
                    (*ene_util_set_anim)(task, 6, 0.05f, 1);
                    inn_set_pos_rot(task, 1.0f, -24.0f, 3.0f, 0, 0x2FF, 0);
                    break;
                case CHR_YAE:
                    (*ene_util_set_anim)(task, 7, 0.05f, 1);
                    inn_set_pos_rot(task, 1.0f, -24.0f, 3.0f, 0, 0x2FF, 0);
                    break;
            }
            break;

        case 2:
            (*ene_util_scale_by)(task, 0.5f);

            switch (character) {
                case CHR_GOE:
                    (*ene_util_set_anim)(task, 8, 0.0625f, 1);
                    inn_set_pos_rot(task, 0.0f, -11.0f, 0.0f, 0x300, 0, 0);
                    break;
                case CHR_EBI:
                    (*ene_util_set_anim)(task, 9, 0.0625f, 1);
                    inn_set_pos_rot(task, 0.0f, -11.0f, 0.0f, 0x300, 0x130, 0);
                    break;
                case CHR_SAS:
                    (*ene_util_set_anim)(task, 10, 0.1f, 1);
                    inn_set_pos_rot(task, -1.0f, -11.0f, -1.0f, 0, 0x39F, 0);
                    break;
                case CHR_YAE:
                    (*ene_util_set_anim)(task, 11, 0.2f, 1);
                    inn_set_pos_rot(task, -8.0f, -10.0f, -6.0f, 0, 0x3F, 0);
                    break;
            }
            break;
    }
}

void inn_set_pos_rot(Task *task, float x, float y, float z, unsigned short rot_x,
                     unsigned short rot_y, unsigned short rot_z)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    model->tx = x;
    model->ty = y;
    model->tz = z;
    model->rx = rot_x;
    model->ry = rot_y;
    model->rz = rot_z;
}

Task *inn_fan_woman_create(Task *task, float x, float y, float z, unsigned short rot_y)
{
    Task *child = (*ene_util_create_child)(task, tsk_nop, ENE_CATEGORY_MAIN);
    ObjSolid *model;

    child->wave.wave_no = WAVE_INN_AND_HOUSE_TLB;
    child->wave.data = (*wave_uty_get_addr)(WAVE_INN_AND_HOUSE_TLB);
    child->Eid = g_ene_mgr.next_id++;
    child->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE;
    child->Etype2 = 763;

    model = (ObjSolid *)child->obj_head;
    model->tx = x;
    model->ty = y;
    model->tz = z;
    model->ry = rot_y;

    (*ene_util_set_anim)(child, 0, 0.125f, 1);
    return child;
}

void house_first_talk(Task *task, ObjSolid *obj)
{
    if (!(*flag_test)(SAVE_FLAG_START_TALK_DONE)) {
        (*flag_set)(SAVE_FLAG_START_TALK_DONE);
        (*scTalkStart)(SC_HAGURE_311);
    }

    (*tsk_kill_self_and_children)();
}

void house_bought_init(Task *task, ObjSolid *obj)
{
    if ((*flag_test)(SAVE_FLAG_BOUGHT_DHARMA)) {
        house_bought_create(task, 0);
    }
    if ((*flag_test)(SAVE_FLAG_BOUGHT_NOTICE_BOARD)) {
        house_bought_create(task, 1);
    }
    if ((*flag_test)(SAVE_FLAG_BOUGHT_DOLL)) {
        house_bought_create(task, 2);
    }

    (*tsk_chg)(tsk_nop);
}

void house_bought_talk(Task *task, ObjSolid *obj)
{
    if (task->Ebuf00I == 1) {
        (*ene_talk_sign_check)(task);
    }
}

Task *house_bought_create(Task *task, int index)
{
    Task *child;
    Task *object;
    Task *base;

    switch (index) {
        case 0:
            child = (*ene_util_create_child)(task, house_bought_talk, ENE_CATEGORY_MAIN);
            if (child == NULL) {
                return NULL;
            }

            child->Eflags_04 = ENE_FLAG_VISIBLE;
            child->Etype2 = 306;
            (*ene_util_set_anim)(child, 0, 0.0f, 0);
            house_set_pos_yaw(child, 48.0f, -10.0f, -62.0f, 0);
            break;

        case 1:
            child = (*ene_util_create_child)(task, house_bought_talk, ENE_CATEGORY_RIDE);
            if (child == NULL) {
                return NULL;
            }

            child->Earg_msg = SC_ERAYA_453;
            child->Etype2 = 139;
            (*ene_talk_init)(child);

            child->Ecol_width = 5;
            child->Ecol_entry = 0;
            child->Eflags_04 |= ENE_FLAG_RIDEABLE;

            (*ene_util_set_model_scaled)(child, 0);
            house_set_pos_yaw(child, -30.0f, -35.0f, 0.0f, 0);
            break;

        case 2:
            child = (*ene_util_create_child)(task, house_bought_talk, ENE_CATEGORY_MAIN);
            if (child == NULL) {
                return NULL;
            }

            child->Etype2 = 251;
            (*ene_util_set_anim)(child, 0, 0.0f, 9);
            child->Eflags_04 = ENE_FLAG_VISIBLE;

            (*ene_util_set_tex)(child, (unsigned int)g_otukitai_tex_1, 3, 2);
            (*ene_util_set_tex)(child, (unsigned int)g_otukitai_tex_1, 4, 2);
            (*ene_util_scale_by)(child, 0.75f);

            house_set_pos_yaw(child, -45.0f, -22.0f, -36.0f, 0x87);
            break;
    }

    object = child;
    base = object;
    object->Eid = g_ene_mgr.next_id++;
    base->wave.wave_no = WAVE_INN_AND_HOUSE_TLB;
    base->wave.data = (*wave_uty_get_addr)(WAVE_INN_AND_HOUSE_TLB);
    child->Ebuf00I = index;
    child->Earg_msg = 0;

    return child;
}

void house_set_pos_yaw(Task *task, float x, float y, float z, unsigned short rot_y)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    model->tx = x;
    model->ty = y;
    model->tz = z;
    model->ry = rot_y;
}
