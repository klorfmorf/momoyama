/*
 * Author: Katsuma Kashiwagi (likely)
 */

#include "actor/edo_tobira.h"
#include "save_flags.h"
#include "douchu/stage_setup.h"
#include "enemy/ene_ctrl.h"
#include "enemy/ene_main.h"
#include "enemy/ene_talk.h"
#include "enemy/ene_util.h"
#include "enemy/ocs_player.h"
#include "sys/flag.h"
#include "sys/sd_main.h"
#include "sys/sys.h"
#include "sys/tsk.h"
#include "data/gfx/guard_tex/guard_tex.h"

void edo_tobira_monban_idle(Task *task, ObjSolid *obj)
{
    task->Eflags_04 |= ENE_FLAG_SOLID_BODY;
    (*ene_talk_check)(task);

    if (task->Eflags_0c & ENE_STATE_TALK_ENDED) {
        task->Eflags_0c &= ~ENE_STATE_TALK_ENDED;
        (*ene_util_set_anim)(task, 1, 0.25f, 1);
    }

    (*ocs_player_eyes_blink)(task, 1);
}

void edo_tobira_monban_talk_result(Task *task, ObjSolid *obj)
{
    int result = (*enemy_control)(task);

    (*ocs_player_eyes_blink)(task, 1);

    if (result == 3) {
        PRINTF(("tegata 13\n"));
        (*SdSet)(0x162);
    }

    if (result == 2) {
        PRINTF(("tegata 14\n"));
        (*flag_set_temp)(1);
    }

    if (result == 1) {
        g_sys->event_input_locked = 0;
        obj->ry = 0x200;
        (*ene_talk_init)(task);
        (*ene_util_set_anim)(task, 1, 0.25f, 1);
        (*tsk_chg)(edo_tobira_monban_idle);
    }
}

void edo_tobira_monban_wait_open(Task *task, ObjSolid *obj)
{
    if ((*flag_test)(SAVE_FLAG_GOT_SUPER_PASS)) {
        PRINTF(("tegata 1\n"));
        (*ene_talk_check_locked)(task);

        if (task->Eflags_0c & ENE_STATE_TALK_ENDED) {
            PRINTF(("tegata 2\n"));
            task->Eflags_0c &= ~ENE_STATE_TALK_ENDED;
            (*flag_set_temp)(0);
            (*ene_util_set_anim)(task, 1, 0.25f, 1);
        }

        if ((*flag_test_temp)(0)) {
            PRINTF(("tegata 3\n"));
            task->Eflags_04 &= ~ENE_FLAG_SOLID_BODY;

            if (task->Earg_side) {
                PRINTF(("tegata 4\n"));
                (*ene_ctrl_set)(task, 0x43);
            } else {
                PRINTF(("tegata 5\n"));
                (*ene_ctrl_set)(task, 0x44);
            }

            (*tsk_chg)(edo_tobira_monban_talk_result);
            return;
        }
    } else {
        PRINTF(("tegata 6\n"));
        (*ene_talk_check)(task);

        if (task->Eflags_0c & ENE_STATE_TALK_ENDED) {
            PRINTF(("tegata 7\n"));
            task->Eflags_0c &= ~ENE_STATE_TALK_ENDED;
            (*ene_util_set_anim)(task, 1, 0.25f, 1);
        }
    }

    (*ocs_player_eyes_blink)(task, 1);
}

void edo_tobira_monban_init(Task *task, ObjSolid *obj)
{
    task->Etype2 = 716;
    (*ene_talk_init)(task);
    (*ocs_player_eyes_set)(task, (unsigned int)g_guard_tex_2, (unsigned int)g_guard_tex_3,
                           (unsigned int)g_guard_tex_4);
    (*ene_util_set_tex)(task, (unsigned int)g_guard_tex_2, 3, 1);
    (*ene_util_set_anim)(task, 1, 0.25f, 1);
    task->Eflags_04 |= ENE_FLAG_SOLID_BODY;
    task->Ecol_width = 7;

    if ((*flag_test)(SAVE_FLAG_PASS_GATE_OPEN)) {
        if (task->Earg_side) {
            obj->tx -= 15.0f;
        } else {
            obj->tx += 15.0f;
        }

        obj->tz += 20.0f;
        (*tsk_chg)(edo_tobira_monban_idle);
    } else {
        (*tsk_chg)(edo_tobira_monban_wait_open);
    }
}

void edo_tobira_gate_end(Task *task, ObjSolid *obj) {}

void edo_tobira_gate_opening(Task *task, ObjSolid *obj)
{
    if (obj->ani_fg & ANI_FG_END) {
        task->Eflags_04 &= ~ENE_FLAG_ANIMATE;
        g_sys->unk_cf899 = 0;
        g_sys->trigger_id = task->Earg_side;
        PRINTF(("転送します。\n"));
        (*tsk_chg)(edo_tobira_gate_end);
    }
}

void edo_tobira_gate_wait_touch(Task *task, ObjSolid *obj)
{
    if (task->Earg_stops_pl) {
        PRINTF(("プレイヤーが門番の門と接触しました。\n"));
        (*stage_setup_stop_pl)();
        g_ene_mgr.flags |= ENE_MGR_STOPPED;
        (*SdSet)(0x15E);
        task->Eflags_04 |= ENE_FLAG_ANIMATE;
        (*tsk_chg)(edo_tobira_gate_opening);
    }
}

void edo_tobira_gate_wait_walk_in(Task *task, ObjSolid *obj)
{
    if (task->Earg_stops_pl) {
        PRINTF(("プレイヤーが門番の門と接触しました。\n"));
        (*stage_setup_stop_pl)();
        g_sys->unk_cf899 = 0;
        g_sys->trigger_id = task->Earg_side;
        PRINTF(("いきなり転送します。\n"));
    }
}

void edo_tobira_gate_wait_monban(Task *task, ObjSolid *obj)
{
    if ((*flag_test_temp)(1)) {
        task->Eflags_04 |= ENE_FLAG_ANIMATE;
        (*SdSet)(0x15E);
        (*tsk_chg)(edo_tobira_gate_wait_walk_in);
    }
}

void edo_tobira_gate_init(Task *task, ObjSolid *obj)
{
    task->Etype2 = 576;
    PRINTF(("門番の門セット。[edo_tobira]\n"));
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80 | ENE_FLAG_MOVE
                    | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE | ENE_FLAG_RIDEABLE;
    task->Eflags_08 = ENE_ATTR_KEEP_RUNNING;
    task->Ecol_entry = 0;

    (*ene_util_set_anim)(task, 0, 0.05f, 0);
    obj->sx = obj->sy = obj->sz = 0.101f;

    if ((*flag_test)(SAVE_FLAG_PASS_GATE_OPEN)) {
        (*tsk_chg)(edo_tobira_gate_wait_touch);
    } else {
        (*tsk_chg)(edo_tobira_gate_wait_monban);
    }
}

void edo_tobira_wall_wait_open(Task *task, ObjSolid *obj)
{
    if ((*flag_test_temp)(1)) {
        (*tsk_kill_self_and_children)();
    }
}

void edo_tobira_wall_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_RIDEABLE;
    task->Ecol_entry = 0;
    (*ene_util_set_model_scaled)(task, 0);

    obj->sx = obj->sy = obj->sz = 1.0f;
    obj->tx = 0.0f;
    obj->ty = 0.0f;
    obj->tz = -9.0f;
    (*tsk_chg)(edo_tobira_wall_wait_open);

    if ((*flag_test)(SAVE_FLAG_PASS_GATE_OPEN)) {
        (*tsk_kill_self_and_children)();
    }
}
