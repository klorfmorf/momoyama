#ifndef BOMBER_BOMBER_SMOKE_H
#define BOMBER_BOMBER_SMOKE_H

#include "common.h"
#include "task.h"
#include "bomber/bomber.h"

void bomber_smoke_init(Task *task, ObjSolid *obj);
void bomber_smoke_main(Task *task, ObjSolid *obj);
void bomber_smoke_stay(Task *task, ObjSolid *obj);
void bomber_smoke_put_fixed(Task *task, ObjSolid *obj);
void bomber_smoke_follow(Task *task, ObjSolid *obj);
void bomber_smoke_put_follow(Task *task, ObjSolid *obj);
Task *bomber_smoke_create(Task *task, unsigned char step, float size, unsigned char period,
                          unsigned char r, unsigned char g, unsigned char b, unsigned char a,
                          float x, float y, float z, float offset_x, float offset_y,
                          float offset_z);
Task *bomber_smoke_attach(Task *task, Task *puffs, unsigned char step);
int bomber_smoke_add(Task *puffs, float size, unsigned char period, unsigned char r,
                     unsigned char g, unsigned char b, unsigned char a, float x, float y, float z,
                     float offset_x, float offset_y, float offset_z);
Task *bomber_smoke_hold(Task *task, Task *effect, unsigned char step);
void bomber_smoke_release(Task *task);

#endif  // BOMBER_BOMBER_SMOKE_H
