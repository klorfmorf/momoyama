/*
 * Author: Noriyuki Gonda (possible)
 */

#include "enemy_tlb/weapon_upgrade.h"
#include "math_types.h"
#include "save_flags.h"
#include "douchu/pl_init.h"
#include "enemy/ene_move.h"
#include "enemy/ene_talk.h"
#include "enemy/ene_util.h"
#include "sys/anime.h"
#include "sys/fade.h"
#include "sys/flag.h"
#include "sys/gfx_data.h"
#include "sys/scenario.h"
#include "sys/sd_main.h"
#include "sys/sys.h"
#include "sys/tsk.h"
#include "sys/wave_uty.h"
#include "files/enums.h"

// clang-format off

// <<<<< data >>>>>
unsigned short g_weapon_upgrade_weapon_kinds[4] = { 0x403, 0x404, 0x405, 0x406 };

unsigned short g_weapon_upgrade_weapon_kinds_2[4] = { 0x403, 0x404, 0x405, 0x406 };
// clang-format on

void weapon_upgrade_demo(Task *task, ObjSolid *obj)
{
    WeaponUpgradeDemoWork *L = WEAPON_UPGRADE_DEMO_WORK(task);
    ObjSolid *weapon_head;
    ObjSolid *light_head;

    switch (L->step) {
        case 0:
            task->Eflags_08 = ENE_ATTR_KEEP_RUNNING;
            L->done = (*flag_test)(SAVE_FLAG_WEAPON_SILVER);
            if (L->done) {
                (*tsk_kill_self_and_children)();
                return;
            }

            L->step++;

        case 1:
            if ((*flag_test)(SAVE_FLAG_WEAPON_SILVER)-L->done) {
                L->step++;
            }
            break;

        case 2:
            (*SdSet)(0x108);
            (*fade_start_color_timed)(task, 0xFF, 0xFF, 0xFF, 15, 30, 30);
            L->timer = 0;
            L->step++;
            break;

        case 3:
            if (L->timer >= 30) {
                L->step++;
            }
            break;

        case 4:
            if (L->timer >= 60) {
                L->weapon =
                    (*ene_util_create_child)(task, weapon_upgrade_weapon_main, ENE_CATEGORY_MAIN);
                L->weapon->Etype2 = g_weapon_upgrade_weapon_kinds[g_pl_1->Pcharacter];
                (*ene_util_set_model)(L->weapon, 0);

                L->weapon->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE;
                L->weapon->Eflags_08 = ENE_ATTR_KEEP_RUNNING;
                L->weapon->file.file_id = FILE_WEAPON_UPGRADE_TLB;
                L->weapon->file.data = (*wave_uty_get_addr)(FILE_WEAPON_UPGRADE_TLB);
                L->weapon->Eid = g_ene_mgr.next_id++;
                L->light = (*ene_util_sparkle_create)(task, 1);

                weapon_head = (ObjSolid *)L->weapon->obj_head;
                light_head = (ObjSolid *)L->light->obj_head;
                light_head->tx = weapon_head->tx = g_pl_1_sld->tx;
                light_head->ty = weapon_head->ty = g_pl_1_sld->ty + 24.0f;
                light_head->tz = weapon_head->tz = g_pl_1_sld->tz;

                weapon_head->init_glist = weapon_head->init_glist;
                L->light->Eflags_08 = ENE_ATTR_KEEP_RUNNING;
                L->step++;
            }
            break;

        case 5:
            if (!(*scenario_is_running)()) {
                weapon_upgrade_weapon_float_to(L->weapon, g_pl_1_sld->tx, g_pl_1_sld->ty + 2.0f,
                                               g_pl_1_sld->tz, 2.5f);
                weapon_upgrade_weapon_shrink(L->weapon, 0.9f);
                (*tsk_kill_with_children)(L->light);
                L->step++;
            }
            break;

        case 6:
            if (!weapon_upgrade_weapon_is_shrinking(L->weapon)) {
                (*tsk_kill_with_children)(L->weapon);
                L->weapon = NULL;
                (*tsk_kill_self_and_children)();
                L->step++;
            }
            break;

        case 7:
            break;
    }

    if (L->weapon != NULL) {
        ((ObjSolid *)L->weapon->obj_head)->ry += 0x20;
    }

    L->timer++;
}

void weapon_upgrade_weapon_main(Task *task, ObjSolid *obj)
{
    WeaponUpgradeWeaponWork *L = WEAPON_UPGRADE_WEAPON_WORK(task);

    obj->ry = (obj->ry + 0x10) & 0x3FF;

    if (L->moving) {
        if (!(*ene_move_to_point)(task, L->target_x, L->target_y, L->target_z, L->speed)) {
            L->moving = 0;
        }
    }

    if (L->shrinking) {
        obj->sx *= L->scale_rate;
        if (obj->sx < 0.001) {
            L->shrinking = 0;
        }

        obj->sy *= L->scale_rate;
        obj->sz *= L->scale_rate;
    }
}

