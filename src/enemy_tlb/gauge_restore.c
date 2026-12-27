/*
 * Author: unknown
 */

#include "enemy_tlb/gauge_restore.h"
#include "douchu/gauge.h"
#include "enemy/ene_talk.h"
#include "sys/tsk.h"

void gauge_restore_main(Task *task, ObjSolid *obj)
{
    (*gauge_show)();
    (*ene_talk_unlock_input)();
    (*tsk_kill_self_and_children)();
}
