/*
 * Author: Katsuma Kashiwagi (likely)
 */

#include "actor/switches.h"
#include "douchu/cam_main.h"
#include "enemy/ene_move.h"
#include "enemy/ene_util.h"
#include "enemy/ocs_player.h"
#include "sys/anime.h"
#include "sys/flag.h"
#include "sys/sd_location.h"
#include "sys/sd_main.h"
#include "sys/sys.h"
#include "sys/tsk.h"
#include "sys/wave_uty.h"
#include "data/files/enums.h"

void switches_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_UNK_80 | ENE_FLAG_HITTABLE | ENE_FLAG_NO_DMG
                    | ENE_FLAG_RIDEABLE;
    PRINTF(("スイッチをセットします。\n"));
    (*ene_util_set_hit_cylinder)(task, 60, 60, 0);
    obj->sx = obj->sy = obj->sz = 0.15f;
    task->hit_kind = HIT_KIND_NONE;
    (*ene_move_ground_set)(task);

    SWITCHES_STEP_IF(task->Eswitch_mode == 0 || task->Eswitch_mode == 1, switches_a_init);
    else if (task->Eswitch_kind == 2)
    {
        (*tsk_chg)(switches_b_init);
    }
    else if (task->Eswitch_kind == 3)
    {
        (*tsk_chg)(switches_c_init);
    }
    else
    {
        PRINTF(("スイッチカインドのエラーじゃいやー。\n"));
    }
}

void switches_a_init(Task *task, ObjSolid *obj)
{
    PRINTF(("スイッチタイプＡ\n"));
    task->Eflags_04 &= ~ENE_FLAG_ANIMATE;
    task->Ecol_entry = 0;

    (*ene_util_set_anim)(task, 0, 1.0f, 0);
    (*ene_util_set_hit_cylinder)(task, 60, 60, 0);
    (*ene_util_set_col_size)(task, 10, 0, 0, 0);

    task->hit_kind = HIT_KIND_NONE;
    (*tsk_chg)(switches_a_check_set);
}

void switches_a_check_set(Task *task, ObjSolid *obj)
{
    if (task->Eswitch_mode == 1 && (*flag_test)(task->Eswitch_flag)) {
        PRINTF(("スイッチＡは押されずみである。\n"));
        (*tsk_chg)(switches_a_on);
    } else {
        (*tsk_chg)(switches_a_wait_hit);
    }
}

void switches_a_wait_hit(Task *task, ObjSolid *obj)
{
    Task *hitter;

    if (task->Eflags_0c & ENE_STATE_GOT_HIT) {
        PRINTF(("スイッチＡは押されました。\n"));
        hitter = task->hit_by;
        if (hitter->hit_kind == HIT_KIND_PL_BOMB) {
            (*SdSet)(0x2A5);
        } else {
            (*sd_location_play_solid_yaw_range)(0x24F, g_cam_main_cam, obj, 400.0f);
            (*SdSet)(0x2A5);
        }

        (*tsk_chg)(switches_a_on);
    }
}

void switches_a_on(Task *task, ObjSolid *obj)
{
    PRINTF(("スイッチタイプＡオン\n"));
    task->Eflags_04 |= ENE_FLAG_ANIMATE_BACKWARDS;
    (*ene_util_set_anim)(task, 0, 1.0f, 0);
    task->Ecol_entry = 1;
    task->Eflags_04 &= ~ENE_FLAG_ANIMATE;
    obj->sx = obj->sy = obj->sz = 0.15f;
    (*tsk_chg)(switches_a_set_flag);
}

void switches_a_set_flag(Task *task, ObjSolid *obj)
{
    if (task->Eswitch_mode == 0) {
        (*flag_set_temp)(task->Eswitch_flag);
        PRINTF(("スイッチオンしました。sw1 No[%d]\n", task->Eswitch_flag));
    } else if (task->Eswitch_mode == 1) {
        (*flag_set)(task->Eswitch_flag);
        PRINTF(("スイッチオンしました。sw3 No[%d]\n", task->Eswitch_flag));
    }

    task->Enext_exec = switches_a_done;
    (*tsk_chg)(switches_sparkles_create);
}

