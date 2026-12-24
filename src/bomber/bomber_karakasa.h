#ifndef BOMBER_BOMBER_KARAKASA_H
#define BOMBER_BOMBER_KARAKASA_H

#include "common.h"
#include "task.h"
#include "bomber/bomber.h"

typedef struct BomberKarakasaWork {
    /* 0x00 */ int speed;
    /* 0x04 */ int accel;
    /* 0x08 */ short timer;
} BomberKarakasaWork;  // size = 0xC

#define BOMBER_KARAKASA_WORK(task) ((BomberKarakasaWork *)BOMBER_WORK(task)->kind)

void bomber_karakasa_init(Task *task, ObjSolid *obj);
void bomber_karakasa_main(Task *task, ObjSolid *obj);
void bomber_karakasa_hold(Task *task, ObjSolid *obj);
void bomber_karakasa_swing(Task *task, ObjSolid *obj);
void bomber_karakasa_defeat(Task *task, ObjSolid *obj);

#endif  // BOMBER_BOMBER_KARAKASA_H