void weapon_upgrade_weapon_float_to(Task *task, float x, float y, float z, float speed)
{
    WeaponUpgradeWeaponWork *L = WEAPON_UPGRADE_WEAPON_WORK(task);

    L->moving = 1;
    L->target_x = x;
    L->target_y = y;
    L->target_z = z;
    L->speed = speed;
}

void weapon_upgrade_weapon_shrink(Task *task, float rate)
{
    WeaponUpgradeWeaponWork *L = WEAPON_UPGRADE_WEAPON_WORK(task);

    L->shrinking = 1;
    L->scale_rate = rate;
}

int weapon_upgrade_weapon_is_shrinking(Task *task)
{
    WeaponUpgradeWeaponWork *L = WEAPON_UPGRADE_WEAPON_WORK(task);

    return L->shrinking;
}

void mmimic_main(Task *task, ObjSolid *obj)
{
    WeaponUpgradeWork *L = WEAPON_UPGRADE_WORK(task);
    ObjSolid *head;
    ObjSolid *event_head;

    switch (L->step) {
        case 0:
            if (!(*flag_test)(SAVE_FLAG_HEARD_OF_WISE_MAN)) {
                (*tsk_kill_self_and_children)();
                return;
            }

            (*flag_clear)(SAVE_FLAG_TALK_CUE_1);
            task->Etype2 = 984;
            (*ene_talk_set_anim)(task, 0, 0.25f, 1);
            task->Emessage = SC_SOGEN_550;
            head = (ObjSolid *)task->obj_head;
            head->init_glist =
                (Gfx *)((unsigned int)weapon_upgrade_build_env_list(task, 0, 0, 0, 0xFF)
                        | ANIME_GLIST_COPY);
            (*ene_talk_init)(task);
            task->Ecol_width = 7;
            task->Eflags_04 |= ENE_FLAG_SOLID_BODY;

            if ((*flag_test)(SAVE_FLAG_WEAPON_GOLD)) {
                PRINTF(("mmimic_main: 26th flag was set\n"));
                L->step++;
                break;
            }

            L->event = (*ene_util_create_child)(task, mmimic_event_start, ENE_CATEGORY_MAIN);
            if (L->event != NULL) {
                event_head = (ObjSolid *)L->event->obj_head;
                L->event->file.file_id = FILE_WEAPON_UPGRADE_TLB;
                L->event->file.data = (*wave_uty_get_addr)(FILE_WEAPON_UPGRADE_TLB);
                MMIMIC_EVENT_WORK(L->event)->owner = task;

                L->event->Eflags_04 = 0;
                L->event->Eflags_08 = ENE_ATTR_KEEP_RUNNING;
                L->event->Eid = g_ene_mgr.next_id++;

                (*ene_util_set_anim)(L->event, 1, 1.0f / 3, 1);
                event_head->tx = obj->tx;
                event_head->ty = obj->ty;
                event_head->tz = obj->tz;
                event_head->ry = obj->ry;
            }

            L->step++;
            break;

        case 1:
            (*ene_talk_person_check)(task);
            break;
    }

    L->done = (*flag_test)(SAVE_FLAG_WEAPON_GOLD);
}

void mmimic_event_start(Task *task, ObjSolid *obj)
{
    MmimicEventWork *L = MMIMIC_EVENT_WORK(task);
    Task *owner = L->owner;

    L->owner = owner;
    L->done = (*flag_test)(SAVE_FLAG_WEAPON_GOLD);

    if ((*wave_uty_get_addr)(FILE_D_UNI) == -1) {
        (*wave_uty_load)(FILE_D_UNI);
    }

    (*tsk_chg)(mmimic_event_main);
}

