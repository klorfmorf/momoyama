/*
 * Author: Katsuma Kashiwagi (likely)
 */

#include "actor/pickups.h"
#include "save_flags.h"
#include "douchu/pl_change.h"
#include "enemy/ene_talk.h"
#include "enemy/ene_util.h"
#include "sys/flag.h"
#include "sys/save.h"
#include "sys/scenario.h"
#include "sys/sd_main.h"
#include "sys/tsk.h"

void pickups_yajirushi_init(Task *task, ObjSolid *obj)
{
    if ((*flag_test)(task->Epickup_flag)) {
        PRINTF(("矢印君はすでにいません。\n"));
        task->Eflags_0c |= ENE_STATE_DEAD;
        return;
    }

    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80 | ENE_FLAG_MOVE
                    | ENE_FLAG_FALL_OUT | ENE_FLAG_NO_DMG;
    task->hit_kind = HIT_KIND_TREASURE;
    (*ene_util_set_atk_sphere)(task, 500, 50, 0);
    (*ene_util_set_model_scaled)(task, 0);
    (*ene_util_shadow_create)(task, 8, 0);
    (*ene_util_face_cam)(task);

    PRINTF(("矢印君をセットします。[%x]\n", task));
    (*tsk_chg)(pickups_yajirushi_wait_touch);
}

void pickups_yajirushi_wait_touch(Task *task, ObjSolid *obj)
{
    if (task->Eflags_0c & ENE_STATE_TOUCHED) {
#ifndef JAPAN_0
        (*ene_talk_lock_input)();
#endif

        (*scTalkStart)(0x6C);
        (*ene_util_set_atk_sphere)(task, 0, 0, 0);
        (*ene_util_shadow_hide)(task);
        (*flag_set)(task->Epickup_flag);
        task->Eflags_04 = 0;
        (*tsk_chg)(pickups_glow);
    }
}

void pickups_glow(Task *task, ObjSolid *obj)
{
    (*ene_util_sparkle_create)(task, 0);
    (*tsk_chg)(pickups_wait_talk);
}

void pickups_wait_talk(Task *task, ObjSolid *obj)
{
    if (!(*scenario_is_running)()) {
        (*ene_talk_unlock_input)();
        (*tsk_kill_self_and_children)();
    }
}

void pickups_korezou_init(Task *task, ObjSolid *obj)
{
    if ((*flag_test)(task->Epickup_flag)) {
        PRINTF(("これぞう君はすでにいません。\n"));
        task->Eflags_0c |= ENE_STATE_DEAD;
        return;
    }

    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80 | ENE_FLAG_MOVE
                    | ENE_FLAG_FALL_OUT | ENE_FLAG_NO_DMG;
    task->hit_kind = HIT_KIND_TREASURE;
    (*ene_util_set_atk_sphere)(task, 500, 50, 0);
    (*ene_util_set_model_scaled)(task, 0);
    (*ene_util_shadow_create)(task, 8, 0);
    (*ene_util_face_cam)(task);

    PRINTF((" korezou start %x\n", task));
    (*tsk_chg)(pickups_korezou_wait_touch);
}

void pickups_korezou_wait_touch(Task *task, ObjSolid *obj)
{
    if (task->Eflags_0c & ENE_STATE_TOUCHED) {
#ifndef JAPAN_0
        (*ene_talk_lock_input)();
#endif

        (*scTalkStart)(0x6B);
        (*ene_util_set_atk_sphere)(task, 0, 0, 0);
        (*ene_util_shadow_hide)(task);
        task->Eflags_04 = 0;
        (*flag_set)(task->Epickup_flag);
        (*tsk_chg)(pickups_glow);
    }
}

void pickups_dango2_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80 | ENE_FLAG_MOVE
                    | ENE_FLAG_FALL_OUT | ENE_FLAG_NO_DMG;
    (*ene_util_set_atk_sphere)(task, 500, 50, 0);
    (*ene_util_set_model_scaled)(task, 0);
    (*ene_util_shadow_create)(task, 8, 0);
    (*ene_util_face_cam)(task);

    task->hit_kind = HIT_KIND_PICKUP;
    task->Epickup_child = (*ene_util_sparkle_create)(task, 1);
    PRINTF((" dango2 start %x\n", task));
    (*tsk_chg)(pickups_dango2_wait_touch);
}

void pickups_dango2_wait_touch(Task *task, ObjSolid *obj)
{
    if (task->Eflags_0c & ENE_STATE_TOUCHED) {
        task->Eflags_04 &= ~ENE_FLAG_SHADOW;
        (*SdSet)(0x26C);
        (*pl_change_add_health)(40);
        (*tsk_chg)(pickups_end);
    }
}

void pickups_end(Task *task, ObjSolid *obj)
{
    (*ene_util_sparkle_create)(task, 0);

    if (task->Epickup_child != NULL) {
        task->Epickup_child->Ebuf00B[0] = 1;
    }

    (*ene_talk_unlock_input)();

#ifndef JAPAN_0
    (*tsk_kill_self_and_children)();
#endif
}

