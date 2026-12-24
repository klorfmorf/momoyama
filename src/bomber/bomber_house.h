#ifndef BOMBER_BOMBER_HOUSE_H
#define BOMBER_BOMBER_HOUSE_H

#include "common.h"
#include "task.h"

void bomber_house_init(Task *task, ObjSolid *obj);
void bomber_house_main(Task *task, ObjSolid *obj);
void bomber_house_defeat(Task *task, ObjSolid *obj);

#endif  // BOMBER_BOMBER_HOUSE_H
