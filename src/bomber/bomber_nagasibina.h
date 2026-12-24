#ifndef BOMBER_BOMBER_NAGASIBINA_H
#define BOMBER_BOMBER_NAGASIBINA_H

#include "common.h"
#include "task.h"

void bomber_nagasibina_init(Task *task, ObjSolid *obj);
void bomber_nagasibina_main(Task *task, ObjSolid *obj);
void bomber_nagasibina_hold(Task *task, ObjSolid *obj);
void bomber_nagasibina_swing(Task *task, ObjSolid *obj);
void bomber_nagasibina_defeat(Task *task, ObjSolid *obj);

#endif  // BOMBER_BOMBER_NAGASIBINA_H
