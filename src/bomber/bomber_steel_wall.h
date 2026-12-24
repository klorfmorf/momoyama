#ifndef BOMBER_BOMBER_STEEL_WALL_H
#define BOMBER_BOMBER_STEEL_WALL_H

#include "common.h"
#include "task.h"

void bomber_steel_wall_init(Task *task, ObjSolid *obj);
void bomber_steel_wall_main(Task *task, ObjSolid *obj);
void bomber_steel_wall_defeat(Task *task, ObjSolid *obj);

#endif  // BOMBER_BOMBER_STEEL_WALL_H
