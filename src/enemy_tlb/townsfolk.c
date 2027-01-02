/*
 * Author: Osamu Maruyama (likely)
 */

#include "enemy_tlb/townsfolk.h"
#include "save_flags.h"
#include "scenario_ids.h"
#include "douchu/cam_main.h"
#include "douchu/pl_change.h"
#include "douchu/pl_init.h"
#include "enemy/ene_common.h"
#include "enemy/ene_ctrl.h"
#include "enemy/ene_move.h"
#include "enemy/ene_talk.h"
#include "enemy/ene_util.h"
#include "enemy/ocs_player.h"
#include "sys/flag.h"
#include "sys/sd_location.h"
#include "sys/sys.h"
#include "sys/tsk.h"
#include "sys/wave_uty.h"
#include "waves/enums.h"
#include "gfx/guard_tex/guard_tex.h"
#include "gfx/suri/suri.h"
#include "gfx/townsfolk_blue_man/townsfolk_blue_man.h"
#include "gfx/townsfolk_boy/townsfolk_boy.h"
#include "gfx/townsfolk_brown_man/townsfolk_brown_man.h"
#include "gfx/townsfolk_farmer/townsfolk_farmer.h"
#include "gfx/townsfolk_girl/townsfolk_girl.h"
#include "gfx/townsfolk_hiker/townsfolk_hiker.h"
#include "gfx/townsfolk_middle_aged_man/townsfolk_middle_aged_man.h"
#include "gfx/townsfolk_old_man/townsfolk_old_man.h"
#include "gfx/townsfolk_purple_woman/townsfolk_purple_woman.h"
#include "gfx/townsfolk_red_woman/townsfolk_red_woman.h"
#include "gfx/townsfolk_ronin/townsfolk_ronin.h"
#include "gfx/townsfolk_running_man/townsfolk_running_man.h"
#include "gfx/townsfolk_young_woman/townsfolk_young_woman.h"

// clang-format off

// <<<<< data >>>>>
short g_townsfolk_suri_path_a[] = {
    0, 9999,
    -23, -193,
    -108, -200,
    -122, -158,
    -107, 42,
    -22, 228,
    289, 111,
    304, 98,
    391, 19,
    9999, 9999,
};

short g_townsfolk_suri_path_b[] = {
    0, 9999,
    982, -142,
    879, -250,
    678, -258,
    461, -232,
    256, -232,
    83, -207,
    69, -28,
    -137, -11,
    -288, 6,
    -279, 52,
    -279, 306,
    -216, 305,
    9999, 9999,
};
// clang-format on

void townsfolk_talker_common_init(Task *task)
{
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE
                    | ENE_FLAG_FALL_OUT | ENE_FLAG_BREAK_GROUND | ENE_FLAG_GRAVITY
                    | ENE_FLAG_STAGE_PUSH | ENE_FLAG_SOLID_BODY;
    task->Eflags_08 = ENE_ATTR_SHADOW_ON_FLOOR;
    (*ene_ctrl_set)(task, task->Ebuf00H[1]);
    (*ene_move_ground_set)(task);
    (*ene_util_shadow_create)(task, 5, 0);
}

void townsfolk_brown_man_2_init(Task *task, ObjSolid *obj)
{
    task->Etype2 = 706;
    (*ene_ctrl_set)(task, task->Ebuf00H[1]);
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_MOVE;
    (*tsk_chg)(townsfolk_brown_man_2_main);
}

void townsfolk_brown_man_2_main(Task *task, ObjSolid *obj)
{
    (*enemy_control)(task);
}

void townsfolk_dog_init(Task *task, ObjSolid *obj)
{
    if (task->Ebuf02I != 1
        || g_sys->controller[0].btn_held_down
               == (A_BUTTON | B_BUTTON | U_CBUTTONS | D_CBUTTONS | L_CBUTTONS | R_CBUTTONS)) {
        (*ene_talk_person_init)(task);
        (*tsk_chg)(townsfolk_dog_talk);
    }
}

