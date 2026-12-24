#ifndef BOMBER_BOMBER_CARGO_SHIP_H
#define BOMBER_BOMBER_CARGO_SHIP_H

#include "common.h"
#include "task.h"
#include "bomber/bomber.h"

typedef struct BomberCargoShipWork {
    /* 0x00 */ float bob_y;
    /* 0x04 */ int speed;
    /* 0x08 */ int accel;
    /* 0x0C */ short timer;
} BomberCargoShipWork;  // size = 0x10

#define BOMBER_CARGO_SHIP_WORK(task) ((BomberCargoShipWork *)BOMBER_WORK(task)->kind)

void bomber_cargo_ship_init(Task *task, ObjSolid *obj);
void bomber_cargo_ship_main(Task *task, ObjSolid *obj);
void bomber_cargo_ship_hold(Task *task, ObjSolid *obj);
void bomber_cargo_ship_swing(Task *task, ObjSolid *obj);
void bomber_cargo_ship_defeat(Task *task, ObjSolid *obj);

#endif  // BOMBER_BOMBER_CARGO_SHIP_H
