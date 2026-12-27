/*
 * Author: unknown
 */

#include "enemy_tlb/demo_test.h"
#include "enemy/ene_util.h"
#include "sys/scenario.h"

void demo_test_init(Task *task, ObjSolid *obj)
{
    PRINTF(("demo: demo_test (TLB)\n"));
}

void demo_test_sc_anim_set(Task *task)
{
    task->Eflags_04 |= ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE;
    task->Etype2 = g_scenario_arg_1;
    (*ene_util_set_anim)(task, g_scenario_arg_3, (float)g_scenario_arg_4 / 256, 1);
    PRINTF(("demo: demo_test (TLB) end\n"));
}
