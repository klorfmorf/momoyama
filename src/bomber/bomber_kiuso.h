#ifndef BOMBER_BOMBER_KIUSO_H
#define BOMBER_BOMBER_KIUSO_H

#include "common.h"
#include "task.h"
#include "bomber/bomber.h"

typedef struct BomberKiusoWork {
    /* 0x00 */ int speed_y;
} BomberKiusoWork;  // size = 0x4

#define BOMBER_KIUSO_WORK(task) ((BomberKiusoWork *)BOMBER_WORK(task)->kind)

void bomber_kiuso_init(Task *task, ObjSolid *obj);
void bomber_kiuso_main(Task *task, ObjSolid *obj);
void bomber_kiuso_wait(Task *task, ObjSolid *obj);
void bomber_kiuso_fall(Task *task, ObjSolid *obj);
void bomber_kiuso_landed(Task *task, ObjSolid *obj);
void bomber_kiuso_defeat(Task *task, ObjSolid *obj);

#endif  // BOMBER_BOMBER_KIUSO_H