void townsfolk_dog_talk(Task *task, ObjSolid *obj)
{
    if (task->Ebuf02I != 0 && ++task->Ebuf02I == 3) {
        (*ene_util_smoke_in_front)(task, 2.0f);
        task->Ebuf02I = 0;
    }

    if (!(*ene_talk_check)(task)) {
        (*enemy_control)(task);
    }
}

void townsfolk_old_man_init(Task *task, ObjSolid *obj)
{
    (*ene_talk_person_init)(task);
    (*ocs_player_eyes_set)(task, (unsigned int)g_townsfolk_old_man_tex_1,
                           (unsigned int)g_townsfolk_old_man_tex_3,
                           (unsigned int)g_townsfolk_old_man_tex_2);
    (*tsk_chg)(townsfolk_old_man_talk);
}

void townsfolk_old_man_talk(Task *task, ObjSolid *obj)
{
    if (!(*ene_talk_check)(task)) {
        (*ocs_player_eyes_blink)(task, 2);
        (*enemy_control)(task);
    }
}

void townsfolk_boy_init(Task *task, ObjSolid *obj)
{
    (*ene_talk_person_init)(task);
    (*ocs_player_eyes_set)(task, (unsigned int)g_townsfolk_boy_tex_1,
                           (unsigned int)g_townsfolk_boy_tex_2,
                           (unsigned int)g_townsfolk_boy_tex_3);
    (*tsk_chg)(townsfolk_boy_talk);
}

void townsfolk_boy_talk(Task *task, ObjSolid *obj)
{
    if (!(*ene_talk_check)(task)) {
        (*ocs_player_eyes_blink)(task, 2);
        (*enemy_control)(task);
    }
}

void townsfolk_purple_woman_init(Task *task, ObjSolid *obj)
{
    (*ene_talk_person_init)(task);
    (*ocs_player_eyes_set)(task, (unsigned int)g_townsfolk_purple_woman_tex_3,
                           (unsigned int)g_townsfolk_purple_woman_tex_2,
                           (unsigned int)g_townsfolk_purple_woman_tex_1);
    (*tsk_chg)(townsfolk_purple_woman_talk);
}

void townsfolk_purple_woman_talk(Task *task, ObjSolid *obj)
{
    if (!(*ene_talk_check)(task)) {
        (*ocs_player_eyes_blink)(task, 2);
        (*enemy_control)(task);
    }
}

void townsfolk_girl_init(Task *task, ObjSolid *obj)
{
    (*ene_talk_person_init)(task);
    (*ocs_player_eyes_set)(task, (unsigned int)g_townsfolk_girl_tex_1,
                           (unsigned int)g_townsfolk_girl_tex_2,
                           (unsigned int)g_townsfolk_girl_tex_3);
    (*tsk_chg)(townsfolk_girl_talk);
}

void townsfolk_girl_talk(Task *task, ObjSolid *obj)
{
    if (!(*ene_talk_check)(task)) {
        (*ocs_player_eyes_blink)(task, 2);
        (*enemy_control)(task);
    }
}

void townsfolk_folkypoke_girl_init(Task *task, ObjSolid *obj)
{
    if ((*flag_test)(SAVE_FLAG_DHARUMANYO_BEATEN)) {
        task->Etype2 = 705;
        (*tsk_chg)(townsfolk_girl_init);
    } else {
        (*tsk_kill_self_and_children)();
    }
}

void townsfolk_folkypoke_boy_init(Task *task, ObjSolid *obj)
{
    if ((*flag_test)(SAVE_FLAG_DHARUMANYO_BEATEN)) {
        task->Etype2 = 703;
        (*tsk_chg)(townsfolk_boy_init);
    } else {
        (*tsk_kill_self_and_children)();
    }
}

void townsfolk_brown_man_init(Task *task, ObjSolid *obj)
{
    (*ene_talk_person_init)(task);
    (*ocs_player_eyes_set)(task, (unsigned int)g_townsfolk_brown_man_tex_1,
                           (unsigned int)g_townsfolk_brown_man_tex_2,
                           (unsigned int)g_townsfolk_brown_man_tex_3);
    (*tsk_chg)(townsfolk_brown_man_talk);
}

