#ifndef BOMBER_BOMBER_SHOTS_H
#define BOMBER_BOMBER_SHOTS_H

#include "common.h"
#include "task.h"
#include "bomber/bomber.h"

void bomber_shots_init(Task *task, ObjSolid *obj);
void bomber_shots_idle(Task *task, ObjSolid *obj);
void bomber_shots_remove(Task *task);
unsigned char bomber_shots_is_full(BomberGame *game);
void bomber_shots_add(Task *task);

#endif  // BOMBER_BOMBER_SHOTS_H
