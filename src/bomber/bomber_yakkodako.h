#ifndef BOMBER_BOMBER_YAKKODAKO_H
#define BOMBER_BOMBER_YAKKODAKO_H

#include "common.h"
#include "task.h"
#include "bomber/bomber.h"

typedef struct BomberYakkodakoWork {
    /* 0x00 */ int speed_z;
    /* 0x04 */ short timer;
} BomberYakkodakoWork;  // size = 0x8

#define BOMBER_YAKKODAKO_WORK(task) ((BomberYakkodakoWork *)BOMBER_WORK(task)->kind)

void bomber_yakkodako_init(Task *task, ObjSolid *obj);
void bomber_yakkodako_main(Task *task, ObjSolid *obj);
void bomber_yakkodako_dash(Task *task, ObjSolid *obj);
void bomber_yakkodako_drift(Task *task, ObjSolid *obj);
void bomber_yakkodako_to_dash(Task *task);
void bomber_yakkodako_to_drift(Task *task);
void bomber_yakkodako_defeat(Task *task, ObjSolid *obj);

#endif  // BOMBER_BOMBER_YAKKODAKO_H