void townsfolk_brown_man_talk(Task *task, ObjSolid *obj)
{
    if (!(*ene_talk_check)(task)) {
        (*ocs_player_eyes_blink)(task, 2);
        (*enemy_control)(task);
    }
}

void townsfolk_suri_tousou(Task *task)
{
    short *path = task->Erunner_path;
    int nearest = 0;
    int second = 0;
    ObjSolid *model = (ObjSolid *)task->obj_head;
    int i = 0;
    float nearest_dist = 99999.0f;
    float second_dist = 99999.0f;
    float nearest_player = 0.0f;
    float second_player = 0.0f;
    float px;
    float pz;
    float dx;
    float dz;
    float dist;
    float player_dz;
    float player_dx;

    PRINTF(("suri tousou\n"));

    while (path[i] != 9999) {
        px = path[i++];
        pz = path[i++];
        dx = model->tx - px;
        dz = model->tz - pz;
        dist = (*sqrtf)(dx * dx + dz * dz);
        PRINTF(("suri0  %f ,%f,%f,%f,%f \n", px, pz, dx, dz, dist));

        if (dist < nearest_dist) {
            second = nearest;
            second_dist = nearest_dist;
            second_player = nearest_player;
            nearest = i;
            nearest_dist = dist;
            player_dz = model->tz - g_pl_1_sld->tz;
            player_dx = model->tx - g_pl_1_sld->tx;
            nearest_player = (*sqrtf)(player_dz * player_dz + player_dx * player_dx);
        } else if (dist < second_dist) {
            second = i;
            second_dist = dist;
            player_dz = model->tz - g_pl_1_sld->tz;
            player_dx = model->tx - g_pl_1_sld->tx;
            second_player = (*sqrtf)(player_dz * player_dz + player_dx * player_dx);
        }
    }

    PRINTF(("suri2  %d,%d,%d \n", nearest, second, i));

    if (second_player < nearest_player) {
        task->Erunner_path_index = nearest - 2;

        if (second < nearest) {
            task->Erunner_path_step = 2;
        } else {
            task->Erunner_path_step = -2;
        }
    } else {
        task->Erunner_path_index = second - 2;

        if (nearest < second) {
            task->Erunner_path_step = 2;
        } else {
            task->Erunner_path_step = -2;
        }
    }

    PRINTF(("suri3  %d,%d \n", task->Erunner_path_index, task->Erunner_path_step));
}

int townsfolk_suri_check_hit(Task *task)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;
    Task *child;

    if (task->Eflags_0c & ENE_STATE_HIT) {
        child = (*ene_util_create_child)(task, ene_common_smoke_init, ENE_CATEGORY_EFFECT);
        if (child != NULL) {
            (*ene_util_scale_by)(child, (float)(*ene_util_rand)(5) / 10.0 + 2.0);
        }

        task->Erunner_hit = 1;
        task->Evx = task->Evz = 0.0f;
        task->Evy = 3.0f;

        (*sd_location_play_solid_yaw_range)(0x24F, g_cam_main_cam, model, 400.0f);
        (*sd_location_play_solid_yaw_range)(0x358, g_cam_main_cam, model, 400.0f);
        (*ene_util_set_anim)(task, 0, 4.0f, 1);
        townsfolk_suri_tousou(task);
        task->Ecol_mask = ENE_COL_GROUND;
        task->Etimer = 20;
        (*tsk_chg)(townsfolk_suri_hit_pause);

        return 1;
    }

    return 0;
}