void switches_a_done(Task *task, ObjSolid *obj) {}

void switches_b_init(Task *task, ObjSolid *obj)
{
    PRINTF(("スイッチタイプＢ\n"));
    (*ene_util_set_anim)(task, 1, 1.0f, 0);
    task->Eflags_04 &= ~ENE_FLAG_ANIMATE;
    task->Ecol_entry = 0;
    (*tsk_chg)(switches_b_wait_hit);
}

void switches_b_wait_hit(Task *task, ObjSolid *obj)
{
    Task *hitter;

    if (task->Eflags_0c & ENE_STATE_HIT) {
        hitter = task->hit_by;
        if (hitter->hit_kind == HIT_KIND_PL_BOMB) {
            (*sd_location_play_solid_yaw_range)(0x2A5, g_cam_main_cam, obj, 400.0f);
        } else {
            (*sd_location_play_solid_yaw_range)(0x2A5, g_cam_main_cam, obj, 400.0f);
            (*sd_location_play_solid_yaw_range)(0x24F, g_cam_main_cam, obj, 400.0f);
        }

        (*flag_set_temp)(task->Eswitch_flag);
        PRINTF(("スイッチＢは押されました。\n"));
        (*tsk_chg)(switches_b_on);
    }
}

void switches_b_on(Task *task, ObjSolid *obj)
{
    PRINTF(("スイッチタイプＢオン\n"));
    task->Eflags_04 |= ENE_FLAG_ANIMATE_BACKWARDS;
    (*ene_util_set_anim)(task, 1, 1.0f, 0);
    task->Ecol_entry = 1;
    task->Eflags_04 &= ~ENE_FLAG_ANIMATE;
    obj->sx = obj->sy = obj->sz = 0.15f;
    task->Etimer = task->Eswitch_time;
    task->Enext_exec = switches_b_release;
    (*tsk_chg)(switches_sparkles_create);
}

void switches_b_release(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    task->Eflags_04 &= ~ENE_FLAG_ANIMATE_BACKWARDS;
    (*ene_util_set_anim)(task, 1, 1.0f, 0);
    task->Ecol_entry = 0;
    obj->sx = obj->sy = obj->sz = 0.15f;
    (*flag_clear_temp)(task->Eswitch_flag);
    PRINTF(("スイッチＢは解除されました。\n"));
    task->Eflags_0c &= ~ENE_STATE_HIT;
    (*tsk_chg)(switches_b_init);
}

void switches_c_init(Task *task, ObjSolid *obj)
{
    PRINTF(("スイッチタイプＣ\n"));
    (*ene_util_set_anim)(task, 2, 1.0f, 0);
    task->Ecol_entry = 0;
    task->Eflags_04 &= ~ENE_FLAG_ANIMATE;

    if (g_sys->controller[0].btn_held_down & B_BUTTON) {
        (*flag_set_temp)(task->Eswitch_flag);
    }

    if ((*flag_test_temp_2)(task->Eswitch_flag)) {
        (*tsk_chg)(switches_c_on);
    } else {
        (*tsk_chg)(switches_c_wait_hit);
    }
}

void switches_c_wait_hit(Task *task, ObjSolid *obj)
{
    Task *hitter;

    if (task->Eflags_0c & ENE_STATE_GOT_HIT) {
        PRINTF(("スイッチＣは押されました。\n"));
        hitter = task->hit_by;
        if (hitter->hit_kind == HIT_KIND_PL_BOMB) {
            (*sd_location_play_solid_yaw_range)(0x2A5, g_cam_main_cam, obj, 400.0f);
        } else {
            (*sd_location_play_solid_yaw_range)(0x2A5, g_cam_main_cam, obj, 400.0f);
            (*sd_location_play_solid_yaw_range)(0x24F, g_cam_main_cam, obj, 400.0f);
        }

        (*tsk_chg)(switches_c_on);
    }
}

