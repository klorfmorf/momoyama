#ifndef BOMBER_BOMBER_CRANE_H
#define BOMBER_BOMBER_CRANE_H

#include "common.h"
#include "task.h"

void bomber_crane_init(Task *task, ObjSolid *obj);
void bomber_crane_main(Task *task, ObjSolid *obj);
void bomber_crane_defeat(Task *task, ObjSolid *obj);

#endif  // BOMBER_BOMBER_CRANE_H