void townsfolk_suri_init(Task *task, ObjSolid *obj)
{
    if (task->Ebuf02I == 0) {
        task->Erunner_path = g_townsfolk_suri_path_b;
    } else if (g_sys->controller[0].btn_held_down
               == (A_BUTTON | B_BUTTON | U_CBUTTONS | D_CBUTTONS | L_CBUTTONS | R_CBUTTONS)) {
        task->Erunner_path = g_townsfolk_suri_path_a;
    } else {
        return;
    }

    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_STAGE_COLLIDE
                    | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE | ENE_FLAG_NO_DMG
                    | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH;
    task->hit_kind = HIT_KIND_NONE;
    (*ene_util_shadow_create)(task, 5, 0);
    (*ene_ctrl_set)(task, task->Ebuf00H[1]);
    (*ocs_player_eyes_set)(task, (unsigned int)g_suri_tex_3, (unsigned int)g_suri_tex_2,
                           (unsigned int)g_suri_tex_4);
    task->Ecol_mask = ENE_COL_GROUND | ENE_COL_WALL_FRONT;
    (*tsk_chg)(townsfolk_suri_wait);
}

void townsfolk_suri_wait(Task *task, ObjSolid *obj)
{
    float dz;
    float dx;

    if (task->Ebuf02I != 0) {
        if (++task->Ebuf02I == 3) {
            (*ene_util_smoke_in_front)(task, 2.0f);
            (*sd_location_play_solid_yaw_range)(0x105, g_cam_main_cam, obj, 400.0f);
            task->Ebuf02I = 0;
        }

        (*enemy_control)(task);
        (*ocs_player_eyes_blink)(task, 2);
        return;
    }

    if (townsfolk_suri_check_hit(task)) {
        return;
    }

    (*enemy_control)(task);
    (*ocs_player_eyes_blink)(task, 2);
    dz = obj->tz - g_pl_1_sld->tz;

    dx = obj->tx - g_pl_1_sld->tx;
    if (dz * dz + dx * dx <= 10000.0f) {
        task->Erunner_timer = 100;
        task->Ebuf02SH[0] = obj->tx;
        task->Ebuf02SH[1] = obj->tz;
        (*ene_util_set_anim)(task, 1, 0.25f, 1);
        (*tsk_chg)(townsfolk_suri_chase);
    }
}

void townsfolk_suri_chase(Task *task, ObjSolid *obj)
{
    Task *child;
    float dz;
    float dx;

    if (townsfolk_suri_check_hit(task)) {
        return;
    }

    if (task->Erunner_timer--) {
        if (task->Ecol_hits & ENE_COL_GROUND) {
            task->Evy = 2.0f;
        }

        (*ene_move_steer_to_point)(task, 1.0f, 50, g_pl_1_sld->tx, g_pl_1_sld->tz);
        dz = obj->tz - g_pl_1_sld->tz;

        dx = obj->tx - g_pl_1_sld->tx;
        if (dz * dz + dx * dx <= 100.0f && g_pl_1_sld->ty <= obj->ty + 10.0f) {
            (*ene_util_set_anim)(task, 0, 4.0f, 1);
            task->Erunner_caught_ryo = g_stats.money;
            (*pl_change_add_ryo)(-50);
            townsfolk_suri_tousou(task);
            task->Eflags_04 |= ENE_FLAG_HITTABLE | ENE_FLAG_NO_DMG;
            task->Ecol_mask = ENE_COL_GROUND;
            (*sd_location_play_solid_yaw_range)(0x2B2, g_cam_main_cam, obj, 400.0f);

            child = (*ene_util_create_child)(task, townsfolk_suri_mark_init, ENE_CATEGORY_EFFECT);
            if (child != NULL) {
                child->wave.wave_no = WAVE_TOWNSFOLK_TLB;
                child->wave.data = (*wave_uty_get_addr)(WAVE_TOWNSFOLK_TLB);
            }

            (*tsk_chg)(townsfolk_suri_flee);
        }
    } else {
        task->Evx = task->Evy = task->Evz = 0.0f;
        (*ene_util_set_anim)(task, 0, 1.0f, 1);
        (*ocs_player_eyes_blink)(task, 2);
        (*tsk_chg)(townsfolk_suri_turn_home);
    }
}

