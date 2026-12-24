/*
 * Author: Katsuma Kashiwagi (likely)
 */

#include "enemy/ene_show.h"
#include "enemy/ene_spawn.h"
#include "enemy/ene_talk.h"
#include "enemy/ene_util.h"
#include "sys/tsk.h"
#include "sys/warp.h"

void ene_show_nop(void) {}

void ene_show_nop_2(Task *task, ObjSolid *obj) {}

void ene_show_nop_3(void) {}

void ene_show_nop_4(Task *task, ObjSolid *obj) {}

void ene_show_nop_5(void) {}

void ene_show_nop_6(Task *task, ObjSolid *obj) {}

void ene_show_nop_7(void) {}

void ene_show_nop_8(Task *task, ObjSolid *obj) {}

void ene_show_nop_9(Task *task, ObjSolid *obj) {}

void ene_show_nop_10(Task *task, ObjSolid *obj) {}

void ene_show_nop_11(Task *task, ObjSolid *obj) {}

void ene_show_nop_12(Task *task, ObjSolid *obj) {}

void ene_show_nop_13(Task *task, ObjSolid *obj) {}

void ene_show_nop_14(Task *task, ObjSolid *obj) {}

void ene_show_nop_15(Task *task, ObjSolid *obj) {}

void ene_show_nop_16(Task *task, ObjSolid *obj) {}

void ene_show_nop_17(Task *task, ObjSolid *obj) {}

void ene_show_nop_18(void) {}

void ene_show_nop_19(Task *task, ObjSolid *obj) {}

void ene_show_talk_then_logo(Task *task, ObjSolid *obj)
{
    if (ene_talk_person_check(task) != 1 && task->Etalk_resume != NULL) {
        warp_to_konami_logo();
    }
}

void ene_show_dancin_init(Task *task, ObjSolid *obj)
{
    PRINTF(("ショウ専用ダンシンをセットします。\n"));
    ene_talk_person_init(task);
    ene_talk_set_anim(task, 0, 1.0f / 3.0f, 1);
    obj->sx = obj->sy = obj->sz = 0.1f;
    (*ene_util_shadow_create)(task, 10, 0);
    task->Etalk_resume = NULL;
    tsk_chg(ene_show_talk_then_logo);
}

void ene_show_lily_init(Task *task, ObjSolid *obj)
{
    PRINTF(("ショウ専用蘭子をセットします。\n"));
    ene_talk_person_init(task);
    ene_talk_set_anim(task, 0, 1.0f / 3.0f, 1);
    obj->sx = obj->sy = obj->sz = 0.1f;
    (*ene_util_shadow_create)(task, 10, 0);
    tsk_chg(ene_show_talk_then_logo);
}
