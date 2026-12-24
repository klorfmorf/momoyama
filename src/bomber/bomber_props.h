#ifndef BOMBER_BOMBER_PROPS_H
#define BOMBER_BOMBER_PROPS_H

#include "common.h"
#include "task.h"

void bomber_props_init(Task *task, ObjSolid *obj);
void bomber_props_main(Task *task, ObjSolid *obj);
void bomber_props_remove(Task *task);

#endif  // BOMBER_BOMBER_PROPS_H