void townsfolk_suri_turn_home(Task *task, ObjSolid *obj)
{
    if (townsfolk_suri_check_hit(task)) {
        return;
    }

    (*ocs_player_eyes_blink)(task, 2);

    if (!(*ene_util_turn_to_point)(task, task->Ebuf02SH[0], obj->ty, task->Ebuf02SH[1], 12)) {
        (*tsk_chg)(townsfolk_suri_walk_home);
    }
}

void townsfolk_suri_walk_home(Task *task, ObjSolid *obj)
{
    if (townsfolk_suri_check_hit(task)) {
        return;
    }
    if (task->Ecol_hits & ENE_COL_GROUND) {
        task->Evy = 2.0f;
    }

    (*ocs_player_eyes_blink)(task, 2);

    if (!(*ene_move_to_point_xz)(task, task->Earg_point_x, task->Earg_point_z, 3.0f)) {
        (*tsk_chg)(townsfolk_suri_wait);

#if !defined(JAPAN_0) && !defined(JAPAN_1)
        task->Earg02I = 0;
#endif
    }
}

void townsfolk_suri_hit_pause(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    (*tsk_chg)(townsfolk_suri_flee);
}

void townsfolk_suri_flee(Task *task, ObjSolid *obj)
{
    Task *puff;
    int coins;
    unsigned short index;
    short *path;
    float px;
    float pz;
    float dx;
    float dz;
    short x;
    short z;

    if (task->Erunner_hit == 0 && (task->Eflags_0c & ENE_STATE_HIT)) {
        puff = (*ene_util_create_child)(task, ene_common_smoke_init, ENE_CATEGORY_EFFECT);
        if (puff != NULL) {
            (*ene_util_scale_by)(puff, (float)(*ene_util_rand)(5) / 10.0 + 2.0);
        }

        coins = task->Erunner_caught_ryo / 10;
        if (coins > 5) {
            coins = 5;
        }

        while (coins != 0) {
            if ((*ene_move_bullet_create)(task, ene_common_koban_init, ENE_CATEGORY_ITEM, 0.0f,
                                          10.0f, 0.0f, coins * 204)
                != NULL) {
                PRINTF(("....小判[%2d]射出完了。\n", coins));
                coins--;
            }
        }

        task->Erunner_hit = 1;
        task->Evy = 5.0f;
        (*sd_location_play_solid_yaw_range)(0x24F, g_cam_main_cam, obj, 400.0f);
        (*sd_location_play_solid_yaw_range)(0x358, g_cam_main_cam, obj, 400.0f);
    }

    index = task->Erunner_path_index;
    path = task->Erunner_path;
    PRINTF(("suri4  %d,%d \n", task->Erunner_path_index, task->Erunner_path_step));
    x = *(path + index);
    z = *(path + index + 1);
    PRINTF(("px %d pz %d \n", x, z));
    px = x;
    pz = z;
    (*ene_move_face_point)(task, px, pz);

    if (task->Erunner_hit) {
        (*ene_move_steer_to_point)(task, 3.0f, 50, px, pz);
    } else {
        (*ene_move_steer_to_point)(task, 1.0f, 50, px, pz);
    }

    dx = obj->tx - px;
    dz = obj->tz - pz;
    if (dx * dx + dz * dz <= 100.0f) {
        task->Erunner_path_index += task->Erunner_path_step;
        if (path[task->Erunner_path_index + 1] == 9999) {
            PRINTF(("dochite\n"));
            task->Eflags_0c |= ENE_STATE_DEAD;
        }
    }
}

void townsfolk_suri_mark_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_MOVE;
    task->Etype2 = 708;
    (*ene_util_set_model_scaled)(task, 2);
    task->Etimer = 20;
    (*ene_util_face_cam)(task);

    obj->tx = g_pl_1_sld->tx;
    obj->ty = g_pl_1_sld->ty + 20.0;
    obj->tz = g_pl_1_sld->tz;
    (*tsk_chg)(townsfolk_suri_mark_rise);
}

void townsfolk_suri_mark_rise(Task *task, ObjSolid *obj)
{
    obj->ty += 1.0f;

    if (task->Etimer--) {
        return;
    }

    (*tsk_kill_self_and_children)();
}

