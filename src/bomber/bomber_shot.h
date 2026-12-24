#ifndef BOMBER_BOMBER_SHOT_H
#define BOMBER_BOMBER_SHOT_H

#include "common.h"
#include "task.h"
#include "bomber/bomber.h"

typedef struct BomberShotWork {
    /* 0x00 */ float vel_x;
    /* 0x04 */ float vel_y;
    /* 0x08 */ float vel_z;
    /* 0x0C */ unsigned short spin;
} BomberShotWork;  // size = 0x10

#define BOMBER_SHOT_WORK(task) ((BomberShotWork *)BOMBER_WORK(task)->kind)

void bomber_shot_init(Task *task, ObjSolid *obj);
void bomber_shot_main(Task *task, ObjSolid *obj);
void bomber_shot_hit_main(Task *task, ObjSolid *obj);
void bomber_shot_burst_init(Task *task, ObjSolid *obj);
void bomber_shot_burst(Task *task, ObjSolid *obj);
int bomber_shot_create(Task *task, ObjSolid *obj);

#endif  // BOMBER_BOMBER_SHOT_H
