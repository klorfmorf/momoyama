#ifndef BOMBER_BOMBER_BACKDROP_H
#define BOMBER_BOMBER_BACKDROP_H

#include "common.h"
#include "task.h"
#include "sys/obj.h"

void bomber_backdrop_init(Task *task, ObjSolid *obj);
void bomber_backdrop_scroll(Task *task, ObjGbg *image);
void bomber_backdrop_end_wait(Task *task, ObjSolid *obj);
void bomber_backdrop_fade_in(Task *task, ObjGbg *image);

#endif  // BOMBER_BOMBER_BACKDROP_H