void mmimic_event_main(Task *task, ObjSolid *obj)
{
    MmimicEventWork *L = MMIMIC_EVENT_WORK(task);
    ObjSolid *weapon_head;
    ObjSolid *light_head;

    switch (L->step) {
        case 0:
            if ((*flag_test)(SAVE_FLAG_WEAPON_GOLD)-L->done) {
                L->owner->Eflags_04 &= ~ENE_FLAG_VISIBLE;
                task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE;

#ifndef JAPAN_0
                task->Eflags_08 = ENE_ATTR_KEEP_RUNNING;
                task->Etype2 = 984;
                task->file.file_id = FILE_WEAPON_UPGRADE_TLB;
                task->file.data = (*wave_uty_get_addr)(FILE_WEAPON_UPGRADE_TLB);
#endif

                (*ene_util_set_anim)(task, 1, 0.5f, 1);

#ifndef JAPAN_0
                obj->init_glist =
                    (Gfx *)((unsigned int)weapon_upgrade_build_env_list(task, 0, 0, 0, 0xFF)
                            | ANIME_GLIST_COPY);
#endif

                obj->ry = ((ObjSolid *)L->owner->obj_head)->ry;
                L->angle = (obj->ry + 0x200) & 0x3FF;
                L->step++;
            }
            break;

        case 1:
#ifndef JAPAN_0
            PRINTF(("mmimic_main WAIT: %03x\n", L->angle));
#endif

            if (weapon_upgrade_turn_to(task, L->angle, 16)) {
                L->flash = (*fade_start_color_timed)(task, 0xFF, 0xFF, 0xFF, 15, 30, 30);
                L->timer = 0;
                L->step++;
            }
            break;

        case 2:
            if (L->timer == 15) {
                (*SdSet)(0x108);
            }
            if (L->timer == 30) {
                (*ene_util_turn_to_pl)(task, 0x10);
            }
            if (L->timer >= 45) {
                L->step++;
            }
            break;

        case 3:
            (*ene_util_turn_to_pl)(task, 0x10);

            if (L->timer >= 60) {
                L->weapon =
                    (*ene_util_create_child)(task, weapon_upgrade_weapon_main, ENE_CATEGORY_MAIN);
                L->weapon->Etype2 = g_weapon_upgrade_weapon_kinds_2[g_pl_1->Pcharacter];
                (*ene_util_set_model)(L->weapon, 1);

                L->weapon->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE;
                L->weapon->Eflags_08 = ENE_ATTR_KEEP_RUNNING;
                L->weapon->file.file_id = FILE_WEAPON_UPGRADE_TLB;
                L->weapon->file.data = (*wave_uty_get_addr)(FILE_WEAPON_UPGRADE_TLB);
                L->weapon->Eid = g_ene_mgr.next_id++;
                L->light = (*ene_util_sparkle_create)(task, 1);

                weapon_head = (ObjSolid *)L->weapon->obj_head;
                light_head = (ObjSolid *)L->light->obj_head;
                light_head->tx = weapon_head->tx = g_pl_1_sld->tx;
                light_head->ty = weapon_head->ty = g_pl_1_sld->ty + 24.0f;
                light_head->tz = weapon_head->tz = g_pl_1_sld->tz;

                weapon_head->init_glist = weapon_head->init_glist;
                L->light->Eflags_08 = ENE_ATTR_KEEP_RUNNING;
                L->step++;
            }
            break;

        case 4:
            if (!(*ene_util_turn_to_pl)(task, 0x10)) {
                L->owner->Eflags_04 |= ENE_FLAG_VISIBLE;
                task->Eflags_04 &= ~(ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE);
                L->step++;
            }
            break;

        case 5:
            if (!(*scenario_is_running)()) {
                weapon_upgrade_weapon_float_to(L->weapon, g_pl_1_sld->tx, g_pl_1_sld->ty + 2.0f,
                                               g_pl_1_sld->tz, 2.5f);
                weapon_upgrade_weapon_shrink(L->weapon, 0.9f);
                (*tsk_kill_with_children)(L->light);
                L->step++;
            }
            break;

        case 6:
            if (!weapon_upgrade_weapon_is_shrinking(L->weapon)) {
                (*tsk_kill_with_children)(L->weapon);
                (*tsk_kill_self_and_children)();
                L->step++;
            }
            break;

        case 7:
            break;
    }

    L->done = (*flag_test)(SAVE_FLAG_WEAPON_GOLD);
    L->timer++;
}

int weapon_upgrade_turn_to(Task *task, int angle, int speed)
{
    ObjSolid *head = (ObjSolid *)task->obj_head;
    int yaw = head->ry;

#ifdef JAPAN_0
    if (angle < yaw + 0x200) {
        yaw += speed;

        if (ABS(angle - yaw) < speed) {
            head->ry = angle;
            return 1;
        }

        yaw &= 0x3FF;
    } else {
        yaw -= speed;

        if (ABS(angle - yaw) < speed) {
            head->ry = angle;
            return 1;
        }

        if (yaw < 0) {
            yaw += 0x400;
        }
    }

    head->ry = yaw;
    return 0;
#else
    PRINTF(("mmimic_main TURN: %03x, %03x\n", yaw, angle));
    yaw += speed;

    if (ABS(angle - yaw) < speed) {
        head->ry = angle;
        return 1;
    }

    head->ry = yaw & 0x3FF;
    return 0;
#endif
}

Gfx *weapon_upgrade_build_env_list(Task *task, int r, int g, int b, int alpha)
{
    Gwords *start;
    Gwords *dl;

    dl = (Gwords *)((ObjSolid *)task->obj_head)->work;
    start = dl;
    gSPDisplayList(dl++, g_gfx_data_lit_tex_edge_dl);
    gDPSetEnvColor(dl++, r, g, b, alpha);
    gSPEndDisplayList(dl++);
    (*osWritebackDCache)(start, (unsigned int)start - (unsigned int)dl);

    return (Gfx *)start;
}
