#ifndef ENEMY_TLB_EDO_TOBIRA_H
#define ENEMY_TLB_EDO_TOBIRA_H

#include "common.h"
#include "task.h"

#define Earg_side     work.E.buf[2].hu0
#define Earg_stops_pl work.E.buf[2].hu1

void edo_tobira_monban_idle(Task *task, ObjSolid *obj);
void edo_tobira_monban_talk_result(Task *task, ObjSolid *obj);
void edo_tobira_monban_wait_open(Task *task, ObjSolid *obj);
void edo_tobira_monban_init(Task *task, ObjSolid *obj);
void edo_tobira_gate_end(Task *task, ObjSolid *obj);
void edo_tobira_gate_opening(Task *task, ObjSolid *obj);
void edo_tobira_gate_wait_touch(Task *task, ObjSolid *obj);
void edo_tobira_gate_wait_walk_in(Task *task, ObjSolid *obj);
void edo_tobira_gate_wait_monban(Task *task, ObjSolid *obj);
void edo_tobira_gate_init(Task *task, ObjSolid *obj);
void edo_tobira_wall_wait_open(Task *task, ObjSolid *obj);
void edo_tobira_wall_init(Task *task, ObjSolid *obj);

#endif  // ENEMY_TLB_EDO_TOBIRA_H
