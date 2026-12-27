#ifndef ENEMY_TLB_POT_H
#define ENEMY_TLB_POT_H

#include "common.h"
#include "task.h"

#define Epot_setting work.E.buf[6].u
#define Epot_thrown  work.E.buf[6].b0
#define Epot_count   work.E.buf[6].b1
#define Epot_falls   work.E.buf[6].b2

void pot_init(Task *task, ObjSolid *obj);
void pot_wait(Task *task, ObjSolid *obj);
void pot_hit(Task *task, ObjSolid *obj);
void pot_break(Task *task, ObjSolid *obj);
void pot_end(Task *task, ObjSolid *obj);

#endif  // ENEMY_TLB_POT_H