void townsfolk_hiker_init(Task *task, ObjSolid *obj)
{
    (*ene_talk_person_init)(task);
    (*ocs_player_eyes_set)(task, (unsigned int)g_townsfolk_hiker_tex_1,
                           (unsigned int)g_townsfolk_hiker_tex_2,
                           (unsigned int)g_townsfolk_hiker_tex_3);
    (*tsk_chg)(townsfolk_hiker_talk);
}

void townsfolk_hiker_talk(Task *task, ObjSolid *obj)
{
    if (!(*ene_talk_check)(task)) {
        (*enemy_control)(task);
        (*ocs_player_eyes_blink)(task, 2);
    }
}

void townsfolk_hiker_or_boy_init(Task *task, ObjSolid *obj)
{
    if ((*flag_test)(SAVE_FLAG_DHARUMANYO_BEATEN)) {
        task->Etype2 = 703;
        task->Ebuf01I = SC_ZAZEN_334;
        (*tsk_chg)(townsfolk_boy_init);
    } else {
        task->Etype2 = 709;
        (*tsk_chg)(townsfolk_hiker_init);
    }
}

void townsfolk_middle_aged_man_init(Task *task, ObjSolid *obj)
{
    if (task->Ebuf02I != 1
        || g_sys->controller[0].btn_held_down
               == (A_BUTTON | B_BUTTON | U_CBUTTONS | D_CBUTTONS | L_CBUTTONS | R_CBUTTONS)) {
        (*ene_talk_person_init)(task);
        (*ocs_player_eyes_set)(task, (unsigned int)g_townsfolk_middle_aged_man_tex_2,
                               (unsigned int)g_townsfolk_middle_aged_man_tex_1,
                               (unsigned int)g_townsfolk_middle_aged_man_tex_3);
        (*tsk_chg)(townsfolk_middle_aged_man_talk);
    }
}

void townsfolk_middle_aged_man_talk(Task *task, ObjSolid *obj)
{
    if (task->Ebuf02I != 0 && ++task->Ebuf02I == 3) {
        (*ene_util_smoke_in_front)(task, 2.0f);
        (*sd_location_play_solid_yaw_range)(0x105, g_cam_main_cam, obj, 400.0f);
        task->Ebuf02I = 0;
    }

    if (!(*ene_talk_check)(task)) {
        (*enemy_control)(task);
        (*ocs_player_eyes_blink)(task, 2);
    }
}

void townsfolk_blue_man_init(Task *task, ObjSolid *obj)
{
    (*ene_talk_person_init)(task);
    (*ocs_player_eyes_set)(task, (unsigned int)g_townsfolk_blue_man_tex_1,
                           (unsigned int)g_townsfolk_blue_man_tex_2,
                           (unsigned int)g_townsfolk_blue_man_tex_3);
    (*tsk_chg)(townsfolk_blue_man_talk);
}

void townsfolk_blue_man_talk(Task *task, ObjSolid *obj)
{
    if (!(*ene_talk_check)(task)) {
        (*enemy_control)(task);
        (*ocs_player_eyes_blink)(task, 2);
    }
}

void townsfolk_farmer_init(Task *task, ObjSolid *obj)
{
    (*ene_talk_person_init)(task);
    (*ocs_player_eyes_set)(task, (unsigned int)g_townsfolk_farmer_tex_1,
                           (unsigned int)g_townsfolk_farmer_tex_2,
                           (unsigned int)g_townsfolk_farmer_tex_3);
    (*tsk_chg)(townsfolk_farmer_talk);
}

void townsfolk_farmer_talk(Task *task, ObjSolid *obj)
{
    if (!(*ene_talk_check)(task)) {
        (*enemy_control)(task);
        (*ocs_player_eyes_blink)(task, 2);
    }
}

