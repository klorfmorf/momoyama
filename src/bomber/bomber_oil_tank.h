#ifndef BOMBER_BOMBER_OIL_TANK_H
#define BOMBER_BOMBER_OIL_TANK_H

#include "common.h"
#include "task.h"

void bomber_oil_tank_init(Task *task, ObjSolid *obj);
void bomber_oil_tank_main(Task *task, ObjSolid *obj);
void bomber_oil_tank_defeat(Task *task, ObjSolid *obj);

#endif  // BOMBER_BOMBER_OIL_TANK_H