void switches_c_on(Task *task, ObjSolid *obj)
{
    PRINTF(("スイッチタイプＣオン\n"));
    task->Eflags_04 |= ENE_FLAG_ANIMATE_BACKWARDS;
    (*ene_util_set_anim)(task, 2, 1.0f, 0);
    task->Ecol_entry = 1;
    task->Eflags_04 &= ~ENE_FLAG_ANIMATE;
    obj->sx = obj->sy = obj->sz = 0.15f;
    (*tsk_chg)(switches_c_set_flag);
}

void switches_c_set_flag(Task *task, ObjSolid *obj)
{
    task->Etimer = 30;

    if ((*flag_test_temp)(task->Eswitch_flag)) {
        (*tsk_chg)(switches_c_hold);
    } else {
        task->Enext_exec = switches_c_hold;
        (*flag_set_temp)(task->Eswitch_flag);
        (*tsk_chg)(switches_sparkles_create);
    }
}

void switches_c_hold(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    task->Eflags_0c &= ~ENE_STATE_HIT;
    (*tsk_chg)(switches_c_wait_off);
}

void switches_c_wait_off(Task *task, ObjSolid *obj)
{
    if (task->Eflags_0c & ENE_STATE_HIT) {
        (*tsk_chg)(switches_c_off);
    }
}

void switches_c_off(Task *task, ObjSolid *obj)
{
    task->Eflags_04 &= ~ENE_FLAG_ANIMATE_BACKWARDS;
    task->Ecol_entry = 0;
    (*ene_util_set_anim)(task, 2, 1.0f, 0);
    task->Eflags_04 &= ~ENE_FLAG_ANIMATE;
    obj->sx = obj->sy = obj->sz = 0.15f;
    task->Etimer = 15;
    (*tsk_chg)(switches_c_release);
}

void switches_c_release(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    task->Eflags_0c &= ~ENE_STATE_HIT;
    (*flag_clear_temp)(task->Eswitch_flag);
    PRINTF(("スイッチＣは解除されました。\n"));
    (*tsk_chg)(switches_c_wait_hit);
}

void switches_nop(void) {}

void switches_idle(Task *task, ObjSolid *obj) {}

void switches_sparkles_create(Task *task, ObjSolid *obj)
{
    int i;
    Task *sparkle;

    i = 0;
    while (i < 6) {
        sparkle = (*apper_set)(task, 0x227, ENE_CATEGORY_EFFECT);
        if (sparkle != NULL) {
            sparkle->file.file_id = FILE_SWITCHES_TLB;
            sparkle->file.data = (*wave_uty_get_addr)(FILE_SWITCHES_TLB);
            sparkle->Eheading = i * 170;
        }

        i++;
    }

    PRINTF(("キラキラ効果[%2d]を射出しました。\n", i));
    (*tsk_chg)(task->Enext_exec);
}

void switches_sparkle_init(Task *task, ObjSolid *obj)
{
    obj->init_glist = (Gfx *)((unsigned int)(*ene_util_env_color_dl)(task, 0xB4, 0xFA, 0xFA, 0)
                              | ANIME_GLIST_COPY);
    task->Etype2 = 1;
    task->Eflags_04 = ENE_FLAG_TEX_ANIMATE | ENE_FLAG_TEX_FILE_2 | ENE_FLAG_VISIBLE | ENE_FLAG_MOVE
                    | ENE_FLAG_GRAVITY;
    task->Esparkle_alpha = 0xF6;
    task->Evy = 0.6f;
    task->Egravity = 5;

    (*ene_util_set_model)(task, 5);
    (*ene_util_face_cam)(task);
    (*ene_util_scale_by)(task, 0.9f);

    (*ocs_player_tex_anim_set)(task, 1, 2.0f, 1);
    (*ene_move_at_angle)(task, task->Eheading, 0.4f);
    (*tsk_chg)(switches_sparkle_fade);
}

void switches_sparkle_fade(Task *task, ObjSolid *obj)
{
    (*ene_util_scale_add)(task, -0.0012f);
    task->Esparkle_alpha -= 12;
    (*ene_util_env_color_dl)(task, task->Esparkle_alpha, 0xFA, 0xFA, 0);

    if (task->Esparkle_alpha < 20) {
        (*tsk_kill_self_and_children)();
    }
}

void switches_sparkle_idle(Task *task, ObjSolid *obj) {}
