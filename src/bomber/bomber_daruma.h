#ifndef BOMBER_BOMBER_DARUMA_H
#define BOMBER_BOMBER_DARUMA_H

#include "common.h"
#include "task.h"
#include "bomber/bomber.h"

typedef struct BomberDarumaWork {
    /* 0x00 */ int speed_y;
    /* 0x04 */ int speed_z;
    /* 0x08 */ float goal_y;
    /* 0x0C */ short roll;
} BomberDarumaWork;  // size = 0x10

#define BOMBER_DARUMA_WORK(task) ((BomberDarumaWork *)BOMBER_WORK(task)->kind)

void bomber_daruma_init(Task *task, ObjSolid *obj);
void bomber_daruma_main(Task *task, ObjSolid *obj);
void bomber_daruma_fall(Task *task, ObjSolid *obj);
void bomber_daruma_level(Task *task, ObjSolid *obj);
void bomber_daruma_fly(Task *task, ObjSolid *obj);
void bomber_daruma_defeat(Task *task, ObjSolid *obj);

#endif  // BOMBER_BOMBER_DARUMA_H
