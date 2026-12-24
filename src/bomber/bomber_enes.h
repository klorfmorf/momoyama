#ifndef BOMBER_BOMBER_ENES_H
#define BOMBER_BOMBER_ENES_H

#include "common.h"
#include "task.h"

void bomber_enes_init(Task *task, ObjSolid *obj);
void bomber_enes_main(Task *task, ObjSolid *obj);
void bomber_enes_remove(Task *task);

#endif  // BOMBER_BOMBER_ENES_H
