#ifndef BOMBER_BOMBER_BALL_LIST_H
#define BOMBER_BOMBER_BALL_LIST_H

#include "common.h"
#include "task.h"
#include "bomber/bomber.h"

void bomber_ball_list_init(Task *task, ObjSolid *obj);
void bomber_ball_list_idle(Task *task, ObjSolid *obj);
void bomber_ball_list_remove(Task *task);
unsigned char bomber_ball_list_is_full(BomberGame *game);
void bomber_ball_list_add(Task *task);

#endif  // BOMBER_BOMBER_BALL_LIST_H
