#ifndef BOMBER_BOMBER_SHOT_LIST_H
#define BOMBER_BOMBER_SHOT_LIST_H

#include "common.h"
#include "task.h"
#include "bomber/bomber.h"

void bomber_shot_list_init(Task *task, ObjSolid *obj);
void bomber_shot_list_idle(Task *task, ObjSolid *obj);
void bomber_shot_list_remove(Task *task);
unsigned char bomber_shot_list_is_full(BomberGame *game);
void bomber_shot_list_add(Task *task);

#endif  // BOMBER_BOMBER_SHOT_LIST_H