void townsfolk_running_man_init(Task *task, ObjSolid *obj)
{
    (*ene_talk_person_init)(task);
    (*ocs_player_eyes_set)(task, (unsigned int)g_townsfolk_running_man_tex_1,
                           (unsigned int)g_townsfolk_running_man_tex_3,
                           (unsigned int)g_townsfolk_running_man_tex_2);
    (*tsk_chg)(townsfolk_running_man_talk);
}

void townsfolk_running_man_talk(Task *task, ObjSolid *obj)
{
    if (!(*ene_talk_check)(task)) {
        (*enemy_control)(task);
        (*ocs_player_eyes_blink)(task, 2);
    }
}

void townsfolk_red_woman_init(Task *task, ObjSolid *obj)
{
    (*ene_talk_person_init)(task);
    (*ocs_player_eyes_set)(task, (unsigned int)g_townsfolk_red_woman_tex_1,
                           (unsigned int)g_townsfolk_red_woman_tex_3,
                           (unsigned int)g_townsfolk_red_woman_tex_2);
    (*tsk_chg)(townsfolk_red_woman_talk);
}

void townsfolk_red_woman_talk(Task *task, ObjSolid *obj)
{
    if (!(*ene_talk_check)(task)) {
        (*enemy_control)(task);
        (*ocs_player_eyes_blink)(task, 2);
    }
}

void townsfolk_ronin_init(Task *task, ObjSolid *obj)
{
    (*ene_talk_person_init)(task);
    (*ocs_player_eyes_set)(task, (unsigned int)g_townsfolk_ronin_tex_1,
                           (unsigned int)g_townsfolk_ronin_tex_3,
                           (unsigned int)g_townsfolk_ronin_tex_4);
    (*tsk_chg)(townsfolk_ronin_talk);
}

void townsfolk_ronin_talk(Task *task, ObjSolid *obj)
{
    if (!(*ene_talk_check)(task)) {
        (*enemy_control)(task);
        (*ocs_player_eyes_blink)(task, 2);
    }
}

void townsfolk_guard_init(Task *task, ObjSolid *obj)
{
    (*ene_talk_person_init)(task);
    (*ocs_player_eyes_set)(task, (unsigned int)g_guard_tex_2, (unsigned int)g_guard_tex_3,
                           (unsigned int)g_guard_tex_4);
    (*ene_util_set_tex)(task, (unsigned int)g_guard_tex_2, 3, 1);
    (*tsk_chg)(townsfolk_guard_talk);
}

void townsfolk_guard_talk(Task *task, ObjSolid *obj)
{
    if (!(*ene_talk_check)(task)) {
        (*enemy_control)(task);
        (*ocs_player_eyes_blink)(task, 1);
    }
}

void townsfolk_lantern_guard_init(Task *task, ObjSolid *obj)
{
    (*ene_talk_person_init)(task);
    (*ocs_player_eyes_set)(task, (unsigned int)g_guard_tex_2, (unsigned int)g_guard_tex_3,
                           (unsigned int)g_guard_tex_4);
    (*ene_util_set_tex)(task, (unsigned int)g_guard_tex_2, 3, 1);
    (*tsk_chg)(townsfolk_lantern_guard_talk);
}

void townsfolk_lantern_guard_talk(Task *task, ObjSolid *obj)
{
    if (!(*ene_talk_check)(task)) {
        (*enemy_control)(task);
        (*ocs_player_eyes_blink)(task, 1);
    }
}

void townsfolk_young_woman_init(Task *task, ObjSolid *obj)
{
    (*ene_talk_person_init)(task);
    (*ocs_player_eyes_set)(task, (unsigned int)g_townsfolk_young_woman_tex_1,
                           (unsigned int)g_townsfolk_young_woman_tex_3,
                           (unsigned int)g_townsfolk_young_woman_tex_2);
    (*tsk_chg)(townsfolk_red_woman_talk);
}

void townsfolk_young_woman_talk(Task *task, ObjSolid *obj)
{
    if (!(*ene_talk_check)(task)) {
        (*enemy_control)(task);
        (*ocs_player_eyes_blink)(task, 2);
    }
}

void townsfolk_idle(Task *task, ObjSolid *obj) {}
