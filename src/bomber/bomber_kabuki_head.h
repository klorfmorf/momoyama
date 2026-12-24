#ifndef BOMBER_BOMBER_KABUKI_HEAD_H
#define BOMBER_BOMBER_KABUKI_HEAD_H

#include "common.h"
#include "task.h"
#include "bomber/bomber.h"

typedef struct BomberKabukiHeadWork {
    /* 0x00 */ int speed_x;
    /* 0x04 */ int accel_x;
    /* 0x08 */ int speed_y;
    /* 0x0C */ int accel_y;
} BomberKabukiHeadWork;  // size = 0x10

#define BOMBER_KABUKI_HEAD_WORK(task) ((BomberKabukiHeadWork *)BOMBER_WORK(task)->kind)

void bomber_kabuki_head_init(Task *task, ObjSolid *obj);
void bomber_kabuki_head_main(Task *task, ObjSolid *obj);
void bomber_kabuki_head_defeat(Task *task, ObjSolid *obj);

#endif  // BOMBER_BOMBER_KABUKI_HEAD_H
