#ifndef BOMBER_BOMBER_SEA_ROCK_H
#define BOMBER_BOMBER_SEA_ROCK_H

#include "common.h"
#include "task.h"

void bomber_sea_rock_init(Task *task, ObjSolid *obj);
void bomber_sea_rock_main(Task *task, ObjSolid *obj);
void bomber_sea_rock_defeat(Task *task, ObjSolid *obj);

#endif  // BOMBER_BOMBER_SEA_ROCK_H
