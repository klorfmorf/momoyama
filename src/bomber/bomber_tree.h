#ifndef BOMBER_BOMBER_TREE_H
#define BOMBER_BOMBER_TREE_H

#include "common.h"
#include "task.h"

void bomber_tree_init(Task *task, ObjSolid *obj);
void bomber_tree_main(Task *task, ObjSolid *obj);
void bomber_tree_defeat(Task *task, ObjSolid *obj);

#endif  // BOMBER_BOMBER_TREE_H
