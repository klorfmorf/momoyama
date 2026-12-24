#ifndef BOMBER_BOMBER_BRIDGE_H
#define BOMBER_BOMBER_BRIDGE_H

#include "common.h"
#include "task.h"

void bomber_bridge_init(Task *task, ObjSolid *obj);
void bomber_bridge_main(Task *task, ObjSolid *obj);
void bomber_bridge_defeat(Task *task, ObjSolid *obj);

#endif  // BOMBER_BOMBER_BRIDGE_H