void pickups_maneki_gin_init(Task *task, ObjSolid *obj)
{
    int kind;

    if ((*flag_test)(task->Epickup_flag)) {
        PRINTF(("銀のまねきねこはすでにいません。\n"));
        task->Eflags_0c |= ENE_STATE_DEAD;
        return;
    }

    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80 | ENE_FLAG_MOVE
                    | ENE_FLAG_FALL_OUT | ENE_FLAG_NO_DMG;
    task->hit_kind = HIT_KIND_TREASURE;
    (*ene_util_set_atk_sphere)(task, 500, 50, 0);
    kind = task->Etype2;
    task->Etype2 = 1;
    (*ene_util_set_model_scaled)(task, 2);
    task->Etype2 = kind;
    (*ene_util_shadow_create)(task, 8, 0);
    (*ene_util_face_cam)(task);
    PRINTF(("銀のまねきねこをセットします。%x\n", task));
    (*tsk_chg)(pickups_maneki_gin_wait_touch);
}

void pickups_maneki_gin_wait_touch(Task *task, ObjSolid *obj)
{
    if (task->Eflags_0c & ENE_STATE_TOUCHED) {
#ifndef JAPAN_0
        (*ene_talk_lock_input)();
#endif

        (*ene_util_sparkle_create)(task, 0);
        (*flag_set)(task->Epickup_flag);

        if ((*flag_test)(SAVE_FLAG_SILVER_CAT_HUSBAND_WIFE_ROCKS)) {
            (*scTalkStart)(0x312);
        } else {
            (*scTalkStart)(0x66);
        }

        (*ene_util_set_atk_sphere)(task, 0, 0, 0);
        (*ene_util_shadow_hide)(task);
        task->Eflags_04 = 0;
        (*tsk_chg)(pickups_maneki_wait_talk);
    }
}

void pickups_maneki_wait_talk(Task *task, ObjSolid *obj)
{
#ifdef JAPAN_0
    (*scenario_is_running)();
    PRINTF(("集めた招き猫の数=%d \n"));
    (*ene_talk_unlock_input)();
    (*tsk_kill_self_and_children)();
#else
    if (!(*scenario_is_running)()) {
        PRINTF(("集めた招き猫の数=%d \n"));
        (*save_check_lucky_cats)();
        (*ene_talk_unlock_input)();
        (*tsk_kill_self_and_children)();
    }
#endif
}

void pickups_maneki_kin_init(Task *task, ObjSolid *obj)
{
    int kind;

    if ((*flag_test)(task->Epickup_flag)) {
        PRINTF(("金のまねきねこはすでにいません。\n"));
        task->Eflags_0c |= ENE_STATE_DEAD;
        return;
    }

    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80 | ENE_FLAG_MOVE
                    | ENE_FLAG_FALL_OUT | ENE_FLAG_NO_DMG;
    task->hit_kind = HIT_KIND_TREASURE;
    (*ene_util_set_atk_sphere)(task, 500, 50, 0);
    kind = task->Etype2;
    task->Etype2 = 1;
    (*ene_util_set_model_scaled)(task, 1);
    task->Etype2 = kind;

    (*ene_util_shadow_create)(task, 8, 0);
    (*ene_util_face_cam)(task);
    task->Epickup_child = (*ene_util_sparkle_create)(task, 0);

    PRINTF(("金のまねきねこをセットします。 %x\n", task));
    (*tsk_chg)(pickups_maneki_kin_wait_touch);
}

void pickups_maneki_kin_wait_touch(Task *task, ObjSolid *obj)
{
    if (task->Eflags_0c & ENE_STATE_TOUCHED) {
#ifndef JAPAN_0
        (*ene_talk_lock_input)();
#endif

        (*ene_util_sparkle_create)(task, 0);
        (*scTalkStart)(0x6A);
        (*ene_util_set_atk_sphere)(task, 0, 0, 0);
        (*ene_util_shadow_hide)(task);
        task->Eflags_04 = 0;
        (*flag_set)(task->Epickup_flag);

        if (task->Epickup_child != NULL) {
            task->Epickup_child->Ebuf00B[0] = 1;
        }

        (*tsk_chg)(pickups_maneki_wait_talk);
    }
}

void pickups_ooiri_init(Task *task, ObjSolid *obj)
{
    if ((*flag_test)(task->Epickup_flag)) {
        PRINTF(("大入袋はすでにありません。\n"));
        task->Eflags_0c |= ENE_STATE_DEAD;
        return;
    }

    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80 | ENE_FLAG_MOVE
                    | ENE_FLAG_FALL_OUT | ENE_FLAG_NO_DMG;
    task->hit_kind = HIT_KIND_TREASURE;
    (*ene_util_set_atk_sphere)(task, 500, 50, 0);
    (*ene_util_set_model_scaled)(task, 0);
    (*ene_util_shadow_create)(task, 8, 0);

    obj->sx = obj->sy = obj->sz = 0.02f;
    task->Epickup_child = (*ene_util_sparkle_create)(task, 1);
    PRINTF(("大入袋をセットします。 %x\n", task));
    (*tsk_chg)(pickups_ooiri_wait_touch);
}

void pickups_ooiri_wait_touch(Task *task, ObjSolid *obj)
{
    obj->ry = (obj->ry + 4) & 0x3FF;

    if (task->Eflags_0c & ENE_STATE_TOUCHED) {
#ifndef JAPAN_0
        (*ene_talk_lock_input)();
#endif

        (*scTalkStart)(0x64);
        (*ene_util_set_atk_sphere)(task, 0, 0, 0);
        (*ene_util_shadow_hide)(task);
        task->Eflags_04 = 0;
        (*flag_set)(task->Epickup_flag);

        if (task->Epickup_child != NULL) {
            task->Epickup_child->Ebuf00B[0] = 1;
        }

        (*tsk_chg)(pickups_end);
    }
}
