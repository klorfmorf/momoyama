#ifndef BOMBER_BOMBER_BALLS_H
#define BOMBER_BOMBER_BALLS_H

#include "common.h"
#include "task.h"
#include "bomber/bomber.h"

void bomber_balls_init(Task *task, ObjSolid *obj);
void bomber_balls_idle(Task *task, ObjSolid *obj);
void bomber_balls_remove(Task *task);
unsigned char bomber_balls_is_full(BomberGame *game);
void bomber_balls_add(Task *task);

#endif  // BOMBER_BOMBER_BALLS_H
