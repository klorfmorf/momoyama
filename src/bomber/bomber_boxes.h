#ifndef BOMBER_BOMBER_BOXES_H
#define BOMBER_BOMBER_BOXES_H

#include "common.h"
#include "task.h"

void bomber_boxes_init(Task *task, ObjSolid *obj);
void bomber_boxes_main(Task *task, ObjSolid *obj);
void bomber_boxes_defeat(Task *task, ObjSolid *obj);

#endif  // BOMBER_BOMBER_BOXES_H
